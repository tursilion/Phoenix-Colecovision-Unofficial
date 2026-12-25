/* Cartridge images in slots 1 and 2.
 *
 * The cartridges share 368K of the SRAM: slot 1's from the bottom, slot 2's
 * from the top.  Plain ROMs go where their header says; bigger ones have a
 * mapper, which is guessed from the addresses the program writes to (as
 * openMSX does) and can be changed in the menu.
 */

#include <string.h>
#include "pff/pff.h"
#include "msx.h"

struct cart cart[2];
const char * const type_names[] = { "plain", "ASCII 8K", "ASCII 16K", "Konami", "Konami SCC" };

static struct mapped m;

void cart_eject(BYTE n)
{
    cart[n].path[0] = 0;
    cart[n].pages = 0;
}

const BYTE *scan(const BYTE *p, WORD n);       /* scan.s */

/* Count the writes to each mapper's registers: LD (nn),A */
static BYTE guess(BYTE page, BYTE pages)
{
    static WORD hits[5];
    WORD a;
    const BYTE *p, *end;
    BYTE best = M_KONAMI, t;

    memset(hits, 0, sizeof(hits));
    while (pages) {
        WIN_BANK = page >> 1;
        p = WINDOW + ((page & 1) ? 0x2000 : 0);
        end = p + 0x2000 - 2;
        while ((p = scan(p, end - p)) != 0) {
            a = p[0] | (WORD)p[1] << 8;
            switch (a) {
            case 0x5000: case 0x9000: case 0xB000:
                ++hits[M_SCC];
                break;
            case 0x4000: case 0x8000: case 0xA000:
                ++hits[M_KONAMI];
                break;
            case 0x6800: case 0x7800:
            case 0x60FF: case 0x68FF: case 0x70FF: case 0x78FF:    /* converted ones */
                ++hits[M_ASCII8];
                break;
            case 0x6000:
                ++hits[M_KONAMI];
                ++hits[M_ASCII8];
                ++hits[M_ASCII16];
                break;
            case 0x7000:
                ++hits[M_SCC];
                ++hits[M_ASCII8];
                ++hits[M_ASCII16];
                break;
            case 0x77FF:
                ++hits[M_ASCII16];
                break;
            }
        }
        ++page;
        --pages;
    }
    if (hits[M_ASCII8])
        --hits[M_ASCII8];               /* ASCII 16K wins a draw */
    for (t = 1; t < 5; ++t)
        if (hits[t] > hits[best])
            best = t;
    return best;
}

void cart_type(BYTE n, BYTE type)
{
    cart[n].type = type;
    cart[n].start = 0x3C;               /* 4000-BFFF */
    cart[n].first = 2;
}

const char *cart_load(BYTE n, const char *p)
{
    struct cart *c = &cart[n];
    BYTE r, base, pages;
    const BYTE *w;
    WORD init, text;

    cart_eject(n);
    r = map_file(&m, p);
    if (r)
        return r == MAP_PIECES ? "The file is in too many pieces" : "Cannot read the file";
    if (m.size > (DWORD)CART_PAGES << 13)
        return "The ROM is too big (368K at most)";
    pages = (BYTE)((m.size + 8191) >> 13);
    if (pages + cart[n ^ 1].pages > CART_PAGES)
        return "No room beside the other cartridge";
    base = n ? 0x40 - pages : PAGE_CARTS;
    if (load_pages(&m, 0, (WORD)((m.size + 511) >> 9), base))
        return "Cannot read the file";

    cart_type(n, M_PLAIN);
    WIN_BANK = base >> 1;
    w = WINDOW + ((base & 1) ? 0x2000 : 0);
    init = w[2] | (WORD)w[3] << 8;
    text = w[8] | (WORD)w[9] << 8;
    r = w[0] == 'A' && w[1] == 'B';
    if (pages <= 2) {
        /* 8K, 16K: at 4000 (and again at 8000); a BASIC program only at 8000 */
        if (r && (text & 0xC000) == 0x8000 && !init) {
            c->start = pages == 1 ? 0x10 : 0x30;
            c->first = 4;
        }
    } else if (pages <= 8) {
        /* up to 64K: from 4000, or from 0 if the header is 16K into it */
        if (!r) {
            WIN_BANK = (base + 2) >> 1;         /* (the same half of the window) */
            if (w[0] == 'A' && w[1] == 'B') {
                c->first = 0;
                c->start = pages <= 4 ? 0x0F : pages <= 6 ? 0x3F : 0xFF;
            } else if (pages > 6)
                c->type = guess(base, pages);
        } else if (pages > 6)
            c->type = guess(base, pages);
        else if (pages > 4)
            c->start = 0xFC;
    } else
        c->type = guess(base, pages);
    c->base = base;
    c->pages = pages;
    strcpy(c->path, p);
    return 0;
}

static void bank(BYTE sel, BYTE val)
{
    BANK_SEL = sel;
    BANK_VAL = val;
}

void carts_prepare(void)
{
    BYTE n, i, sel, mask;
    WORD bits;
    const struct cart *c;

    for (n = 0; n < 2; ++n) {
        c = &cart[n];
        sel = n ? 8 : 0;
        mask = 1;
        while (mask < c->pages)
            mask <<= 1;
        --mask;
        if (n) {
            CART2_TYPE = c->type; CART2_BASE = c->base; CART2_MASK = mask;
        } else {
            CART1_TYPE = c->type; CART1_BASE = c->base; CART1_MASK = mask;
        }
        bits = c->pages ? c->start : 0;
        for (i = 0; i < 8; ++i) {
            if (!(bits & 1))
                bank(sel | i, 0);
            else if (c->type == M_ASCII8 || c->type == M_ASCII16)
                bank(sel | i, 0x80);
            else
                bank(sel | i, 0x80 | ((i - c->first) & mask));
            bits >>= 1;
        }
    }
    /* The disk interface, in slot 2 if there is no cartridge: when there is
     * a disk in a drive (it takes memory from BASIC, and some cartridges
     * don't work with it) */
    if (!cart[1].pages && disk_rom && (fd_path[0][0] || fd_path[1][0])) {
        CART2_TYPE = M_PLAIN;
        CART2_BASE = PAGE_DISK;
        CART2_MASK = 1;
        bank(8 | 2, 0x80);
        bank(8 | 3, 0x81);
    } else if (!cart[1].pages && cart[0].pages < CART_PAGES) {
        /* Nothing in slot 2: an SCC alone.  Games converted to other mappers
         * look for one there (Salamander).  Where its ROM would be is a
         * page of FF, as an empty slot. */
        WIN_BANK = PAGE_EMPTY >> 1;
        memset(WINDOW + 0x2000, 0xFF, 0x2000);
        CART2_TYPE = M_SCC;
        CART2_BASE = PAGE_EMPTY;
        CART2_MASK = 0;
    }
}
