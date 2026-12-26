/* The disk drives D1: and D2:, for the Atari's serial bus and for the fast way
 * through the page D1xx, and the loader for programs (.XEX).
 *
 * Disk images are used where they are on the card, one sector at a time, and
 * writes go straight to it.
 */

#include <string.h>
#include "a8.h"
#include "sio.h"

void sram_target(DWORD a);
void disk_forget(void);
BYTE disk_cache(DWORD sector);
BYTE disk_cache_write(void);
BYTE __fastcall__ uart_recv(BYTE *dst);
void __fastcall__ uart_send(const BYTE *src);
void __fastcall__ uart_byte(BYTE b);
void __fastcall__ wait_lines(BYTE n);
extern BYTE u_len;
extern const BYTE stub[];
extern const BYTE stub_size;

/* Patched places in the stub */
#define STUB_BANK   ((BYTE)(SRAM_STUB >> 13))
#define STUB_NATIVE 0x04
#define STUB_POKE_D 0x07
#define STUB_POKE_A 0x09
#define STUB_XEX    0x0B
#define STUB_RTS    0xE0        /* (after its end there are only RTSs) */

struct drive drives[DRIVES];
BYTE prog_state;
struct file prog_file;
BYTE cart_kind, run_cfg;
char prog_path[96];

static BYTE buf[256];

/* ------------------------------------------------------------------------ */
/* Files.  Petit FatFs has one open file; the others' state is kept here. */

static struct file *cur;

void use_file(struct file *f)
{
    if (f == cur)
        return;
    if (cur)
        memcpy(cur, &fs.fptr, sizeof(struct file));
    if (f) {
        memcpy(&fs.fptr, f, sizeof(struct file));
        fs.flag = 1;            /* FA_OPENED */
    }
    cur = f;
}

void grab_file(struct file *f)
{
    memcpy(f, &fs.fptr, sizeof(struct file));
    cur = f;
}

BYTE mount(void)
{
    BYTE n;
    disk_forget();
    cur = 0;
    L_FRAME = 0;                /* clear "the card has been out" */
    for (n = 0; n < 3; ++n)
        if (pf_mount(&fs) == FR_OK)
            return 1;
    return 0;
}

void relocate(void)
{
    BYTE n;
    struct drive *d;

    for (n = 0; n < DRIVES; ++n) {
        d = &drives[n];
        if (!d->in)
            continue;
        use_file(0);
        if (pf_open(d->path) == FR_OK)
            grab_file(&d->f);
        else {
            d->in = 0;
            note = "A disk's file is gone";
        }
    }
    if (prog_state) {
        use_file(0);
        if (pf_open(prog_path) == FR_OK)
            grab_file(&prog_file);
        else
            prog_state = 0;
    }
}

BYTE card_ok(void)
{
    if (!(L_CTRL & STAT_CARD_OUT))
        return 1;
    if (!(L_CTRL & STAT_CARD) || !mount())
        return 0;
    relocate();
    return 1;
}

/* Get the byte at off of the open file into the cache */
static BYTE locate(DWORD off)
{
    /* (at the first byte of a cluster, pf_lseek() would stay in the last one) */
    if (off >= fs.fsize || pf_lseek((off & ~511UL) + 1) != FR_OK)
        return 1;
    return disk_cache(fs.dsect);
}

/* ------------------------------------------------------------------------ */
/* Disk images */

