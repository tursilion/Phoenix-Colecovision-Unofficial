/* Phoenix MSX: the loader and the menu, run by the MSX's own Z80 in the
 * core's overlay (see ../rtl/msx_phoenix.v and crt0.s).
 *
 * main(): power-on.  Mounts the SD card, loads the BIOS (MSX.ROM, or C-BIOS)
 * and the disk ROM from the MSX folder or the root, and shows the menu.
 * warm(): the MSX was reset; sets the slots up.
 * service(): the MSX called for its disk drives or its tape (disk.c,
 * tape.c), or the menu was asked for (F12, SNES Select).
 *
 * The MSX stands still while the overlay is on.
 */

#include <string.h>
#include "pff/pff.h"
#include "pff/diskio.h"
#include "msx.h"

/* ------------------------------------------------------------------------ */
/* Directory listing */

#define MAX_ENTRIES 255

struct entry {
    char name[12];          /* 8.3 name, not terminated if 12 characters */
    BYTE kind;
};

#define KIND_PARENT 0       /* ".." */
#define KIND_DIR    1
#define KIND_ROM    2
#define KIND_DISK   3
#define KIND_DISKRO 4       /* the same, read-only */
#define KIND_TAPE   5

static struct entry entries[MAX_ENTRIES];
static BYTE order[MAX_ENTRIES];     /* sorted entry numbers */
static BYTE count;

static DIR dir;
static FILINFO fno;
static char path[80];               /* current folder, "" is the root */
static char file[96];
static const char *note;            /* message for the next menu */
static BYTE cbios;                  /* there is only C-BIOS */

/* ------------------------------------------------------------------------ */
/* Screen (40 x 30) */

#define COLS        40
#define TITLE_ROW   0
#define PATH_ROW    1
#define TARGET_ROW  3
#define LIST_ROW    9
#define LIST_ROWS   16
#define HELP_ROW    26
#define STATUS_ROW  29

/* Write a string, then spaces up to column end; inv = inverse (80h) */
static void text(BYTE col, BYTE row, const char *s, BYTE end, BYTE inv)
{
    BYTE *p = OSD + (WORD)row * COLS + col;
    while (*s && col < end) {
        *p++ = (BYTE)*s++ | inv;
        ++col;
    }
    while (col++ < end)
        *p++ = ' ' | inv;
}

static void line(BYTE row, const char *s)
{
    text(0, row, s, COLS, 0);
}

static void clear_screen(void)
{
    memset(OSD, ' ', COLS * 30);
}

static void status(const char *s)
{
    line(STATUS_ROW, s ? s : "");
}

/* ------------------------------------------------------------------------ */
/* Input: keys and the pad (with auto-repeat) */

static BYTE pad_last, pad_frame, pad_wait;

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

#define PAD_DIRS (PAD_UP | PAD_DOWN | PAD_LEFT | PAD_RIGHT)

static BYTE get_key(void)
{
    BYTE k, now, pressed;
    for (;;) {
        k = key_menu();
        if (k)
            return k;
        now = PAD;
        pressed = now & ~pad_last;
        pad_last = now;
        if (pressed) {
            pad_frame = FRAMES;
            pad_wait = 20;
            return pad_key(pressed);
        }
        if ((now & PAD_DIRS) && (BYTE)(FRAMES - pad_frame) >= pad_wait) {
            pad_frame = FRAMES;
            pad_wait = 4;
            return pad_key(now & PAD_DIRS);
        }
    }
}

static void flush_keys(void)
{
    key_flush();
    pad_last = PAD;
}

/* ------------------------------------------------------------------------ */
/* Directory */

static const char * const system_roms[] = { "MSX.ROM", "DISK.ROM", "CBIOS.ROM", "CBLOGO.ROM" };

static BYTE ext_kind(void)
{
    const char *dot = strchr(fno.fname, '.');
    BYTE i;
    if (!dot)
        return 0;
    for (i = 0; i < 4; ++i)             /* not cartridges */
        if (!strcmp(fno.fname, system_roms[i]))
            return 0;
    if (!strcmp(dot, ".ROM") || !strcmp(dot, ".MX1"))
        return KIND_ROM;
    if (!strcmp(dot, ".CAS"))
        return KIND_TAPE;
    if (!strcmp(dot, ".DSK") && fno.fsize >= 163840UL && fno.fsize <= 737280UL)
        return (fno.fattrib & AM_RDO) ? KIND_DISKRO : KIND_DISK;
    return 0;
}

