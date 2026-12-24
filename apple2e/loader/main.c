/* Phoenix Apple IIe loader and disk menu.
 *
 * Power-on (main): mounts the SD card, loads the Apple's ROMs (APPLE2E.ROM,
 * DISK2.ROM, and VIDEO.ROM if there is one; in the APPLE2 folder or the
 * root), shows the disk menu, and starts the Apple.
 *
 * NMI from the running Apple (nmi_main): writes changed disk tracks back to
 * the card, and/or shows the disk menu over the picture.
 *
 * The disk menu lists the folders and 140K disk images (.DSK, .DO, .PO) of
 * the current folder, folders first, sorted by name.  It starts in the
 * APPLE2 folder if the card has one.
 *
 * Disk images are kept whole in the SRAM.  The core marks the tracks the
 * Apple writes; they are written back to the image file on the card when
 * the drive stops, and before another image goes into that drive.  An
 * image file that is fragmented on the card can't be written back, so it
 * goes in write-protected.
 */

#include <string.h>
#include "pff/pff.h"
#include "a2.h"

extern const unsigned char font[];     /* ASCII 32-122, 8 bytes each */

void sram_target(DWORD a);
void disk_forget(void);
BYTE disk_write_sector(DWORD sector, const BYTE *src);
BYTE disk_read_multi(DWORD sector, UINT count);

/* ------------------------------------------------------------------------ */
/* Directory listing, at $6000 in the loader RAM */

#define MAX_ENTRIES 256

struct entry {
    char name[12];          /* 8.3 name, not terminated if 12 characters */
    BYTE kind;              /* KIND_*, plus KIND_RDO */
};

#define KIND_PARENT 0       /* ".." */
#define KIND_DIR    1
#define KIND_DOS    2       /* .DSK, .DO: DOS 3.3 sector order */
#define KIND_PRODOS 3       /* .PO: ProDOS sector order */
#define KIND_MASK   0x0F
#define KIND_RDO    0x80    /* read-only file */

#define ENTRIES ((struct entry *)0x6000)    /* 256 x 13 = $0D00 bytes */
#define ORDER   ((BYTE *)0x6D00)            /* sorted entry numbers */
#define BUF2K   ((BYTE *)0x6000)            /* the same RAM, before the menu */

static WORD count;

/* ------------------------------------------------------------------------ */
/* Drives */

struct drive {
    BYTE loaded;
    BYTE wp;                /* write protected (read-only file, or fragmented) */
    BYTE rdo;               /* read-only file */
    BYTE po;                /* ProDOS order */
    DWORD sector;           /* first sector of the image on the card */
    char path[80];
    char name[13];
};

static struct drive drv[2];
static BYTE target;         /* drive the menu inserts into */
static const char *note;    /* message for the next menu */

static BYTE ctl;            /* A2_REASON write bits: display, LED */

static void set_ctl(BYTE v)
{
    ctl = v;
    A2_REASON = v;
}

static FATFS fs;
static DIR dir;
static FILINFO fno;
static char path[80];       /* current folder, "" is the root */
static char file[96];
static DWORD first_sector;

/* ------------------------------------------------------------------------ */
/* Screen (40 x 30) */

#define COLS        40
#define TITLE_ROW   0
#define PATH_ROW    1
#define DRIVE_ROW   3
#define LIST_ROW    6
#define LIST_ROWS   20
#define HELP_ROW    27
#define STATUS_ROW  29

static unsigned char *osd_at(BYTE col, BYTE row)
{
    return OSD + (WORD)row * COLS + col;
}

/* Write a string, then spaces up to column end; inv = inverse */
static void text(BYTE col, BYTE row, const char *s, BYTE end, BYTE inv)
{
    unsigned char *p = osd_at(col, row);
    while (*s && col < end) {
        *p++ = (BYTE)*s++ | inv;
        ++col;
    }
    while (col++ < end)
        *p++ = ' ' | inv;
}

static void clear_screen(void)
{
    memset(OSD, ' ', COLS * 30);
}

static void status(const char *s)
{
    text(0, STATUS_ROW, s, COLS, 0);
}

/* ------------------------------------------------------------------------ */
/* Input: keys and the pad (with auto-repeat), as key codes */

static BYTE pad_last;
static BYTE pad_frame;
static BYTE pad_wait;

