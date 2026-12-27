/* The disk DSR: what TI's disk controller card does for programs, on disk
 * images (sector dumps) on the SD card.  The TI calls a stub at >4000
 * (dsk_init() builds it), which sets the CRU bit that calls the overlay
 * (WHY_DSR), and dsk_call() does the work with the TI stopped.  The rules
 * and error codes are those of TI's DSR; ../sim/dsr runs both and compares.
 *
 * SRAM page 24, second half (at 9000 through window 0):
 *   9000  the stub, 256 bytes, which the TI sees at 4000
 *   9100  the cache: 7 blocks of 512 bytes (two TI sectors)
 *   9F00  256 zeros, in place of a sector that can't be read
 * Changed blocks go to the card before a call ends.
 *
 * A disk: sector 0 the name, size and the bitmap of used sectors (at 56),
 * sector 1 the files' descriptor records (FDRs) in the order of their
 * names, 256 bytes to a sector.
 * An FDR: 0 name, 12 flags, 13 records in a sector, 14 sectors, 16 bytes
 * used in the last one, 17 record length, 18 records (or sectors) used, low
 * byte first, 28 the sectors: 3 bytes for a run, its first sector and the
 * last's number in the file (12 bits each).  */
#include "ti.h"

#define PAGE     24
#define STUB     (WINDOW0 + 0x1000)
#define CACHE    (WINDOW0 + 0x1100)
#define NOTHING  (WINDOW0 + 0x1F00)
#define N_CACHE  7
#define N_FILES  16

/* An FDR's flags */
#define T_PROG   0x01
#define T_INT    0x02
#define T_PROT   0x08
#define T_VAR    0x80
/* A PAB's */
#define P_REL    0x01
#define P_MODE   0x06
#define P_UPDATE 0x00
#define P_OUTPUT 0x02
#define P_INPUT  0x04
#define P_APPEND 0x06
#define P_INT    0x08
#define P_VAR    0x10
/* Errors: the PAB's codes */
enum { E_NONE, E_PROT, E_ATTR, E_OP, E_FULL, E_EOF, E_DEVICE, E_FILE };
/* What went wrong with a sector */
#define IO_READ  1
#define IO_WRITE 2
#define IO_PROT  4

struct drive dsk[3];

struct file {
    u8  drive;                  /* 1-3, 0: free */
    u8  mode;                   /* the PAB's flags when it was opened */
    u8  ofs;                    /* the next record (variable) */
    char name[10];              /* starts with 0: the catalog */
    u16 fdr;                    /* its sector */
    u16 sec;                    /* the sector in the file, NONE: before it */
};
#define NONE 0xFFFFU

static struct file files[N_FILES];
static u8  n_files;             /* CALL FILES */

static u32 c_lba[N_CACHE];
static u16 c_used[N_CACHE];     /* when; 0: empty */
static u8  c_dirty[N_CACHE];
static u16 c_time;

static struct drive *D;         /* the drive of this call */
static u8  io, err;
static u16 pab;
static char name[10];

/* ------------------------------------------------------------------------ */
/* The TI's memory */

#define VADDR    PORT(0x86)
#define VDATA_W  PORT(0x84)
#define VDATA_R  PORT(0x80)
#define PAD8(a)  (*(volatile u8 *)(0xC000 + (a)))       /* 83xx */
#define PAD16(a) (*(volatile u16 *)(0xC000 + (a)))
#define TI_PC    (*(volatile u16 *)0xC13C)
#define TI_ST    (*(volatile u16 *)0xC13E)

static void v_read(u16 a)
{
    VADDR = a << 8;
    VADDR = a & 0x3F00;
}

static void v_write(u16 a)
{
    VADDR = a << 8;
    VADDR = (a & 0x3F00) | 0x4000;
}

static u8 vget(u16 a)
{
    v_read(a);
    return (u8)(VDATA_R >> 8);
}

static u16 vget2(u16 a)
{
    u16 h;
    v_read(a);
    h = VDATA_R & 0xFF00;
    return h | (VDATA_R >> 8);
}

static void vput(u16 a, u8 v)
{
    v_write(a);
    VDATA_W = (u16)v << 8;
}

static void vput2(u16 a, u16 v)
{
    v_write(a);
    VDATA_W = v;
    VDATA_W = v << 8;
}

static void to_vdp(u16 a, const u8 *p, u16 n)
{
    v_write(a);
    while (n--)
        VDATA_W = (u16)*p++ << 8;
}

static void from_vdp(u8 *p, u16 a, u16 n)
{
    v_read(a);
    while (n--)
        *p++ = (u8)(VDATA_R >> 8);
}

/* ------------------------------------------------------------------------ */
/* Sectors */

static u16 get2(const u8 *p)
{
    return (u16)p[0] << 8 | p[1];
}

static void put2(u8 *p, u16 v)
{
    p[0] = (u8)(v >> 8);
    p[1] = (u8)v;
}

static void clear(u8 *p, u16 n)
{
    while (n--)
        *p++ = 0;
}

static u8 *nothing(u8 why)
{
    io |= why;
    clear(NOTHING, 256);
    return NOTHING;
}

