/* Phoenix NABU: the net CPU's program.
 *
 * Power-on: mounts the SD card, loads the NABU's ROM (NABU.ROM, 4K or 8K,
 * in the NABU folder or the root), shows the menu, and starts the NABU.
 * Then it is the NABU's network adapter (adapter.c) and its keyboard
 * (keys.c).  F12 (or SNES Select) holds the NABU and opens the menu again.
 *
 * What the adapter serves (the source) is chosen in the menu:
 *  - a program, a .NAB file (the .nabu files of homebrew; their 8.3 name
 *    ends in .NAB): the NABU loads it as image 1;
 *  - a cycle of the original NABU network, a folder of 000001.PAK,
 *    000002.PAK, ...: the menu shows its 000001.PAK.
 * The other files in the source's folder are the NHACP storage (CP/M's
 * disk images, for example).
 */

#include <string.h>
#include "pff/pff.h"
#include "pff/diskio.h"
#include "nabu.h"

void sram_target(DWORD a);
void disk_forget(void);
BYTE disk_write_sector(DWORD sector, const BYTE *src);

/* ------------------------------------------------------------------------ */
/* Directory listing, at $4000 */

#define MAX_ENTRIES 256

struct entry {
    char name[12];          /* 8.3 name, not terminated if 12 characters */
    BYTE kind;              /* KIND_* */
};

#define KIND_PARENT 0       /* ".." */
#define KIND_DIR    1
#define KIND_PROG   2       /* .NAB */
#define KIND_CYCLE  3       /* 000001.PAK */

#define ENTRIES ((struct entry *)0x4000)    /* 256 x 13 = $0D00 bytes */
#define ORDER   ((BYTE *)0x4D00)            /* sorted entry numbers */

static WORD count;

static FATFS fs;
static DIR dir;
static FILINFO fno;
static char path[80];       /* current folder, "" is the root */
static char file[96];
static BYTE wbuf[512];
static const char *note;    /* message for the next menu */

BYTE src_kind;
char src_dir[80];
char src_file[13];

/* ------------------------------------------------------------------------ */
/* Files on the card, by their sectors */

static struct mapped *cur;  /* extents callback */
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

/* The card sector of 512-byte sector s of the file, 0 if none */
static DWORD sector_of(struct mapped *m, WORD s)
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

BYTE map_file(struct mapped *m, const char *p)
{
    m->next = 0;
    m->size = 0;
    if (pf_open(p) != FR_OK || fs.fsize == 0)
        return 1;
    cur = m;
    ext_over = 0;
    if (pf_extents(ext_cb) || ext_over)
        return 1;
    m->size = fs.fsize;
    m->rdo = 0;
    return 0;
}

/* n bytes from off, within one sector */
BYTE mapped_read(struct mapped *m, DWORD off, BYTE *dst, WORD n)
{
    DWORD s = sector_of(m, (WORD)(off >> 9));
    if (!s)
        return 1;
    return disk_readp(dst, s, (WORD)off & 511, n) != RES_OK;
}

BYTE mapped_write(struct mapped *m, DWORD off, const BYTE *src, WORD n)
{
    WORD part, o;
    DWORD s;
    while (n) {
        o = (WORD)off & 511;
        part = 512 - o;
        if (part > n)
            part = n;
        s = sector_of(m, (WORD)(off >> 9));
        if (!s || disk_readp(wbuf, s, 0, 512) != RES_OK)
            return 1;
        memcpy(wbuf + o, src, part);
        if (disk_write_sector(s, wbuf))
            return 1;
        off += part;
        src += part;
        n -= part;
    }
    return 0;
}

/* After the card was out: mount it again; the adapter forgets its files */
BYTE card_ok(void)
{
    if (AD_CTRL & STAT_CARD_OUT) {
        if (!(AD_CTRL & STAT_CARD) || !mount())
            return 0;
        adapter_reset();
    }
    return 1;
}

/* Read the open file into the SRAM */
static BYTE read_to_sram(DWORD a, DWORD n)
{
    UINT br;
    sram_target(a);
    return pf_read(0, (UINT)n, &br) != FR_OK || br != (UINT)n;
}