const char *insert_disk(struct drive *d, const char *p, const char *name, BYTE rdo)
{
    UINT br;
    DWORD n;
    static const char bad[] = "Not a disk image we know";

    d->in = 0;
    use_file(0);
    if (pf_open(p) != FR_OK || pf_read(buf, 16, &br) != FR_OK || br != 16)
        return "Cannot read the file";
    n = fs.fsize;
    d->size = 128;
    d->head = 0;
    d->wp = d->rdo = rdo;
    if (buf[0] == 0x96 && buf[1] == 0x02) {
        /* its header has the size, and the file can be shorter */
        n = (((DWORD)buf[6] << 16) | *(UINT *)(buf + 2)) << 4;
        if (n < fs.fsize - 16)
            n = fs.fsize - 16;
        d->head = 16;
        d->size = buf[4] | ((UINT)buf[5] << 8);
        if (buf[15] & 1)
            d->wp = 1;
        if (d->size != 128 && d->size != 256)
            return "Its sectors are not 128 or 256 bytes";
    } else if (n == 183936UL || n == 184320UL)
        d->size = 256;
    else if (n != 92160UL && n != 133120UL)
        return bad;
    d->padded = 0;
    if (d->size == 128)
        n >>= 7;
    else {
        d->padded = !((BYTE)n & 0x80);
        if (!d->padded)
            n += 384;
        n >>= 8;
    }
    if (n == 0 || n > 65535UL)
        return bad;
    d->sectors = (UINT)n;
    grab_file(&d->f);
    strcpy(d->path, p);
    strcpy(d->name, name);
    d->in = 1;
    return 0;
}

static UINT sector_size(const struct drive *d, UINT n)
{
    return n <= 3 ? 128 : d->size;
}

/* Read a sector into buf or write it.  0: it worked */
static BYTE sector_io(struct drive *d, UINT n, BYTE write)
{
    DWORD off;
    UINT left = sector_size(d, n);
    UINT at, part;
    BYTE *p = buf;

    --n;
    off = n;
    if (d->size == 128)
        off <<= 7;
    else if (d->padded)
        off <<= 8;
    else if (n < 3)
        off <<= 7;
    else
        off = (off << 8) - 384;
    off += d->head;

    use_file(&d->f);
    if (off >= fs.fsize) {                      /* missing in the file: empty */
        memset(buf, 0, sizeof buf);
        return write;
    }
    while (left) {
        if (locate(off))
            return 1;
        at = (UINT)off & 511;
        part = 512 - at;
        if (part > left)
            part = left;
        if (write) {
            memcpy(CACHE + at, p, part);
            if (disk_cache_write())
                return 1;
        } else
            memcpy(p, CACHE + at, part);
        p += part;
        off += part;
        left -= part;
    }
    return 0;
}

/* Fill the disk with zeros */
static BYTE format(struct drive *d)
{
    DWORD off = 0;

    use_file(&d->f);
    while (off < fs.fsize) {
        if (locate(off))
            return 1;
        memset(CACHE + (off ? 0 : d->head), 0, off ? 512 : 512 - d->head);
        if (off + 512 > fs.fsize)               /* (what follows isn't ours) */
            break;
        if (disk_cache_write())
            return 1;
        off += 512;
    }
    /* the last sector, if the file ends in it */
    if (off < fs.fsize) {
        disk_forget();
        if (locate(off))
            return 1;
        memset(CACHE, 0, (UINT)(fs.fsize - off));
        return disk_cache_write();
    }
    return 0;
}

/* ------------------------------------------------------------------------ */
/* A drive's commands */

static struct {
    BYTE dev, cmd;
    UINT aux;
} rq;
static struct drive *drv;
static UINT blen;               /* length of the data */

#define T_NONE  0               /* no such command (NAK) */
#define T_READ  1               /* data for the Atari */
#define T_WRITE 2               /* data from it */
#define T_PLAIN 3

/* What the drive says to rq */
static BYTE cmd_type(void)
{
    blen = 128;
    if (prog_state && rq.dev == 0x31 && rq.cmd != 'S' && rq.cmd != '?' && (rq.cmd != 'R' || rq.aux != 1))
        return T_NONE;          /* the program is in D1:, for the moment */
    switch (rq.cmd) {
    case 'S':
        blen = 4;
        return T_READ;
    case 'N':
        blen = 12;
        return T_READ;
    case 'O':
        blen = 12;
        return T_WRITE;
    case '?':
        blen = 1;
        return T_READ;
    case 'R':
    case 'P':
    case 'W':
        if (prog_state && rq.dev == 0x31)
            return T_READ;
        if (!rq.aux || rq.aux > drv->sectors)
            return T_NONE;
        blen = sector_size(drv, rq.aux);
        return rq.cmd == 'R' ? T_READ : T_WRITE;
    case 0x22:
        if (drv->sectors != 1040)
            return T_NONE;
        return T_READ;
    case 0x21:
        blen = drv->size;
        return T_READ;
    }
    return T_NONE;
}

