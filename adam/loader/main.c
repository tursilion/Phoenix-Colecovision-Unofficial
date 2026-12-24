/* Phoenix ADAM: the net CPU's program.
 *
 * Power-on: mounts the SD card, loads the ADAM's ROMs (WRITER.ROM,
 * EOS.ROM, COLECO.ROM; in the ADAM folder or the root), shows the media
 * menu, and starts the ADAM.  Then it is the ADAM's AdamNet master
 * (net.c): keyboard, disk drives 1-2, data pack drives 1-2, printer.  F12
 * (or SNES Select) holds the ADAM and opens the menu again.
 *
 * Media: .DSK disk images (160K, or bigger for the larger drives) and .DDP
 * data pack images (256K) stay on the card; each block is read from, and
 * written to, the image file when the ADAM asks for it.  The file may be
 * in pieces on the card: its pieces (extents) are found when it goes in.
 * Cartridges (.COL, .ROM, .BIN, up to 32K) are loaded into the SRAM.
 */

#include <string.h>
#include "pff/pff.h"
#include "pff/diskio.h"
#include "adam.h"

void sram_target(DWORD a);
void disk_forget(void);
BYTE disk_write_sector(DWORD sector, const BYTE *src);
void net_window_moved(void);

/* ------------------------------------------------------------------------ */
/* Directory listing, at $4000 */

#define MAX_ENTRIES 256

struct entry {
    char name[12];          /* 8.3 name, not terminated if 12 characters */
    BYTE kind;              /* KIND_*, plus KIND_RDO */
};

#define KIND_PARENT 0       /* ".." */
#define KIND_DIR    1
#define KIND_DISK   2       /* .DSK */
#define KIND_TAPE   3       /* .DDP */
#define KIND_CART   4       /* .COL .ROM .BIN */
#define KIND_MASK   0x0F
#define KIND_RDO    0x80    /* read-only file */

#define ENTRIES ((struct entry *)0x4000)    /* 256 x 13 = $0D00 bytes */
#define ORDER   ((BYTE *)0x4D00)            /* sorted entry numbers */

static WORD count;

/* ------------------------------------------------------------------------ */
/* Media */

#define MAX_EXT 24

struct extent {
    DWORD sector;
    WORD n;                 /* sectors */
};

struct medium {
    BYTE present;
    BYTE rdo;               /* read-only file */
    BYTE next;              /* extents */
    WORD blocks;            /* 1K blocks */
    struct extent ext[MAX_EXT];
    char path[80];
    char name[13];
};

static struct medium med[NDEV];
static BYTE cart_in;
static char cart_name[13];
static BYTE target;         /* 0-3 a drive, 4 the cartridge */
static const char *note;    /* message for the next menu */

static FATFS fs;
static DIR dir;
static FILINFO fno;
static char path[80];       /* current folder, "" is the root */
static char file[96];
static BYTE wbuf[512];

static struct medium *cur;  /* extents callback */
static BYTE ext_over;

static void ext_cb(DWORD sect, DWORD n)
{
    if (cur->next >= MAX_EXT) {
        ext_over = 1;
        return;
    }
    cur->ext[cur->next].sector = sect;
    cur->ext[cur->next].n = (WORD)n;
    ++cur->next;
}

/* The card sector of 512-byte sector s of medium d, 0 if none */
static DWORD sector_of(struct medium *m, WORD s)
{
    BYTE i;
    for (i = 0; i < m->next; ++i) {
        if (s < m->ext[i].n)
            return m->ext[i].sector + s;
        s -= m->ext[i].n;
    }
    return 0;
}

static BYTE mount(void)
{
    BYTE n;
    disk_forget();
    AD_CARD_CLR = 0;
    for (n = 0; n < 3; ++n)
        if (pf_mount(&fs) == FR_OK)
            return 1;
    return 0;
}

/* Open file p and find its pieces.  0 if it worked. */
static BYTE map_file(struct medium *m, const char *p)
{
    m->next = 0;
    if (pf_open(p) != FR_OK || fs.fsize < 1024)
        return 1;
    cur = m;
    ext_over = 0;
    if (pf_extents(ext_cb) || ext_over)
        return 1;
    m->blocks = (WORD)(fs.fsize >> 10);
    return 0;
}