/* A block of the image to its sector on the card */
static u32 lba_of(const struct drive *d, u16 block)
{
    const struct frag *f = d->frag;
    u8 n = d->n_frag;
    while (n > 1 && block >= f[1].at) {
        ++f;
        --n;
    }
    return f->sec + (block - f->at);
}

static void write_back(u8 i)
{
    if (c_dirty[i]) {
        c_dirty[i] = 0;
        if (sd_write(c_lba[i], CACHE + ((u16)i << 9)))
            io |= IO_WRITE;
    }
}

/* Sector s of D, valid until six other blocks are asked for */
static u8 *sector(u16 s)
{
    u32 lba;
    u8  i, old = 0;
    u8 *p;

    if (s >= D->sectors)
        return nothing(IO_READ);
    lba = lba_of(D, s >> 1);
    if (++c_time == 0) {
        for (i = 0; i < N_CACHE; ++i)
            if (c_used[i])
                c_used[i] = 1;
        c_time = 2;
    }
    for (i = 0; i < N_CACHE; ++i) {
        if (c_used[i] && c_lba[i] == lba)
            break;
        if (c_used[i] < c_used[old])
            old = i;
    }
    if (i == N_CACHE) {
        i = old;
        write_back(i);
        c_used[i] = 0;
        if (sd_read(lba, CACHE + ((u16)i << 9)))
            return nothing(IO_READ);
        c_lba[i] = lba;
    }
    c_used[i] = c_time;
    p = CACHE + ((u16)i << 9);
    if (s & 1)
        p += 256;
    return p;
}

/* The sector with p in it has changed */
static void changed(const u8 *p)
{
    if (D->ro)
        io |= IO_PROT;
    else if (p < NOTHING)
        c_dirty[(u8)((u16)(p - CACHE) >> 9)] = 1;
}

/* The end of a call.  After an error nothing more is written. */
static void flush(void)
{
    u8 i;
    if (!io)
        for (i = 0; i < N_CACHE; ++i)
            write_back(i);
    if (io)
        for (i = 0; i < N_CACHE; ++i)
            c_dirty[i] = c_used[i] = 0;
}

/* ------------------------------------------------------------------------ */
/* The bitmap, runs of sectors, the directory */

static void bit_free(u16 s)
{
    u8 *p = sector(0) + 56 + (s >> 3);
    *p &= ~(u8)(1 << (s & 7));
    changed(p);
}

/* The first free sector from s on, then from the disk's start; 0 = none */
static u16 bit_alloc(u16 s)
{
    u8 *map = sector(0) + 56;
    u16 i = s >> 3, n;
    u8  used = (u8)((1 << (s & 7)) - 1), b;     /* the ones before s */

    if (i >= 200)
        i = used = 0;
    for (n = 0; n <= 200; ++n) {
        used |= map[i];
        if (used != 0xFF) {
            for (b = 0; used & (1 << b); ++b)
                ;
            s = (i << 3) + b;
            if (s >= D->sectors)
                return 0;
            map[i] |= (u8)(1 << b);
            changed(map);
            return s;
        }
        used = 0;
        if (++i == 200)
            i = 0;
    }
    return 0;
}

static u16 n_free(void)
{
    const u8 *p = sector(0) + 56;
    u16 n = 0;
    u8  i, b;
    for (i = 200; i; --i)
        for (b = ~*p++; b; b >>= 1)
            n += b & 1;
    return n;
}

#define RUN_SEC(c)  ((u16)((c)[1] & 15) << 8 | (c)[0])
#define RUN_LAST(c) ((u16)(c)[2] << 4 | (c)[1] >> 4)

/* Sector n of a file, 0 = it has fewer */
static u16 file_sector(const u8 *fdr, u16 n)
{
    const u8 *c = fdr + 28, *end = fdr + 256;
    u16 first = 0, last;
    while (c != end && RUN_SEC(c)) {
        last = RUN_LAST(c);
        if (n <= last)
            return RUN_SEC(c) + (n - first);
        first = last + 1;
        c += 3;
    }
    return 0;
}

/* One sector more for a file.  1 = it worked */
static u8 grow(u16 fsec)
{
    u8 *fdr = sector(fsec), *c = fdr + 28, *end = fdr + 256, *k = 0;
    u16 n = 0, s = 0, last = 0;

    while (c != end && RUN_SEC(c)) {
        k = c;
        last = RUN_SEC(c) + (RUN_LAST(c) - n);
        n = RUN_LAST(c) + 1;
        c += 3;
    }
    s = bit_alloc(last ? last + 1 : 34);
    if (s && !(last && s == last + 1)) {        /* another run */
        if (c == end) {
            bit_free(s);
            s = 0;
        } else {
            c[0] = (u8)s;
            c[1] = (u8)(s >> 8);
            k = c;
        }
    }
    if (!s) {
        err = E_FULL;
        return 0;
    }
    k[1] = (k[1] & 15) | (u8)(n << 4);
    k[2] = (u8)(n >> 4);
    put2(fdr + 14, n + 1);
    changed(fdr);
    return !io;
}