/* Do it, with the data in buf.  0: it worked */
static BYTE cmd_run(void)
{
    BYTE virt = prog_state && rq.dev == 0x31;

    if (!card_ok() || (!virt && !drv->in)) {
        memset(buf, 0, sizeof buf);
        return 1;
    }
    switch (rq.cmd) {
    case 'S':
        buf[0] = 0x10;
        if (!virt) {
            if (drv->wp)
                buf[0] |= 0x08;
            if (drv->size == 256)
                buf[0] |= 0x20;
            else if (drv->sectors == 1040)
                buf[0] |= 0x80;
        }
        buf[1] = 0xFF;
        buf[2] = 0xE0;
        buf[3] = 0;
        break;
    case 'N':
        /* one side: 40 tracks (or as if a hard disk: one track) */
        memset(buf, 0, 12);
        blen = 12;
        if (drv->sectors == 720 || drv->sectors == 1040) {
            buf[0] = 40;
            buf[3] = drv->sectors == 720 ? 18 : 26;
        } else {
            buf[0] = 1;
            buf[2] = (BYTE)(drv->sectors >> 8);
            buf[3] = (BYTE)drv->sectors;
        }
        buf[5] = (drv->size == 256 || drv->sectors == 1040) ? 4 : 0;
        buf[6] = (BYTE)(drv->size >> 8);
        buf[7] = (BYTE)drv->size;
        buf[8] = 0xFF;
        break;
    case 'O':
        break;                  /* the disk stays what it is */
    case '?':
        buf[0] = 8;             /* POKEY's divisor for the high speed */
        break;
    case 'R':
        if (virt) {
            /* A boot sector that goes on in the stub: it loads the program */
            memset(buf, 0, 128);
            buf[1] = 1;
            buf[3] = 0x07;
            buf[4] = STUB_RTS;
            buf[5] = 0xD1;
            buf[6] = 0x4C;
            buf[7] = STUB_XEX;
            buf[8] = 0xD1;
            break;
        }
        return sector_io(drv, rq.aux, 0);
    case 'P':
    case 'W':
        if (drv->wp)
            return 1;
        return sector_io(drv, rq.aux, 1);
    case 0x21:
    case 0x22:
        if (drv->wp || format(drv))
            return 1;
        memset(buf, 0, sizeof buf);
        buf[0] = buf[1] = 0xFF; /* no bad sectors */
        break;
    }
    return 0;
}

/* Is there a drive rq.dev? */
static BYTE find_drive(void)
{
    BYTE n = rq.dev - 0x31;
    if (n == 0 && prog_state) {
        drv = &drives[0];
        return 1;
    }
    if (n >= DRIVES)
        return 0;
    drv = &drives[n];
    return drv->in;
}

/* ------------------------------------------------------------------------ */
/* The Atari's memory, as its CPU sees it: the SRAM's 8K bank for the 2K page of a,
 * or 0xFF if there is something else than RAM */

static BYTE ram_bank(BYTE page)
{
    BYTE pb = L_PORTB;

    if (page >= 0xC0)
        return (pb & 1) || (page & 0xF8) == 0xD0 ? 0xFF : page >> 5;
    if (page >= 0x80) {
        if (cart_kind)
            return 0xFF;
        if (page >= 0xA0 && ((run_cfg & CFG_800) ? (run_cfg & CFG_BAS800) : !(pb & 2)))
            return 0xFF;
    } else if (page >= 0x40 && !(run_cfg & CFG_800)) {
        if ((page & 0xF8) == 0x50 && !(pb & 0x80) && (pb & 1))
            return 0xFF;
        if ((run_cfg & CFG_128K) && !(pb & 0x10))
            return 8 + ((pb & 0x0C) >> 1) + ((page >> 5) & 1);
    }
    return page >> 5;
}