static BYTE pad_key(BYTE b)
{
    if (b & PAD_UP)    return K_UP;
    if (b & PAD_DOWN)  return K_DOWN;
    if (b & PAD_LEFT)  return K_PGUP;
    if (b & PAD_RIGHT) return K_PGDN;
    if (b & PAD_FIRE1) return K_ENTER;
    if (b & PAD_FIRE2) return K_TAB;
    if (b & PAD_MENU)  return K_ESC;
    return 0;
}

static BYTE get_key(void)
{
    BYTE k, now, pressed;

    for (;;) {
        k = A2_KEY;
        if (k)
            return k;
        now = A2_PAD;
        pressed = now & ~pad_last;
        pad_last = now;
        if (pressed) {
            pad_frame = A2_FRAME;
            pad_wait = 20;
            return pad_key(pressed);
        }
        if (now & (PAD_UP | PAD_DOWN | PAD_LEFT | PAD_RIGHT)) {
            if ((BYTE)(A2_FRAME - pad_frame) >= pad_wait) {
                pad_frame = A2_FRAME;
                pad_wait = 4;
                return pad_key(now & (PAD_UP | PAD_DOWN | PAD_LEFT | PAD_RIGHT));
            }
        }
    }
}

static void flush_keys(void)
{
    while (A2_KEY)
        ;
    pad_last = A2_PAD;
}

/* ------------------------------------------------------------------------ */
/* Files */

static BYTE ext_kind(const char *name)
{
    const char *dot = strchr(name, '.');
    if (!dot)
        return 0;
    if (!strcmp(dot, ".DSK") || !strcmp(dot, ".DO"))
        return KIND_DOS;
    if (!strcmp(dot, ".PO"))
        return KIND_PRODOS;
    return 0;
}

static void page_cb(UINT n, DWORD sect)
{
    if (n == 0)
        first_sector = sect;
}

/* Open a file and find its first sector.  Returns 0 if it opened,
 * frag = 1 if it is not in one piece. */
static BYTE open_file(const char *p, BYTE *frag)
{
    BYTE r;
    if (pf_open(p) != FR_OK)
        return 1;
    r = pf_pages(0, (UINT)((fs.fsize + 8191) >> 13), page_cb);
    if (r == 1)
        return 1;
    *frag = r == 2;
    return 0;
}

/* Read the open file into the SRAM */
static BYTE read_to_sram(DWORD a, DWORD n)
{
    UINT br, part;
    sram_target(a);
    while (n) {
        part = n > 0x4000 ? 0x4000 : (UINT)n;
        if (pf_read(0, part, &br) != FR_OK || br != part)
            return 1;
        n -= part;
    }
    return 0;
}

/* Find a file in APPLE2, then in the root */
static BYTE find_file(const char *name)
{
    strcpy(file, "APPLE2/");
    strcat(file, name);
    if (pf_open(file) == FR_OK)
        return 1;
    strcpy(file, name);
    return pf_open(file) == FR_OK;
}

/* ------------------------------------------------------------------------ */
/* The Apple's ROMs */

/* The text half of a IIe video ROM, made from the menu font.  Addresses:
 * {bank (2 bits), code (6 bits), row (3 bits)}; a 0 bit is a lit dot,
 * bit 0 is the leftmost dot.  Banks: 0 inverse, 1 MouseText (made inverse
 * here) and inverse lower case, 2 normal, 3 normal upper and lower case. */
static void make_char_rom(void)
{
    WORD a;
    BYTE bank, code, row, ch, f, v, k, inv;

    A2_CR_LO = 0;
    A2_CR_HI = 0;
    for (a = 0; a < 2048; ++a) {
        bank = (BYTE)(a >> 9);
        code = (BYTE)(a >> 3) & 63;
        row = (BYTE)a & 7;
        if (bank == 3 || (bank == 1 && code >= 32))
            ch = code + 64;
        else
            ch = code < 32 ? code + 64 : code;
        inv = bank < 2;
        f = (ch >= 32 && ch <= 122) ? font[(WORD)(ch - 32) * 8 + row] : 0;
        /* dot k (1-6) = font pixel k-1 (MSB = left) */
        v = 0;
        for (k = 1; k < 7; ++k)
            if (f & (0x80 >> (k - 1)))
                v |= 1 << k;
        A2_CR_DATA = inv ? v : (BYTE)~v;
    }
}