/* After a card change: find the media's files again */
static void relocate(void)
{
    BYTE d;
    for (d = 0; d < NDEV; ++d)
        if (med[d].present && map_file(&med[d], med[d].path)) {
            med[d].present = 0;
            note = "A drive's file is gone: ejected";
        }
}

static BYTE card_ok(void)
{
    if (AD_CTRL & STAT_CARD_OUT) {
        if (!(AD_CTRL & STAT_CARD) || !mount())
            return 0;
        relocate();
    }
    return 1;
}

BYTE media_present(BYTE d)
{
    return med[d].present;
}

WORD media_blocks(BYTE d)
{
    return med[d].blocks;
}

/* Disk images keep each 4K track's 512-byte sectors in the drive's
 * interleave order (as ColEm and the MiSTer core read them) */
static const BYTE interleave[8] = { 0, 5, 2, 7, 4, 1, 6, 3 };

static WORD file_sector(BYTE d, DWORD block, BYTE half)
{
    WORD s = (WORD)block * 2 + half;
    BYTE lo = (BYTE)s;
    /* (cc65 -Oirs masked the wrong register with "(s & ~7) | ..." here) */
    if (d <= DEV_DISK2) {
        s &= 0xFFF8u;
        s |= interleave[lo & 7];
    }
    return s;
}

BYTE media_read(BYTE d, DWORD block, WORD addr)
{
    BYTE h;
    DWORD s;
    if (!card_ok() || !med[d].present)
        return 1;
    for (h = 0; h < 2; ++h) {
        s = sector_of(&med[d], file_sector(d, block, h));
        if (!s)
            return 1;
        sram_target(SRAM_RAM + (WORD)(addr + h * 512));
        if (disk_readp(0, s, 0, 512) != RES_OK)
            return 1;
    }
    return 0;
}

BYTE media_write(BYTE d, DWORD block, WORD addr)
{
    BYTE h;
    WORD a, i;
    DWORD s;
    if (!card_ok() || !med[d].present)
        return 1;
    if (med[d].rdo)
        return 0;                       /* read-only: the write is lost */
    for (h = 0; h < 2; ++h) {
        s = sector_of(&med[d], file_sector(d, block, h));
        if (!s)
            return 1;
        a = addr + h * 512;
        /* the 512 bytes may cross an 8K bank */
        i = 0x2000 - (a & 0x1FFF);
        if (i > 512)
            i = 512;
        AD_BANK = (BYTE)(a >> 13);
        memcpy(wbuf, WINDOW + (a & 0x1FFF), i);
        if (i < 512) {
            AD_BANK = (BYTE)((WORD)(a + i) >> 13);
            memcpy(wbuf + i, WINDOW, 512 - i);
        }
        if (disk_write_sector(s, wbuf))
            return 1;
    }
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

/* Fill n bytes of SRAM from a (8K aligned) with v */
static void sram_fill(DWORD a, WORD n, BYTE v)
{
    while (n) {
        AD_BANK = (BYTE)(a >> 13);
        memset(WINDOW, v, 0x2000);
        a += 0x2000;
        n -= 0x2000;
    }
    net_window_moved();
}

/* Find a file in ADAM, then in the root */
static BYTE find_file(const char *name)
{
    strcpy(file, "ADAM/");
    strcat(file, name);
    if (pf_open(file) == FR_OK)
        return 1;
    strcpy(file, name);
    return pf_open(file) == FR_OK;
}

/* Returns a message, or 0 if the ROMs are loaded */
static const char *load_roms(void)
{
    if (!find_file("WRITER.ROM"))
        return "WRITER.ROM not found";
    if (fs.fsize != 32768)
        return "WRITER.ROM is not 32K";
    if (read_to_sram(SRAM_WRITER, 32768))
        return "Cannot read WRITER.ROM";
    if (!find_file("EOS.ROM"))
        return "EOS.ROM not found";
    if (fs.fsize != 8192)
        return "EOS.ROM is not 8K";
    if (read_to_sram(SRAM_EOS, 8192))
        return "Cannot read EOS.ROM";
    if (!find_file("COLECO.ROM"))
        return "COLECO.ROM not found";
    if (fs.fsize != 8192)
        return "COLECO.ROM is not 8K";
    if (read_to_sram(SRAM_OS7, 8192))
        return "Cannot read COLECO.ROM";
    return 0;
}

static void eject(BYTE t)
{
    if (t < NDEV)
        med[t].present = 0;
    else if (cart_in) {
        cart_in = 0;
        sram_fill(SRAM_CART, 0x8000, 0xFF);
    }
}

/* Put file p into target t.  Returns a message, or 0. */
static const char *insert(BYTE t, const char *p, const char *name, BYTE k)
{
    struct medium *m;

    if (t == 4) {
        cart_in = 0;
        if (pf_open(p) != FR_OK)
            return "Cannot read the file";
        if (fs.fsize > 0x8000 || fs.fsize == 0)
            return "Not a cartridge (up to 32K)";
        sram_fill(SRAM_CART, 0x8000, 0xFF);
        if (pf_open(p) != FR_OK || read_to_sram(SRAM_CART, fs.fsize))
            return "Read error";
        cart_in = 1;
        strcpy(cart_name, name);
        return 0;
    }

    m = &med[t];
    m->present = 0;
    if (map_file(m, p))
        return "Cannot read the file";
    m->rdo = (k & KIND_RDO) != 0;
    strcpy(m->path, p);
    strcpy(m->name, name);
    m->present = 1;
    return 0;
}

/* ------------------------------------------------------------------------ */
/* Screen (40 x 30) */

#define COLS        40
#define TITLE_ROW   0
#define PATH_ROW    1
#define DRIVE_ROW   3
#define LIST_ROW    9
#define LIST_ROWS   17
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
/* Input for the menu: keys and the pad (with auto-repeat) */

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
        k = key_menu();
        if (k)
            return k;
        if (key_hot == K_CAD) {
            key_hot = 0;
            return K_CAD;
        }
        now = AD_PAD;
        pressed = now & ~pad_last;
        pad_last = now;
        if (pressed) {
            pad_frame = AD_FRAME;
            pad_wait = 20;
            return pad_key(pressed);
        }
        if (now & (PAD_UP | PAD_DOWN | PAD_LEFT | PAD_RIGHT)) {
            if ((BYTE)(AD_FRAME - pad_frame) >= pad_wait) {
                pad_frame = AD_FRAME;
                pad_wait = 4;
                return pad_key(now & (PAD_UP | PAD_DOWN | PAD_LEFT | PAD_RIGHT));
            }
        }
    }
}