static const char *entry_name(BYTE n)
{
    static char s[13];
    memcpy(s, entries[n].name, 12);
    return s;
}

static BYTE after(BYTE a, BYTE b)
{
    const struct entry *ea = &entries[a];
    const struct entry *eb = &entries[b];
    BYTE ka = ea->kind > KIND_DIR ? KIND_ROM : ea->kind;
    BYTE kb = eb->kind > KIND_DIR ? KIND_ROM : eb->kind;
    if (ka != kb)
        return ka > kb;
    return strncmp(ea->name, eb->name, 12) > 0;
}

static void sort_entries(void)
{
    static const BYTE gaps[] = { 57, 23, 10, 4, 1 };
    BYTE g, gap, t, i, j;
    for (g = 0; g < sizeof(gaps); ++g) {
        gap = gaps[g];
        for (i = gap; i < count; ++i) {
            t = order[i];
            for (j = i; j >= gap && after(order[j - gap], t); j -= gap)
                order[j] = order[j - gap];
            order[j] = t;
        }
    }
}

static void add_entry(const char *name, BYTE kind)
{
    struct entry *e = &entries[count];
    memset(e->name, 0, 12);
    memcpy(e->name, name, strlen(name));
    e->kind = kind;
    order[count] = count;
    ++count;
}

static BYTE read_dir(void)
{
    BYTE k;
    count = 0;
    if (path[0])
        add_entry("..", KIND_PARENT);
    if (pf_opendir(&dir, path) != FR_OK)
        return 0;
    while (count < MAX_ENTRIES) {
        if (pf_readdir(&dir, &fno) != FR_OK)
            return 0;
        if (!fno.fname[0])
            break;
        if (fno.fname[0] == '.' || (fno.fattrib & (AM_HID | AM_SYS)))
            continue;
        k = (fno.fattrib & AM_DIR) ? KIND_DIR : ext_kind();
        if (k)
            add_entry(fno.fname, k);
    }
    sort_entries();
    return 1;
}