static BYTE *window(UINT a, BYTE bank)
{
    L_BANK = bank;
    return WINDOW + (a & 0x1FFF);
}

/* Copy n bytes between buf and the Atari's memory.  1: it isn't all RAM */
#define COPY_CHECK 0
#define COPY_TO    1
#define COPY_FROM  2
static BYTE copy(UINT a, UINT n, BYTE what)
{
    BYTE *p = buf;
    BYTE bank;
    UINT part;

    while (n) {
        part = 0x800 - (a & 0x7FF);
        if (part > n)
            part = n;
        bank = ram_bank((BYTE)(a >> 8));
        if (bank == 0xFF)
            return 1;
        if (what == COPY_TO)
            memcpy(window(a, bank), p, part);
        else if (what == COPY_FROM)
            memcpy(p, window(a, bank), part);
        p += part;
        a += part;
        n -= part;
    }
    return 0;
}

/* ------------------------------------------------------------------------ */
/* Through the page D1xx */

/* SIOV, with the OS's device control block at 0300.  The answer: the operation's
 * status, or 0 to use the serial bus after all */
static BYTE fast_sio(void)
{
    BYTE *dcb = window(0x0300, 0);
    UINT a;
    BYTE t;

    rq.dev = dcb[0] + dcb[1] - 1;
    rq.cmd = dcb[2];
    a = dcb[4] | ((UINT)dcb[5] << 8);
    rq.aux = dcb[10] | ((UINT)dcb[11] << 8);
    if (rq.dev == 0x5F)
        return 0;                               /* the cassette recorder has no address */
    if (!find_drive())
        return 138;                             /* time-out: there is nothing else */
    t = cmd_type();
    if (t == T_NONE)
        return 139;                             /* NAK */
    if (t != T_PLAIN) {
        dcb = window(0x0300, 0);
        /* something unusual: let the OS see what comes of it */
        if (blen != (dcb[8] | ((UINT)dcb[9] << 8)) || (dcb[3] & 0xC0) != (t == T_READ ? 0x40 : 0x80)
            || copy(a, blen, COPY_CHECK))
            return 0;
    }
    if (t == T_WRITE)
        copy(a, blen, COPY_FROM);
    if (cmd_run()) {
        if (t == T_READ)
            copy(a, blen, COPY_TO);
        return 144;                             /* the drive's error */
    }
    if (t == T_READ)
        copy(a, blen, COPY_TO);
    return 1;
}

static UINT seg_at, seg_left;
static BYTE seg_init;           /* a segment is done: look at INITAD */

static BYTE next_byte(BYTE *p)
{
    UINT br;
    return pf_read(p, 1, &br) != FR_OK || br != 1;
}

static BYTE next_word(UINT *w)
{
    return next_byte((BYTE *)w) || next_byte((BYTE *)w + 1);
}

/* Go on with loading the program.  0: the stub calls INITAD, 1: it is all there,
 * 2: the stub writes a byte to D0xx-D7xx */