static void flush_keys(void)
{
    key_flush();
    key_hot = 0;
    pad_last = AD_PAD;
}

/* ------------------------------------------------------------------------ */
/* Directory */

static BYTE ext_kind(const char *name)
{
    const char *dot = strchr(name, '.');
    if (!dot)
        return 0;
    if (!strcmp(dot, ".DSK"))
        return KIND_DISK;
    if (!strcmp(dot, ".DDP"))
        return KIND_TAPE;
    if (!strcmp(dot, ".COL") || !strcmp(dot, ".ROM") || !strcmp(dot, ".BIN"))
        return KIND_CART;
    return 0;
}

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
    if (ka > KIND_DISK) ka = KIND_DISK;     /* all files together */
    if (kb > KIND_DISK) kb = KIND_DISK;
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
        else if (!(k = ext_kind(fno.fname)) || !strcmp(fno.fname, "WRITER.ROM") ||
                 !strcmp(fno.fname, "EOS.ROM") || !strcmp(fno.fname, "COLECO.ROM"))
            continue;           /* (not the ADAM's own ROMs) */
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
/* The cartridge port */

static BYTE slot_cart;      /* a cartridge is in the port */

static BYTE cart_byte(WORD a)
{
    AD_CART_A0 = (BYTE)a;
    AD_CART_A1 = (BYTE)(a >> 8);
    __asm__("nop");
    __asm__("nop");
    __asm__("nop");
    __asm__("nop");
    return AD_CART_D;
}

/* Look for a cartridge in the port (the ADAM must be held): a ColecoVision
 * cartridge starts with AA 55 or 55 AA */
static void probe_slot(void)
{
    BYTE a = cart_byte(0), b = cart_byte(1);
    slot_cart = (a == 0xAA && b == 0x55) || (a == 0x55 && b == 0xAA);
}

/* The ADAM's cartridge: a file loaded from the card, else the port's */
static void set_cart(void)
{
    AD_CART_PORT = !cart_in && slot_cart;
}

/* ------------------------------------------------------------------------ */
/* Menu
 *
 * The list starts with what to do next (resume, computer reset, cartridge
 * reset when there is a cartridge), then the folder.  Enter on a file puts
 * it in its drive and stays in the menu. */

