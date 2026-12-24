/* PS/2 keyboard (scan code set 2) to NABU keyboard codes, the joysticks,
 * and the menu's keys.
 *
 * The NABU keyboard sends ASCII (Ctrl+letter 01-1A; GO 0D, DEL 7F), and
 * for its other keys a code when the key goes down and another when it
 * comes up: right arrow E0/F0, left E1/F1, up E2/F2, down E3/F3, |||> E4/F4,
 * <||| E5/F5, NO E6/F6, YES E7/F7, SYM E8/F8, PAUSE E9/F9, TV/NABU EA/FA.
 * The joysticks: 80 (joystick 1) or 81 (joystick 2), then A0 + fire 10,
 * up 08, right 04, down 02, left 01, when one changes.  Every 3.7 seconds
 * it sends 94, which the ROM waits for at power-on.
 *
 * PC keys: Enter GO, Backspace and Delete DEL, Page Down |||>, Page Up
 * <|||, F1 YES, F2 NO, F3 TV/NABU, F4 SYM, F5 / Pause PAUSE.  F12 opens
 * the menu, Ctrl+Alt+Del resets the NABU.
 */

#include "pff/pff.h"
#include "nabu.h"

/* Scan codes 00-7F without and with Shift; 0 = not a character key */
static const char norm[128] = {
    0,   0,   0,   0,   0,   0,   0,   0,   0,   0,   0,   0,   0,   9, '`',  0,
    0,   0,   0,   0,   0, 'q', '1',  0,   0,   0, 'z', 's', 'a', 'w', '2',  0,
    0, 'c', 'x', 'd', 'e', '4', '3',  0,   0, ' ', 'v', 'f', 't', 'r', '5',  0,
    0, 'n', 'b', 'h', 'g', 'y', '6',  0,   0,   0, 'm', 'j', 'u', '7', '8',  0,
    0, ',', 'k', 'i', 'o', '0', '9',  0,   0, '.', '/', 'l', ';', 'p', '-',  0,
    0,   0, '\'', 0, '[', '=',  0,   0,   0,   0,  13, ']',  0, '\\', 0,   0,
    0,   0,   0,   0,   0,   0,   8,   0,   0, '1',  0, '4', '7',  0,   0,   0,
  '0', '.', '2', '5', '6', '8',  27,  0,   0, '+', '3', '-', '*', '9',  0,   0
};
static const char shft[128] = {
    0,   0,   0,   0,   0,   0,   0,   0,   0,   0,   0,   0,   0,   9, '~',  0,
    0,   0,   0,   0,   0, 'Q', '!',  0,   0,   0, 'Z', 'S', 'A', 'W', '@',  0,
    0, 'C', 'X', 'D', 'E', '$', '#',  0,   0, ' ', 'V', 'F', 'T', 'R', '%',  0,
    0, 'N', 'B', 'H', 'G', 'Y', '^',  0,   0,   0, 'M', 'J', 'U', '&', '*',  0,
    0, '<', 'K', 'I', 'O', ')', '(',  0,   0, '>', '?', 'L', ':', 'P', '_',  0,
    0,   0, '"',  0, '{', '+',  0,   0,   0,   0,  13, '}',  0, '|',  0,   0,
    0,   0,   0,   0,   0,   0,   8,   0,   0, '1',  0, '4', '7',  0,   0,   0,
  '0', '.', '2', '5', '6', '8',  27,  0,   0, '+', '3', '-', '*', '9',  0,   0
};

static BYTE mq[8], mq_r, mq_w;        /* menu keys */
static BYTE e0, brk, skip;
static BYTE lshift, rshift, lctrl, rctrl, lalt, ralt;
static BYTE caps;
static BYTE joy_last[2];
static BYTE wd_frame;

BYTE key_hot;
BYTE key_mode = 1;

/* NABU keyboard bytes */
#define NQ 16
static BYTE nq[NQ], nq_r, nq_w;

static void put_nabu(BYTE k)
{
    BYTE n = (nq_w + 1) & (NQ - 1);
    if (n != nq_r) {
        nq[nq_w] = k;
        nq_w = n;
    }
}

static void put_menu(BYTE k)
{
    BYTE n = (mq_w + 1) & 7;
    if (n != mq_r) {
        mq[mq_w] = k;
        mq_w = n;
    }
}

/* A NABU special key (E0-EA): its code, 0 if not one */
static BYTE special(BYTE c, BYTE ext)
{
    if (ext) {
        switch (c) {
        case 0x74: return 0xE0;                 /* right */
        case 0x6B: return 0xE1;                 /* left */
        case 0x75: return 0xE2;                 /* up */
        case 0x72: return 0xE3;                 /* down */
        case 0x7A: return 0xE4;                 /* Page Down: |||> */
        case 0x7D: return 0xE5;                 /* Page Up: <||| */
        default:   return 0;
        }
    }
    switch (c) {
    case 0x05: return 0xE7;                     /* F1: YES */
    case 0x06: return 0xE6;                     /* F2: NO */
    case 0x04: return 0xEA;                     /* F3: TV/NABU */
    case 0x0C: return 0xE8;                     /* F4: SYM */
    case 0x03: return 0xE9;                     /* F5: PAUSE */
    default:   return 0;
    }
}