/* Returns a message, or 0 if the ROMs are loaded */
static const char *load_roms(void)
{
    UINT br, i;
    BYTE t;

    if (!find_file("APPLE2E.ROM"))
        return "APPLE2E.ROM not found";
    if (fs.fsize != 16384)
        return "APPLE2E.ROM is not 16K";
    if (read_to_sram(SRAM_ROM, 16384))
        return "Cannot read APPLE2E.ROM";
    /* The reset vector should be in the top half ($FFFC); swap the halves
     * if they are the other way round. */
    A2_BANK = (BYTE)(SRAM_ROM >> 13) + 1;
    t = WINDOW[0x1FFD];
    A2_BANK = (BYTE)(SRAM_ROM >> 13);
    if (t < 0xC0 && WINDOW[0x1FFD] >= 0xC0)
        for (i = 0; i < 0x2000; i += 0x200) {
            A2_BANK = (BYTE)(SRAM_ROM >> 13);
            memcpy(BUF2K, WINDOW + i, 0x200);
            A2_BANK = (BYTE)(SRAM_ROM >> 13) + 1;
            memcpy(BUF2K + 0x200, WINDOW + i, 0x200);
            memcpy(WINDOW + i, BUF2K, 0x200);
            A2_BANK = (BYTE)(SRAM_ROM >> 13);
            memcpy(WINDOW + i, BUF2K + 0x200, 0x200);
        }

    if (!find_file("DISK2.ROM"))
        return "DISK2.ROM not found";
    if (fs.fsize != 256)
        return "DISK2.ROM is not 256 bytes";
    if (read_to_sram(SRAM_DISK2, 256))
        return "Cannot read DISK2.ROM";

    if (find_file("VIDEO.ROM") && fs.fsize >= 2048 &&
        pf_read(BUF2K, 2048, &br) == FR_OK && br == 2048) {
        A2_CR_LO = 0;
        A2_CR_HI = 0;
        for (i = 0; i < 2048; ++i)
            A2_CR_DATA = BUF2K[i];
    } else
        make_char_rom();
    return 0;
}

/* ------------------------------------------------------------------------ */
/* Disk images */

static DWORD drive_base(BYTE d)
{
    return d ? SRAM_DRIVE1 : SRAM_DRIVE0;
}

static void set_disks(void)
{
    BYTE v = 0, d;
    for (d = 0; d < 2; ++d) {
        if (drv[d].loaded) v |= DSK_LOADED(d);
        if (drv[d].wp)     v |= DSK_WP(d);
        if (drv[d].po)     v |= DSK_PO(d);
    }
    A2_DISKS = v;
}

static BYTE mount(void)
{
    BYTE n;
    disk_forget();
    A2_FRAME = 0;           /* clear "card out" */
    for (n = 0; n < 3; ++n)
        if (pf_mount(&fs) == FR_OK)
            return 1;
    return 0;
}

/* After a card change: find the drives' files again */
static void relocate(void)
{
    BYTE d, frag;
    for (d = 0; d < 2; ++d) {
        if (!drv[d].loaded)
            continue;
        if (open_file(drv[d].path, &frag) || fs.fsize != IMAGE_SIZE) {
            drv[d].wp = 1;
            drv[d].sector = 0;
            note = d ? "Drive 2's file is gone: read only" : "Drive 1's file is gone: read only";
        } else {
            drv[d].sector = first_sector;
            drv[d].wp = drv[d].rdo | frag;
        }
    }
    set_disks();
}