static WORD top, sel;
static BYTE booting;
static BYTE nact;           /* action rows before the folder's entries */

#define ACT_RESUME   0
#define ACT_COMPUTER 1
#define ACT_CART     2

static const char *const tname[5] = {
    " Disk 1: ", " Disk 2: ", " Tape 1: ", " Tape 2: ", " Cart:   "
};

static void count_actions(void)
{
    nact = (cart_in || slot_cart) ? 3 : 2;
}

static void draw_drives(void)
{
    BYTE d;
    char line[COLS + 1];

    for (d = 0; d < 5; ++d) {
        strcpy(line, tname[d]);
        if (target == d)
            line[0] = '>';
        if (d < NDEV ? med[d].present : cart_in) {
            strcat(line, d < NDEV ? med[d].name : cart_name);
            if (d < NDEV && med[d].rdo)
                strcat(line, "  (read only)");
        } else if (d == 4 && slot_cart)
            strcat(line, "(the cartridge port)");
        else
            strcat(line, "(empty)");
        text(0, DRIVE_ROW + d, line, COLS, 0);
    }
}

static void draw_row(BYTE row)
{
    WORD n = top + row;
    WORD total = nact + count;
    char line[24];
    BYTE l;

    if (n < nact) {
        strcpy(line, n == ACT_RESUME ? (booting ? "[Start the ADAM]" : "[Resume]")
                   : n == ACT_COMPUTER ? "[Computer reset]" : "[Cartridge reset]");
    } else if (n < total) {
        strcpy(line, entry_name(ORDER[n - nact]));
        if ((ENTRIES[ORDER[n - nact]].kind & KIND_MASK) < KIND_DISK) {
            l = strlen(line);
            line[l] = '/';
            line[l + 1] = 0;
        }
    } else
        line[0] = 0;
    text(1, LIST_ROW + row, n == sel && n < total ? (const char *)">" : (const char *)" ", 2, 0);
    text(3, LIST_ROW + row, line, COLS, 0);
}

static void draw_page(void)
{
    BYTE r;
    char line[COLS + 1];

    text(0, TITLE_ROW, " Coleco ADAM  -  media", COLS, 0x80);
    strcpy(line, " /");
    strncat(line, path, COLS - 3);
    text(0, PATH_ROW, line, COLS, 0);
    draw_drives();
    for (r = 0; r < LIST_ROWS; ++r)
        draw_row(r);
    text(0, HELP_ROW, " Enter=insert 1-5=drive 0=eject R=boot", COLS, 0);
    text(0, HELP_ROW + 1, booting ? (const char *)" C/G=reset F5=card  Esc=start the ADAM"
                                  : (const char *)" C/G=reset F5=card  Esc=resume", COLS, 0);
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
    count_actions();
    draw_page();
}

