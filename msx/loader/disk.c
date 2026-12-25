/* The disk drives: the driver of the MSX's disk ROM, on disk images.
 *
 * All the disk ROMs of MSX-DOS 1 have the same kernel (Microsoft's) with the
 * maker's driver for its controller behind it.  disk_patch() replaces the
 * driver's entries with calls to disk_call(), so any of them works, whatever
 * controller it is for:
 *   4010 DSKIO, 4013 DSKCHG, 4016 GETDPB, 4019 CHOICE, 401C DSKFMT and
 *   401F MTOFF are jumps at fixed addresses;
 *   INIHRD, DRIVES and INIENV are called once each by the kernel, at 576F,
 *   5850 and 588F.
 * The entries are described in ASCII's MSX Technical Data Book.
 *
 * An image is the disk's sectors in order.
 */

#include <string.h>
#include "pff/pff.h"
#include "msx.h"

/* Error codes */
#define E_WPROT    0
#define E_NOTREADY 2
#define E_NOTFOUND 8
#define E_WRITE    10
#define E_READ     4
#define E_OTHER    12
#define OK         0xFF

char fd_path[2][96];
struct mapped fd[2];
BYTE disk_rom;
static BYTE changed[2];
static BYTE buf[512];

BYTE disk_patch(void)
{
    BYTE *r = WINDOW;
    BYTE i;

    WIN_BANK = BANK_DISK;
    if (r[0] != 'A' || r[1] != 'B' || r[0x176F] != 0xCD || r[0x1850] != 0xCD || r[0x188F] != 0xCD)
        return 0;
    for (i = 0x10; i < 0x1F; i += 3) {
        if (r[i] != 0xC3)
            return 0;
        r[i] = 0xD3;                    /* OUT (2F),A; RET */
        r[i + 1] = 0x2F;
        r[i + 2] = 0xC9;
    }
    if (r[0x1F] == 0xC3)
        r[0x1F] = 0xC9;                 /* no motor */
    memset(r + 0x176F, 0, 3);           /* no hardware */
    memset(r + 0x188F, 0, 3);           /* no work area */
    r[0x1850] = 0x2E;                   /* LD L,2: drives */
    r[0x1851] = 2;
    r[0x1852] = 0;
    return 1;
}

void fd_eject(BYTE d)
{
    fd_path[d][0] = 0;
    changed[d] = 1;
}

const char *fd_insert(BYTE d, const char *p, BYTE rdo)
{
    BYTE r;
    fd_eject(d);
    r = map_file(&fd[d], p);
    if (r)
        return r == MAP_PIECES ? "The file is in too many pieces" : "Cannot read the disk image";
    fd[d].rdo = rdo;
    strcpy(fd_path[d], p);
    return 0;
}

/* The disk parameter block (at p), from the boot sector (in buf), or from
 * the media byte if there is none */
static void put_dpb(BYTE *p, BYTE media)
{
    BYTE spc = buf[0x0D], fats = buf[0x10], ents = buf[0x11], fatsiz = buf[0x16];
    BYTE i;
    WORD res = buf[0x0E] | (WORD)buf[0x0F] << 8;
    WORD total = buf[0x13] | (WORD)buf[0x14] << 8;
    WORD w;

    if (buf[0x0B] || buf[0x0C] != 2 || !spc || !fats || !ents || !fatsiz || !total) {
        /* F8-FB: 80 tracks, FC-FF: 40; bit 0: 2 sides; bit 1: 8 sectors */
        i = media & 7;
        total = (i & 2) ? 640 : 720;
        if (i & 1)
            total <<= 1;
        if (i & 4)
            total >>= 1;
        spc = (i & 4) && !(i & 1) ? 1 : 2;
        ents = spc == 1 ? 64 : 112;
        res = 1;
        fats = 2;
        fatsiz = 2;
        if (i == 1)
            fatsiz = 3;
        else if (i == 2 || i >= 6)
            fatsiz = 1;
    } else
        media = buf[0x15];

    p[0] = media;
    p[1] = 0;
    p[2] = 2;                           /* 512 bytes */
    p[3] = 15;
    p[4] = 4;
    p[5] = spc - 1;
    for (i = 1; spc > 1; spc >>= 1)
        ++i;
    p[6] = i;
    p[7] = (BYTE)res;
    p[8] = (BYTE)(res >> 8);
    p[9] = fats;
    p[10] = ents;
    p[15] = fatsiz;
    w = res;
    for (i = fats; i; --i)
        w += fatsiz;
    p[16] = (BYTE)w;                    /* the directory */
    p[17] = (BYTE)(w >> 8);
    w += (ents + 15) >> 4;
    p[11] = (BYTE)w;                    /* the data */
    p[12] = (BYTE)(w >> 8);
    w = total - w;
    for (i = p[5]; i; i >>= 1)
        w >>= 1;
    ++w;
    p[13] = (BYTE)w;
    p[14] = (BYTE)(w >> 8);
}

/* Bytes between buf and the MSX's RAM */
static void to_ram(WORD a, const BYTE *p, WORD n)
{
    while (n--) {
        WIN_BANK = (BYTE)(a >> 14);
        WINDOW[a & 0x3FFF] = *p++;
        ++a;
    }
}