static BYTE path_enter(const char *name)
{
    BYTE l = strlen(path);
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

static const char *base_name(const char *p)
{
    const char *s = strrchr(p, '/');
    return s ? s + 1 : p;
}

/* ------------------------------------------------------------------------ */
/* Menu
 *
 * The list starts with what to do, then the folder.  Enter on a file puts it
 * in the selected target if it is of that kind, otherwise in the first of its
 * kind; the menu stays open. */

#define T_CART1  0
#define T_CART2  1
#define T_DRIVEA 2
#define T_DRIVEB 3
#define T_TAPE   4
#define TARGETS  5

static WORD top, sel;
static BYTE target;
static BYTE booting;        /* the MSX hasn't started */
static BYTE must_reset;     /* a cartridge changed */

#define NACT       2
#define ACT_RESUME 0
#define ACT_RESET  1

static void draw_targets(void)
{
    static const char * const names[TARGETS] =
        { " 1 Slot 1:  ", " 2 Slot 2:  ", " 3 Drive A: ", " 4 Drive B: ", " 5 Tape:    " };
    char s[COLS + 24];
    const char *p;
    BYTE t;

    for (t = 0; t < TARGETS; ++t) {
        strcpy(s, names[t]);
        if (t == target)
            s[0] = '>';
        p = t <= T_CART2 ? cart[t].path : t <= T_DRIVEB ? fd_path[t - T_DRIVEA] : tape_path;
        if (*p)
            strcat(s, base_name(p));
        else if (t == T_CART2 && disk_rom && (fd_path[0][0] || fd_path[1][0]))
            strcat(s, "(the disk interface)");
        else
            strcat(s, "-");
        if (*p) {
            if (t <= T_CART2) {
                strcat(s, "  ");
                strcat(s, type_names[cart[t].type]);
            } else if (t <= T_DRIVEB && fd[t - T_DRIVEA].rdo)
                strcat(s, "  read only");
            else if (t == T_TAPE)
                strcat(s, !tape_pos ? "  at the start" : tape_pos >= tape.size ? "  at the end" : "  in the middle");
        }
        line(TARGET_ROW + t, s);
    }
}

static void draw_row(BYTE row)
{
    static const char * const what[] = { "/", "/", "", "  (disk)", "  (disk, read only)", "  (tape)" };
    WORD n = top + row;
    char s[COLS];
    BYTE e;

    s[0] = 0;
    if (n < NACT)
        strcpy(s, n == ACT_RESET ? "[Reset the MSX]" : booting ? "[Start the MSX]" : "[Resume]");
    else if (n < NACT + count) {
        e = order[n - NACT];
        strcpy(s, entry_name(e));
        strcat(s, what[entries[e].kind]);
    }
    text(1, LIST_ROW + row, n == sel ? ">" : " ", 2, 0);
    text(3, LIST_ROW + row, s, COLS, 0);
}

static void draw_page(void)
{
    BYTE r;
    text(0, TITLE_ROW, cbios ? " MSX (C-BIOS: cartridges only)" : " MSX", COLS, 0x80);
    text(0, PATH_ROW, " /", 2, 0);
    text(2, PATH_ROW, path, COLS, 0);
    draw_targets();
    for (r = 0; r < LIST_ROWS; ++r)
        draw_row(r);
    line(HELP_ROW, " Enter=put in  R=put in and reset");
    line(HELP_ROW + 1, " 1-5=select  0=take out  M=ROM type");
    line(HELP_ROW + 2, booting ? " W=rewind tape  F5=new card  Esc=start"
                               : " W=rewind tape  F5=new card  Esc=resume");
    status(note);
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

/* Find the images again (after a card change) */
void relocate(void)
{
    BYTE d, rdo;
    for (d = 0; d < 2; ++d)
        if (fd_path[d][0]) {
            rdo = fd[d].rdo;
            if (map_file(&fd[d], fd_path[d]))
                fd_eject(d);
            fd[d].rdo = rdo;
        }
    if (tape_path[0] && map_file(&tape, tape_path))
        tape_eject();
}

static void rescan(void)
{
    status("Reading the card...");
    if (!(SPI_CTRL & STAT_CARD) || !mount()) {
        count = 0;
        top = sel = 0;
        note = "No SD card";
        draw_page();
        return;
    }
    relocate();
    if (pf_opendir(&dir, path) != FR_OK)
        path[0] = 0;
    show_folder();
}

static void eject(void)
{
    if (target <= T_CART2) {
        cart_eject(target);
        must_reset = 1;
    } else if (target <= T_DRIVEB)
        fd_eject(target - T_DRIVEA);
    else
        tape_eject();
    draw_targets();
    status(0);
}

/* Put the selected file in; 1 if it worked */
static BYTE put_in(void)
{
    BYTE e = order[sel - NACT];
    BYTE k = entries[e].kind;
    BYTE t = target;
    BYTE l = strlen(path);
    const char *err;

    strcpy(file, path);
    if (l)
        file[l++] = '/';
    strcpy(file + l, entry_name(e));
    status("Loading...");
    if (k == KIND_ROM) {
        if (t > T_CART2)
            t = T_CART1;
        must_reset = 1;
        err = cart_load(t, file);
    } else if (k == KIND_TAPE) {
        err = cbios ? "C-BIOS has no tape routines" : tape_insert(file);
    } else {
        if (t != T_DRIVEB)
            t = T_DRIVEA;
        err = disk_rom ? fd_insert(t - T_DRIVEA, file, k == KIND_DISKRO)
                       : "The drives need a DISK.ROM on the card";
    }
    draw_targets();
    status(err);
    return !err;
}

#define GO_BACK  0
#define GO_RESET 1

static BYTE menu(void)
{
    BYTE k, e;

    show_folder();
    flush_keys();
    for (;;) {
        k = get_key();
        switch (k) {
        case K_DOWN:  move_to(sel + 1); break;
        case K_UP:    if (sel) move_to(sel - 1); break;
        case K_PGDN:
        case K_RIGHT: move_to(sel + LIST_ROWS); break;
        case K_PGUP:
        case K_LEFT:  move_to(sel >= LIST_ROWS ? sel - LIST_ROWS : 0); break;
        case K_HOME:  move_to(0); break;
        case K_END:   move_to(NACT + count - 1); break;
        case K_BS:
            if (path[0]) {
                path_leave();
                show_folder();
            }
            break;
        case K_F5:
            rescan();
            break;
        case '1': case '2': case '3': case '4': case '5':
            target = k - '1';
            draw_targets();
            break;
        case K_TAB:
            if (++target == TARGETS)
                target = 0;
            draw_targets();
            break;
        case '0':
        case K_DEL:
            eject();
            break;
        case 'M':
            if (target <= T_CART2 && cart[target].path[0]) {
                k = cart[target].type + 1;
                cart_type(target, k > M_SCC ? M_PLAIN : k);
                must_reset = 1;
                draw_targets();
            }
            break;
        case 'W':
            tape_pos = 0;
            draw_targets();
            break;
        case 'R':
            if (sel >= NACT && entries[order[sel - NACT]].kind >= KIND_ROM && !put_in())
                break;
            return GO_RESET;
        case K_ESC:
        case K_F12:
            return booting || must_reset ? GO_RESET : GO_BACK;
        case K_ENTER:
            if (sel == ACT_RESET)
                return GO_RESET;
            if (sel == ACT_RESUME)
                return booting || must_reset ? GO_RESET : GO_BACK;
            e = order[sel - NACT];
            if (entries[e].kind == KIND_PARENT) {
                path_leave();
                show_folder();
            } else if (entries[e].kind == KIND_DIR) {
                if (path_enter(entry_name(e)))
                    show_folder();
            } else
                put_in();
            break;
        }
    }
}

static BYTE run_menu(void)
{
    BYTE go;
    clear_screen();
    SHOW = 1;
    if (card_ok()) {
        if (pf_opendir(&dir, path) != FR_OK)
            path[0] = 0;
    } else {
        count = 0;
        note = "No SD card";
    }
    go = menu();
    SHOW = 0;
    flush_keys();
    return go;
}

/* ------------------------------------------------------------------------ */
/* The ROMs */

static struct mapped rom;

/* The file, in the MSX folder or the root, of "size" bytes, to the SRAM's
 * 16K bank */
static BYTE load(const char *name, WORD size, BYTE bank)
{
    strcpy(file, "MSX/");
    strcpy(file + 4, name);
    if (map_file(&rom, file) && map_file(&rom, name))
        return 0;
    if (rom.size != size)
        return 0;
    return !load_pages(&rom, 0, size >> 9, bank << 1);
}

/* 0, or a message */
static const char *load_roms(void)
{
    cbios = 0;
    SLOT0 = 0;
    if (!load("MSX.ROM", 32768U, BANK_BIOS)) {
        if (!load("CBIOS.ROM", 32768U, BANK_BIOS))
            return "No MSX.ROM or CBIOS.ROM (32K)";
        cbios = 1;
        SLOT0 = load("CBLOGO.ROM", 16384, BANK_LOGO);
    }
    WIN_BANK = BANK_BIOS;
    if (WINDOW[0x2D])
        return "The BIOS is not an MSX1's";
    disk_rom = 0;
    if (!cbios) {
        tape_patch();
        if (load("DISK.ROM", 16384, BANK_DISK)) {
            disk_rom = disk_patch();
            if (!disk_rom)
                note = "This DISK.ROM is not supported";
        }
    }
    return 0;
}

static void start(void)
{
    carts_prepare();
    booting = must_reset = 0;
}

static void wait_key(void)
{
    flush_keys();
    get_key();
}

void main(void)
{
    const char *err;

    clear_screen();
    SHOW = 1;
    text(0, TITLE_ROW, " MSX", COLS, 0x80);
    for (;;) {
        if (!(SPI_CTRL & STAT_CARD))
            err = "Insert an SD card";
        else if (!mount())
            err = "Cannot read the SD card";
        else {
            line(3, " Loading the ROMs...");
            err = load_roms();
            if (!err)
                break;
        }
        text(1, 3, err, COLS, 0);
        line(5, " The MSX's ROMs go in the MSX folder:");
        line(6, " MSX.ROM (32K) or CBIOS.ROM,");
        line(7, " and DISK.ROM (16K) for disks.");
        line(9, " Press a key to try again.");
        wait_key();
        clear_screen();
        text(0, TITLE_ROW, " MSX", COLS, 0x80);
    }
    strcpy(path, "MSX");
    booting = 1;
    run_menu();
    start();
}

void warm(void)
{
    start();
}

void service(void)
{
    BYTE why = WHY;
    WORD pc = RET_LO | (WORD)RET_HI << 8;

    WHY = 0;
    if (why & WHY_CALL) {
        if ((BYTE)(pc >> 8) == 0x40)
            disk_call((BYTE)pc);
        else if (!(pc >> 8))
            tape_call((BYTE)pc);
    }
    if ((why & WHY_MENU) && run_menu() == GO_RESET)
        MSX_RESET = 0;
}
