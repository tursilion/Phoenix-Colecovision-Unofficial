/* The cassette recorder: the BIOS's tape routines, on .CAS files.
 *
 * tape_patch() replaces the BIOS's TAPION (00E1: find the next header),
 * TAPIN (00E4: read a byte), TAPOON (00EA) and TAPOUT (00ED) with calls to
 * tape_call().  A .CAS file is the bytes with an 8-byte mark, at a multiple
 * of 8, for each header.  Tapes are only read: saving gives "Device I/O
 * error".
 */

#include <string.h>
#include "pff/pff.h"
#include "pff/diskio.h"
#include "msx.h"

char tape_path[96];
struct mapped tape;
DWORD tape_pos;

static const BYTE mark[8] = { 0x1F, 0xA6, 0xDE, 0xBA, 0xCC, 0x13, 0x7D, 0x74 };

void tape_patch(void)
{
    static const BYTE at[4] = { 0xE1, 0xE4, 0xEA, 0xED };
    BYTE i;
    BYTE *p;
    WIN_BANK = BANK_BIOS;
    for (i = 0; i < 4; ++i) {
        p = WINDOW + at[i];
        p[0] = 0xD3;                    /* OUT (2F),A; RET */
        p[1] = 0x2F;
        p[2] = 0xC9;
    }
}

void tape_eject(void)
{
    tape_path[0] = 0;
    tape_pos = 0;
}

const char *tape_insert(const char *p)
{
    BYTE r;
    tape_eject();
    r = map_file(&tape, p);
    if (r)
        return r == MAP_PIECES ? "The file is in too many pieces" : "Cannot read the tape";
    strcpy(tape_path, p);
    return 0;
}

static BYTE get(BYTE *p, BYTE n)
{
    DWORD s;
    if (!card_ok() || !tape_path[0] || tape_pos + n > tape.size)
        return 0;
    s = sector_of(&tape, (WORD)(tape_pos >> 9));
    return s && disk_readp(p, s, (WORD)tape_pos & 511, n) == RES_OK;
}

void tape_call(BYTE pc)
{
    static BYTE b[8];
    BYTE ok = 0;

    switch (pc) {
    case 0xE3:                          /* TAPION */
        tape_pos = (tape_pos + 7) & ~7UL;
        while (get(b, 8)) {
            tape_pos += 8;
            if (!memcmp(b, mark, 8)) {
                ok = 1;
                break;
            }
        }
        break;
    case 0xE6:                          /* TAPIN */
        if (get(b, 1)) {
            REGS->a = b[0];
            ++tape_pos;
            ok = 1;
        }
        break;
    case 0xEC:                          /* TAPOON, TAPOUT */
    case 0xEF:
        break;
    default:
        return;
    }
    if (ok)
        REGS->f &= ~F_CARRY;
    else
        REGS->f |= F_CARRY;
}