/* Write the drive's changed tracks back to its file.  0 if done. */
static BYTE flush(BYTE d)
{
    BYTE t, s, dirty[5];
    DWORD a;

    if (!drv[d].loaded)
        return 0;
    A2_DSEL = d;
    for (t = 0; t < 5; ++t)
        dirty[t] = A2_DIRTY[t];
    if (!(dirty[0] | dirty[1] | dirty[2] | dirty[3] | dirty[4]))
        return 0;

    if (A2_CTRL & STAT_CARD_OUT) {          /* the card has been out */
        if (!(A2_CTRL & STAT_CARD) || !mount())
            return 1;
        relocate();
    }
    if (drv[d].wp || !drv[d].sector)
        return 1;

    set_ctl(ctl | 0x02);                    /* LED on */
    for (t = 0; t < 35; ++t) {
        if (!(dirty[t >> 3] & (1 << (t & 7))))
            continue;
        for (s = 0; s < 8; ++s) {
            a = drive_base(d) + ((DWORD)t << 12) + ((WORD)s << 9);
            A2_BANK = (BYTE)(a >> 13);
            if (disk_write_sector(drv[d].sector + t * 8 + s, WINDOW + ((WORD)a & 0x1FFF))) {
                set_ctl(ctl & 0x01);
                return 1;
            }
        }
    }
    set_ctl(ctl & 0x01);
    A2_DSEL = d;
    A2_DCLR = 0;
    return 0;
}

static void eject(BYTE d)
{
    if (flush(d))
        note = "Could not write the changes back";
    drv[d].loaded = 0;
    set_disks();
}

/* Put file p (kind k) into drive d.  Returns a message, or 0. */
static const char *insert(BYTE d, const char *p, const char *name, BYTE k)
{
    BYTE frag;

    if (flush(d))
        note = "Could not write the changes back";
    drv[d].loaded = 0;
    set_disks();
    if (open_file(p, &frag))
        return "Cannot read the file";
    if (fs.fsize != IMAGE_SIZE)
        return "Not a 140K disk image";
    /* An image in one piece is read with one multiple-block read */
    if (frag ? read_to_sram(drive_base(d), IMAGE_SIZE)
             : (sram_target(drive_base(d)), disk_read_multi(first_sector, IMAGE_SIZE / 512)))
        return "Read error";
    drv[d].loaded = 1;
    drv[d].rdo = (k & KIND_RDO) != 0;
    drv[d].wp = drv[d].rdo | frag;
    drv[d].po = (k & KIND_MASK) == KIND_PRODOS;
    drv[d].sector = first_sector;
    strcpy(drv[d].path, p);
    strcpy(drv[d].name, name);
    A2_DSEL = d;
    A2_DCLR = 0;
    set_disks();
    if (frag)
        return "Fragmented on the card: read only";
    return 0;
}

/* ------------------------------------------------------------------------ */
/* Directory */

static const char *entry_name(BYTE n)
{
    static char s[14];
    memcpy(s, ENTRIES[n].name, 12);
    s[12] = 0;
    return s;
}

static signed char entry_cmp(BYTE a, BYTE b)
{
    const struct entry *ea = &ENTRIES[a];
    const struct entry *eb = &ENTRIES[b];
    BYTE ka = ea->kind & KIND_MASK;
    BYTE kb = eb->kind & KIND_MASK;
    int r;
    if (ka > KIND_DOS) ka = KIND_DOS;       /* all images together */
    if (kb > KIND_DOS) kb = KIND_DOS;
    if (ka != kb)
        return ka < kb ? -1 : 1;
    r = strncmp(ea->name, eb->name, 12);
    return r < 0 ? -1 : r > 0 ? 1 : 0;
}

/* Shell sort of ORDER[0..count-1] */
static void sort_entries(void)
{
    static const BYTE gaps[] = { 57, 23, 10, 4, 1 };
    BYTE g, gap, t;
    WORD i, j;

    for (g = 0; g < sizeof(gaps); ++g) {
        gap = gaps[g];
        for (i = gap; i < count; ++i) {
            t = ORDER[i];
            for (j = i; j >= gap && entry_cmp(ORDER[j - gap], t) > 0; j -= gap)
                ORDER[j] = ORDER[j - gap];
            ORDER[j] = t;
        }
    }
}

static BYTE read_dir(void)
{
    struct entry *e;
    BYTE k;

    count = 0;
    if (path[0]) {
        e = &ENTRIES[0];
        memset(e->name, 0, 12);
        memcpy(e->name, "..", 2);
        e->kind = KIND_PARENT;
        ORDER[0] = 0;
        count = 1;
    }

    if (pf_opendir(&dir, path) != FR_OK)
        return 0;
    while (count < MAX_ENTRIES) {
        if (pf_readdir(&dir, &fno) != FR_OK)
            return 0;
        if (fno.fname[0] == 0)
            break;
        if (fno.fname[0] == '.' || (fno.fattrib & (AM_HID | AM_SYS)))
            continue;
        if (fno.fattrib & AM_DIR)
            k = KIND_DIR;
        else if (!(k = ext_kind(fno.fname)) || fno.fsize != IMAGE_SIZE)
            continue;
        if (fno.fattrib & AM_RDO)
            k |= KIND_RDO;
        e = &ENTRIES[count];
        memset(e->name, 0, 12);
        memcpy(e->name, fno.fname, strlen(fno.fname));
        e->kind = k;
        ORDER[count] = (BYTE)count;
        ++count;
    }
    sort_entries();
    return 1;
}

