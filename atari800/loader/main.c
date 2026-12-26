/* Phoenix Atari 800XL core: the I/O processor's program.
 *
 * At power-on it loads the ROMs, shows the menu and starts the Atari.  Then it is
 * the Atari's disk drives (sio.c) until the menu is asked for, which stops the
 * Atari and lets it go on afterwards.
 *
 * The menu lists the folders and the disk images (.ATR, .XFD), cartridges (.CAR,
 * .A52, .ROM, .BIN) and programs (.XEX, .COM, .EXE), sorted.  It starts in the folder
 * ATARI800 or ATARI if the card has one.  What is chosen goes in, and the menu
 * stays until it is left with G, R or Esc.
 */

#include <string.h>
#include "a8.h"
#include "sio.h"

void sram_target(DWORD a);

/* ------------------------------------------------------------------------ */

#define MAX_ENTRIES 256

struct entry {
    char name[12];          /* 8.3 name, not terminated if 12 characters */
    BYTE kind;
};

#define KIND_PARENT 0
#define KIND_DIR    1
#define KIND_DISK   2
#define KIND_CART   3
#define KIND_PROG   4
#define KIND_MASK   0x0F
#define KIND_RDO    0x80

#define ENTRIES ((struct entry *)ENTRIES_AT)
#define ORDER   ((BYTE *)ORDER_AT)

static WORD count;

static char cart_name[13];
static BYTE cart_in, cart_mask, cart_sel;       /* cart_in: its kind (a8_cart.v) */
static char cart_path[96];
static BYTE cart_two;       /* a 5200's 16K cartridge: with two chips */
#define TWO_ASK 2           /* look at it */
static BYTE prog_in;
static char prog_name[13];
static BYTE fresh;          /* something changed that needs a cold start */
static BYTE booting;

#define MODEL_XL  0
#define MODEL_XE  1
#define MODEL_800 2
#define MODEL_52  3     /* a cartridge that is in is always one for the model */
static BYTE model;
#define BASIC_AUTO 0        /* on if nothing else is in */
#define BASIC_ON   1
#define BASIC_OFF  2
static BYTE basic;
static BYTE have_basic, have_osb, have_52;
static BYTE cfg = CFG_FAST;
static BYTE opt_on, opt_frame;

const char *note;

FATFS fs;
static DIR dir;
static FILINFO fno;
static char path[80];
static char file[96];
static BYTE buf[128];

/* Menu keys */
#define K_UP     1
#define K_DOWN   2
#define K_PGUP   3
#define K_PGDN   4
#define K_HOME   5
#define K_END    6
#define K_ENTER  7
#define K_ESC    8
#define K_BACK   9
#define K_RUN    10
#define K_START  11
#define K_D1OUT  12
#define K_D2OUT  13
#define K_D2IN   14
#define K_NOCART 15
#define K_NOPRG  16
#define K_CARD   17
#define K_MODEL  18
#define K_VIDEO  19
#define K_BASIC  20
#define K_FAST   21
#define K_ARTI   22
#define K_SWAP   23
#define K_KEYS   24
#define K_RESET  25

/* ------------------------------------------------------------------------ */
/* Screen (40 x 30) */

#define COLS        40
#define INVERSE     0x80
#define DISK_ROW    1
#define CART_ROW    3
#define PROG_ROW    4
#define SET_ROW     5
#define PATH_ROW    10
#define LIST_ROW    11
#define LIST_ROWS   13
#define STATUS_ROW  24
#define HELP_ROW    25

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
    text(0, STATUS_ROW, " ", 1, INVERSE);
    text(1, STATUS_ROW, s, COLS, INVERSE);
}

/* ------------------------------------------------------------------------ */
/* Input */

static BYTE pad_last, pad_frame, pad_wait;