static BYTE next_xex(void)
{
    BYTE *p;
    BYTE bank;
    UINT end, part, br;

    use_file(&prog_file);
    if (prog_state == 1) {
        prog_state = 2;
        seg_left = 0;
        seg_init = 0;
        pf_lseek(0);
        /* as after a boot from a disk */
        window(0x0244, 0)[0] = 0;               /* COLDST */
        window(0x0009, 0)[0] = 1;               /* BOOT? */
        memset(window(0x02E0, 0), 0, 4);
    }
    for (;;) {
        if (!seg_left) {
            p = window(0x02E0, 0);
            if (seg_init) {
                seg_init = 0;
                if (p[2] | p[3])
                    return 0;
            }
            p[2] = p[3] = 0;
            do {
                if (next_word(&seg_at))
                    goto done;
            } while (seg_at == 0xFFFF);
            if (next_word(&end) || end < seg_at)
                goto done;
            seg_left = end - seg_at + 1;
            seg_init = 1;
            p = window(0x02E0, 0);
            if (!(p[0] | p[1])) {               /* without a RUNAD: its beginning */
                p[0] = (BYTE)seg_at;
                p[1] = (BYTE)(seg_at >> 8);
            }
            if (!seg_left)                      /* (0000-FFFF) */
                goto done;
        }
        part = 0x800 - (seg_at & 0x7FF);
        if (part > seg_left)
            part = seg_left;
        bank = ram_bank((BYTE)(seg_at >> 8));
        if (bank != 0xFF) {
            sram_target(((DWORD)bank << 13) | (seg_at & 0x1FFF));
            if (pf_read(0, part, &br) != FR_OK || br != part)
                goto done;
        } else if ((seg_at >> 11) == 0xD000 >> 11) {
            p = window((UINT)(SRAM_STUB & 0x1FFF), STUB_BANK);
            if (next_byte(p + STUB_POKE_D))
                goto done;
            /* (next_byte() leaves the window alone) */
            *(UINT *)(p + STUB_POKE_A) = seg_at;
            ++seg_at;
            --seg_left;
            return 2;
        } else if (pf_lseek(fs.fptr + part) != FR_OK)
            goto done;
        seg_at += part;
        seg_left -= part;
    }
done:
    prog_state = 0;
    p = window(0x0000, 0);
    p[0x0A] = p[0x02E0];                        /* DOSVEC, for RESET */
    p[0x0B] = p[0x02E1];
    if (!(run_cfg & CFG_FAST))
        L_CONFIG = run_cfg;                     /* (it needed this) */
    return 1;
}

/* The code for the page D1xx, for the OS in use */
void put_stub(void)
{
    BYTE *p;
    UINT v;
    BYTE n;

    L_BANK = (run_cfg & CFG_800) ? (BYTE)((SRAM_OSB + 0xC59) >> 13) : (BYTE)((SRAM_XLOS + 0x2459) >> 13);
    v = *(UINT *)(WINDOW + 0x045A);             /* E45A: where SIOV goes */
    p = window((UINT)(SRAM_STUB & 0x1FFF), STUB_BANK);
    memset(p, 0x60, 256);                       /* (RTS) */
    for (n = 0; n < stub_size; ++n)
        p[n] = stub[n];
    *(UINT *)(p + STUB_NATIVE) = v;
}

void trap(void)
{
    BYTE n = L_TRAP & 0x7F;

    L_OPTION = 0;
    L_TRAP = n == 1 ? fast_sio() : n == 2 && prog_state ? next_xex() : 1;
}

/* ------------------------------------------------------------------------ */
/* The serial bus */

#define SPEED_NORMAL 94         /* cycles for a bit: 19040 bits/s */
#define SPEED_HIGH   30         /* 2 x (8 + 7), see the command '?' */
static BYTE speed;

void sio_reset(void)
{
    speed = SPEED_NORMAL;
}

void sio_poll(void)
{
    BYTE t, err;

    if ((L_USTAT & U_COMMAND) == 0)
        return;
    L_UDIV = speed;
    u_len = 4;
    t = uart_recv(buf);
    /* COMMAND goes high */
    for (err = 255; err && (L_USTAT & U_COMMAND); --err)
        wait_lines(4);
    if (!t) {
        speed = speed == SPEED_NORMAL ? SPEED_HIGH : SPEED_NORMAL;
        return;
    }
    L_OPTION = 0;
    rq.dev = buf[0];
    rq.cmd = buf[1];
    rq.aux = buf[2] | ((UINT)buf[3] << 8);
    if (!find_drive())
        return;
    t = cmd_type();
    wait_lines(12);
    if (t == T_NONE) {
        uart_byte('N');
        return;
    }
    uart_byte('A');
    u_len = (BYTE)blen;                         /* (256: 0) */
    if (t == T_WRITE) {
        L_UDIV = speed;
        err = uart_recv(buf);
        wait_lines(30);
        uart_byte(err ? 'A' : 'N');
        if (!err)
            return;
    }
    err = cmd_run();
    wait_lines(30);
    uart_byte(err ? 'E' : 'C');
    if (t == T_READ) {
        wait_lines(8);
        uart_send(buf);
    }
}