static void move_to(WORD n)
{
    WORD new_top;
    BYTE old;
    WORD total = nact + count;

    if (n >= total)
        n = total - 1;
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

/* The drives or the actions changed: show them (the list moves if an
 * action row came or went) */
static void drives_changed(void)
{
    BYTE old = nact;
    count_actions();
    if (nact != old) {
        if (sel >= old)
            sel = sel - old + nact;
        if (sel >= nact + count)
            sel = nact + count - 1;
        top = sel - sel % LIST_ROWS;
        draw_page();
    } else
        draw_drives();
}

static void rescan(void)
{
    status("Reading the card...");
    if (!(AD_CTRL & STAT_CARD) || !mount()) {
        count = 0;
        note = "No SD card";
        count_actions();
        top = sel = 0;
        draw_page();
        return;
    }
    relocate();
    if (pf_opendir(&dir, path) != FR_OK)
        path[0] = 0;
    show_folder();
}

/* What the menu does on leaving */
#define GO_BACK     0
#define GO_COMPUTER RESET_COMPUTER
#define GO_CART     RESET_CARTRIDGE

static const char *const inserted[5] = {
    "In disk drive 1", "In disk drive 2", "In data pack drive 1",
    "In data pack drive 2", "Cartridge loaded: Cartridge reset starts it"
};

static BYTE menu(void)
{
    const struct entry *e;
    const char *err;
    BYTE k, kind, t;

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
        case K_END:   move_to(nact + count - 1); break;
        case '1': case '2': case '3': case '4': case '5':
            target = k - '1';
            draw_drives();
            break;
        case K_TAB:
            target = target == 4 ? 0 : target + 1;
            draw_drives();
            break;
        case '0':
        case K_DEL:
            eject(target);
            drives_changed();
            break;
        case K_BS:
        case K_LEFT:
            if (path[0]) {
                path_leave();
                show_folder();
            }
            break;
        case K_F5:
            rescan();
            break;
        case 'C':
        case K_CAD:
            return GO_COMPUTER;
        case 'G':
            return (cart_in || slot_cart) ? GO_CART : GO_COMPUTER;
        case K_ESC:
        case K_F12:
            return booting ? GO_COMPUTER : GO_BACK;
        case K_ENTER:
        case 'R':
            if (sel < nact) {
                if (k == 'R')
                    break;
                if (sel == ACT_RESUME)
                    return booting ? GO_COMPUTER : GO_BACK;
                return sel == ACT_COMPUTER ? GO_COMPUTER : GO_CART;
            }
            e = &ENTRIES[ORDER[sel - nact]];
            if (e->kind == KIND_PARENT) {
                path_leave();
                show_folder();
                break;
            }
            kind = e->kind & KIND_MASK;
            if (kind == KIND_DIR) {
                if (path_enter(entry_name(ORDER[sel - nact])))
                    show_folder();
                break;
            }
            /* the selected drive if it is the file's kind, else the first */
            if (kind == KIND_DISK)
                t = target == DEV_DISK2 ? DEV_DISK2 : DEV_DISK1;
            else if (kind == KIND_TAPE)
                t = target == DEV_TAPE2 ? DEV_TAPE2 : DEV_TAPE1;
            else
                t = 4;
            strcpy(file, path);
            if (file[0])
                strcat(file, "/");
            strcat(file, entry_name(ORDER[sel - nact]));
            status("Loading...");
            err = insert(t, file, entry_name(ORDER[sel - nact]), e->kind);
            target = t;
            if (err) {
                note = err;
                drives_changed();
                status(note);
                note = 0;
                break;
            }
            if (k == 'R')
                return t == 4 ? GO_CART : GO_COMPUTER;
            drives_changed();
            status(inserted[t]);
            break;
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

static void run_menu(void)
{
    BYTE go;

    key_mode = 1;
    clear_screen();
    AD_SHOW = SHOW_OSD | SHOW_HOLD;
    if (pf_opendir(&dir, path) != FR_OK)
        path[0] = 0;
    probe_slot();
    go = menu();
    set_cart();
    net_window_moved();
    clear_screen();
    if (go != GO_BACK) {
        AD_RESET = go;
        AD_EVENTS = EV_NETRESET;
        net_reset();
    }
    flush_keys();
    key_mode = 0;
    AD_SHOW = 0;
}

void main(void)
{
    const char *err;
    BYTE pad, pad_d = 0;

    clear_screen();
    AD_SHOW = SHOW_OSD | SHOW_HOLD;
    text(0, TITLE_ROW, " Coleco ADAM", COLS, 0x80);
    sram_fill(SRAM_CART, 0x8000, 0xFF);

    for (;;) {
        if (!(AD_CTRL & STAT_CARD)) {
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
        text(1, 4, "Put WRITER.ROM (32K), EOS.ROM (8K)", COLS, 0);
        text(1, 5, "and COLECO.ROM (8K) in the ADAM folder", COLS, 0);
        text(1, 6, "or the root of the card; press a key.", COLS, 0);
        wait_key();
        text(1, 5, "", COLS, 0);
        text(1, 6, "", COLS, 0);
    }

    strcpy(path, "ADAM");
    if (pf_opendir(&dir, path) != FR_OK)
        path[0] = 0;

    booting = 1;
    run_menu();
    booting = 0;

    for (;;) {
        key_poll();
        if (key_hot == K_F12) {
            key_hot = 0;
            run_menu();
        } else if (key_hot == K_CAD) {
            key_hot = 0;
            AD_RESET = RESET_COMPUTER;
        }
        pad = AD_PAD & PAD_MENU;
        if (pad && !pad_d)
            run_menu();
        pad_d = pad;
        if (AD_EVENTS & EV_NETRESET) {
            AD_EVENTS = EV_NETRESET;
            net_reset();
        }
        net_poll();
    }
}
