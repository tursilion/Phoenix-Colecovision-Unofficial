/* The floppy disk controller card (WD2797) and its two drives.
 *
 * The registers and the data transfers are in ../rtl/nabu_phoenix.v; the
 * commands are done here, on disk images in files.  An image is the
 * disk's sectors in order: 1024-byte sectors, 5 on a track, side 0 then
 * side 1 of each cylinder:
 *   200K  40 cylinders, 1 side      400K  40 cylinders, 2 sides
 *   800K  80 cylinders, 2 sides
 * fdc_poll() never waits for the NABU: a program that stops in the middle
 * of a transfer must not keep the menu from opening.
 */

#include <string.h>
#include "pff/pff.h"
#include "nabu.h"

void __fastcall__ fdc_put512(const BYTE *src);
void __fastcall__ fdc_get512(BYTE *dst);

#define SECTORS 5

/* Status bits (type II and III commands) */
#define ST_WPROT 0x40
#define ST_FAULT 0x20
#define ST_RNF   0x10           /* record not found; type I: seek error */
#define ST_CRC   0x08
#define ST_TYPE1 0x01

char fd_path[2][96];
BYTE fd_rdo[2];

static struct mapped fd[2];
static BYTE fd_cyls[2], fd_heads[2];
static BYTE cyl[2];             /* where the heads are */
static BYTE step_out;           /* direction of the last step */
static BYTE next_id;            /* sector of the next Read Address */

static BYTE state;
#define F_IDLE   0
#define F_READ   1              /* the NABU is taking a sector */
#define F_WRITE  2              /* the NABU is sending a sector */
#define F_TAKE   3              /* taking an ID or a track */
#define F_FORMAT 4              /* sending a track */

static BYTE cmd, drive, side;
static BYTE fbuf[512];

/* See fdboot.asm */
const BYTE fd_boot[] = {
  0x00, 0x00, 0x00, 0xf3, 0x3e, 0x0e, 0xd3, 0x41, 0xaf, 0xd3, 0x40, 0x3e,
  0x02, 0xd3, 0xcf, 0x3e, 0xd0, 0xd3, 0xc0, 0x06, 0x00, 0x10, 0xfe, 0x3e,
  0x09, 0xd3, 0xc0, 0xdb, 0xc0, 0x1f, 0x38, 0xfb, 0x3e, 0x01, 0xd3, 0xc2,
  0x21, 0x00, 0xc0, 0x0e, 0xc3, 0x3e, 0x88, 0xd3, 0xc0, 0xdb, 0xc0, 0x1f,
  0x30, 0x07, 0x1f, 0x30, 0xf8, 0xed, 0xa2, 0x18, 0xf4, 0xdb, 0xc0, 0xe6,
  0xfc, 0x20, 0xcc, 0xd3, 0xcf, 0xc3, 0x00, 0xc0
};
const BYTE fd_boot_size = sizeof(fd_boot);

/* ------------------------------------------------------------------------ */
/* Disks */

static void lines(void)
{
    BYTE l = 0;
    if (fd_path[0][0]) l |= 0x01;
    if (fd_path[1][0]) l |= 0x02;
    if (!cyl[0])       l |= 0x04;
    if (!cyl[1])       l |= 0x08;
    if (fd_rdo[0])     l |= 0x10;
    if (fd_rdo[1])     l |= 0x20;
    AD_FDC_LINES = l;
}

static void finish(BYTE st)
{
    state = F_IDLE;
    AD_FDC_END = st;
}

BYTE fd_size_ok(DWORD size)
{
    return size == 204800UL || size == 409600UL || size == 819200UL;
}

void fd_eject(BYTE d)
{
    if (state != F_IDLE && drive == d)
        finish(ST_RNF);         /* the disk went in the middle of it */
    fd_path[d][0] = 0;
    fd_rdo[d] = 0;
    lines();
}

static const char *fd_map(BYTE d)
{
    BYTE r = map_file(&fd[d], fd_path[d]);
    if (!r && fd_size_ok(fd[d].size)) {
        fd_heads[d] = fd[d].size == 204800UL ? 1 : 2;
        fd_cyls[d] = fd[d].size == 819200UL ? 80 : 40;
        return 0;
    }
    fd_eject(d);
    return r == 2 ? "The file is in too many pieces" : "Cannot read the disk image";
}