static BYTE ready(BYTE d)
{
    return d < 2 && card_ok() && fd_path[d][0];
}

static BYTE get_dpb(BYTE d, WORD hl, BYTE media)
{
    static BYTE dpb[18];
    DWORD s;
    if (!ready(d))
        return E_NOTREADY;
    s = sector_of(&fd[d], 0);
    if (!s || disk_read_sector(s, buf))
        return E_READ;
    put_dpb(dpb, media);
    to_ram(hl + 1, dpb, 18);
    return OK;
}

/* One sector of drive d and the MSX's memory at a (always the RAM: that is
 * where the kernel wants page 1, and there is no other RAM) */
static BYTE sector_io(BYTE d, WORD n, WORD a, BYTE write)
{
    BYTE *w = WINDOW + (a & 0x3FFF);
    DWORD s = sector_of(&fd[d], n);
    WORD part;

    if (!s || n >= (WORD)(fd[d].size >> 9))
        return E_NOTFOUND;
    WIN_BANK = (BYTE)(a >> 14);
    if (w <= WINDOW + 0x3E00) {
        if (write)
            return disk_write_sector(s, w) ? E_WRITE : OK;
        return disk_read_sector(s, w) ? E_READ : OK;
    }
    /* across the window's end */
    part = WINDOW + 0x4000 - w;
    if (!write && disk_read_sector(s, buf))
        return E_READ;
    if (write)
        memcpy(buf, w, part);
    else
        memcpy(w, buf, part);
    WIN_BANK = (BYTE)((a >> 14) + 1) & 3;
    if (write) {
        memcpy(buf + part, WINDOW, 512 - part);
        return disk_write_sector(s, buf) ? E_WRITE : OK;
    }
    memcpy(WINDOW, buf + part, 512 - part);
    return OK;
}

/* The boot sector that DSKFMT writes: C000 in the MSX's memory.  At C01E,
 * called with carry set, it starts MSX-DOS if MSXDOS.SYS is on the disk (see
 * bootsect.asm); otherwise the disk ROM goes on to Disk BASIC. */
extern const BYTE boot_code[];
extern const BYTE boot_size;

static BYTE format(BYTE d)
{
    WORD n, total;
    BYTE two, fatsiz;

    if (!ready(d))
        return E_NOTREADY;
    if (fd[d].rdo)
        return E_WPROT;
    total = (WORD)(fd[d].size >> 9);
    if (total != 720 && total != 1440)
        return E_OTHER;
    two = total == 1440;
    fatsiz = two ? 3 : 2;

    /* the FATs and the directory; the data sectors stay as they are */
    for (n = 2 * fatsiz + 7; n; --n) {
        memset(buf, 0, 512);
        if (n == 1 || n == 1 + fatsiz) {
            buf[0] = two ? 0xF9 : 0xF8;
            buf[1] = buf[2] = 0xFF;
        }
        if (disk_write_sector(sector_of(&fd[d], n), buf))
            return E_WRITE;
    }
    memset(buf, 0, 512);
    memcpy(buf, boot_code, boot_size);
    buf[0x13] = (BYTE)total;
    buf[0x14] = (BYTE)(total >> 8);
    buf[0x15] = two ? 0xF9 : 0xF8;
    buf[0x16] = fatsiz;
    buf[0x1A] = two ? 2 : 1;
    buf[510] = 0x55;                    /* (for PCs) */
    buf[511] = 0xAA;
    changed[d] = 1;
    return disk_write_sector(sector_of(&fd[d], 0), buf) ? E_WRITE : OK;
}

void disk_call(BYTE pc)
{
    volatile struct regs *r = REGS;
    BYTE d = r->a, res = OK, write;
    WORD hl = r->l | (WORD)r->h << 8;
    WORD de = r->e | (WORD)r->d << 8;

    switch (pc) {
    case 0x12:                          /* DSKIO */
        write = r->f & F_CARRY;
        if (!ready(d))
            res = E_NOTREADY;
        else if (write && fd[d].rdo)
            res = E_WPROT;
        else
            while (r->b) {
                res = sector_io(d, de, hl, write);
                if (res != OK)
                    break;
                ++de;
                hl += 512;
                --r->b;
            }
        break;
    case 0x15:                          /* DSKCHG */
        if (!ready(d))
            res = E_NOTREADY;
        else if (changed[d]) {
            res = get_dpb(d, hl, r->c);
            if (res == OK)
                changed[d] = 0;
            r->b = 0xFF;
        } else
            r->b = 1;
        break;
    case 0x18:                          /* GETDPB */
        res = get_dpb(d, hl, r->b);
        break;
    case 0x1B:                          /* CHOICE: none */
        r->l = r->h = 0;
        break;
    case 0x1E:                          /* DSKFMT */
        res = format(r->d);
        break;
    default:
        return;
    }
    if (res == OK)
        r->f &= ~F_CARRY;
    else {
        r->a = res;
        r->f |= F_CARRY;
    }
}
