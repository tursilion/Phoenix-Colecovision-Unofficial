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
 *  - the floppy disk in drive 1.
 * The other files in the source's folder are the NHACP storage (CP/M's
 * disk images, for example).
 *
 * The menu also puts floppy disk images (.DSK or .IMG files of 200K, 400K
 * or 800K) in the two drives (fdc.c), at any time.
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
#define KIND_DISK   4       /* a floppy disk image */
#define KIND_DISKRO 5       /* the same, read-only */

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

/* 0, 1 = cannot read it, 2 = too many pieces */
BYTE map_file(struct mapped *m, const char *p)
{
    m->next = 0;
    m->size = 0;
    if (pf_open(p) != FR_OK || fs.fsize == 0)
        return 1;
    cur = m;
    ext_over = 0;
    if (pf_extents(ext_cb))
        return 1;
    if (ext_over)
        return 2;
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
        if (!s)
            return 1;
        if (part == 512) {
            if (disk_write_sector(s, src))
                return 1;
        } else {
            if (disk_readp(wbuf, s, 0, 512) != RES_OK)
                return 1;
            memcpy(wbuf + o, src, part);
            if (disk_write_sector(s, wbuf))
                return 1;
        }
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
        fd_relocate();
    }
    return 1;
}

/* Returns a message, or 0 if the ROM is loaded (it is in the NABU folder
 * or in the root) */
static const char *load_rom(void)
{
    static struct mapped m;
    WORD n;
    BYTE i;
    if (map_file(&m, "NABU/NABU.ROM") && map_file(&m, "NABU.ROM"))
        return "NABU.ROM not found";
    n = (WORD)m.size;
    if (m.size != 4096 && m.size != 8192)
        return "NABU.ROM is not 4K or 8K";
    sram_target(SRAM_ROM);
    for (i = 0; i < (BYTE)(n >> 9); ++i)
        if (disk_readp(0, sector_of(&m, i), 0, 512) != RES_OK)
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
#define DRIVE_ROW   5
#define LIST_ROW    8
#define LIST_ROWS   18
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

static BYTE ext_kind(void)
{
    const char *name = fno.fname;
    const char *dot = strchr(name, '.');
    if (!dot)
        return 0;
    if ((!strcmp(dot, ".DSK") || !strcmp(dot, ".IMG")) && fd_size_ok(fno.fsize))
        return (fno.fattrib & AM_RDO) ? KIND_DISKRO : KIND_DISK;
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
    if (ka == KIND_DISKRO) ka = KIND_DISK;
    if (kb == KIND_DISKRO) kb = KIND_DISK;
    if (ka != kb)
        return ka < kb ? -1 : 1;
    if (ka == 1 && ea->kind != eb->kind)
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
        else if (!(k = ext_kind()))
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
 * on a program or a cycle makes it the source and starts the NABU; on a
 * disk image it puts the disk in the selected drive. */

static WORD top, sel;
static BYTE booting;

static BYTE target;         /* the drive for the next disk */

#define NACT         3
#define ACT_RESUME   0
#define ACT_RESET    1
#define ACT_BOOT     2

static void draw_source(void)
{
    char line[COLS + 1];
    const char *d;

    if (src_kind == SRC_NONE) {
        text(0, SRC_ROW, " Source: (none: pick a program, a", COLS, 0);
        text(0, SRC_ROW + 1, "         cycle or a disk)", COLS, 0);
        return;
    }
    strcpy(line, src_kind == SRC_CYCLE ? " Cycle:   " : " Program: ");
    if (src_kind == SRC_DISK)
        strcat(line, "(the disk in drive 1)");
    else if (src_kind == SRC_PROGRAM)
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

static void draw_drives(void)
{
    char line[COLS + 1];
    const char *p;
    BYTE d;

    for (d = 0; d < 2; ++d) {
        strcpy(line, target == d ? ">Drive 1: " : " Drive 1: ");
        line[7] = '1' + d;
        if (fd_path[d][0]) {
            p = strrchr(fd_path[d], '/');
            strcat(line, p ? p + 1 : (const char *)fd_path[d]);
            if (fd_rdo[d])
                strcat(line, "  (read only)");
        } else
            strcat(line, "(empty)");
        text(0, DRIVE_ROW + d, line, COLS, 0);
    }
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
             : n == ACT_RESET ? "[Reset the NABU]" : "[Boot the disk in drive 1]");
    } else if (n < total) {
        e = &ENTRIES[ORDER[n - NACT]];
        strcpy(line, entry_name(ORDER[n - NACT]));
        l = strlen(line);
        if (e->kind <= KIND_DIR) {
            line[l] = '/';
            line[l + 1] = 0;
        } else if (e->kind == KIND_CYCLE)
            strcat(line, "  (this folder's cycle)");
        else if (e->kind >= KIND_DISK)
            strcat(line, "  (disk)");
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
    draw_drives();
    for (r = 0; r < LIST_ROWS; ++r)
        draw_row(r);
    text(0, HELP_ROW, " Enter=run/insert  1-2=drive  0=eject", COLS, 0);
    text(0, HELP_ROW + 1, booting ? (const char *)" B=boot disk R=reset F5=card Esc=start"
                                  : (const char *)" B=boot disk R=reset F5=card Esc=resume", COLS, 0);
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
    fd_relocate();
    if (pf_opendir(&dir, path) != FR_OK)
        path[0] = 0;
    show_folder();
}

/* What the menu does on leaving */
#define GO_BACK  0
#define GO_RESET 1

/* The disk in drive 1 becomes the source; 0 if there is none */
static BYTE boot_disk(void)
{
    char *p;
    if (!fd_path[0][0]) {
        status("No disk in drive 1");
        return 0;
    }
    strncpy(src_dir, fd_path[0], sizeof(src_dir) - 1);
    p = strrchr(src_dir, '/');
    if (!p)
        p = src_dir;
    *p = 0;
    src_kind = SRC_DISK;
    adapter_reset();
    return 1;
}

/* Put the selected list entry's disk in drive d; 1 if it worked */
static BYTE insert(BYTE d)
{
    const char *err;
    BYTE n = ORDER[sel - NACT];
    BYTE l = strlen(path);

    strcpy(file, path);
    if (l)
        file[l++] = '/';
    strcpy(file + l, entry_name(n));
    err = fd_insert(d, file, ENTRIES[n].kind == KIND_DISKRO);
    draw_drives();
    status(err ? err : (const char *)"");
    return err == 0;
}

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
        case '1':
        case '2':
            target = k - '1';
            draw_drives();
            break;
        case K_TAB:
            target ^= 1;
            draw_drives();
            break;
        case '0':
        case K_DEL:
            fd_eject(target);
            draw_drives();
            break;
        case 'B':
            /* the selected disk, or the one that is in drive 1 */
            if (sel >= NACT && ENTRIES[ORDER[sel - NACT]].kind >= KIND_DISK
                && !insert(0))
                break;
            if (boot_disk())
                return GO_RESET;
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
                if (sel == ACT_BOOT && !boot_disk())
                    break;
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
            if (e->kind >= KIND_DISK) {
                insert(target);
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
    fdc_poll();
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
            text(1, 3, "Insert an SD card", COLS, 0);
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

    fdc_reset();                /* the drives' lines */
    booting = 1;
    run_menu();
    booting = 0;

    for (;;) {
        adapter_run();
        run_menu();
    }
}
