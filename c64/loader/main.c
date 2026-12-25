/* Phoenix C64 loader and menu.  It runs on the 1541's CPU.
 *
 * Power-on (main): mounts the SD card, loads the C64's and the 1541's ROMs, shows
 * the menu, and starts the machine.
 *
 * nmi_main: the core stopped the machine: for the menu, to write changed tracks to
 * the card, or because a time we asked for is over (the C64 has started, and a
 * program can go into its memory or a command into its keyboard buffer).
 *
 * The menu lists the folders and the .D64, .PRG, .T64 and .CRT files, sorted.  It
 * starts in the folder C64 if the card has one.
 *
 * A disk image stays whole in the SRAM.  Changed tracks go back to its file when
 * the drive's motor stops.  A file that is fragmented on the card can't be written,
 * so it goes in write protected.
 */

#include <string.h>
#include "pff/pff.h"
#include "c64.h"

void sram_target(DWORD a);
void disk_forget(void);
BYTE disk_write_sector(DWORD sector, const BYTE *src);
BYTE disk_read_multi(DWORD sector, UINT count);

/* ------------------------------------------------------------------------ */

#define MAX_ENTRIES 256

struct entry {
    char name[12];          /* 8.3 name, not terminated if 12 characters */
    BYTE kind;
};

#define KIND_PARENT 0
#define KIND_DIR    1
#define KIND_D64    2
#define KIND_PRG    3
#define KIND_T64    4
#define KIND_CRT    5
#define KIND_MASK   0x0F
#define KIND_RDO    0x80

#define ENTRIES ((struct entry *)ENTRIES_AT)
#define ORDER   ((BYTE *)ORDER_AT)

static WORD count;

static BYTE disk_in, disk_wp, disk_rdo, disk_tracks;
static DWORD disk_sector;
static char disk_path[80];
static char disk_name[13];
static char cart_name[13];
static BYTE cart_banks;     /* 8K banks, 0 = no cartridge */
static BYTE cart_reg, cart_base, cart_mask;
#define CART_FASTLOAD 6     /* the kind that works with a disk program */

/* What to do when the C64 is ready */
#define DO_NOTHING 0
#define DO_PROGRAM 1        /* load run_path into its memory */
#define DO_DISK    2        /* type LOAD"*",8,1 */
#define DO_RUN     3        /* type RUN */
static BYTE pending;
static BYTE prog_in;        /* its kind, 0 = no program */
static char prog_path[96];
static char prog_name[13];
static BYTE fresh;          /* a cartridge or a program changed since the C64's start */

static const char *note;
static BYTE cfg;
static BYTE ctl;
static BYTE booting;

static FATFS fs;
static DIR dir;
static FILINFO fno;
static char path[80];
static char file[96];
static BYTE buf[64];
static DWORD first_sector;

static void set_ctl(BYTE v)
{
    ctl = v;
    L_PAD = v;
}

/* ------------------------------------------------------------------------ */
/* Screen (40 x 30) */

#define COLS        40
#define DISK_ROW    2
#define CART_ROW    3
#define PROG_ROW    4
#define OPT_ROW     5
#define PATH_ROW    7
#define LIST_ROW    8
#define LIST_ROWS   17
#define HELP_ROW    25
#define STATUS_ROW  29