/* Find a file in NABU, then in the root */
static BYTE find_file(const char *name)
{
    strcpy(file, "NABU/");
    strcat(file, name);
    if (pf_open(file) == FR_OK)
        return 1;
    strcpy(file, name);
    return pf_open(file) == FR_OK;
}

/* Returns a message, or 0 if the ROM is loaded */
static const char *load_rom(void)
{
    WORD n;
    if (!find_file("NABU.ROM"))
        return "NABU.ROM not found";
    n = (WORD)fs.fsize;
    if (fs.fsize != 4096 && fs.fsize != 8192)
        return "NABU.ROM is not 4K or 8K";
    if (read_to_sram(SRAM_ROM, n))
        return "Cannot read NABU.ROM";
    AD_ROM8K = n == 8192;
    return 0;
}

/* ------------------------------------------------------------------------ */
/* Screen (40 x 30) */

#define COLS        40
#define TITLE_ROW   0
#define PATH_ROW    1
#define SRC_ROW     3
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
    if (b & PAD_FIRE2) return K_BS;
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
    if (!strcmp(dot, ".NAB"))
        return KIND_PROG;
    if (!strcmp(name, "000001.PAK"))
        return KIND_CYCLE;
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
    BYTE ka = ea->kind, kb = eb->kind;
    int r;
    if (ka == KIND_CYCLE) ka = 1;           /* a cycle first, with the folders */
    if (kb == KIND_CYCLE) kb = 1;
    if (ka != kb)
        return ka < kb ? -1 : 1;
    if (ea->kind != eb->kind)
        return ea->kind == KIND_CYCLE ? -1 : 1;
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
        else if (!(k = ext_kind(fno.fname)))
            continue;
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
/* Menu
 *
 * The list starts with what to do (resume, reset), then the folder.  Enter
 * on a program or a cycle makes it the source and starts the NABU. */

static WORD top, sel;
static BYTE booting;

#define NACT         2
#define ACT_RESUME   0
#define ACT_RESET    1

static void draw_source(void)
{
    char line[COLS + 1];
    const char *d;

    if (src_kind == SRC_NONE) {
        text(0, SRC_ROW, " Source: (none: pick a program or", COLS, 0);
        text(0, SRC_ROW + 1, "         a cycle)", COLS, 0);
        return;
    }
    strcpy(line, src_kind == SRC_PROGRAM ? " Program: " : " Cycle:   ");
    if (src_kind == SRC_PROGRAM)
        strcat(line, src_file);
    else {
        d = strrchr(src_dir, '/');
        if (d)
            ++d;
        else
            d = src_dir[0] ? (const char *)src_dir : (const char *)"/";
        strncat(line, d, COLS - 11);
    }
    text(0, SRC_ROW, line, COLS, 0);
    strcpy(line, " Folder:  /");
    strncat(line, src_dir, COLS - 12);
    text(0, SRC_ROW + 1, line, COLS, 0);
}

static void draw_row(BYTE row)
{
    WORD n = top + row;
    WORD total = NACT + count;
    const struct entry *e;
    char line[COLS];
    BYTE l;

    if (n < NACT) {
        strcpy(line, n == ACT_RESUME ? (booting ? "[Start the NABU]" : "[Resume]")
                                     : "[Reset the NABU]");
    } else if (n < total) {
        e = &ENTRIES[ORDER[n - NACT]];
        strcpy(line, entry_name(ORDER[n - NACT]));
        l = strlen(line);
        if (e->kind <= KIND_DIR) {
            line[l] = '/';
            line[l + 1] = 0;
        } else if (e->kind == KIND_CYCLE)
            strcat(line, "  (this folder's cycle)");
    } else
        line[0] = 0;
    text(1, LIST_ROW + row, n == sel && n < total ? (const char *)">" : (const char *)" ", 2, 0);
    text(3, LIST_ROW + row, line, COLS, 0);
}