static void free_data(u16 fsec)
{
    u8 *fdr = sector(fsec), *c = fdr + 28, *end = fdr + 256;
    u16 s, n = 0, last;
    while (c != end && (s = RUN_SEC(c)) != 0) {
        last = RUN_LAST(c);
        for (; n <= last; ++n)
            bit_free(s++);
        c += 3;
    }
    clear(fdr + 28, 228);
    put2(fdr + 14, 0);
    fdr[16] = 0;
    put2(fdr + 18, 0);
    changed(fdr);
}

static signed char compare(const char *a, const u8 *b)
{
    u8 i;
    for (i = 0; i < 10; ++i)
        if ((u8)a[i] != b[i])
            return (u8)a[i] < b[i] ? -1 : 1;
    return 0;
}

static u8 at;                   /* where in sector 1 it is, or belongs */

/* The FDR's sector of the file "name", 0 = there is none */
static u16 lookup(void)
{
    u8  i, found = 0;
    u16 s;
    signed char c;
    at = 0;
    for (i = 0; i < 128; ++i) {
        s = get2(sector(1) + ((u16)i << 1));
        if (s == 0)
            break;
        c = compare(name, sector(s));
        if (c == 0) {
            at = i;
            return s;
        }
        if (c < 0 && !found) {
            at = i;
            found = 1;
        }
    }
    if (!found)
        at = i;
    return 0;
}

/* Take entry "at" out of sector 1, or put s there */
static void dir_remove(void)
{
    u8 *d = sector(1), *p;
    for (p = d + ((u16)at << 1); p != d + 254; ++p)
        p[0] = p[2];
    put2(d + 254, 0);
    changed(d);
}

static u8 dir_insert(u16 s)
{
    u8 *d = sector(1), *p, *q;
    if (get2(d + 252))                  /* 127 files at most */
        return 0;
    q = d + ((u16)at << 1);
    for (p = d + 253; p >= q + 2; --p)
        p[0] = p[-2];
    put2(q, s);
    changed(d);
    return 1;
}

/* A new file "name" where lookup() left off; its FDR's sector or 0 */
static u16 create(void)
{
    u16 s = bit_alloc(0);
    u8 *p, i;
    if (!s) {
        err = E_FULL;
        return 0;
    }
    if (!dir_insert(s)) {
        bit_free(s);
        err = E_FULL;
        return 0;
    }
    p = sector(s);
    clear(p, 256);
    for (i = 0; i < 10; ++i)
        p[i] = (u8)name[i];
    changed(p);
    return s;
}

/* ------------------------------------------------------------------------ */
/* Names, drives */

/* A name in VDP RAM to "name": up to a space or n characters, all bits of
 * which count.  0 = not a name */
static u8 name_at(u16 a, u8 n)
{
    u8 i, c;
    v_read(a);
    for (i = 0; i < n; ++i) {
        c = (u8)(VDATA_R >> 8);
        if (c == ' ' || c == '.' || c == 0 || (c & 0x80))
            break;
        name[i] = (char)c;
    }
    n = i;
    for (; i < 10; ++i)
        name[i] = ' ';
    return n;
}

static u8 use_drive(u8 n)
{
    if (n < 1 || n > 3)
        return 0;
    D = &dsk[n - 1];
    return D->sectors ? n : 0;
}

static u8 drive_no(void)
{
    return (u8)(D - dsk) + 1;
}

static struct file *find_open(void)
{
    struct file *f;
    for (f = files; f != files + N_FILES; ++f)
        if (f->drive == drive_no() && compare(name, (u8 *)f->name) == 0)
            return f;
    return 0;
}

static struct file *find_free(void)
{
    u8 i;
    for (i = 0; i < n_files; ++i)
        if (!files[i].drive)
            return &files[i];
    err = E_FULL;
    return 0;
}

/* ------------------------------------------------------------------------ */
/* The catalog: "DSK1." as a file of records of 38 bytes */

static void number(u16 v, u8 minus)     /* in TI's format, 8 bytes */
{
    u8  b[8], i;
    u16 h = 0;
    clear(b, 8);
    if (v >= 100) {
        while (v >= 100) {
            v -= 100;
            ++h;
        }
        h |= 0x4100;
        b[2] = (u8)v;
    } else if (v)
        h = 0x4000 | v;
    if (minus)
        h = -h;
    put2(b, h);
    VDATA_W = 8 << 8;
    for (i = 0; i < 8; ++i)
        VDATA_W = (u16)b[i] << 8;
}

static void catalog_read(void)
{
    u16 rec = vget2(pab + 6), s, size = 0, n = 0;
    u8  type = 0, prot = 0, len = 0, fl;
    const u8 *p;

    if (rec > 127) {
        err = E_EOF;
        return;
    }
    vput2(pab + 6, rec + 1);
    p = 0;
    if (rec == 0) {
        p = sector(0);
        size = get2(p + 10) - 2;
        n = n_free();
        p = sector(0);
    } else {
        s = get2(sector(1) + ((rec - 1) << 1));
        if (s) {
            p = sector(s);
            size = get2(p + 14) + 1;
            n = p[17];
            fl = p[12];
            prot = fl & T_PROT;
            type = (fl & T_PROG) ? 5 : (fl & T_INT) ? 3 : 1;
            if ((fl & (T_VAR | T_PROG)) == T_VAR)
                ++type;
        }
    }
    if (p)
        while (len < 10 && p[len] != ' ')
            ++len;
    v_write(vget2(pab + 2));
    VDATA_W = (u16)len << 8;
    for (fl = 0; fl < len; ++fl)
        VDATA_W = (u16)p[fl] << 8;
    number(type, prot);
    number(size, 0);
    number(n, 0);
    vput(pab + 5, 38);
}

