/* The menu's keys from PS/2 scan codes (set 2).  (The MSX's own keyboard is
 * ../rtl/msx_keys.v.) */

#include "pff/pff.h"
#include "msx.h"

/* Scan codes 00-7F; 0 = not used */
static const char plain[128] = {
    0,   0,   0,   K_F5, 0, 0,   0,  K_F12, 0,   0,   0,   0,   0, K_TAB, 0,  0,
    0,   0,   0,   0,   0, 'Q', '1',  0,   0,   0, 'Z', 'S', 'A', 'W', '2',  0,
    0, 'C', 'X', 'D', 'E', '4', '3',  0,   0, ' ', 'V', 'F', 'T', 'R', '5',  0,
    0, 'N', 'B', 'H', 'G', 'Y', '6',  0,   0,   0, 'M', 'J', 'U', '7', '8',  0,
    0,   0, 'K', 'I', 'O', '0', '9',  0,   0,   0,   0, 'L',  0, 'P',  0,   0,
    0,   0,   0,   0,   0,   0,   0,   0,   0,   0, K_ENTER, 0, 0,  0,   0,   0,
    0,   0,   0,   0,   0,   0, K_BS, 0,   0, '1',  0, '4', '7',  0,   0,   0,
  '0',   0, '2', '5', '6', '8', K_ESC, 0,  0,   0, '3',  0,   0, '9',  0,   0
};

static BYTE e0, up;
static volatile BYTE c_dummy;

static BYTE extended(BYTE c)
{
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
    }
    return 0;
}

BYTE key_menu(void)
{
    BYTE c, k;
    while (KEY_AVAIL & 1) {
        c = KEY_CODE;
        if (c == 0xE0) {
            e0 = 1;
            continue;
        }
        if (c == 0xF0) {
            up = 1;
            continue;
        }
        k = up ? 0 : e0 ? extended(c) : c < 0x80 ? (BYTE)plain[c] : 0;
        e0 = up = 0;
        if (k)
            return k;
    }
    return 0;
}

void key_flush(void)
{
    while (KEY_AVAIL & 1)
        c_dummy = KEY_CODE;
    e0 = up = 0;
}