/* A key went down: the NABU's ASCII code, or 0 */
static BYTE nabu_code(BYTE c, BYTE ext)
{
    BYTE ctrl = lctrl | rctrl;
    BYTE k;

    if (ext) {
        switch (c) {
        case 0x71: return 0x7F;                 /* Delete: DEL */
        case 0x4A: return '/';
        case 0x5A: return 13;
        default:   return 0;
        }
    }
    if (c >= 0x80)
        return 0;
    if (c == 0x66)
        return 0x7F;                            /* Backspace: DEL */
    k = (lshift | rshift) ? shft[c] : norm[c];
    if (!k)
        return 0;
    if (caps && k >= 'a' && k <= 'z')
        k -= 32;
    if (ctrl) {
        if ((k >= 'a' && k <= 'z') || (k >= 'A' && k <= 'Z'))
            return k & 0x1F;
        if (k == '[') return 0x1B;
        if (k == '\\') return 0x1C;
        if (k == ']') return 0x1D;
        if (k == '^' || k == '6') return 0x1E;
        if (k == '_' || k == '-') return 0x1F;
        if (k == '@' || k == '2') return 0x00;
    }
    return k;
}

/* A key went down: the menu's code, or 0 */
static BYTE menu_code(BYTE c, BYTE ext)
{
    if (ext) {
        switch (c) {
        case 0x75: return K_UP;
        case 0x72: return K_DOWN;
        case 0x6B: return K_LEFT;
        case 0x74: return K_RIGHT;
        case 0x7D: return K_PGUP;
        case 0x7A: return K_PGDN;
        case 0x6C: return K_HOME;
        case 0x69: return K_END;
        case 0x71: return K_DEL;
        case 0x5A: return K_ENTER;
        default:   return 0;
        }
    }
    if (c == 0x03) return K_F5;
    if (c == 0x07) return K_F12;
    if (c >= 0x80)
        return 0;
    return (lshift | rshift) ? shft[c] : norm[c];
}

static void scan(void)
{
    BYTE c, k, down;

    while (AD_KEY_AVAIL & 1) {
        c = AD_KEY;
        if (skip) {                             /* the rest of Pause's codes */
            --skip;
            continue;
        }
        if (c == 0xE1) {                        /* Pause: E1 14 77 E1 F0 14 F0 77 */
            skip = 7;
            if (!key_mode) {
                put_nabu(0xE9);
                put_nabu(0xF9);
            }
            continue;
        }
        if (c == 0xE0) { e0 = 1; continue; }
        if (c == 0xF0) { brk = 1; continue; }
        down = !brk;
        brk = 0;

        /* modifiers */
        if (!e0 && c == 0x12) { lshift = down; continue; }
        if (!e0 && c == 0x59) { rshift = down; continue; }
        if (c == 0x14) { if (e0) rctrl = down; else lctrl = down; e0 = 0; continue; }
        if (c == 0x11) { if (e0) ralt = down; else lalt = down; e0 = 0; continue; }
        if (e0 && c == 0x12) { e0 = 0; continue; }      /* Print Screen's fake shift */

        if (down && e0 && c == 0x71 && (lctrl | rctrl) && (lalt | ralt)) {
            key_hot = K_CAD;
        } else if (key_mode) {
            if (down && (k = menu_code(c, e0)) != 0)
                put_menu(k);
        } else if (down && !e0 && c == 0x07) {
            key_hot = K_F12;
        } else if (down && !e0 && c == 0x58) {
            caps ^= 1;
        } else if ((k = special(c, e0)) != 0) {
            put_nabu(down ? k : k + 0x10);
        } else if (down && (k = nabu_code(c, e0)) != 0) {
            put_nabu(k);
        }
        e0 = 0;
    }
}

static void joystick(BYTE n, BYTE now)
{
    if (now != joy_last[n]) {
        joy_last[n] = now;
        put_nabu(0x80 + n);
        put_nabu(0xA0 | now);
    }
}

void key_poll(void)
{
    scan();
    if (key_mode)
        return;
    joystick(0, AD_JOY1 & 0x1F);
    joystick(1, AD_JOY2 & 0x1F);
    if ((BYTE)(AD_FRAME - wd_frame) >= 222) {   /* 3.7 seconds */
        wd_frame = AD_FRAME;
        put_nabu(0x94);
    }
    while (nq_r != nq_w && !(AD_KBD & 1)) {
        AD_KBD = nq[nq_r];
        nq_r = (nq_r + 1) & (NQ - 1);
    }
}

void key_nabu_reset(void)
{
    nq_r = nq_w;
    joy_last[0] = joy_last[1] = 0;
    wd_frame = AD_FRAME - 200;      /* the first 94 soon after the reset */
}

BYTE key_menu(void)
{
    BYTE k;
    scan();
    if (mq_r == mq_w)
        return 0;
    k = mq[mq_r];
    mq_r = (mq_r + 1) & 7;
    return k;
}

void key_flush(void)
{
    scan();
    mq_r = mq_w;
    nq_r = nq_w;
}