static void catalog(u8 op)
{
    struct file *f;
    u8 fl = vget(pab + 1), len;

    clear((u8 *)name, 10);
    f = find_open();
    switch (op) {
    case 0:
        len = vget(pab + 4);
        if ((fl & (P_VAR | P_INT | P_MODE)) != (P_INT | P_INPUT) || (len && len != 38)) {
            err = E_ATTR;
            return;
        }
        vput(pab + 4, 38);
        if (f) {
            err = E_FILE;
            return;
        }
        f = find_free();
        if (f) {
            f->drive = drive_no();
            clear((u8 *)f->name, 10);
        }
        break;
    case 1:
        if (f)
            f->drive = 0;
        else
            err = E_FILE;
        break;
    case 2:
        if (!f)
            err = E_FILE;
        else if (!D->sectors)
            err = E_DEVICE;
        else
            catalog_read();
        break;
    default:
        err = E_OP;
        return;
    }
    if (f && (err || io))
        f->drive = 0;
}

/* ------------------------------------------------------------------------ */
/* Files */

/* An empty file "name": a new one, or the old one without its sectors.
 * type: the flags, len: the record length.  Its FDR's sector or 0 */
static u16 make(u8 type, u8 len)
{
    u16 s = lookup();
    u8 *p;

    if (s) {
        if (sector(s)[12] & T_PROT) {
            err = E_PROT;
            return 0;
        }
        free_data(s);
    } else {
        s = create();
        if (!s)
            return 0;
    }
    p = sector(s);
    p[12] = type;
    p[17] = len;
    p[13] = 0;
    if (len)
        p[13] = (type & T_VAR) ? 255 / ((u16)len + 1) : 256 / len;
    changed(p);
    return s;
}

static void do_open(void)
{
    u8  fl = vget(pab + 1), len = vget(pab + 4), mode = fl & P_MODE, type;
    u16 s, n;
    struct file *f;
    u8 *p;

    f = find_free();
    type = (fl & P_INT ? T_INT : 0) | (fl & P_VAR ? T_VAR : 0);
    s = lookup();
    f->sec = NONE;
    f->ofs = 0;
    if (mode == P_OUTPUT || (!s && mode != P_INPUT)) {
        if (!len)
            len = 80;
        n = vget2(pab + 6);             /* records to reserve space for */
        if (n & 0x8000) {
            err = E_ATTR;
            return;
        }
        s = make(type, len);
        if (!s)
            return;
        vput(pab + 4, len);
        vput2(pab + 6, 0);
        if (n) {
            u16 k = sector(s)[13];
            if (!k)
                k = type & T_VAR ? 1 : 256;
            for (n = (n + k - 1) / k; n; --n)
                if (!grow(s))
                    return;
        }
    } else if (!s) {
        err = E_ATTR;
        return;
    } else {
        p = sector(s);
        if ((p[12] & T_PROT) && mode != P_INPUT) {
            err = E_PROT;
            return;
        }
        if ((p[12] & (T_VAR | T_INT | T_PROG)) != type || (len && len != p[17])) {
            err = E_ATTR;
            return;
        }
        vput(pab + 4, p[17]);
        if (mode == P_APPEND) {
            n = p[18] | (u16)p[19] << 8;
            if (n) {
                f->sec = n - 1;
                f->ofs = p[16];
            }
        }
    }
    f->fdr = s;
    f->mode = fl;
    for (len = 0; len < 10; ++len)
        f->name[len] = name[len];
    f->drive = drive_no();
}

/* The sector and the place in it of record n */
static u16 rec_sector(const u8 *fdr, u16 n, u8 *ofs)
{
    u16 k = fdr[13] ? fdr[13] : 256;            /* (0: 256 of one byte) */
    *ofs = (u8)((n % k) * fdr[17]);
    return n / k;
}

static void read_fixed(struct file *f)
{
    u8 *p = sector(f->fdr), ofs, len = p[17];
    u16 n = vget2(pab + 6), s;

    if (n & 0x8000) {
        err = E_ATTR;
        return;
    }
    if (n >= (p[18] | (u16)p[19] << 8)) {
        err = E_EOF;
        return;
    }
    vput2(pab + 6, n + 1);
    s = file_sector(p, rec_sector(p, n, &ofs));
    if (!s) {
        err = E_FILE;
        return;
    }
    to_vdp(vget2(pab + 2), sector(s) + ofs, len);
    vput(pab + 5, len);
}