const char *fd_insert(BYTE d, const char *p, BYTE rdo)
{
    const char *err;
    fd_eject(d);
    strcpy(fd_path[d], p);
    err = fd_map(d);
    if (!err)
        fd_rdo[d] = rdo;
    lines();
    return err;
}

void fd_relocate(void)
{
    BYTE d;
    for (d = 0; d < 2; ++d)
        if (fd_path[d][0])
            fd_map(d);
}

void fdc_reset(void)
{
    state = F_IDLE;
    lines();
}

/* ------------------------------------------------------------------------ */
/* Commands */

static void start(WORD n, BYTE from_nabu, BYTE next)
{
    AD_FDC_LEN_LO = (BYTE)n;
    AD_FDC_LEN_HI = (BYTE)(n >> 8);
    state = next;
    AD_FDC_START = from_nabu;
}

/* Where sector s (1-5) of the track under the heads is in the image */
static DWORD disk_pos(BYTE s)
{
    WORD n = cyl[drive];
    if (fd_heads[drive] == 2)
        n = n * 2 + side;
    n = n * SECTORS + s - 1;
    return (DWORD)n << 10;
}

/* The drive can read the track under its heads */
static BYTE track_ok(void)
{
    return drive < 2 && fd_path[drive][0] && !(AD_FDC_SELECT & 1)
        && cyl[drive] < fd_cyls[drive] && side < fd_heads[drive]
        && card_ok() && fd_path[drive][0];
}

static BYTE sector_ok(void)
{
    BYTE s = AD_FDC_SECTOR;
    return s && s <= SECTORS && AD_FDC_TRACK == cyl[drive] && track_ok();
}

static void sector_command(void)
{
    BYTE i;
    DWORD pos;

    if (drive > 1 || !sector_ok()) {
        finish(ST_RNF);
        return;
    }
    if (cmd & 0x20) {                   /* write */
        if (fd_rdo[drive])
            finish(ST_WPROT);
        else if (!(cmd & 0x08))
            finish(ST_FAULT);           /* (a short sector) */
        else
            start(1024, 1, F_WRITE);
        return;
    }
    pos = disk_pos(AD_FDC_SECTOR);
    AD_FDC_REWIND = 0;
    for (i = 0; i < 2; ++i) {
        if (mapped_read(&fd[drive], pos, fbuf, 512)) {
            finish(ST_CRC);
            return;
        }
        fdc_put512(fbuf);
        pos += 512;
    }
    /* without the L bit, the ID's size code 3 means 128 bytes */
    start((cmd & 0x08) ? 1024 : 128, 0, F_READ);
}

/* The next sector of a multiple-sector command; it ends after the last
 * with "record not found", as on the real thing */
static void sector_done(void)
{
    if (cmd & 0x10) {
        AD_FDC_SECTOR = AD_FDC_SECTOR + 1;
        sector_command();
    } else
        finish(0);
}

static void sector_written(void)
{
    BYTE i;
    DWORD pos = disk_pos(AD_FDC_SECTOR);
    if (!card_ok() || !fd_path[drive][0]) {
        finish(ST_FAULT);
        return;
    }
    AD_FDC_REWIND = 0;
    for (i = 0; i < 2; ++i) {
        fdc_get512(fbuf);
        if (mapped_write(&fd[drive], pos, fbuf, 512)) {
            finish(ST_FAULT);
            return;
        }
        pos += 512;
    }
    sector_done();
}

/* Write Track is for formatting: the track's sectors become E5s */
static void track_written(void)
{
    BYTE i;
    DWORD pos = disk_pos(1);
    memset(fbuf, 0xE5, 512);
    for (i = 0; i < SECTORS * 2; ++i) {
        if (!card_ok() || !fd_path[drive][0]
            || mapped_write(&fd[drive], pos, fbuf, 512)) {
            finish(ST_FAULT);
            return;
        }
        pos += 512;
    }
    finish(0);
}

/* What NABU's own CP/M finds before the first sector of the disk (with
 * Read Track): its CP/M disk parameter block, for 200K, 400K and 800K */
