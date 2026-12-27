/* The menu's input: PS/2 scan codes (set 2) and joystick 1.  (The TI's own
 * keyboard is ../rtl/ti_keys.v.) */
#include "ti.h"

/* Scan codes 00-7F; 0 = not used */
static const u8 plain[128] = {
    0,   0,   0,   K_F5, 0, 0,   0,  K_ESC, 0,   0,   0,   0,   0, K_TAB, 0,  0,
    0,   0,   0,   0,   0, 'Q', '1',  0,   0,   0, 'Z', 'S', 'A', 'W', '2',  0,
    0, 'C', 'X', 'D', 'E', '4', '3',  0,   0, K_SPACE, 'V', 'F', 'T', 'R', '5',  0,
    0, 'N', 'B', 'H', 'G', 'Y', '6',  0,   0,   0, 'M', 'J', 'U', '7', '8',  0,
    0,   0, 'K', 'I', 'O', '0', '9',  0,   0,   0,   0, 'L',  0, 'P',  0,   0,
    0,   0,   0,   0,   0,   0,   0,   0,   0,   0, K_ENTER, 0, 0,  0,   0,   0,
    0,   0,   0,   0,   0,   0, K_BS, 0,   0, '1',  0, '4', '7',  0,   0,   0,
  '0',   0, '2', '5', '6', '8', K_ESC, 0,  0,   0, '3',  0,   0, '9',  0,   0
};

static u8 e0, up;
static u8 held;                 /* the scan code of the last key, if held */
static u8 pad_last, pad_time;

static u8 extended(u8 c)
{
    switch (c) {
    case 0x75: return K_UP;
    case 0x72: return K_DOWN;
    case 0x7D: case 0x6B: return K_PGUP;
    case 0x7A: case 0x74: return K_PGDN;
    case 0x6C: return K_HOME;
    case 0x69: return K_END;
    case 0x5A: return K_ENTER;
    }
    return 0;
}

static u8 from_pad(void)
{
    u8 p = (u8)PAD & 0x7F, now = (u8)FRAMES;
    if (p == 0) {
        pad_last = 0;
        return 0;
    }
    if (p == pad_last) {
        if ((p & 0x70) || (u8)(now - pad_time) < 24)
            return 0;
        pad_time = now - 20;            /* repeats every 4 frames */
    } else {
        pad_last = p;
        pad_time = now;
    }
    if (p & 0x10) return K_ENTER;
    if (p & 0x60) return K_ESC;
    if (p & 1) return K_UP;
    if (p & 2) return K_DOWN;
    if (p & 4) return K_PGUP;
    return K_PGDN;
}

u8 key_get(void)
{
    u16 v;
    u8  c, k;
    while ((v = KEY_CODE) & 0x100) {
        c = (u8)v;
        if (c == 0xE0) {
            e0 = 1;
            continue;
        }
        if (c == 0xF0) {
            up = 1;
            continue;
        }
        k = 0;
        if (up) {
            if (c == held)
                held = 0;
        } else {
            held = c;
            if (e0)
                k = extended(c);
            else if (c < 0x80)
                k = plain[c];
        }
        e0 = up = 0;
        if (k)
            return k;
    }
    return from_pad();
}

void key_flush(void)
{
    while (KEY_CODE & 0x100)
        ;
    e0 = up = held = 0;
    pad_last = (u8)PAD & 0x7F;          /* what opened the menu isn't input */
    pad_time = (u8)FRAMES;
}

void key_released(void)
{
    u8 t = (u8)FRAMES;
    while ((held || ((u8)PAD & 0x7F)) && (u8)((u8)FRAMES - t) < 180)
        key_get();
}