static void read_variable(struct file *f)
{
    u8 *p;
    u16 s, last;
    u8  len;

    for (;;) {
        p = sector(f->fdr);
        last = p[18] | (u16)p[19] << 8;         /* sectors used */
        if (f->sec != NONE) {
            s = file_sector(p, f->sec);
            if (!s) {
                err = E_FILE;
                return;
            }
            p = sector(s);
            len = p[f->ofs];
            if (len != 0xFF || f->ofs == 0)
                break;
        }
        if ((u16)(f->sec + 1) >= last || io) {
            err = E_EOF;
            return;
        }
        ++f->sec;
        f->ofs = 0;
    }
    if ((u16)f->ofs + len > 255)                /* a damaged file */
        len = 255 - f->ofs;
    to_vdp(vget2(pab + 2), p + f->ofs + 1, len);
    f->ofs += len + 1;
    vput(pab + 5, len);
}

static void write_fixed(struct file *f)
{
    u8 *p = sector(f->fdr), ofs, len = p[17];
    u16 n = vget2(pab + 6), k;

    if (n & 0x8000) {
        err = E_ATTR;
        return;
    }
    k = rec_sector(p, n, &ofs);
    while (get2(p + 14) <= k) {
        if (!grow(f->fdr))
            return;
        p = sector(f->fdr);
    }
    vput2(pab + 6, n + 1);
    if (n >= (p[18] | (u16)p[19] << 8)) {
        p[18] = (u8)(n + 1);
        p[19] = (u8)((n + 1) >> 8);
        changed(p);
    }
    p = sector(file_sector(p, k));
    from_vdp(p + ofs, vget2(pab + 2), len);
    changed(p);
}

static void write_variable(struct file *f)
{
    u8 *p, len = vget(pab + 5);
    u16 s;

    if (f->sec == NONE || (u16)f->ofs + len + 1 > 255) {
        if (len == 255) {                       /* doesn't fit in any */
            err = E_ATTR;
            return;
        }
        ++f->sec;                               /* (NONE + 1 = 0) */
        f->ofs = 0;
        if (get2(sector(f->fdr) + 14) <= f->sec && !grow(f->fdr)) {
            --f->sec;
            f->ofs = f->sec == NONE ? 0 : sector(f->fdr)[16];
            return;
        }
    }
    p = sector(f->fdr);
    s = file_sector(p, f->sec);
    if (!s) {
        err = E_FILE;
        return;
    }
    p[16] = f->ofs + len + 1;                   /* the file ends here now */
    p[18] = (u8)(f->sec + 1);
    p[19] = (u8)((f->sec + 1) >> 8);
    changed(p);
    p = sector(s);
    p[f->ofs] = len;
    from_vdp(p + f->ofs + 1, vget2(pab + 2), len);
    f->ofs += len + 1;
    p[f->ofs] = 0xFF;
    changed(p);
}

static void do_load(void)
{
    u16 s = lookup(), n, k, buf = vget2(pab + 2), size, need;
    const u8 *p;

    if (!s) {
        err = E_FILE;
        return;
    }
    p = sector(s);
    n = get2(p + 14);
    need = size = (n << 8) - (p[16] ? 256 - p[16] : 0);
    k = vget2(pab + 6);                         /* room, TI's way: if the */
    if (p[16] == 0 && (k & 255)) {              /* last sector is a full one, */
        k |= 255;                               /* room for some of it will do */
        --need;
    }
    if (!(p[12] & T_PROG) || n == 0 || n > 64 || need > k) {
        err = E_FILE;
        return;
    }
    for (k = 0; size && !io; ++k) {
        n = size > 256 ? 256 : size;
        to_vdp(buf, sector(file_sector(sector(s), k)), n);
        buf += 256;
        size -= n;
    }
}

static void do_save(void)
{
    u16 s, n = vget2(pab + 6), k, buf = vget2(pab + 2), m;
    u8 *p;

    s = make(0, 0);
    if (!s)
        return;
    for (k = 0; n && !io; ++k) {
        if (!grow(s))                           /* (TI's keeps what is there, too) */
            return;
        m = n > 256 ? 256 : n;
        p = sector(file_sector(sector(s), k));
        from_vdp(p, buf, m);
        changed(p);
        buf += 256;
        n -= m;
    }
    p = sector(s);                              /* now it's a program */
    p[12] = T_PROG;
    p[16] = (u8)vget2(pab + 6);
    changed(p);
}

static void do_delete(void)
{
    struct file *f = find_open();
    u16 s = lookup();

    if (f)
        f->drive = 0;
    if (!s)
        return;
    if (sector(s)[12] & T_PROT) {
        err = E_PROT;
        return;
    }
    free_data(s);
    dir_remove();
    bit_free(s);
}

static void do_status(void)
{
    struct file *f = find_open();
    u16 s = lookup(), n, k, last;
    const u8 *p;
    u8  st, fl, ofs;

    if (!s)
        st = 0x80;
    else {
        p = sector(s);
        fl = p[12];
        st = (fl & T_PROT ? 0x40 : 0) | (fl & T_INT ? 0x10 : 0) | (fl & T_PROG ? 0x08 : 0)
           | (fl & T_VAR ? 0x04 : 0);
        if (!fl)                                /* DISPLAY, FIXED: TI's bug */
            st = 0x04;
        if (f) {
            last = p[18] | (u16)p[19] << 8;
            if (fl & T_VAR) {
                if (f->sec == NONE)
                    st |= last == 0;
                else if (f->sec + 1 >= last)
                    st |= sector(file_sector(p, f->sec))[f->ofs] == 0xFF;
            } else {
                n = vget2(pab + 6);
                if (n >= last) {
                    n = rec_sector(p, n, &ofs) + 1;
                    k = get2(p + 14);
                    st |= n > k && n_free() < n - k ? 2 : 1;    /* 2: no room for it */
                }
            }
        }
    }
    vput(pab + 8, st);
}

