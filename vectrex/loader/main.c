/* Phoenix Vectrex loader and menu.
 *
 * Shows the folders and cartridge files (.VEC, .BIN, .GAM) of the SD card,
 * folders first, sorted by name, drawn as vectors by the system ROM.  The
 * chosen file is copied to the cartridge's memory and started.  Mine Storm is in
 * the system ROM, so it is always there.
 *
 * Stick: up/down move, left/right page.  Button 4: open, button 1: back.
 */

#include "pff/pff.h"
#include "pff/diskio.h"
#include "phoenix.h"

#define MAX_ENTRIES 200
#define SHOWN       20              /* characters of a name */

struct entry {                      /* 35 bytes */
    char name[13];                  /* 8.3 name */
    BYTE kind;                      /* KIND_*, in the menu's order */
    char show[SHOWN + 1];           /* long name, upper case, no extension; ends with 80 */
};

#define KIND_BUILTIN 0              /* Mine Storm */
#define KIND_PARENT  1
#define KIND_DIR     2
#define KIND_FILE    3

#define END "\x80"

static FATFS fs;
static DIR dir;
static FILINFO fno;
static char path[80];               /* current folder, "" is the root */
static BYTE count, top, sel, card_ok;
static const char *message;

/* ------------------------------------------------------------------------ */
/* No C library */

static BYTE length(const char *s)
{
    BYTE n = 0;

    while (*s++)
        ++n;
    return n;
}

static void copy(char *d, const char *s)
{
    while ((*d++ = *s++) != 0)
        ;
}

static char upper(char c)
{
    return (c >= 'a' && c <= 'z') ? c - ('a' - 'A') : c;
}

/* ------------------------------------------------------------------------ */
/* The folder */

static BYTE is_cart(const char *n)
{
    while (*n && *n != '.')
        ++n;
    if (*n == 0)
        return 0;
    return (n[1] == 'V' && n[2] == 'E' && n[3] == 'C') ||
           (n[1] == 'B' && n[2] == 'I' && n[3] == 'N') ||
           (n[1] == 'G' && n[2] == 'A' && n[3] == 'M');
}

/* The name to show, without a file's extension */
static void set_show(struct entry *e, const char *s, BYTE file)
{
    const char *p, *end = 0;
    char *d = e->show;
    char c;
    BYTE n = 0;

    if (file)
        for (p = s; *p; ++p)
            if (*p == '.')
                end = p;
    if ((end ? (BYTE)(end - s) : length(s)) > SHOWN)    /* too long: without " (World)" */
        for (p = s + 1; *p && p != end; ++p)
            if (*p == '(' && p[-1] == ' ') {
                end = p - 1;
                break;
            }
    while (n < SHOWN && *s && s != end) {
        c = upper(*s++);
        *d++ = (c < ' ' || c > '_') ? '?' : c;
        ++n;
    }
    *d = (char)0x80;
}

static struct entry *add(BYTE kind, const char *name, const char *show)
{
    struct entry *e = &ENTRIES[count];

    copy(e->name, name);
    e->kind = kind;
    set_show(e, show, kind == KIND_FILE);
    ORDER[count] = count;
    ++count;
    return e;
}

/* Does a come after b? */
static BYTE after(BYTE a, BYTE b)
{
    const struct entry *ea = &ENTRIES[a];
    const struct entry *eb = &ENTRIES[b];
    const char *p = ea->show, *q = eb->show;
    BYTE x, y, n;

    if (ea->kind != eb->kind)
        return ea->kind > eb->kind;
    for (n = SHOWN + 1; n; --n) {
        x = (BYTE)*p++;
        y = (BYTE)*q++;
        if (x == 0x80)
            x = 0;
        if (y == 0x80)
            y = 0;
        if (x != y)
            return x > y;
        if (x == 0)
            break;
    }
    return 0;
}

static void sort(void)
{
    static const BYTE gaps[] = { 57, 23, 10, 4, 1 };
    BYTE g, gap, t, i, j;

    for (g = 0; g < sizeof gaps; ++g) {
        gap = gaps[g];
        for (i = gap; i < count; ++i) {
            t = ORDER[i];
            for (j = i; j >= gap && after(ORDER[j - gap], t); j -= gap)
                ORDER[j] = ORDER[j - gap];
            ORDER[j] = t;
        }
    }
}

static void read_folder(void)
{
    BYTE d;

    count = top = sel = 0;
    message = 0;
    if (path[0])
        add(KIND_PARENT, "", ".. BACK");
    else
        add(KIND_BUILTIN, "", "MINE STORM");
    if (!card_ok) {
        if (disk_initialize()) {
            message = "NO SD CARD" END;
            return;
        }
        if (pf_mount(&fs) != FR_OK) {
            message = "CANNOT READ CARD" END;
            return;
        }
        card_ok = 1;
    }
    if (pf_opendir(&dir, path) != FR_OK) {
        message = "CANNOT READ FOLDER" END;
        card_ok = 0;
        return;
    }
    while (count < MAX_ENTRIES) {
        if (pf_readdir(&dir, &fno) != FR_OK) {
            message = "READ ERROR" END;
            card_ok = 0;
            break;
        }
        if (fno.fname[0] == 0)
            break;
        if (fno.fname[0] == '.' || pf_lfn[0] == '.' || (fno.fattrib & (AM_HID | AM_SYS)))
            continue;
        d = fno.fattrib & AM_DIR;
        if (!d && !is_cart(fno.fname))
            continue;
        add(d ? KIND_DIR : KIND_FILE, fno.fname, pf_lfn[0] ? pf_lfn : fno.fname);
    }
    sort();
}

