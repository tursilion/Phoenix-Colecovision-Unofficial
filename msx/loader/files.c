/* Files on the card, by their sectors: Petit FatFs keeps one file open, so
 * each image is mapped to its pieces when it is put in. */

#include "pff/pff.h"
#include "pff/diskio.h"
#include "msx.h"

FATFS fs;

static struct mapped *cur;
static BYTE over;

static void piece(DWORD sect, DWORD n)
{
    struct extent *e;
    if (cur->next >= MAX_EXT) {
        over = 1;
        return;
    }
    e = &cur->ext[cur->next++];
    e->sector = sect;
    e->n = (WORD)n;
}

BYTE mount(void)
{
    BYTE n;
    disk_forget();
    CARD_CLR = 0;
    for (n = 0; n < 3; ++n)
        if (pf_mount(&fs) == FR_OK)
            return 1;
    return 0;
}

BYTE map_file(struct mapped *m, const char *p)
{
    m->next = 0;
    m->size = 0;
    m->rdo = 0;
    if (pf_open(p) != FR_OK || !fs.fsize)
        return MAP_NONE;
    cur = m;
    over = 0;
    if (pf_extents(piece))
        return MAP_NONE;
    if (over)
        return MAP_PIECES;
    m->size = fs.fsize;
    return 0;
}

DWORD sector_of(struct mapped *m, WORD s)
{
    BYTE i;
    struct extent *e = m->ext;
    for (i = m->next; i; --i) {
        if (s < e->n)
            return e->sector + s;
        s -= e->n;
        ++e;
    }
    return 0;
}

/* n sectors of the file, from sector "from", to 8K page "page" of the SRAM
 * on.  Returns 0 if it worked. */
BYTE load_pages(struct mapped *m, WORD from, WORD n, BYTE page)
{
    BYTE *p = WINDOW + ((page & 1) ? 0x2000 : 0);
    DWORD s;
    WIN_BANK = page >> 1;
    while (n--) {
        if (p == WINDOW + 0x4000) {
            p = WINDOW;
            ++page;
            ++page;
            WIN_BANK = page >> 1;
        }
        s = sector_of(m, from++);
        if (!s || disk_read_sector(s, p))
            return 1;
        p += 512;
    }
    return 0;
}

BYTE card_ok(void)
{
    if (SPI_CTRL & STAT_CARD_OUT) {
        if (!(SPI_CTRL & STAT_CARD) || !mount())
            return 0;
        relocate();
    }
    return 1;
}