static void text(BYTE col, BYTE row, const char *s, BYTE end, BYTE inv)
{
    unsigned char *p = OSD + (WORD)row * COLS + col;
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
/* Input */

static BYTE pad_last, pad_frame, pad_wait;

static const BYTE keymap[] = {
    0x5A, K_ENTER, 0x76, K_ESC, 0x07, K_ESC, 0x66, K_BACK, 0x2D, K_RUN,
    0x21, K_RESET, 0x24, K_EJECT, 0x22, K_NOCART, 0x2A, K_VIDEO, 0x1B, K_SID,
    0x3C, K_REU, 0x3B, K_SWAP, 0x03, K_CARD, 0x2C, K_NOPRG, 0x34, K_START, 0x42, K_LAYOUT,
    /* the numeric pad's or the E0 keys */
    0x75, K_UP, 0x72, K_DOWN, 0x7D, K_PGUP, 0x7A, K_PGDN, 0x6C, K_HOME, 0x69, K_END,
    0x6B, K_PGUP, 0x74, K_PGDN, 0
};

static BYTE pad_key(BYTE b)
{
    if (b & PAD_UP)    return K_UP;
    if (b & PAD_DOWN)  return K_DOWN;
    if (b & PAD_LEFT)  return K_PGUP;
    if (b & PAD_RIGHT) return K_PGDN;
    if (b & PAD_FIRE1) return K_RUN;
    if (b & PAD_FIRE2) return K_ENTER;
    if (b & PAD_MENU)  return K_ESC;
    return 0;
}

#define PAD_DIRS (PAD_UP | PAD_DOWN | PAD_LEFT | PAD_RIGHT)

static BYTE get_key(void)
{
    BYTE now, pressed, code;
    const BYTE *m;

    for (;;) {
        if (L_KEYF & 0x80) {            /* a key; the flag first, then the code */
            code = L_KEY;
            for (m = keymap; *m; m += 2)
                if (*m == code)
                    return m[1];
        }
        now = L_PAD & 0x7F;
        pressed = now & ~pad_last;
        pad_last = now;
        if (pressed) {
            pad_frame = L_FRAME;
            pad_wait = 20;
            return pad_key(pressed);
        }
        if (now & PAD_DIRS) {
            if ((BYTE)(L_FRAME - pad_frame) >= pad_wait) {
                pad_frame = L_FRAME;
                pad_wait = 4;
                return pad_key(now & PAD_DIRS);
            }
        }
    }
}

static void flush_keys(void)
{
    code_drop:
    if (L_KEYF & 0x80)
        goto code_drop;
    pad_last = L_PAD & 0x7F;
}

/* ------------------------------------------------------------------------ */
/* Files */

static BYTE ext_kind(const char *name)
{
    const char *dot = strchr(name, '.');
    if (!dot)
        return 0;
    if (!strcmp(dot, ".D64")) return KIND_D64;
    if (!strcmp(dot, ".PRG")) return KIND_PRG;
    if (!strcmp(dot, ".T64")) return KIND_T64;
    if (!strcmp(dot, ".CRT")) return KIND_CRT;
    return 0;
}

static void page_cb(UINT n, DWORD sect)
{
    if (n == 0)
        first_sector = sect;
}

/* Open a file and find its first sector; frag = 1 if it isn't in one piece */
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

/* Read from the open file into the SRAM */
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

static BYTE read_buf(UINT n)
{
    UINT br;
    return pf_read(buf, n, &br) != FR_OK || br != n;
}

static BYTE mount(void)
{
    BYTE n;
    disk_forget();
    L_FRAME = 0;            /* clear "the card has been out" */
    for (n = 0; n < 3; ++n)
        if (pf_mount(&fs) == FR_OK)
            return 1;
    return 0;
}

/* ------------------------------------------------------------------------ */
/* ROMs: C64/<name> or <name>, any of the usual names */

struct rom {
    const char *names;      /* separated by commas */
    UINT size;
    DWORD at;
};

static const struct rom roms[] = {
    { "BASIC.ROM,BASIC",                             8192,  SRAM_BASIC },
    { "KERNAL.ROM,KERNAL",                           8192,  SRAM_KERNAL },
    { "CHARGEN.ROM,CHARGEN,CHAR.ROM",                4096,  SRAM_CHARGEN },
    { "DOS1541.ROM,DOS1541,C1541.ROM,1541.ROM",      16384, SRAM_DOS },
};

static BYTE find_rom(const struct rom *r)
{
    const char *p = r->names;
    BYTE l;

    for (;;) {
        strcpy(file, "C64/");
        for (l = 4; *p && *p != ','; ++p)
            file[l++] = *p;
        file[l] = 0;
        if (pf_open(file) == FR_OK && fs.fsize == r->size)
            return 1;
        if (pf_open(file + 4) == FR_OK && fs.fsize == r->size)
            return 1;
        if (!*p)
            return 0;
        ++p;
    }
}

/* Returns 0, or the row number + 1 of the first ROM that isn't there */
static BYTE load_roms(void)
{
    BYTE i;
    for (i = 0; i < 4; ++i)
        if (!find_rom(&roms[i]) || read_to_sram(roms[i].at, roms[i].size))
            return i + 1;
    return 0;
}

/* ------------------------------------------------------------------------ */
/* The disk */

static BYTE track_sectors(BYTE t)
{
    return t < 18 ? 21 : t < 25 ? 19 : t < 31 ? 18 : 17;
}

static void set_disk(void)
{
    L_DISK = disk_in ? (disk_wp ? 3 : 1) : 0;
}

/* After a card change: find the disk's file again */
static void relocate(void)
{
    BYTE frag;
    if (!disk_in)
        return;
    if (open_file(disk_path, &frag)) {
        disk_wp = 1;
        disk_sector = 0;
        note = "The disk's file is gone: read only";
        set_disk();
    } else {
        disk_sector = first_sector;
    }
}

/* Write the changed tracks back.  0 if done. */
static BYTE flush(void)
{
    BYTE t, n, dirty[5];
    WORD lba, s, last;
    DWORD a;

    if (!disk_in)
        return 0;
    for (t = 0; t < 5; ++t)
        dirty[t] = L_DIRTY[t];
    if (!(dirty[0] | dirty[1] | dirty[2] | dirty[3] | dirty[4]))
        return 0;
    if (L_CTRL & STAT_CARD_OUT) {
        if (!(L_CTRL & STAT_CARD) || !mount())
            return 1;
        relocate();
    }
    if (disk_wp || !disk_sector)
        return 1;

    set_ctl(ctl | 2);
    lba = 0;
    last = 0xFFFF;
    for (t = 0; t < disk_tracks; ++t) {
        n = track_sectors(t + 1);
        if (dirty[t >> 3] & (1 << (t & 7))) {
            /* the card's sectors hold two of the disk's */
            for (s = lba >> 1; s <= (WORD)(lba + n - 1) >> 1; ++s) {
                if (s == last)
                    continue;
                a = SRAM_DISK + ((DWORD)s << 9);
                L_BANK = (BYTE)(a >> 13);
                if (disk_write_sector(disk_sector + s, WINDOW + ((WORD)a & 0x1FFF))) {
                    set_ctl(ctl & 1);
                    return 1;
                }
                last = s;
            }
        }
        lba += n;
    }
    set_ctl(ctl & 1);
    L_DCLR = 0;
    return 0;
}

static void eject(void)
{
    if (flush())
        note = "Could not write the changes back";
    disk_in = 0;
    L_DCLR = 0;
    set_disk();
}

/* (the C64 sees it at its next start) */
static void cart_out(void)
{
    if (cart_banks)
        fresh = 1;
    cart_banks = 0;
    cart_reg = 0;
}

static void prog_out(void)
{
    prog_in = 0;
}

static const char *insert_disk(const char *p, const char *name, BYTE k)
{
    BYTE frag;
    DWORD n;

    eject();
    if (cart_banks > 24)            /* a big cartridge is where the disk goes */
        cart_out();
    if (open_file(p, &frag))
        return "Cannot read the file";
    n = fs.fsize;
    if (n == 174848UL || n == 175531UL)
        disk_tracks = 35;
    else if (n == 196608UL || n == 197376UL)
        disk_tracks = 40;
    else
        return "Not a 35 or 40 track .D64";
    n = disk_tracks == 35 ? 174848UL : 196608UL;
    if (frag ? read_to_sram(SRAM_DISK, n)
             : (sram_target(SRAM_DISK), disk_read_multi(first_sector, (UINT)((n + 511) >> 9))))
        return "Read error";
    /* the ID is in track 18, sector 0 */
    L_BANK = (BYTE)((SRAM_DISK + 0x16500UL) >> 13);
    L_ID1 = WINDOW[0x05A2];
    L_ID2 = WINDOW[0x05A3];
    disk_in = 1;
    disk_rdo = (k & KIND_RDO) != 0;
    disk_wp = disk_rdo | frag;
    disk_sector = first_sector;
    strcpy(disk_path, p);
    strcpy(disk_name, name);
    L_DCLR = 0;
    set_disk();
    if (frag)
        note = "Fragmented on the card: read only";
    return 0;
}

/* ------------------------------------------------------------------------ */
/* Cartridges (.CRT) */

/* CRT types and the core's kinds */
static const BYTE cart_types[] = { 0, 0, 5, 1, 19, 2, 15, 3, 17, 4, 7, 5, 10, 6, 8, 7, 0xFF };

static const char *insert_cart(const char *p, const char *name)
{
    static char msg[] = "Cartridge type 000 is not supported";
    BYTE type, kind, bank, n, top;
    const BYTE *t;
    DWORD pos, a;
    UINT addr, size;
    BYTE pass;

    if (pf_open(p) != FR_OK || read_buf(64) || memcmp(buf, "C64 CARTRIDGE", 13))
        return "Not a .CRT file";
    type = buf[0x17];
    for (t = cart_types; t[0] != type || (t != cart_types && type == 0); t += 2)
        if (t[0] == 0xFF)
            break;
    if (buf[0x16] || t[0] == 0xFF) {
        msg[15] = '0' + type / 100;
        msg[16] = '0' + type / 10 % 10;
        msg[17] = '0' + type % 10;
        return msg;
    }
    kind = t[1];
    cart_out();
    fresh = 1;                      /* (its memory changes) */
    cart_reg = (kind << 2) | (buf[0x18] ? 0 : 1) | (buf[0x19] ? 0 : 2);

    /* First the size, then the data */
    top = 0;
    for (pass = 0; pass < 2; ++pass) {
        pos = 0x40;
        while (pos + 16 <= fs.fsize) {
            if (pf_lseek(pos) != FR_OK || read_buf(16) || memcmp(buf, "CHIP", 4))
                break;
            bank = buf[0x0B];
            addr = (UINT)buf[0x0C] << 8;
            size = ((UINT)buf[0x0E] << 8) | buf[0x0F];
            if (kind == 5)                          /* Fun Play's numbers */
                bank = ((bank & 1) << 3) | ((bank >> 3) & 7);
            else if (kind == 7)
                bank <<= 1;
            else if (kind == 0 && addr >= 0xA000)   /* ROMH */
                bank = 1;
            n = bank + (size > 0x2000 ? 1 : 0);
            if (n > top)
                top = n;
            if (n > 47) {
                cart_reg = 0;
                return "The cartridge is too big";
            }
            if (pass) {
                a = ((DWORD)(cart_base + bank) << 13) + (addr & 0x1FFF);
                if (read_to_sram(a, size))
                    return "Read error";
                if (size == 0x1000 && !(addr & 0x1000)) {   /* 4K: twice */
                    if (pf_lseek(pos + 16) != FR_OK || read_to_sram(a + 0x1000, size))
                        return "Read error";
                }
            }
            pos += 16 + (DWORD)size;
        }
        if (!pass) {
            cart_base = 0x50000UL >> 13;
            if (top >= 24) {
                eject();
                cart_base = 0x20000UL >> 13;
                if (pf_open(p) != FR_OK)
                    return "Read error";
            }
        }
    }
    for (n = 1; n <= top; n <<= 1)
        ;
    cart_mask = n - 1;
    cart_banks = top + 1;
    if (cart_banks > 8)             /* the REU's memory */
        cfg &= ~CFG_REU;
    strcpy(cart_name, name);
    return 0;
}

/* ------------------------------------------------------------------------ */
/* The C64's memory */

/* Type into its keyboard buffer */
static void type_keys(const char *s)
{
    BYTE n = 0;
    L_BANK = 0;
    while (*s)
        WINDOW[0x277 + n++] = *s++;
    WINDOW[0xC6] = n;
}

/* Put the program prog_path into its memory and start it */
static const char *load_program(void)
{
    UINT start, end;
    DWORD n;
    BYTE i;
    WORD v;
    static char sys[10];

    if (pf_open(prog_path) != FR_OK)
        return "Cannot read the file";
    if (prog_in == KIND_T64) {
        /* the first entry of the directory */
        if (read_buf(64) || read_buf(32))
            return "Cannot read the file";
        start = buf[2] | ((UINT)buf[3] << 8);
        end = buf[4] | ((UINT)buf[5] << 8);
        n = *(DWORD *)(buf + 8);
        if (pf_lseek(n) != FR_OK)
            return "Cannot read the file";
        n = fs.fsize - n;
        if (end > start && n > (DWORD)(end - start))
            n = end - start;
    } else {
        if (read_buf(2))
            return "Cannot read the file";
        start = buf[0] | ((UINT)buf[1] << 8);
        n = fs.fsize - 2;
    }
    if (n > 0x10000UL - start)
        n = 0x10000UL - start;
    if (read_to_sram(start, n))
        return "Read error";
    end = start + (UINT)n;

    L_BANK = 0;
    if (start == 0x0801) {
        /* BASIC's pointers: the end of the program */
        for (i = 0x2D; i <= 0x31; i += 2) {
            WINDOW[i] = (BYTE)end;
            WINDOW[i + 1] = (BYTE)(end >> 8);
        }
        WINDOW[0xAE] = (BYTE)end;
        WINDOW[0xAF] = (BYTE)(end >> 8);
        type_keys("RUN\r");
    } else {
        memcpy(sys, "SYS00000\r", 10);
        v = start;
        for (i = 7; i > 2; --i) {
            sys[i] = '0' + v % 10;
            v /= 10;
        }
        type_keys(sys);
    }
    return 0;
}

/* Reset and go; when the C64 is ready, do what */
static void start(BYTE what)
{
    clear_screen();
    fresh = 0;
    L_CONFIG = cfg;
    L_CART = cart_reg;
    L_CBASE = cart_base;
    L_CMASK = cart_mask;
    pending = what;
    L_WAKE = what ? 170 : 0;
    L_START = 0;
    for (;;)
        ;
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
    if (ka > KIND_D64) ka = KIND_D64;
    if (kb > KIND_D64) kb = KIND_D64;
    if (ka != kb)
        return ka < kb ? -1 : 1;
    r = strncmp(ea->name, eb->name, 12);
    return r < 0 ? -1 : r > 0 ? 1 : 0;
}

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
        else if (!(k = ext_kind(fno.fname)))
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

static void draw_state(void)
{
    char line[COLS + 1];

    strcpy(line, " Drive 8:   ");
    strcat(line, disk_in ? (const char *)disk_name : (const char *)"(empty)");
    if (disk_in && disk_wp)
        strcat(line, "  (read only)");
    text(0, DISK_ROW, line, COLS, 0);
    strcpy(line, " Cartridge: ");
    strcat(line, cart_banks ? (const char *)cart_name : (const char *)"(none)");
    text(0, CART_ROW, line, COLS, 0);
    strcpy(line, " Program:   ");
    strcat(line, prog_in ? (const char *)prog_name : (const char *)"(none)");
    text(0, PROG_ROW, line, COLS, 0);
    strcpy(line, cfg & CFG_PAL ? " PAL " : " NTSC");
    strcat(line, cfg & CFG_8580 ? " SID 8580" : " SID 6581");
    strcat(line, cfg & CFG_REU ? " REU 128K" : " no REU  ");
    strcat(line, cfg & CFG_SWAP ? " Pad 1" : " Pad 2");
    strcat(line, cfg & CFG_C64KEY ? " Keys C64" : " Keys PC");
    text(0, OPT_ROW, line, COLS, 0);
}

/* The menu's last line: what Esc does, or a message */
static void draw_help(void)
{
    text(0, HELP_ROW, " Enter=insert/open  R=insert and run", COLS, 0);
    text(0, HELP_ROW + 1, " Take out: E=disk X=cartridge T=program", COLS, 0);
    text(0, HELP_ROW + 2, " V=PAL/NTSC S=SID U=REU J=ports K=keys", COLS, 0);
    text(0, HELP_ROW + 3, booting || fresh ? (const char *)" G,Esc=start the C64  F5=read card again"
                                           : (const char *)" G=restart Esc=back to C64 F5=read card", COLS, 0);
}

static void draw_row(BYTE row)
{
    WORD n = top + row;
    char line[16];
    BYTE l;

    if (n < count) {
        strcpy(line, entry_name(ORDER[n]));
        if ((ENTRIES[ORDER[n]].kind & KIND_MASK) < KIND_D64) {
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

    text(0, 0, " Commodore 64", COLS, 0x80);
    draw_state();
    strcpy(line, " /");
    strncat(line, path, COLS - 3);
    text(0, PATH_ROW, line, COLS, 0);
    for (r = 0; r < LIST_ROWS; ++r)
        draw_row(r);
    if (!count)
        text(3, LIST_ROW, "(nothing for the C64 here)", COLS, 0);
    draw_help();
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
    if (!(L_CTRL & STAT_CARD) || !mount()) {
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

/* Start the C64 with what is in */
static void go(void)
{
    start(prog_in ? DO_PROGRAM : DO_NOTHING);
}

/* Open or insert what is selected.  run = R was pressed: start it, too. */
static void choose(BYTE run)
{
    const struct entry *e = &ENTRIES[ORDER[sel]];
    const char *err;
    const char *name;
    BYTE k = e->kind & KIND_MASK;

    if (!count)
        return;
    if (k == KIND_PARENT) {
        path_leave();
        show_folder();
        return;
    }
    name = entry_name(ORDER[sel]);
    if (k == KIND_DIR) {
        if (path_enter(name))
            show_folder();
        return;
    }
    strcpy(file, path);
    if (file[0])
        strcat(file, "/");
    strcat(file, name);
    status("Loading...");
    if (k == KIND_D64) {
        err = insert_disk(file, name, e->kind);
        if (!err && run) {
            if (cart_reg >> 2 != CART_FASTLOAD)
                cart_out();
            prog_out();
            start(DO_DISK);
        }
    } else if (k == KIND_CRT) {
        err = insert_cart(file, name);
        prog_out();             /* (the cartridge has the C64 at its start) */
        if (!err && run)
            go();
    } else {
        err = 0;
        cart_out();
        strcpy(prog_path, file);
        strcpy(prog_name, name);
        prog_in = k;
        fresh = 1;
        if (run)
            go();
    }
    if (err)
        note = err;
    draw_page();
}

static void menu(void)
{
    BYTE k, c;

    show_folder();
    flush_keys();
    for (;;) {
        k = get_key();
        c = 0;
        switch (k) {
        case K_DOWN:  move_to(sel + 1); break;
        case K_UP:    move_to(sel ? sel - 1 : 0); break;
        case K_PGDN:  move_to(sel + LIST_ROWS); break;
        case K_PGUP:  move_to(sel >= LIST_ROWS ? sel - LIST_ROWS : 0); break;
        case K_HOME:  move_to(0); break;
        case K_END:   move_to(count ? count - 1 : 0); break;
        case K_BACK:
            if (path[0]) {
                path_leave();
                show_folder();
            }
            break;
        case K_EJECT:  eject(); draw_page(); break;
        case K_NOCART: cart_out(); draw_page(); break;
        case K_NOPRG:  prog_out(); draw_page(); break;
        case K_START:
        case K_RESET:  go(); break;
        case K_LAYOUT: c = CFG_C64KEY; break;
        case K_VIDEO:  c = CFG_PAL; break;
        case K_SID:    c = CFG_8580; break;
        case K_REU:
            if (cart_banks <= 8)
                c = CFG_REU;
            else
                status("The cartridge uses the REU's memory");
            break;
        case K_SWAP:   c = CFG_SWAP; break;
        case K_CARD:   rescan(); break;
        case K_ESC:
            if (booting || fresh)
                go();
            return;
        case K_ENTER:  choose(0); break;
        case K_RUN:    choose(1); break;
        }
        if (c) {
            cfg ^= c;
            L_CONFIG = cfg;
            draw_state();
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
    BYTE r;
    char line[COLS + 1];

    clear_screen();
    set_ctl(1);
    text(0, 0, " Commodore 64", COLS, 0x80);

    for (;;) {
        if (!(L_CTRL & STAT_CARD)) {
            text(1, 3, "Insert an SD card (FAT16 or FAT32)", COLS, 0);
            text(1, 4, "and press Enter.", COLS, 0);
            wait_key();
            continue;
        }
        if (!mount()) {
            text(1, 3, "Cannot read the SD card.", COLS, 0);
            text(1, 4, "Press Enter to try again.", COLS, 0);
            wait_key();
            continue;
        }
        text(1, 3, "Loading the ROMs...", COLS, 0);
        text(1, 4, "", COLS, 0);
        r = load_roms();
        if (!r)
            break;
        strcpy(line, "Not on the card, or a wrong size:");
        text(1, 3, line, COLS, 0);
        for (r = 0; r < 4; ++r) {
            const char *p = roms[r].names;
            BYTE l = 0;
            while (*p != ',')
                line[l++] = *p++;
            line[l] = 0;
            text(3, 5 + r, find_rom(&roms[r]) ? (const char *)"" : (const char *)line, COLS, 0);
        }
        text(1, 10, "The C64's and the 1541's ROMs go into", COLS, 0);
        text(1, 11, "the folder C64 (or the card's root).", COLS, 0);
        text(1, 12, "Then press Enter.", COLS, 0);
        wait_key();
        clear_screen();
        text(0, 0, " Commodore 64", COLS, 0x80);
    }

    strcpy(path, "C64");
    if (pf_opendir(&dir, path) != FR_OK)
        path[0] = 0;
    clear_screen();
    booting = 1;
    menu();
    start(DO_NOTHING);
}

void nmi_main(void)
{
    BYTE why = L_REASON;
    BYTE what;
    const char *err;

    booting = 0;
    cfg = L_CONFIG & 0x1F;          /* (F9 swaps the ports) */
    if (why & WHY_FLUSH)
        if (flush())
            note = "Could not write the changes back";
    if (why & WHY_WAKE) {
        what = pending;
        pending = DO_NOTHING;
        if (what == DO_PROGRAM) {
            err = load_program();
            if (err) {
                note = err;
                why |= WHY_MENU;
            }
        } else if (what == DO_DISK) {
            type_keys("L\xCF\"*\",8,1\r");
            pending = DO_RUN;
            L_WAKE = 60;
        } else if (what == DO_RUN)
            type_keys("RUN\r");
    }
    if (why & WHY_MENU) {
        clear_screen();
        set_ctl(1);
        if (pf_opendir(&dir, path) != FR_OK)
            path[0] = 0;
        menu();
        set_ctl(0);
        flush_keys();
    }
}