static void file_op(u8 op)
{
    struct file *f = find_open();
    u8 fixed;

    if (!f && (op == 0 || (op > 4 && op < 10)) && !find_free())
        return;                                 /* TI's needs its buffers */
    if (f && op == 0) {
        err = E_FILE;
        return;
    }
    switch (op) {
    case 0: do_open(); return;
    case 5: do_load(); return;
    case 6: do_save(); return;
    case 7: do_delete(); return;
    case 9: do_status(); return;
    case 1: case 2: case 3: case 4: break;
    default: err = E_OP; return;
    }
    if (!f) {
        err = E_FILE;
        return;
    }
    fixed = !(sector(f->fdr)[12] & T_VAR);
    switch (op) {
    case 1:
        f->drive = 0;
        break;
    case 2:
        if (f->mode & P_OUTPUT)                 /* or append */
            err = E_OP;
        else if (fixed)
            read_fixed(f);
        else
            read_variable(f);
        break;
    case 3:
        if ((f->mode & P_MODE) == P_INPUT)
            err = E_OP;
        else if (fixed)
            write_fixed(f);
        else
            write_variable(f);
        break;
    default:                                    /* restore */
        if (f->mode & P_OUTPUT)
            err = E_OP;
        else if (!(vget(pab + 1) & P_REL)) {
            f->sec = NONE;
            f->ofs = 0;
            vput2(pab + 6, 0);
        }
    }
    if (err || io)                              /* TI's closes it, too */
        f->drive = 0;
}

/* An open that can't be right, whatever the file */
static u8 bad_open(u8 op)
{
    u8 fl = vget(pab + 1);
    if (op == 0 && (fl & P_VAR ? vget(pab + 4) == 255 : (fl & P_MODE) == P_APPEND))
        err = E_ATTR;
    return err;
}

/* DSK1-DSK3, and DSK with the disk's name after it (drive 0) */
static void device(u8 drive)
{
    u16 a = PAD16(0x56);                        /* behind the device's name */
    u8  len = PAD8(0x55), left, n, op;

    pab = a - len - 10;
    op = vget(pab);
    vput(pab + 1, vget(pab + 1) & 0x1F);
    left = vget(pab + 9) - len;
    if (op == 8 && left != 1) {                              /* (as TI's) */
        err = E_DEVICE;
        return;
    }
    if (drive == 0) {
        if (left < 2 || vget(a) != '.' || (n = name_at(a + 1, left - 1 > 10 ? 10 : left - 1)) == 0) {
            err = E_FILE;
            return;
        }
        a += n + 1;
        left -= n + 1;
        for (drive = 1; drive <= 3; ++drive)
            if (use_drive(drive) && compare(name, sector(0)) == 0)
                break;
        io = 0;
        if (drive > 3) {
            err = E_FILE;
            return;
        }
    } else
        drive = use_drive(drive);
    if (left == 0 || vget(a) != '.')
        err = E_FILE;
    else if (left == 1)                         /* (opens without a disk) */
        catalog(op);
    else if (bad_open(op))
        ;
    else if (left > 11 || name_at(a + 1, left - 1) != left - 1)
        err = E_FILE;
    else if (drive)
        file_op(op);
    else if (op && op < 5)
        err = E_FILE;                           /* (it isn't open) */
    else if (find_free())                       /* (TI's looks for that first) */
        err = E_DEVICE;
}

/* ------------------------------------------------------------------------ */
/* Subprograms */

/* >10: a sector.  834C drive, 834D 0 = write, 834E buffer, 8350 sector */
static u8 sub_sector(void)
{
    u16 s = PAD16(0x50), buf = PAD16(0x4E);
    u8 *p;

    PAD16(0x4A) = s;
    if (!use_drive(PAD8(0x4C)))
        return 0x06;
    if (s >= D->sectors)
        return PAD8(0x4D) ? 0x23 : 0x33;
    p = sector(s);
    if (io)
        return 0x23;
    if (PAD8(0x4D))
        to_vdp(buf, p, 256);
    else {
        from_vdp(p, buf, 256);
        changed(p);
        flush();
    }
    return io & IO_PROT ? 0x34 : io ? 0x33 : 0;
}

/* >11: format.  834C drive, 834D tracks, 8350 density, 8351 sides.
 * Returns 834A sectors, 834D sectors on a track */
static u8 sub_format(void)
{
    u8  trk = PAD8(0x4D), sides = PAD8(0x51), n = PAD8(0x50) == 2 ? 18 : 9;
    u16 total, k;

    if (!use_drive(PAD8(0x4C) & 15))
        return 0x06;
    if (D->ro)
        return 0x34;
    total = (u16)trk * n;
    if (sides == 2)
        total <<= 1;
    if (total > D->sectors)
        total = D->sectors;
    for (k = 0; k < N_FILES; ++k)
        if (files[k].drive == drive_no())
            files[k].drive = 0;
    for (k = 0; k < N_CACHE; ++k)
        c_used[k] = 0;
    fill(CACHE, 256, 0xE5E5);
    for (k = 0; k < (total + 1) >> 1; ++k)
        if (sd_write(lba_of(D, k), CACHE))
            return 0x33;
    PAD16(0x4A) = total;
    PAD8(0x4D) = n;
    return 0;
}