static void draw_page(void)
{
    BYTE r;
    char line[COLS + 1];

    text(0, TITLE_ROW, " NABU PC", COLS, 0x80);
    strcpy(line, " /");
    strncat(line, path, COLS - 3);
    text(0, PATH_ROW, line, COLS, 0);
    draw_source();
    for (r = 0; r < LIST_ROWS; ++r)
        draw_row(r);
    text(0, HELP_ROW, " Enter=run it  Backspace=up  F5=card", COLS, 0);
    text(0, HELP_ROW + 1, booting ? (const char *)" R=reset  Esc=start the NABU"
                                  : (const char *)" R=reset  Esc=resume", COLS, 0);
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
    WORD total = NACT + count;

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

static void rescan(void)
{
    status("Reading the card...");
    if (!(AD_CTRL & STAT_CARD) || !mount()) {
        count = 0;
        note = "No SD card";
        top = sel = 0;
        draw_page();
        return;
    }
    adapter_reset();
    if (pf_opendir(&dir, path) != FR_OK)
        path[0] = 0;
    show_folder();
}

/* What the menu does on leaving */
#define GO_BACK  0
#define GO_RESET 1

static BYTE menu(void)
{
    const struct entry *e;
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
        case K_END:   move_to(NACT + count - 1); break;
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
        case 'R':
        case K_CAD:
            return GO_RESET;
        case K_ESC:
        case K_F12:
            return booting ? GO_RESET : GO_BACK;
        case K_ENTER:
            if (sel < NACT) {
                if (sel == ACT_RESUME && !booting)
                    return GO_BACK;
                return GO_RESET;
            }
            e = &ENTRIES[ORDER[sel - NACT]];
            if (e->kind == KIND_PARENT) {
                path_leave();
                show_folder();
                break;
            }
            if (e->kind == KIND_DIR) {
                if (path_enter(entry_name(ORDER[sel - NACT])))
                    show_folder();
                break;
            }
            strcpy(src_dir, path);
            strcpy(src_file, entry_name(ORDER[sel - NACT]));
            src_kind = e->kind == KIND_PROG ? SRC_PROGRAM : SRC_CYCLE;
            adapter_reset();
            return GO_RESET;
        default:
            break;
        }
    }
}

/* ------------------------------------------------------------------------ */

static BYTE pad_d;

static void reset_nabu(void)
{
    AD_RESET = 0;
}

BYTE idle(void)
{
    BYTE pad;
    key_poll();
    if (key_hot == K_F12) {
        key_hot = 0;
        return 1;
    }
    if (key_hot == K_CAD) {
        key_hot = 0;
        reset_nabu();
    }
    pad = AD_PAD & PAD_MENU;
    if (pad && !pad_d) {
        pad_d = pad;
        return 1;
    }
    pad_d = pad;
    return 0;
}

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
    go = menu();
    clear_screen();
    if (go == GO_RESET)
        reset_nabu();
    flush_keys();
    pad_d = AD_PAD & PAD_MENU;
    key_mode = 0;
    AD_SHOW = 0;
}

void main(void)
{
    const char *err;

    clear_screen();
    AD_SHOW = SHOW_OSD | SHOW_HOLD;
    text(0, TITLE_ROW, " NABU PC", COLS, 0x80);

    for (;;) {
        if (!(AD_CTRL & STAT_CARD)) {
            text(1, 3, "Insert an SD card (FAT32)", COLS, 0);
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
        text(1, 3, "Loading the ROM...", COLS, 0);
        text(1, 4, "", COLS, 0);
        err = load_rom();
        if (!err)
            break;
        text(1, 3, err, COLS, 0);
        text(1, 4, "Put the NABU's ROM (4K or 8K) in the", COLS, 0);
        text(1, 5, "NABU folder or the root of the card,", COLS, 0);
        text(1, 6, "named NABU.ROM; press a key.", COLS, 0);
        wait_key();
        text(1, 5, "", COLS, 0);
        text(1, 6, "", COLS, 0);
    }

    strcpy(path, "NABU");
    if (pf_opendir(&dir, path) != FR_OK)
        path[0] = 0;

    booting = 1;
    run_menu();
    booting = 0;

    for (;;) {
        adapter_run();
        run_menu();
    }
}
