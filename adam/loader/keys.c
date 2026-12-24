/* PS/2 keyboard (scan code set 2) to ADAM keys, and the menu's keys.
 *
 * ADAM key codes: ASCII, with Ctrl+letter 01-1A, BACKSPACE 08, TAB 09,
 * RETURN 0D, ESCAPE 1B; HOME 80, smart keys I-VI 81-86 (with Shift
 * 89-8E), WILD CARD 90, UNDO 91, MOVE/COPY 92, STORE/GET 93, INSERT 94,
 * PRINT 95, CLEAR 96, DELETE 97 (with Shift 98-9F; Ctrl+DELETE 7F),
 * arrows up A0, right A1, down A2, left A3.
 *
 * PC keys:  F1-F6 smart keys I-VI, F7 UNDO, F8 WILD CARD, F9 / Print
 * Screen PRINT, Insert INSERT, Delete DELETE, Home HOME, End CLEAR,
 * Page Up MOVE/COPY, Page Down STORE/GET, Caps Lock LOCK.  F12 opens the
 * menu, Ctrl+Alt+Del is the computer reset switch.
 */

#include "pff/pff.h"
#include "adam.h"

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

#define QSIZE 32

static BYTE aq[QSIZE], aq_r, aq_w;    /* ADAM keys */
static BYTE mq[8], mq_r, mq_w;        /* menu keys */
static BYTE e0, brk;
static BYTE lshift, rshift, lctrl, rctrl, lalt, ralt;
static BYTE caps;

BYTE key_hot;
BYTE key_mode = 1;

static void put_adam(BYTE k)
{
    BYTE n = (aq_w + 1) & (QSIZE - 1);
    if (n != aq_r) {
        aq[aq_w] = k;
        aq_w = n;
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

/* A key went down: the ADAM's code, or 0 */
static BYTE adam_code(BYTE c, BYTE ext)
{
    BYTE shift = lshift | rshift, ctrl = lctrl | rctrl;
    BYTE k;

    if (ext) {
        switch (c) {
        case 0x75: return 0xA0;                 /* up */
        case 0x74: return 0xA1;                 /* right */
        case 0x72: return 0xA2;                 /* down */
        case 0x6B: return 0xA3;                 /* left */
        case 0x6C: return 0x80;                 /* Home: HOME */
        case 0x69: k = 0x96; break;             /* End: CLEAR */
        case 0x7D: k = 0x92; break;             /* Page Up: MOVE/COPY */
        case 0x7A: k = 0x93; break;             /* Page Down: STORE/GET */
        case 0x70: k = 0x94; break;             /* Insert: INSERT */
        case 0x71:                              /* Delete: DELETE */
            if (ctrl)
                return 0x7F;
            k = 0x97;
            break;
        case 0x7C: k = 0x95; break;             /* Print Screen: PRINT */
        case 0x4A: return '/';
        case 0x5A: return 13;
        default:   return 0;
        }
        return shift ? k + 8 : k;
    }

    switch (c) {
    case 0x05: k = 0x81; break;                 /* F1-F6: smart keys */
    case 0x06: k = 0x82; break;
    case 0x04: k = 0x83; break;
    case 0x0C: k = 0x84; break;
    case 0x03: k = 0x85; break;
    case 0x0B: k = 0x86; break;
    case 0x83: return shift ? 0x99 : 0x91;      /* F7: UNDO */
    case 0x0A: return shift ? 0x98 : 0x90;      /* F8: WILD CARD */
    case 0x01: return shift ? 0x9D : 0x95;      /* F9: PRINT */
    default:
        if (c >= 0x80)
            return 0;
        k = shift ? shft[c] : norm[c];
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
        }
        return k;
    }
    return shift ? k + 8 : k;                   /* smart keys */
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

void key_poll(void)
{
    BYTE c, k, down;

    while (AD_KEY_AVAIL & 1) {
        c = AD_KEY;
        if (c == 0xE0) { e0 = 1; continue; }
        if (c == 0xE1) { continue; }            /* Pause: ignored */
        if (c == 0xF0) { brk = 1; continue; }
        down = !brk;
        brk = 0;

        /* modifiers */
        if (!e0 && c == 0x12) { lshift = down; continue; }
        if (!e0 && c == 0x59) { rshift = down; continue; }
        if (c == 0x14) { if (e0) rctrl = down; else lctrl = down; e0 = 0; continue; }
        if (c == 0x11) { if (e0) ralt = down; else lalt = down; e0 = 0; continue; }
        if (e0 && c == 0x12) { e0 = 0; continue; }      /* Print Screen's fake shift */

        if (down) {
            if (e0 && c == 0x71 && (lctrl | rctrl) && (lalt | ralt)) {
                key_hot = K_CAD;
            } else if (key_mode) {
                if ((k = menu_code(c, e0)) != 0)
                    put_menu(k);
            } else if (!e0 && c == 0x07) {
                key_hot = K_F12;
            } else if (!e0 && c == 0x58) {
                caps ^= 1;
            } else if ((k = adam_code(c, e0)) != 0) {
                put_adam(k);
            }
        }
        e0 = 0;
    }
}

BYTE key_menu(void)
{
    BYTE k;
    key_poll();
    if (mq_r == mq_w)
        return 0;
    k = mq[mq_r];
    mq_r = (mq_r + 1) & 7;
    return k;
}

BYTE key_adam(void)
{
    BYTE k;
    if (aq_r == aq_w)
        return 0;
    k = aq[aq_r];
    aq_r = (aq_r + 1) & (QSIZE - 1);
    return k;
}

BYTE key_adam_count(void)
{
    return (aq_w - aq_r) & (QSIZE - 1);
}

void key_flush(void)
{
    key_poll();
    mq_r = mq_w;
    aq_r = aq_w;
}