/* The drive and a name for the others.  0 = it worked */
static u8 sub_file(u16 a)
{
    u8 n = use_drive(PAD8(0x4C));
    if (n && (!name_at(a, 10) || find_open()))
        err = E_FILE;
    else if (find_free() && !n)
        err = E_DEVICE;
    return err;
}

/* >12: protection.  834D 0 = off, 834E name */
static void sub_protect(void)
{
    u16 s;
    u8 *p;
    if (sub_file(PAD16(0x4E)))
        return;
    s = lookup();
    if (!s) {
        err = E_FILE;
        return;
    }
    p = sector(s);
    p[12] = (p[12] & ~T_PROT) | (PAD8(0x4D) & T_PROT);
    changed(p);
}

/* >13: rename.  834E new name, 8350 old name */
static void sub_rename(void)
{
    u16 s, other;
    u8 *p, i;
    if (sub_file(PAD16(0x4E)))
        return;
    other = lookup();
    if (sub_file(PAD16(0x50)))
        return;
    s = lookup();
    if (!s || (other && other != s)) {          /* its own name is fine */
        err = E_FILE;
        return;
    }
    if (sector(s)[12] & T_PROT) {
        err = E_PROT;
        return;
    }
    dir_remove();
    sub_file(PAD16(0x4E));
    lookup();
    dir_insert(s);
    p = sector(s);
    for (i = 0; i < 10; ++i)
        p[i] = (u8)name[i];
    changed(p);
}

/* >14, >15: a file's sectors.  834C drive, 834D how many, 834E name, 8350
 * where in 83xx: 0 buffer, 2 first sector (or how many there are, 4 FDR's
 * 12-13, 6 FDR's 16-19, when 834D is 0) */
static void sub_direct(u8 out)
{
    u8  n = PAD8(0x4D), blk = PAD8(0x50), i;
    u16 s, first, have, buf;
    u8 *p;

    if (sub_file(PAD16(0x4E)))
        return;
    if (out && n == 0) {                        /* make it */
        s = make(0, 0);
        if (!s)
            return;
        for (first = PAD16(blk + 2); first; --first)
            if (!grow(s))
                return;
        p = sector(s);
        p[12] = PAD8(blk + 4);
        p[13] = PAD8(blk + 5);
        for (i = 0; i < 4; ++i)
            p[16 + i] = PAD8(blk + 6 + i);
        changed(p);
        return;
    }
    s = lookup();
    if (!s) {
        err = E_FILE;
        return;
    }
    p = sector(s);
    have = get2(p + 14);
    if (n == 0) {
        PAD16(blk + 2) = have;
        PAD8(blk + 4) = p[12];
        PAD8(blk + 5) = p[13];
        for (i = 0; i < 4; ++i)
            PAD8(blk + 6 + i) = p[16 + i];
        return;
    }
    buf = PAD16(blk);
    first = PAD16(blk + 2);
    if (out)                                    /* past its end: it grows */
        for (; have < first + n; ++have)
            if (!grow(s))
                return;
    have = first < have ? have - first : 0;
    if (n > have)
        n = (u8)have;
    for (i = 0; i < n && !io; ++i) {
        p = sector(file_sector(sector(s), first + i));
        if (out) {
            from_vdp(p, buf, 256);
            changed(p);
        } else
            to_vdp(buf, p, 256);
        buf += 256;
    }
    PAD16(0x4C) = n;
}

/* How many files can be open: VDP RAM is set aside as on TI's card, 518
 * bytes each, though it isn't used.  1 = it worked */
static u8 set_files(u8 n)
{
    u16 top = PAD16(0x70), new;
    u8  i;

    if (n < 1 || n > 16)
        return 0;
    new = top + (u16)n_files * 518 - (u16)n * 518;
    if (new < 0x0800 || new > 0x3FFF)
        return 0;
    for (i = n; i < N_FILES; ++i)
        files[i].drive = 0;
    n_files = n;
    PAD16(0x70) = new;
    v_write(new + 1);
    VDATA_W = 0xAA00;
    VDATA_W = 0x3F00;
    VDATA_W = 0xFF00;
    VDATA_W = 0x1100;
    VDATA_W = (u16)n << 8;
    return 1;
}

/* CALL FILES(n) from BASIC: 832C points to it in the program */
static void call_files(void)
{
    u16 p = PAD16(0x2C);
    u8  n;
    if (vget2(p + 7) != 0xC801)
        return;
    n = vget(p + 9) - '0';
    if (n < 1 || n > 9 || !set_files(n))
        return;
    PAD16(0x2C) = p + 12;
    PAD8(0x42) = 0;
}

static void power_up(void)
{
    u8 i;
    for (i = 0; i < N_FILES; ++i)
        files[i].drive = 0;
    n_files = 0;
    PAD16(0x70) -= 0x828 - 3 * 518;
    set_files(3);
}