static BYTE path_enter(const char *name)
{
    WORD l = strlen(path);
    if (l + 1 + strlen(name) >= sizeof(path))
        return 0;
    if (l)
        path[l++] = '/';
    strcpy(path + l, name);
    return 1;
}

static void path_leave(void)
{
    char *p = strrchr(path, '/');
    if (p)
        *p = 0;
    else
        path[0] = 0;
}

/* ------------------------------------------------------------------------ */
/* Menu */

static WORD top, sel;
static BYTE booting;

static void draw_drives(void)
{
    BYTE d, row;
    char line[COLS + 1];

    for (d = 0; d < 2; ++d) {
        row = DRIVE_ROW + d;
        strcpy(line, d ? " 2: " : " 1: ");
        if (target == d)
            line[0] = '>';
        if (drv[d].loaded) {
            strcat(line, drv[d].name);
            if (drv[d].wp)
                strcat(line, "  (read only)");
        } else
            strcat(line, "(empty)");
        text(0, row, line, COLS, 0);
    }
}

static void draw_row(BYTE row)
{
    WORD n = top + row;
    char line[16];
    BYTE l;

    if (n < count) {
        strcpy(line, entry_name(ORDER[n]));
        if ((ENTRIES[ORDER[n]].kind & KIND_MASK) < KIND_DOS) {
            l = strlen(line);
            line[l] = '/';
            line[l + 1] = 0;
        }
    } else
        line[0] = 0;
    text(1, LIST_ROW + row, n == sel && n < count ? (const char *)">" : (const char *)" ", 2, 0);
    text(3, LIST_ROW + row, line, COLS, 0);
}

static void draw_page(void)
{
    BYTE r;
    char line[COLS + 1];

    text(0, TITLE_ROW, " Apple IIe  -  disk drives", COLS, 0x80);
    strcpy(line, " /");
    strncat(line, path, COLS - 3);
    text(0, PATH_ROW, line, COLS, 0);
    draw_drives();
    for (r = 0; r < LIST_ROWS; ++r)
        draw_row(r);
    if (!count)
        text(3, LIST_ROW, "(no disk images here)", COLS, 0);
    text(0, HELP_ROW, " Enter=insert 1/2=drive 0=eject R=boot", COLS, 0);
    text(0, HELP_ROW + 1, booting ? (const char *)" F5=read card again  Esc=start the Apple"
                                  : (const char *)" F5=read card again  Esc=back", COLS, 0);
    status(note ? note : (const char *)"");
    note = 0;
}

static void show_folder(void)
{
    top = sel = 0;
    if (!read_dir()) {
        count = 0;
        note = "Cannot read the folder";
    }
    draw_page();
}

static void move_to(WORD n)
{
    WORD new_top;
    BYTE old;

    if (!count)
        return;
    if (n >= count)
        n = count - 1;
    new_top = n - n % LIST_ROWS;
    if (new_top != top) {
        top = new_top;
        sel = n;
        draw_page();
    } else if (n != sel) {
        old = (BYTE)(sel - top);
        sel = n;
        draw_row(old);
        draw_row((BYTE)(sel - top));
    }
}

static void rescan(void)
{
    status("Reading the card...");
    if (!(A2_CTRL & STAT_CARD) || !mount()) {
        count = 0;
        note = "No SD card";
        draw_page();
        return;
    }
    relocate();
    if (pf_opendir(&dir, path) != FR_OK)
        path[0] = 0;
    show_folder();
}