static const BYTE keymap[] = {
    0x5A, K_ENTER, 0x16, K_ENTER, 0x1E, K_D2IN, 0x76, K_ESC, 0x07, K_ESC, 0x66, K_BACK,
    0x2D, K_RUN, 0x34, K_START, 0x09, K_START, 0x24, K_D1OUT, 0x23, K_D2OUT, 0x22, K_NOCART,
    0x2C, K_NOPRG, 0x03, K_CARD, 0x3A, K_MODEL, 0x2A, K_VIDEO, 0x32, K_BASIC, 0x2B, K_FAST,
    0x1C, K_ARTI, 0x3B, K_SWAP, 0x42, K_KEYS, 0x1D, K_RESET,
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
    while (L_KEYF & 0x80)
        ;
    pad_last = L_PAD & 0x7F;
}

/* ------------------------------------------------------------------------ */
/* Files */

static const char kinds[] = "ATR\2XFD\2CAR\3A52\3ROM\3BIN\3XEX\4COM\4EXE\4";

static BYTE ext_kind(const char *name)
{
    const char *dot = strchr(name, '.');
    const char *k;
    if (dot)
        for (k = kinds; *k; k += 4)
            if (!memcmp(dot + 1, k, 3) && !dot[4])
                return k[3];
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

/* ------------------------------------------------------------------------ */
/* ROMs: ATARI800/<name>, ATARI/<name> or <name>.  The second names: Altirra's
 * replacements for them, which are free. */

struct rom {
    const char *names;      /* separated by commas */
    UINT size;
    DWORD at;
};

static const struct rom roms[] = {
    { "ATARIXL.ROM,ALTIRRXL.ROM", 16384, SRAM_XLOS },
    { "ATARIBAS.ROM,ALTIRBAS.ROM", 8192, SRAM_BASIC },
    { "ATARIOSB.ROM,ALTIROSB.ROM", 10240, SRAM_OSB },
    { "ATARI52.ROM,5200.ROM,ALTIR52.ROM", 2048, SRAM_52 },
};
static const char folders[] = "ATARI800/ATARI/";

/* 1: it is loaded */
static BYTE load_rom(const struct rom *r)
{
    const char *p, *f;
    BYTE l;

    for (p = r->names; ; ++p) {
        f = folders;
        for (;;) {
            l = 0;
            while (*f && (file[l++] = *f++) != '/')
                ;
            memcpy(file + l, p, 12);
            file[l + 12] = 0;
            *strchr(strchr(file, '.'), 'M') = 0;
            strcat(file, "M");
            if (pf_open(file) == FR_OK && fs.fsize == r->size && !read_to_sram(r->at, r->size))
                return 1;
            if (!l)
                break;
        }
        p = strchr(p, ',');
        if (!p)
            return 0;
    }
}

/* ------------------------------------------------------------------------ */
/* Cartridges */

static void cart_out(void)
{
    if (cart_in)
        fresh = 1;
    cart_in = 0;
}

/* Not a 5200, for something that a computer takes */
static void computer(void)
{
    if (model == MODEL_52) {
        model = MODEL_XL;
        cart_out();
        fresh = 1;
    }
}

static void prog_out(void)
{
    prog_in = 0;
    prog_state = 0;
}

/* .CAR types: type, kind in a8_cart.v, size / 2K, its sel (and 0x10: inverted) */
static const BYTE cart_types[] = {
    1, 1, 4, 0,         2, 2, 8, 0,         3, 4, 8, 0,         8, 5, 32, 0,        9, 5, 32, 0x17,
    10, 5, 32, 0x1D,    11, 5, 32, 0x1E,    12, 6, 16, 0,       13, 6, 32, 0,       14, 6, 64, 0,
    15, 3, 8, 0,        17, 10, 64, 0,      18, 13, 20, 0,      21, 15, 4, 0,       22, 5, 16, 0,
    23, 6, 128, 0,      26, 8, 8, 0,        27, 8, 16, 0,       28, 8, 32, 0,       29, 8, 64, 0,
    30, 8, 128, 0,      33, 7, 16, 0,       34, 7, 32, 0,       35, 7, 64, 0,       36, 7, 128, 0,
    39, 11, 4, 0,       40, 12, 8, 0,       41, 9, 64, 0,       44, 3, 4, 0,        45, 4, 8, 0,
    46, 11, 2, 0,       50, 9, 32, 0,       51, 9, 64, 0,       53, 15, 4, 0,       54, 14, 64, 0,
    55, 14, 128, 0,     57, 1, 1, 0,        58, 1, 2, 0,        0
};
/* the types that the sizes of files without a header mean */
static const BYTE raw_types[] = { 1, 57, 2, 58, 4, 1, 8, 2, 16, 12, 20, 18, 32, 13, 64, 14, 128, 23, 0 };

/* The .CAR types of the 5200, and the numbers of chips in 16K ones */
static const BYTE types_52[] = { 4, 6, 7, 16, 19, 20, 71, 72, 73, 0 };

/* A 5200's cartridge with n x 2K, k bytes into the open file.  Up to 32K they are put
 * into the SRAM as the 5200 sees them at 4000-BFFF. */
static const char *insert_52(BYTE type, BYTE n, BYTE k)
{
    DWORD at = SRAM_CART, len = (DWORD)n << 11;
    BYTE kind = 1, i, h, bank;
    WORD two = 0, one = 0;
    BYTE *w;

    if (n == 20)
        kind = 13;
    else if (n == 32 || n == 64 || n == 128)
        kind = 8;
    else if (n != 2 && n != 4 && n != 8 && n != 16)
        return "Not a cartridge's size";
    do {
        if (pf_lseek(k) != FR_OK || read_to_sram(at, len))
            return "Read error";
        at += len;
    } while (at < SRAM_CART + 0x8000UL);

    if (n == 8) {
        /* One chip is at 8000-BFFF (and at 4000).  Of two, the first is at 4000 and 6000,
         * the second at 8000 and A000: does the program begin below 8000, or call and
         * jump to a lot there? */
        if (type == 6)
            cart_two = 0;
        else if (type == 16)
            cart_two = 1;
        else if (cart_two == TWO_ASK) {
            for (bank = 0; bank < 2; ++bank) {
                L_BANK = (BYTE)(SRAM_CART >> 13) + bank;
                for (w = WINDOW; w < WINDOW + 0x1FFE; ++w) {
                    i = *w;
                    if (i == 0x20 || i == 0x4C) {
                        h = w[2];
                        if (h >= 0x40 && h < 0x80)
                            ++two;
                        else if (h >= 0x80 && h < 0xA0)
                            ++one;
                    }
                }
            }
            cart_two = WINDOW[0x1FFF] < 0x80 || two > (one << 2) + 32;     /* (BFFF) */
        }
        if (cart_two && (pf_lseek(k) != FR_OK || read_to_sram(SRAM_CART, 0x2000)
                         || pf_lseek(k) != FR_OK || read_to_sram(SRAM_CART + 0x2000, 0x4000)
                         || pf_lseek((DWORD)k + 0x2000) != FR_OK || read_to_sram(SRAM_CART + 0x6000, 0x2000)))
            return "Read error";
    } else
        cart_two = TWO_ASK;
    cart_in = kind;
    cart_mask = (n >> 2) - 1;
    cart_sel = 0;
    return 0;
}

static const char *insert_cart(const char *p, const char *name)
{
    static char msg[] = "Cartridge type 000 is not supported";
    BYTE type, n, k;
    const BYTE *t;
    UINT br, i;
    DWORD at, len;
    BYTE *w;

    use_file(0);
    if (pf_open(p) != FR_OK || pf_read(buf, 16, &br) != FR_OK || br != 16)
        return "Cannot read the file";
    len = fs.fsize;
    if (!memcmp(buf, "CART", 4)) {
        type = buf[7];
        if (buf[6])
            type = 255;
        len -= 16;
        k = 16;
    } else {
        k = 0;
        type = 0;
    }
    if (len > 262144UL)
        return "The cartridge is too big (256K)";
    if (k)
        n = strchr((const char *)types_52, type) != 0;
    else
        n = model == MODEL_52 || strstr(name, ".A52");
    if (n) {
        if (!have_52)
            return "The 5200 needs ATARI52.ROM (2048 bytes)";
        cart_out();
        fresh = 1;
        model = MODEL_52;
        if (p != cart_path) {
            strcpy(cart_path, p);
            cart_two = TWO_ASK;
        }
        strcpy(cart_name, name);
        if ((UINT)len & 0x7FF)
            return "Not a cartridge's size";
        return insert_52(type, (BYTE)(len >> 11), k);
    }
    if (!k) {
        if (!((UINT)len & 0x7FF)) {
            n = (BYTE)(len >> 11);
            for (t = raw_types; *t; t += 2)
                if (*t == n)
                    type = t[1];
        }
        if (!type)
            return "Not a cartridge's size";
    }
    for (t = cart_types; *t && *t != type; t += 4)
        ;
    if (!*t) {
        msg[15] = '0' + type / 100;
        msg[16] = '0' + type / 10 % 10;
        msg[17] = '0' + type % 10;
        return msg;
    }
    if (len < (DWORD)t[2] << 11)
        return "The file is too short";
    len = (DWORD)t[2] << 11;

    cart_out();
    computer();
    fresh = 1;
    /* small ones come more than once */
    at = SRAM_CART;
    do {
        if (pf_lseek(k) != FR_OK || read_to_sram(at, len))
            return "Read error";
        at += len;
    } while (at < (t[1] == 3 ? SRAM_CART + 0x4000 : SRAM_CART + 0x2000));
    if (t[1] == 4) {
        if (type == 3) {                /* "034M": the 4K banks 1 and 2 change places */
            pf_lseek((DWORD)k + 0x1000);
            if (read_to_sram(SRAM_CART + 0x2000, 0x1000) || read_to_sram(SRAM_CART + 0x1000, 0x1000))
                return "Read error";
        }
        /* and two banks that are two at once: 4 = 0 and 2, 5 = 1 and 2 */
        w = WINDOW;
        for (i = 0; i < 0x2000; ++i) {
            L_BANK = (BYTE)(SRAM_CART >> 13) + 1;
            n = w[i & 0x0FFF];
            L_BANK = (BYTE)(SRAM_CART >> 13);
            n &= w[i];
            L_BANK = (BYTE)(SRAM_CART >> 13) + 2;
            w[i] = n;
        }
    }
    cart_in = t[1];
    n = t[2] >> 2;
    cart_mask = n ? n - 1 : 0;
    cart_sel = t[3];
    strcpy(cart_name, name);
    return 0;
}

/* ------------------------------------------------------------------------ */
/* The Atari */

static void go_on(void)
{
    L_PAD = 0;
    flush_keys();
    L_REQCLR = 0xFF;
    L_RUN = RUN_GO;
}

/* What can change without a cold start */
static void apply(void)
{
    run_cfg = (run_cfg & CFG_START) | (cfg & ~CFG_START);
    L_CONFIG = prog_state ? run_cfg | CFG_FAST : run_cfg;
}

static void hold(void)
{
    L_RUN = 0;
    while (L_RUN & RUN_GO)
        ;
}

/* Power it up with what is in */
static void start(void)
{
    BYTE n, on;

    L_RUN = RUN_RESET;
    L_PAD = 1;
    fresh = 0;
    booting = 0;
    for (n = 0; n < 16; ++n) {          /* its memory */
        L_BANK = n;
        memset(WINDOW, 0, 0x2000);
    }
    prog_state = 0;
    if (prog_in) {
        use_file(0);
        if (pf_open(prog_path) == FR_OK) {
            grab_file(&prog_file);
            prog_state = 1;
        }
    }
    on = have_basic && !cart_in && (basic == BASIC_ON || (basic == BASIC_AUTO && !prog_in && !drives[0].in));
    cfg &= ~(CFG_800 | CFG_128K | CFG_BAS800);
    if (model == MODEL_XE)
        cfg |= CFG_128K;
    if (model == MODEL_800)
        cfg |= on ? CFG_800 | CFG_BAS800 : CFG_800;
    run_cfg = cfg;
    if (model == MODEL_52)
        run_cfg = (cfg | CFG_52) & ~CFG_PAL;
    apply();
    cart_kind = cart_in;
    L_CKIND = cart_in;
    L_CMASK = cart_mask;
    L_CSEL = cart_sel;
    opt_on = !on && model < MODEL_800;
    L_OPTION = opt_on;
    opt_frame = L_FRAME;
    put_stub();
    sio_reset();
    L_REQCLR = 0xFF;
    go_on();
}

/* The Atari's RESET key.  The XL's resets the chips, the 800's is an NMI of ANTIC's */
static void warm(void)
{
    if (run_cfg & CFG_800) {
        L_RUN = RUN_GO | RUN_NMI;
        opt_frame = L_FRAME;
        while (L_FRAME == opt_frame)
            ;
    } else
        L_RUN = RUN_RESET;
    sio_reset();
    go_on();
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
    if (ka > KIND_DISK) ka = KIND_DISK;
    if (kb > KIND_DISK) kb = KIND_DISK;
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

/* One of the ROMs of the computer itself? */
static BYTE is_rom(const char *name)
{
    BYTE n;
    for (n = 0; n < sizeof roms / sizeof roms[0]; ++n)
        if (strstr(roms[n].names, name))
            return 1;
    return 0;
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
        else if (!(k = ext_kind(fno.fname)) || is_rom(fno.fname))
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

/* A key (inverse) and what it does */
static void item(BYTE col, BYTE row, const char *key, const char *what, BYTE end)
{
    BYTE n = col + (BYTE)strlen(key);
    text(col, row, key, n, INVERSE);
    text(n, row, " ", n + 1, 0);
    text(n + 1, row, what, end, 0);
}

static void media(BYTE row, const char *key, const char *what, const char *name)
{
    item(1, row, key, what, 13);
    text(13, row, name, COLS, 0);
}

static void set_left(BYTE row, const char *key, const char *what, const char *value)
{
    item(1, SET_ROW + row, key, what, 12);
    text(12, SET_ROW + row, value, 23, 0);
}

static void set_right(BYTE row, const char *key, const char *what, const char *value)
{
    item(23, SET_ROW + row, key, what, 35);
    text(35, SET_ROW + row, value, COLS, 0);
}

static const char *const models[] = { "800XL 64K", "130XE 128K", "800 48K", "5200" };
static const char *const basics[] = { "auto", "on", "off" };
static const char s_on[] = "on";
static const char s_off[] = "off";
static const char s_none[] = "(none)";

static void draw_drive(BYTE n, const char *key, const char *what)
{
    const struct drive *d = &drives[n];
    media(DISK_ROW + n, key, what, d->in ? (const char *)d->name : (const char *)"(empty)");
    if (d->in && d->wp)
        text(27, DISK_ROW + n, "(read only)", COLS, 0);
}

static void draw_state(void)
{
    draw_drive(0, "E", "Drive 1");
    draw_drive(1, "D", "Drive 2");
    media(CART_ROW, "X", "Cartridge", cart_in ? (const char *)cart_name : s_none);
    media(PROG_ROW, "T", "Program", prog_in ? (const char *)prog_name : s_none);
    set_left(1, "M", "Model", models[model]);
    set_left(2, "V", "Video", cfg & CFG_PAL && model != MODEL_52 ? (const char *)"PAL" : (const char *)"NTSC");
    set_left(3, "A", "Artifact", cfg & CFG_ARTI ? s_on : s_off);
    if (model == MODEL_52)
        set_left(4, "B", "16K cart", cart_two == TWO_ASK ? (const char *)"" : cart_two ? (const char *)"2 chips" : (const char *)"1 chip");
    else
        set_left(4, "B", "BASIC", have_basic ? basics[basic] : s_none);
    set_right(1, "F", "Fast disk", cfg & CFG_FAST ? s_on : s_off);
    set_right(2, "J", "Joysticks", cfg & CFG_SWAP ? (const char *)"2,1" : (const char *)"1,2");
    if (model == MODEL_52)
        set_right(3, "K", "Stick", cfg & CFG_KEYS ? (const char *)"stays" : (const char *)"snaps");
    else
        set_right(3, "K", "Keys", cfg & CFG_KEYS ? (const char *)"Atari" : (const char *)"PC");
}

static void help_left(BYTE row, const char *key, const char *what)
{
    item(1, HELP_ROW + row, key, "", 7);
    text(7, HELP_ROW + row, what, 22, 0);
}

static void help_right(BYTE row, const char *key, const char *what)
{
    item(22, HELP_ROW + row, key, "", 27);
    text(27, HELP_ROW + row, what, COLS, 0);
}

static void draw_help(void)
{
    BYTE stopped = booting || fresh;    /* the Atari can't go on */

    help_left(0, "Enter", "open, insert");
    help_left(1, "2", "insert drive 2");
    help_left(2, "R", "insert, start");
    help_left(3, "F5", "reread card");
    help_right(0, "G", stopped ? (const char *)"start" : (const char *)"restart");
    help_right(1, "Esc", stopped ? (const char *)"start" : (const char *)"back to Atari");
    help_right(2, "Bksp", "folder up");
    if (stopped || model == MODEL_52)
        text(22, HELP_ROW + 3, "", COLS, 0);
    else
        help_right(3, "W", "Atari RESET");
}

static void draw_row(BYTE row)
{
    WORD n = top + row;
    char line[16];
    BYTE l;

    if (n < count) {
        strcpy(line, entry_name(ORDER[n]));
        if ((ENTRIES[ORDER[n]].kind & KIND_MASK) < KIND_DISK) {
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

    text(0, 0, " Atari 800XL         (key: take it out)", COLS, INVERSE);
    text(0, SET_ROW, " Settings                 (key: change)", COLS, INVERSE);
    draw_state();
    strcpy(line, " /");
    strncat(line, path, COLS - 3);
    text(0, PATH_ROW, line, COLS, INVERSE);
    for (r = 0; r < LIST_ROWS; ++r)
        draw_row(r);
    if (!count)
        text(3, LIST_ROW, "(nothing for the Atari here)", COLS, 0);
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
    use_file(0);
    if (pf_opendir(&dir, path) != FR_OK)
        path[0] = 0;
    show_folder();
}

/* Open or insert what is selected (a disk: in drive d).  run: start it, too.
 * 1: the Atari runs */
static BYTE choose(BYTE d, BYTE run)
{
    const struct entry *e = &ENTRIES[ORDER[sel]];
    const char *err = 0;
    const char *name;
    BYTE k = e->kind & KIND_MASK;

    if (!count)
        return 0;
    if (k == KIND_PARENT) {
        path_leave();
        show_folder();
        return 0;
    }
    name = entry_name(ORDER[sel]);
    if (k == KIND_DIR) {
        if (path_enter(name))
            show_folder();
        return 0;
    }
    strcpy(file, path);
    if (file[0])
        strcat(file, "/");
    strcat(file, name);
    status("Loading...");
    if (k == KIND_DISK) {
        computer();
        err = insert_disk(&drives[d], file, name, (e->kind & KIND_RDO) != 0);
        if (!err && run) {
            cart_out();
            prog_out();
        }
    } else if (k == KIND_CART) {
        err = insert_cart(file, name);
        prog_out();
    } else {
        computer();
        cart_out();
        prog_out();
        strcpy(prog_path, file);
        strcpy(prog_name, name);
        prog_in = 1;
        fresh = 1;
    }
    if (!err && run) {
        start();
        return 1;
    }
    note = err;
    draw_page();
    return 0;
}

/* 0: a 5200 does nothing without a cartridge */
static BYTE can_start(void)
{
    if (model != MODEL_52 || cart_in)
        return 1;
    status("The 5200 needs a cartridge");
    return 0;
}

/* Until the Atari runs (again) */
static void menu(void)
{
    BYTE c;

    L_PAD = 1;
    clear_screen();
    use_file(0);
    if (!card_ok())
        note = "No SD card";
    show_folder();
    flush_keys();
    for (;;) {
        c = 0;
        switch (get_key()) {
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
        case K_D1OUT:  drives[0].in = 0; draw_page(); break;
        case K_D2OUT:  drives[1].in = 0; draw_page(); break;
        case K_NOCART: cart_out(); draw_page(); break;
        case K_NOPRG:  prog_out(); draw_page(); break;
        case K_CARD:   rescan(); break;
        case K_START:
            if (!can_start())
                break;
            start();
            return;
        case K_RESET:
            if (booting || fresh || model == MODEL_52)  /* nothing runs, or what is in was changed */
                break;
            warm();
            return;
        case K_ESC:
            if (booting || fresh) {
                if (!can_start())
                    break;
                start();
            } else
                go_on();
            return;
        case K_ENTER:  choose(0, 0); break;
        case K_D2IN:   choose(1, 0); break;
        case K_RUN:
            if (choose(0, 1))
                return;
            break;
        case K_MODEL:
            /* What is in decides between the 5200 and the computers */
            if (model == MODEL_52 && cart_in) {
                status("The cartridge is for the 5200");
                break;
            }
            ++model;
            if (model == MODEL_800 && !have_osb)
                ++model;
            if (model == MODEL_52 && (!have_52 || cart_in || prog_in || drives[0].in || drives[1].in))
                ++model;
            if (model > MODEL_52)
                model = MODEL_XL;
            fresh = 1;
            draw_page();
            break;
        case K_BASIC:
            if (model == MODEL_52) {
                if (cart_in && cart_two != TWO_ASK) {
                    cart_two ^= 1;
                    note = insert_cart(cart_path, cart_name);
                }
                draw_page();
                break;
            }
            if (++basic > BASIC_OFF)
                basic = 0;
            fresh = 1;
            draw_page();
            break;
        case K_VIDEO:
            cfg ^= CFG_PAL;
            fresh = 1;
            draw_page();
            break;
        case K_FAST:  c = CFG_FAST; break;
        case K_ARTI:  c = CFG_ARTI; break;
        case K_SWAP:  c = CFG_SWAP; break;
        case K_KEYS:  c = CFG_KEYS; break;
        }
        if (c) {
            cfg ^= c;
            apply();
            draw_state();
        }
    }
}

/* ------------------------------------------------------------------------ */

static void title(void)
{
    clear_screen();
    text(0, 0, " Atari 800XL", COLS, INVERSE);
}

static void wait_key(void)
{
    flush_keys();
    get_key();
    title();
}

void main(void)
{
    BYTE r;

    L_RUN = RUN_RESET;
    title();
    L_PAD = 1;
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
        if (load_rom(&roms[0]))
            break;
        title();
        text(1, 3, "The card needs the file ATARIXL.ROM,", COLS, 0);
        text(1, 4, "the 800XL's OS (16384 bytes), in the", COLS, 0);
        text(1, 5, "folder ATARI800 or in none.", COLS, 0);
        text(1, 7, "Also: ATARIBAS.ROM (BASIC, 8192)", COLS, 0);
        text(1, 8, "and ATARIOSB.ROM (the 800's OS, 10240).", COLS, 0);
        text(1, 10, "Then press Enter.", COLS, 0);
        wait_key();
    }
    have_basic = load_rom(&roms[1]);
    have_osb = load_rom(&roms[2]);
    have_52 = load_rom(&roms[3]);

    strcpy(path, "ATARI800");
    if (pf_opendir(&dir, path) != FR_OK) {
        path[5] = 0;
        if (pf_opendir(&dir, path) != FR_OK)
            path[0] = 0;
    }
    booting = 1;
    menu();

    for (;;) {
        r = L_RUN;
        if (r & REQ_MENU) {
            hold();
            menu();
        }
        if (L_TRAP & 0x80)
            trap();
        sio_poll();
        if (opt_on && (BYTE)(L_FRAME - opt_frame) > 200) {
            opt_on = 0;
            L_OPTION = 0;
        }
    }
}