static BYTE enter(const char *name)
{
    BYTE l = length(path);

    if (l + 1 + length(name) >= (BYTE)sizeof path)
        return 0;
    path[l] = '/';
    copy(path + l + 1, name);
    return 1;
}

static void leave(void)
{
    char *p, *last = path;

    for (p = path; *p; ++p)
        if (*p == '/')
            last = p;
    *last = 0;
}

/* ------------------------------------------------------------------------ */
/* Starting */

static void start(BYTE big)
{
    VEC_COLD = 0;                   /* as from power-on */
    PH_START = big;
    for (;;)
        ;
}

static void start_builtin(void)
{
    PH_BANK = 0;
    CART[0] = 0xFF;                 /* no cartridge */
    start(0);
}

/* The system ROM starts a cartridge that begins with "g GCE" */
static BYTE is_vectrex(void)
{
    static const char id[] = "g GCE";
    BYTE i;

    for (i = 0; i < 5; ++i)
        if (CART[i] != (BYTE)id[i])
            return 0;
    return 1;
}

static void load(const char *name)
{
    DWORD left;
    UINT n, want;
    BYTE bank, banks, r;

    if (!enter(name))
        return;
    r = pf_open(path);
    leave();
    if (r != FR_OK) {
        message = "CANNOT OPEN FILE" END;
        return;
    }
    left = fs.fsize;
    if (left > 0x10000UL) {
        message = "FILE OVER 64K" END;
        return;
    }
    banks = left > 0x8000UL ? 8 : 4;
    for (bank = 0; bank < banks; ++bank) {
        PH_BANK = bank;
        want = left > BANK_SIZE ? BANK_SIZE : (UINT)left;
        if (want) {
            if (pf_read(CART, want, &n) != FR_OK || n != want) {
                message = "READ ERROR" END;
                card_ok = 0;
                return;
            }
            left -= want;
        }
        if (want != BANK_SIZE)
            fill_ff(CART + want, BANK_SIZE - want);
        if (bank == 0 && !is_vectrex()) {
            message = "NOT A CARTRIDGE" END;
            return;
        }
    }
    start(banks == 8);
}

/* ------------------------------------------------------------------------ */
/* The menu */

#define ROWS    8
#define TOP_Y   60
#define STEP_Y  18

static void print(signed char y, signed char x, BYTE bright, const char *s)
{
    vt_y = y;
    vt_x = x;
    vt_bright = bright;
    vt_s = s;
    vec_print();
}

static void draw(void)
{
    const struct entry *e;
    signed char y = TOP_Y;
    static char line[SHOWN + 2];
    BYTE i, n, k;

    VEC_TEXT_H = 0xF8;
    VEC_TEXT_W = 0x40;
    print(96, -80, 0x4F, "PHOENIX VECTREX" END);
    n = top;
    for (i = 0; i < ROWS && n < count; ++i, ++n) {
        e = &ENTRIES[ORDER[n]];
        /* One string: the system ROM takes 10 ms for a single character and
           draws it in the wrong place */
        line[0] = n == sel ? '>' : e->kind == KIND_DIR ? '/' : ' ';
        for (k = 0; k <= SHOWN; ++k)
            line[k + 1] = e->show[k];
        print(y, -100, n == sel ? 0x7F : 0x4F, line);
        y -= STEP_Y;
    }
    print(-100, -80, message ? 0x7F : 0x3F, message ? message : "4 OPEN  1 BACK" END);
}

static void open_entry(void)
{
    struct entry *e = &ENTRIES[ORDER[sel]];

    message = 0;
    switch (e->kind) {
    case KIND_BUILTIN:
        start_builtin();
        break;
    case KIND_PARENT:
        leave();
        read_folder();
        break;
    case KIND_DIR:
        if (enter(e->name))
            read_folder();
        break;
    default:
        load(e->name);
    }
}

#define UP    1
#define DOWN  2
#define LEFT  4
#define RIGHT 8

int main(void)
{
    BYTE b, dirs, last = 0, timer = 0, go;

    vec_init();
    read_folder();
    for (;;) {
        vec_frame();
        b = VEC_BUTTONS;
        dirs = 0;
        if (VEC_JOY_Y > 0)
            dirs = UP;
        else if (VEC_JOY_Y < 0)
            dirs = DOWN;
        else if (VEC_JOY_X < 0)
            dirs = LEFT;
        else if (VEC_JOY_X > 0)
            dirs = RIGHT;
        go = 0;
        if (dirs != last) {
            go = dirs;
            timer = 20;
        } else if (dirs && --timer == 0) {
            go = dirs;
            timer = 5;
        }
        last = dirs;

        if (go == UP && sel)
            --sel;
        else if (go == DOWN && sel + 1 < count)
            ++sel;
        else if (go == LEFT)
            sel = sel > ROWS ? sel - ROWS : 0;
        else if (go == RIGHT)
            sel = sel + ROWS < count ? sel + ROWS : count - 1;
        while (sel < top)
            top = top > ROWS ? top - ROWS : 0;
        while (sel >= top + ROWS)
            top += ROWS;

        if (b & 8)
            open_entry();
        else if (b & 1) {
            if (!card_ok)
                read_folder();      /* try again */
            else if (path[0]) {
                leave();
                read_folder();
            }
        }
        draw();
    }
}