/* ------------------------------------------------------------------------ */
/* The stub and the calls */

#define ENTRY   0x4010          /* 6 bytes for each: SBO 1, NOP, JMP */
#define N_ENTRY 13
#define COMMON  (ENTRY + 6 * N_ENTRY)

void dsk_init(void)
{
    /* length, name; in the order of their entries, after the power-up's */
    static const u8 names[] = "\3DSK\4DSK1\4DSK2\4DSK3\1\x10\1\x11\1\x12\1\x13\1\x14\1\x15\1\x16\5FILES";
    const u8 *s = names;
    u16 *p, *last;
    u8 *q;
    u8  i, k;

    for (i = 0; i < 3; ++i)
        dsk[i].sectors = 0;
    for (i = 0; i < N_FILES; ++i)
        files[i].drive = 0;
    n_files = 3;
    for (i = 0; i < N_CACHE; ++i)
        c_used[i] = c_dirty[i] = 0;
    WIN0 = PAGE;
    fill(STUB, 128, 0);
    p = (u16 *)STUB;
    p[0] = 0xAA02;
    p = (u16 *)(STUB + (ENTRY & 0xFFF));
    for (i = N_ENTRY; i; --i) {
        *p++ = 0x1D01;                          /* SBO 1 */
        *p++ = 0x1000;                          /* NOP */
        *p++ = 0x1000 + 3 * (i - 1);            /* JMP COMMON */
    }
    *p++ = 0x1601;                              /* JNE: not for us */
    *p++ = 0x05CB;                              /* INCT R11 */
    *p++ = 0x045B;                              /* RT */
    ((u16 *)STUB)[2] = COMMON + 6;              /* power-up */
    *p++ = 0;
    *p++ = ENTRY;
    last = (u16 *)STUB + 4;                     /* devices */
    for (i = 1; i < N_ENTRY; ++i) {
        if (i == 5)
            last = (u16 *)STUB + 5;             /* subprograms */
        *last = 0x4000 + (u16)((u8 *)p - STUB);
        last = p;
        *p++ = 0;
        *p++ = ENTRY + 6 * i;
        q = (u8 *)p;
        for (k = *s; k != 0xFF; --k)
            *q++ = *s++;
        p = (u16 *)(((u16)q + 1) & 0xFFFE);
    }
}

void dsk_call(void)
{
    u8 e = (u8)((TI_PC - ENTRY) / 6), n, ok = 1;

    WIN0 = PAGE;
    io = err = 0;
    if (SPI_CTRL & CARD_OUT)                    /* they may be others now */
        for (n = 1; n <= 3; ++n)
            dsk_eject(n);
    switch (e) {
    case 0:
        power_up();
        ok = 0;                                 /* (it returns straight) */
        break;
    case 1: case 2: case 3: case 4:
        device(e - 1);
        flush();
        if (io)
            err = io & IO_PROT ? E_PROT : E_DEVICE;
        if (err)
            vput(pab + 1, (vget(pab + 1) & 0x1F) | (u8)(err << 5));
        break;
    case 5:
        PAD8(0x50) = sub_sector();
        flush();
        break;
    case 6:
        PAD8(0x50) = sub_format();
        flush();
        break;
    case 7: case 8: case 9: case 10:
        if (e == 7)
            sub_protect();
        else if (e == 8)
            sub_rename();
        else
            sub_direct(e == 10);
        flush();
        if (io)
            err = io & IO_PROT ? E_PROT : E_DEVICE;
        PAD16(0x50) = (u16)err << 13;
        break;
    case 11:
        PAD16(0x50) = set_files(PAD8(0x4C)) ? 0 : 0xFFFF;
        break;
    default:
        call_files();
    }
    TI_ST = ok ? TI_ST | 0x2000 : TI_ST & ~0x2000;
}

/* ------------------------------------------------------------------------ */
/* For the menu */

/* (inside dsk_call the compiler gets it wrong: see the Makefile) */
__attribute__((noinline)) void dsk_eject(u8 n)
{
    u8 i;
    dsk[n - 1].sectors = 0;
    for (i = 0; i < N_FILES; ++i)
        if (files[i].drive == n)
            files[i].drive = 0;
    for (i = 0; i < N_CACHE; ++i)               /* (nothing in it is dirty) */
        c_used[i] = 0;
}

/* Put an image in drive n: 0 = it worked, 1 = too many pieces, 2 = size */
u8 dsk_insert(u8 n, u32 clus, u32 size, u8 ro)
{
    struct drive *d = &dsk[n - 1];
    u8 i;

    if (size > 409600UL + 768 || size < 1024)
        return 2;
    dsk_eject(n);
    d->n_frag = file_frags(clus, (u16)((size + 511) >> 9), d->frag, N_FRAG);
    if (d->n_frag == 0)
        return 1;
    for (i = 1; i <= 3; ++i)                    /* it is in one drive only */
        if (i != n && dsk[i - 1].sectors && dsk[i - 1].frag[0].sec == d->frag[0].sec)
            dsk_eject(i);
    d->sectors = (u16)(size >> 8);
    d->ro = ro;
    return 0;
}