/* Returns 1 to start (or restart) the Apple from drive 1 */
static BYTE menu(void)
{
    const struct entry *e;
    const char *err;
    BYTE k;

    show_folder();
    flush_keys();
    for (;;) {
        k = get_key();
        if (k >= 'a' && k <= 'z')
            k -= 32;
        switch (k) {
        case K_DOWN:  move_to(sel + 1); break;
        case K_UP:    move_to(sel ? sel - 1 : 0); break;
        case K_PGDN:  move_to(sel + LIST_ROWS); break;
        case K_PGUP:  move_to(sel >= LIST_ROWS ? sel - LIST_ROWS : 0); break;
        case K_HOME:  move_to(0); break;
        case K_END:   move_to(count ? count - 1 : 0); break;
        case '1':     target = 0; draw_drives(); break;
        case '2':     target = 1; draw_drives(); break;
        case K_TAB:   target ^= 1; draw_drives(); break;
        case '0':
        case K_DEL:
            eject(target);
            draw_page();
            break;
        case K_LEFT:                        /* Backspace: up a folder */
            if (path[0]) {
                path_leave();
                show_folder();
            }
            break;
        case K_F5:
            rescan();
            break;
        case K_ESC:
        case K_F12:
            return 0;
        case K_ENTER:
        case 'R':
            if (!count)
                break;
            e = &ENTRIES[ORDER[sel]];
            if (e->kind == KIND_PARENT) {
                path_leave();
                show_folder();
                break;
            }
            if ((e->kind & KIND_MASK) == KIND_DIR) {
                if (path_enter(entry_name(ORDER[sel])))
                    show_folder();
                break;
            }
            strcpy(file, path);
            if (file[0])
                strcat(file, "/");
            strcat(file, entry_name(ORDER[sel]));
            if (k == 'R')
                target = 0;
            status("Loading...");
            err = insert(target, file, entry_name(ORDER[sel]), e->kind);
            if (err) {
                note = err;
                draw_page();
                if (drv[target].loaded && k == K_ENTER && !booting)
                    return 0;
                break;
            }
            if (k == 'R' || (booting && target == 0))
                return 1;
            if (booting) {
                target = 0;
                draw_drives();
                break;
            }
            return 0;
        default:
            break;
        }
    }
}

/* ------------------------------------------------------------------------ */

static void wait_key(void)
{
    flush_keys();
    get_key();
}

void main(void)
{
    const char *err;

    clear_screen();
    set_ctl(0x01);          /* display on */
    text(0, TITLE_ROW, " Apple IIe", COLS, 0x80);

    for (;;) {
        if (!(A2_CTRL & STAT_CARD)) {
            text(1, 3, "Insert an SD card (FAT16 or FAT32)", COLS, 0);
            text(1, 4, "and press a key.", COLS, 0);
            wait_key();
            continue;
        }
        if (!mount()) {
            text(1, 3, "Cannot read the SD card.", COLS, 0);
            text(1, 4, "Press a key to try again.", COLS, 0);
            wait_key();
            continue;
        }
        text(1, 3, "Loading the ROMs...", COLS, 0);
        text(1, 4, "", COLS, 0);
        err = load_roms();
        if (!err)
            break;
        text(1, 3, err, COLS, 0);
        text(1, 4, "Put APPLE2E.ROM (16K) and DISK2.ROM", COLS, 0);
        text(1, 5, "(256 bytes) in the APPLE2 folder or", COLS, 0);
        text(1, 6, "the root of the card, and press a key.", COLS, 0);
        wait_key();
        text(1, 5, "", COLS, 0);
        text(1, 6, "", COLS, 0);
    }

    strcpy(path, "APPLE2");
    if (pf_opendir(&dir, path) != FR_OK)
        path[0] = 0;

    clear_screen();
    booting = 1;
    menu();
    booting = 0;
    clear_screen();
    A2_START = 1;           /* reset the Apple, cold */
    for (;;)
        ;
}

/* The Apple asked for us (an NMI) */
void nmi_main(void)
{
    BYTE why = A2_REASON;
    BYTE d;

    if (why & WHY_FLUSH)
        for (d = 0; d < 2; ++d)
            if (flush(d))
                note = "Could not write the changes back";
    if (why & WHY_MENU) {
        clear_screen();
        set_ctl(0x01);
        if (pf_opendir(&dir, path) != FR_OK)
            path[0] = 0;
        if (menu()) {
            clear_screen();
            A2_START = 1;
            for (;;)
                ;
        }
        set_ctl(0);
        flush_keys();
    }
}