static const BYTE dpb[3][18] = {
    { 0x00, 0x28, 0x00, 0x03, 0x07, 0x00, 0xC2, 0x00, 0x5F, 0x00, 0xE0, 0x00, 0x00, 0x18, 0x01, 0x00, 0x03, 0x07 },
    { 0x01, 0x28, 0x00, 0x04, 0x0F, 0x01, 0xC4, 0x00, 0xBF, 0x00, 0xE0, 0x00, 0x00, 0x30, 0x01, 0x00, 0x03, 0x07 },
    { 0x02, 0x28, 0x00, 0x04, 0x0F, 0x00, 0x8C, 0x01, 0x7F, 0x01, 0xFC, 0x00, 0x00, 0x61, 0x01, 0x00, 0x03, 0x07 }
};

/* b, n times (0 = 256) */
static void put(BYTE b, BYTE n)
{
    do
        AD_FDC_BUF = b;
    while (--n);
}

/* Read Address, Read Track, Write Track */
static void track_command(void)
{
    BYTE i;
    const BYTE *p;

    if (!track_ok()) {
        finish(ST_RNF);
        return;
    }
    AD_FDC_REWIND = 0;
    if ((cmd & 0xF0) == 0xC0) {
        if (++next_id > SECTORS)
            next_id = 1;
        i = cyl[drive];
        AD_FDC_BUF = i;
        AD_FDC_BUF = side;
        AD_FDC_BUF = next_id;
        put(3, 1);                      /* 1024 bytes */
        put(0, 2);                      /* (no CRC) */
        AD_FDC_SECTOR = i;
        start(6, 0, F_TAKE);
    } else if ((cmd & 0xF0) == 0xE0) {
        /* only the gap before the first sector, 1K of it */
        for (i = 0; i < 4; ++i)
            put(0x4E, 0);               /* (256) */
        AD_FDC_REWIND = 0;
        put(0xA1, 2);
        put(0x4E, 12);
        if (!cyl[drive] && !side) {
            put(0x19, 1);
            put(0x0F, 1);
            put(0x2D, 1);
            put(0x1A, 1);
            p = dpb[fd_heads[drive] == 1 ? 0 : fd_cyls[drive] == 40 ? 1 : 2];
            for (i = 0; i < 18; ++i)
                AD_FDC_BUF = p[i];
        }
        start(1024, 0, F_TAKE);
    } else if (fd_rdo[drive])
        finish(ST_WPROT);
    else
        start(6250, 1, F_FORMAT);
}

/* Restore, seek and the steps */
static void head_command(void)
{
    BYTE t = AD_FDC_TRACK;
    BYTE c = drive < 2 ? cyl[drive] : 0;
    BYTE to, st = ST_TYPE1;

    switch (cmd >> 5) {
    case 0:
        if (cmd & 0x10) {               /* seek */
            to = AD_FDC_DATA;
            step_out = to < t;
            if (to >= t)
                c += to - t;
            else
                c = c > t - to ? c - (t - to) : 0;
            t = to;
        } else                          /* restore */
            c = t = 0;
        break;
    case 2: step_out = 0; goto step;
    case 3: step_out = 1;
    default:
    step:
        if (!step_out) {
            ++c;
            ++t;
        } else {
            if (c)
                --c;
            --t;
        }
        if (!(cmd & 0x10))
            t = AD_FDC_TRACK;           /* the register stays */
        break;
    }
    if (c > 82)
        c = 82;                         /* the end stop */
    if (drive < 2)
        cyl[drive] = c;
    AD_FDC_TRACK = t;
    lines();
    side = 0;
    if ((cmd & 0x04) && (!track_ok() || t != c))
        st |= ST_RNF;
    finish(st);
}

void fdc_poll(void)
{
    BYTE s = AD_FDC_STAT;

    if (s & FDC_NEW) {
        cmd = AD_FDC_CMD;
        s = AD_FDC_SELECT;
        drive = (s & 4) ? 1 : (s & 2) ? 0 : 2;
        side = (cmd >> 1) & 1;
        if (cmd < 0x80)
            head_command();
        else if (cmd < 0xC0)
            sector_command();
        else
            track_command();
        return;
    }
    if (state == F_IDLE || (s & FDC_XFER))
        return;
    if (!(s & FDC_BUSY)) {              /* the NABU stopped it */
        state = F_IDLE;
        return;
    }
    if (s & FDC_LOST) {                 /* the core adds "lost data" */
        finish(0);
        return;
    }
    switch (state) {
    case F_READ:   sector_done(); break;
    case F_WRITE:  sector_written(); break;
    case F_FORMAT: track_written(); break;
    default:       finish(0); break;
    }
}
