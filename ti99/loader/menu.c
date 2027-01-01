/* Phoenix TI-99/4A menu: loads the console's ROMs and cartridges */
#include "ti.h"

#define COLS     40
/* The screen: the drives, the cartridge and the actions stay, the files scroll */
#define DISK_Y  2
#define CART_Y  5
#define ACT_Y   7
#define LIST_Y  13
#define LIST_N  12              /* files on the screen */
#define MSG_Y   25
#define HELP_Y  27
#define MAX_E    220
#define NAME_N   38

/* What a file is, by the letter before its .BIN; disks (RO: read-only) */
enum { F_DIR, F_UP, F_DSK, F_DSKRO, F_RAW, F_C, F_D, F_G, F_8, F_E, F_INV };

struct entry {
    u32  clus, size;
    u8   kind;
    u8   ro;
    u8   grouped;               /* others with the same name go with it */
    char name[NAME_N];
};

static struct entry ent[MAX_E];
static u8  order[MAX_E];        /* sorted, the groups' other files left out */
static u8  n_ent, n_order;
static u8  full;

#define DEPTH 8
static u32 dir_clus[DEPTH];
static u8  depth;

static u8  mounted, sys_ok, started;
static u8  new_cart;            /* loaded since the menu opened */
static u8  cursor;              /* an action, or N_DO + a file */
static u8  top;                 /* the first file on the screen */
static u8  back;                /* the cursor when it was on a file: TAB */
static char cart[NAME_N];

/* The files a cartridge is read from while it runs, and written to */
static struct cfile {
    u32 dir, clus, size;            /* size 0: none */
    u32 sec;                        /* 0: not to be written */
} crom, cgrom, cee;
static u16 cart_has;                /* what is in CART */

/* What is in the drives.  It stays over the reset button and a card that was
 * taken out: then the disks go back in, if their files are still there. */
#define KEEP __attribute__((section(".noinit")))
#define MAGIC 0x5449393AUL
static u32  magic KEEP;
static char disk[3][NAME_N] KEEP;
static struct seat {
    u32 dir, clus, size;
    u8  in;
} seat[3] KEEP;
static u8  ams_want KEEP;       /* the menu's choice: 0 128K, 1 512K, 2 1M */
static u8  drive;               /* the selected one, 0-2 */
static const char *msg;

/* The actions above the files */
enum { DO_GO, DO_RESET, DO_NOCART, DO_SPEED, DO_AMS, N_DO };

/* ------------------------------------------------------------------------ */
/* Display */

static void line(u8 y, u8 x, const char *s, u8 inv)
{
    u8 *p = OSD + (u16)y * COLS + x;
    inv = inv ? 0x80 : 0;
    while (x < COLS && *s) {
        *p++ = (u8)*s++ | inv;
        ++x;
    }
    while (x < COLS) {
        *p++ = ' ' | inv;
        ++x;
    }
}

static void message(const char *s)
{
    msg = s;
    line(MSG_Y, 1, s, 0);
}

static u8 rows(void)
{
    return N_DO + n_order;
}

/* The drives and the cartridge */
static void show_info(void)
{
    static char t[] = " Disk 1:";
    u8 i;
    for (i = 0; i < 3; ++i) {
        t[0] = i == drive ? '>' : ' ';
        t[6] = '1' + i;
        line(DISK_Y + i, 1, t, 0);
        line(DISK_Y + i, 13, dsk[i].sectors ? disk[i] : "(empty)", 0);
        if (dsk[i].sectors && dsk[i].ro)
            line(DISK_Y + i, COLS - 12, " (read only)", 0);
    }
    line(CART_Y, 2, "Cartridge:", 0);
    line(CART_Y, 13, cart[0] ? cart : "(none)", 0);
}

/* An action or a file, if it is on the screen */
static void show_row(u8 r)
{
    char t[COLS];
    const char *s = "";
    u8 y, i;

    if (r < N_DO) {
        y = ACT_Y + r;
        switch (r) {
        case DO_GO:     s = started ? "[Resume]" : "[Start]"; break;
        case DO_RESET:  s = "[Reset]"; break;
        case DO_NOCART: s = "[Remove the cartridge]"; break;
        case DO_AMS:    s = ams_want == 2 ? "[AMS memory: 1M]" : ams_want ? "[AMS memory: 512K]"
                                                               : "[AMS memory: 128K]"; break;
        default:        s = (OVERDRIVE & 1) ? "[Overdrive: ON]" : "[Overdrive: off]"; break;
        }
    } else {
        y = r - N_DO - top;
        if (y >= LIST_N)
            return;
        y += LIST_Y;
        if (r < rows()) {
            const struct entry *e = &ent[order[r - N_DO]];
            i = 0;
            if (e->kind == F_DIR || e->kind == F_UP)
                t[i++] = '<';
            s = e->name;
            while (*s)
                t[i++] = *s++;
            if (e->grouped)
                --i;
            if (e->kind == F_DIR || e->kind == F_UP)
                t[i++] = '>';
            t[i] = 0;
            s = t;
        }
    }
    line(y, 2, s, r == cursor && r < rows());
}

/* 1 = the files had to scroll */
static u8 scroll(void)
{
    u8 at = cursor - N_DO;
    if (cursor < N_DO || (at >= top && at < top + LIST_N))
        return 0;
    top = at < top ? at : at - LIST_N + 1;
    return 1;
}

static void show_list(void)
{
    u8 i;
    scroll();
    for (i = 0; i < N_DO; ++i)
        show_row(i);
    for (i = 0; i < LIST_N; ++i)
        show_row(N_DO + top + i);
}

static void show_all(void)
{
    u8 y;
    line(0, 0, "        Classic99 for the Phoenix", 1);
    for (y = 1; y < 30; ++y)
        line(y, 0, "", 0);
    line(HELP_Y, 0, started ? " TAB=files/menu  ENTER=select  ESC=back"
                            : " TAB=files/menu  ENTER=select  ESC=start", 0);
    line(HELP_Y + 1, 0, " 1-3=choose drive  0=eject  F5=read card", 0);
    line(HELP_Y + 2, 0, " ALT-F12=this menu  ALT-F11=Overdrive", 0);
    if (msg)
        message(msg);
    show_info();
    show_list();
}

/* ------------------------------------------------------------------------ */
/* The directory */

static char upper(char c)
{
    return c >= 'a' && c <= 'z' ? c - 32 : c;
}

static u8 len(const char *s)
{
    u8 n = 0;
    while (s[n])
        ++n;
    return n;
}

static u8 same(const char *a, const char *b)
{
    while (*a && upper(*a) == upper(*b)) {
        ++a;
        ++b;
    }
    return upper(*a) == upper(*b);
}

static u8 before(const struct entry *a, const struct entry *b)
{
    const char *p = a->name, *q = b->name;
    char x, y;
    if ((a->kind <= F_UP) != (b->kind <= F_UP))
        return a->kind <= F_UP;
    if (a->kind == F_UP || b->kind == F_UP)
        return a->kind == F_UP;
    for (;;) {
        x = upper(*p++);
        y = upper(*q++);
        if (x != y)
            return x < y;
        if (x == 0)
            return 0;
    }
}

static u8 is_part(u8 kind)
{
    return kind >= F_C;
}

/* Both are parts of one cartridge: the names but for the last letter */
static u8 same_cart(const struct entry *a, const struct entry *b)
{
    const char *p = a->name, *q = b->name;
    if (!is_part(a->kind) || !is_part(b->kind))
        return 0;
    while (p[1] && q[1]) {
        if (upper(*p) != upper(*q))
            return 0;
        ++p;
        ++q;
    }
    return p[1] == q[1];                /* both 0 */
}

/* Put de.name in e, without .BIN; 0 = it isn't for the list */
static u8 classify(struct entry *e)
{
    u8 n = len(de.name), i, k;

    if (de.attr & A_DIR)
        k = F_DIR;
    else {
        if (n < 5 || de.size == 0)
            return 0;
        k = same(de.name + n - 4, ".DSK");
        if (!k && !same(de.name + n - 4, ".BIN"))
            return 0;
        n -= 4;
        de.name[n] = 0;
        if (k) {
            de.name[n] = '.';           /* shown as it is */
            n += 4;
            k = de.attr & 1 ? F_DSKRO : F_DSK;
        } else if (same(de.name, "994AROM") || same(de.name, "994AGROM") || same(de.name, "SPCHROM"))
            return 0;
        else {
            k = F_RAW;
            if (n > 1)
                switch (upper(de.name[n - 1])) {
                case 'C': k = F_C; break;
                case 'D': k = F_D; break;
                case 'G': k = F_G; break;
                case '8': k = F_8; break;
                case 'E': if (de.size == 4096) k = F_E; break;
                case '3': case '9': k = F_INV; break;
                }
        }
    }
    e->kind = k;
    e->ro = de.attr & 1;
    e->grouped = 0;
    e->clus = de.clus;
    e->size = de.size;
    if (n > NAME_N - 1) {               /* keep the letter that matters */
        de.name[NAME_N - 3] = '~';
        de.name[NAME_N - 2] = de.name[n - 1];
        n = NAME_N - 1;
    }
    for (i = 0; i < n; ++i)
        e->name[i] = de.name[i];
    e->name[n] = 0;
    return 1;
}

static void read_dir(void)
{
    u8 i, j, r, lo, hi, mid;
    struct entry *e;

    n_ent = n_order = 0;
    full = 0;
    if (depth) {
        e = &ent[n_ent];
        e->kind = F_UP;
        e->grouped = 0;
        e->name[0] = e->name[1] = '.';
        e->name[2] = 0;
        order[0] = 0;
        n_ent = 1;
    }
    dir_open(dir_clus[depth]);
    while ((r = dir_next()) == 1) {
        if (n_ent == MAX_E) {
            full = 1;
            break;
        }
        e = &ent[n_ent];
        if (!classify(e))
            continue;
        lo = 0;                         /* after the last not behind it */
        hi = n_ent;
        while (lo < hi) {
            mid = (u8)((u16)(lo + hi) >> 1);
            if (before(e, &ent[order[mid]]))
                hi = mid;
            else
                lo = mid + 1;
        }
        for (i = n_ent; i > lo; --i)
            order[i] = order[i - 1];
        order[lo] = n_ent++;
    }
    /* Leave the groups' other files out */
    j = 0;
    for (i = 0; i < n_ent; ++i) {
        u8 k = j, dup = 0;
        e = &ent[order[i]];
        while (is_part(e->kind) && k > 0) {
            struct entry *f = &ent[order[--k]];
            u8 q, m = len(e->name) - 1;
            if (same_cart(e, f)) {
                f->grouped = 1;
                dup = 1;
                break;
            }
            for (q = 0; q < m && upper(e->name[q]) == upper(f->name[q]); ++q)
                ;
            if (q < m)                  /* another name: no more before it */
                break;
        }
        if (!dup)
            order[j++] = order[i];
    }
    n_order = j;
    if (r == 2)
        message("Can't read the card");
    else if (full)
        message("Too many files: not all are shown");
}

/* ------------------------------------------------------------------------ */
/* Loading */

static void clear_pages(u8 page, u8 n)
{
    while (n--) {
        WIN0 = page++;
        fill(WINDOW0, 4096, 0);
    }
}

/* The open file's next sectors from page on.  0 = it worked */
static u8 load_secs(u16 secs, u8 page)
{
    u8 *p = WINDOW0;
    u8 n = 16;

    WIN0 = page;
    while (secs--) {
        if (file_next(p))
            return 1;
        p += 512;
        if (--n == 0) {
            p = WINDOW0;
            WIN0 = ++page;
            n = 16;
        }
    }
    return 0;
}

static u8 load(u32 clus, u32 size, u8 page)
{
    file_open(clus);
    return load_secs((u16)((size + 511) >> 9), page);
}

/* The first half of the speech ROM: at P_URAM, or P_SPCH if that is an
 * UberGROM's RAM.  The RAM is cleared. */
static void speech_at(u8 page)
{
    static u8 away;                     /* it is at P_SPCH */
    u8  i, from = away ? P_SPCH : P_URAM;
    u16 n, *d, *s;
    if (page == from)
        return;
    away = page == P_SPCH;
    for (i = 0; i < 2; ++i) {
        WIN0 = page + i;
        WIN1 = from + i;
        d = (u16 *)WINDOW0;
        s = (u16 *)WINDOW1;
        for (n = 4096; n; --n)
            *d++ = *s++;
    }
    if (page == P_SPCH)
        clear_pages(P_URAM, 2);
}

static u8 load_system(u32 dir)
{
    u32 rom = 0, grom = 0, gsize = 0, speech = 0;
    dir_open(dir);
    while (dir_next() == 1) {
        if (de.attr & A_DIR)
            continue;
        if (same(de.name, "994AROM.BIN") && de.size == 8192)
            rom = de.clus;
        if (same(de.name, "994AGROM.BIN") && de.size >= 0x5800 && de.size <= 24576UL) {
            grom = de.clus;
            gsize = de.size;
        }
        if (same(de.name, "SPCHROM.BIN") && de.size == 32768UL)
            speech = de.clus;
    }
    if (!rom || !grom)
        return 0;
    if (speech) {
        file_open(speech);
        if (load_secs(32, P_URAM) || load_secs(32, P_SPCH + 2))
            return 0;
    }
    return !load(rom, 8192, P_ROM) && !load(grom, gsize, P_GROM);
}

/* Put a disk in drive n (0-2) */
static u8 put_disk(u8 n, const char *name, u32 clus, u32 size, u8 ro)
{
    u8 r = dsk_insert(n + 1, clus, size, ro), i;
    for (i = 0; i < NAME_N - 1 && name[i]; ++i)
        disk[n][i] = name[i];
    disk[n][i] = 0;
    seat[n].dir = dir_clus[depth];
    seat[n].clus = clus;
    seat[n].size = size;
    for (i = 0; i < 3; ++i)             /* (it may have been in another drive) */
        seat[i].in = dsk[i].sectors != 0;
    message(r == 0 ? ro ? "Read-only: write protected" : ""
          : r == 1 ? "In too many pieces: copy it again" : "Not a disk: up to 400K");
    return r;
}

/* Is that file still there?  It is in de then. */
static u8 find(u32 dir, u32 clus, u32 size)
{
    dir_open(dir);
    while (dir_next() == 1)
        if (!(de.attr & A_DIR) && de.clus == clus && de.size == size)
            return 1;
    return 0;
}

static void put_back(void)
{
    struct seat *s;
    u8 i, k;
    for (i = 0; i < 3; ++i) {
        s = &seat[i];
        if (!s->in)
            continue;
        s->in = 0;
        if (!find(s->dir, s->clus, s->size))
            continue;
        for (k = 0; k < 8 && disk[i][k] && de.name[k] == disk[i][k]; ++k)
            ;
        if (k == 8 || de.name[k] == disk[i][k])
            s->in = dsk_insert(i + 1, de.clus, de.size, de.attr & 1) == 0;
    }
}

static void remove_cart(void)
{
    (void)SPI_CTRL;                     /* waits until no page is coming */
    CART = cart_has = 0;
    BANK_MASK = 0;
    crom.size = cgrom.size = cee.size = 0;
    clear_pages(P_CGROM, 5);
    speech_at(P_URAM);
    WIN0 = P_EE;
    fill(WINDOW0, 2048, 0);
    cart[0] = 0;
}

/* All its pages are read again */
static void cart_again(void)
{
    (void)SPI_CTRL;
    CART = 0;
    (void)FRAMES;                       /* that takes 64 clocks */
    (void)FRAMES;
    (void)FRAMES;
    (void)FRAMES;
    (void)FRAMES;
    (void)FRAMES;
    CART = cart_has;
}

static u8 gone(const struct cfile *f)
{
    return f->size && !find(f->dir, f->clus, f->size);
}

/* ------------------------------------------------------------------------ */
/* An AMS of 512K or 1M.  The SRAM's 32 frames hold 4K pages; the others are
 * in AMSPAGE.DAT.  Frames 2, 3 and A-F keep their own pages: the memory when
 * the mapper is off. */

static struct cfile ams_file;
static u8  ams_mode;                    /* as ams_want, since the last start */
static u8  ams_fail;                    /* the TI waits for a page */
static u8  ams_hand;                    /* the next frame to give up */
static u8  ams_page_in[32];
static u8  ams_saved[32];               /* a bit a page: it is in the file */

#define RAM_AT(r) ((r) == 2 || (r) == 3 || ((r) >= 10 && (r) < 16))

static void find_ams(u32 dir)
{
    dir_open(dir);
    while (dir_next() == 1)
        if (!(de.attr & A_DIR) && de.size >= 524288UL && same(de.name, "AMSPAGE.DAT")) {
            if (!(de.attr & 1) && file_whole(de.clus, de.size >> 9, &ams_file.sec)) {
                ams_file.dir = dir;
                ams_file.clus = de.clus;
                ams_file.size = de.size;
            }
            return;
        }
}

static u8 *ams_frame(u8 f)
{
    WIN0 = f >> 1;
    return f & 1 ? WINDOW0 + 4096 : WINDOW0;
}

/* The frame to give up next: no register points at it, and it wasn't used
 * since the hand came by */
static u8 ams_pick(void)
{
    u8  mapped[32], r, f;
    u16 v;
    for (f = 0; f < 32; ++f)
        mapped[f] = RAM_AT(f);
    for (r = 2; r < 16; ++r) {
        v = AMS_REG(r);
        if (RAM_AT(r) && (v & AMS_THERE))
            mapped[(v >> 8) & 31] = 1;
    }
    for (f = ams_hand; ; f = (f + 1) & 31) {
        if (mapped[f])
            continue;
        AMS_SEL = f;
        if (!(AMS_TAG & AMS_USED))
            break;
        AMS_SEL = 0x100 | f;
    }
    ams_hand = f;
    return f;
}

/* Is it like its file?  Write it if not.  0 = it couldn't */
static u16 ams_clean(u8 f)
{
    u8 page = ams_page_in[f];
    AMS_SEL = f;
    if (AMS_TAG & AMS_DIRTY) {
        if (sd_write8(ams_file.sec + ((u16)page << 3), ams_frame(f)))
            return 0;
        ams_saved[page >> 3] |= 1 << (page & 7);
        AMS_TAG = ((u16)f << 8) | page;
    }
    return 1;
}

/* Get the pages that the registers want.  0 = it can't */
static u16 ams_pages(void)
{
    u8  r, f, page;
    u16 v;

    if (!ams_file.sec || (SPI_CTRL & CARD_OUT))
        return 0;
    for (r = 2; r < 16; ++r) {
        v = AMS_REG(r);
        if (!RAM_AT(r) || (v & AMS_THERE))
            continue;
        page = (u8)v;
        if (ams_mode == 1)
            page &= 0x7F;
        for (f = 0; f < 32 && ams_page_in[f] != page; ++f)
            ;
        if (f == 32) {
            f = ams_pick();
            if (!ams_clean(f))
                return 0;
            if (!(ams_saved[page >> 3] & (1 << (page & 7))))
                fill(ams_frame(f), 2048, 0);
            else if (sd_read8(ams_file.sec + ((u16)page << 3), ams_frame(f)))
                return 0;               /* (the same frame is next, then) */
            ams_page_in[f] = page;
            AMS_TAG = ((u16)f << 8) | page;
            ams_hand = (f + 1) & 31;
        }
        AMS_REG(r) = 0x20 | f;
    }
    /* The next one that goes: written now, the card is busy with it while
     * the TI runs */
    ams_clean(ams_pick());
    if (cart_has & (C_PAGED | C_UBER))
        sd_ready();
    return 1;
}

/* UberGROM's EEPROM to its file */
static void save_ee(void)
{
    u8 i, *p = WINDOW0;
    if (!cee.size || !cee.sec || (SPI_CTRL & CARD_OUT))
        return;
    WIN0 = P_EE;
    for (i = 0; i < 8; ++i) {
        sd_write(cee.sec + i, p);
        p += 512;
    }
}

/* UberGROM's flash controller: 0-FF a buffer, 100 the 256 bytes in the 8K,
 * 101 the command, 102 its inverse, 103 the result, 104 the 8K */
static void flash_cmd(void)
{
    u8 *f = WINDOW1 + 0x1C00, *b = WINDOW1 + 0x1E00;
    u8 cmd, r = 3, i;
    u32 sec;

    WIN1 = P_URAM + 1;
    cmd = f[0x101];
    if ((cmd ^ f[0x102]) == 0xFF && (cmd == 0x31 || cmd == 0xD2) && f[0x100] < 32
        && f[0x104] < 15 && ((u32)f[0x104] << 13) < cgrom.size) {
        sec = cgrom.sec;
        if (!sec)
            r = 2;
        else {
            sec += ((u16)f[0x104] << 4) + (f[0x100] >> 1);
            if (!sd_read(sec, b)) {
                u8 *q = f[0x100] & 1 ? b + 256 : b;
                i = 0;
                do {
                    q[i] = cmd == 0x31 ? 0xFF : q[i] & f[i];
                } while (++i);
                if (!sd_write(sec, b))
                    r = 0;
                cart_again();
            }
        }
    }
    f[0x103] = r;
    if (cmd == 0xD2)
        fill(f, 128, 0xFFFF);
}

static void mount(void)
{
    u8 r, out = (SPI_CTRL & CARD_OUT) != 0;

    message("Reading the card...");
    n_ent = n_order = 0;
    depth = 0;
    dir_clus[0] = 0;
    cursor = top = 0;
    mounted = 0;
    if (out)
        for (r = 1; r <= 3; ++r)
            dsk_eject(r);
    r = fat_mount();
    if (r) {
        message(r == 1 ? ((SPI_CTRL & CARD_IN) ? "The SD card doesn't answer" : "No SD card")
              : r == 2 ? "Can't read the card" : "The card isn't FAT16 or FAT32");
        return;
    }
    mounted = 1;
    if (!sys_ok) {
        dir_open(0);
        while (dir_next() == 1)
            if ((de.attr & A_DIR) && same(de.name, "TI99")) {
                dir_clus[1] = de.clus;
                depth = 1;
                break;
            }
        if (depth)
            sys_ok = load_system(dir_clus[1]);
        if (!sys_ok)
            sys_ok = load_system(0);
    } else {
        dir_open(0);
        while (dir_next() == 1)
            if ((de.attr & A_DIR) && same(de.name, "TI99")) {
                dir_clus[1] = de.clus;
                depth = 1;
                break;
            }
    }
    if (out || !started)
        put_back();
    if (!ams_mode) {
        ams_file.sec = ams_file.size = 0;
        if (depth)
            find_ams(dir_clus[1]);
        if (!ams_file.size)
            find_ams(0);
    } else if (gone(&ams_file))
        ams_file.sec = 0;               /* (the memory is lost) */
    message("");
    if (out && cart_has) {
        if (gone(&crom) || gone(&cgrom) || gone(&cee)) {
            remove_cart();
            started = 0;
            message("The cartridge's file isn't there");
        } else {
            cart_again();
            if (started && (crom.size || cgrom.size))
                message("The card was out: better [Reset]");
        }
    }
    if (!sys_ok)
        message("994AROM.BIN, 994AGROM.BIN not found");
    read_dir();
}

/* Its place on the card, for the hardware; 0: in pieces */
static u8 paged(struct cfile *f, const struct entry *e)
{
    if (!file_whole(e->clus, (e->size + 511) >> 9, &f->sec)) {
        remove_cart();
        message("In pieces on the card: copy it again");
        return 0;
    }
    f->dir = dir_clus[depth];
    f->clus = e->clus;
    f->size = e->size;
    return 1;
}

static u8 all_ff(const u8 *p, u16 n)
{
    while (n--)
        if (*p++ != 0xFF)
            return 0;
    return 1;
}

/* Load the cartridge at order[o] and the files that go with it.  1 = ok */
static u8 load_cart(u8 o)
{
    struct entry *e = &ent[order[o]], *c = 0, *d = 0, *g = 0, *ee = 0, *f;
    u8  i;
    u16 last, i2, has = 0;              /* (pages - 1: 65536 of them fit) */
    u32 at;
    u8  *w = WINDOW0;

    for (i = 0; i < n_ent; ++i) {
        f = &ent[i];
        if (f != e && !same_cart(e, f))
            continue;
        switch (f->kind) {
        case F_G:   g = f; break;
        case F_D:   d = f; break;
        case F_E:   ee = f; break;
        case F_INV: message("Inverted ROMs (3, 9) are not supported"); return 0;
        default:    if (!c || f->kind == F_8) c = f; break;
        }
    }
    if (!g && ee && !c) {               /* only a name that ends in E */
        c = ee;
        ee = 0;
    }
    if (!c && d) {                      /* a D alone: a plain ROM */
        c = d;
        d = 0;
    }
    if (g)
        has = g->size > 40960UL || ee ? C_UBER : C_GROM;
    if (g && g->size > 131072UL) {
        message("GROM over 128K");
        return 0;
    }
    if (c && c->size > 536870912UL) {
        message("ROM over 512M");
        return 0;
    }
    if (d && (c->size > 8192 || d->size > 8192)) {
        message("Too big for ROMs C and D");
        return 0;
    }

    message("Loading...");
    remove_cart();
    if (has & C_GROM) {
        if (load(g->clus, g->size, P_CGROM))
            goto bad;
    } else if (g) {
        if (!paged(&cgrom, g))
            return 0;
        at = sd_addr(cgrom.sec);
        GROM_AT = (u16)(at >> 16);
        GROM_AT_L = (u16)at;
        if (g->ro)
            cgrom.sec = 0;
        speech_at(P_SPCH);
        WIN0 = P_URAM + 1;              /* the flash's buffer */
        fill(WINDOW0 + 0x1C00, 128, 0xFFFF);
        if (ee) {
            if (!paged(&cee, ee))
                return 0;
            if (ee->ro)
                cee.sec = 0;
            if (load(ee->clus, 4096, P_EE))
                goto bad;
            if (all_ff(w, 4096)) {      /* a new one: as the firmware does */
                w[0] = 0;
                w[5] = 0x11;
                w[13] = 0xEE;
                w[6] = 0x12;
                w[14] = 0xED;
            }
        }
    }
    if (c) {
        has |= C_ROM;
        last = (u16)((c->size - 1) >> 13);
        if (d)
            last = 1;
        last |= last >> 1;              /* up to a power of 2 */
        last |= last >> 2;
        last |= last >> 4;
        last |= last >> 8;
        if (last > (has & C_UBER ? 15 : 31)) {  /* from the card, as it is needed */
            if (!paged(&crom, c))
                return 0;
            has |= C_PAGED;
            at = sd_addr(crom.sec);
            ROM_AT = (u16)(at >> 16);
            ROM_AT_L = (u16)at;
            WIN1 = P_CROM;
            if (sd_read(crom.sec, WINDOW1))
                goto bad;
            if (c->size > 33554432UL) {
                has = (has & ~(C_GROM | C_UBER)) | C_GIGA;
                speech_at(P_URAM);
                WIN1 = P_CROM;
                /* 128M, 256M, 512M: its last 256 bytes are GROM */
                if (last >= 16383 && c->size == ((u32)last + 1) << 13) {
                    if (sd_read(crom.sec + (c->size >> 9) - 1, WINDOW1 + 512))
                        goto bad;
                    WIN0 = P_EE;
                    for (i2 = 0; i2 < 256; ++i2)
                        w[i2] = WINDOW1[768 + i2];
                }
            }
        } else {
            clear_pages(P_CROM, (u8)(last + 1));
            if (load(c->clus, c->size, P_CROM))
                goto bad;
            WIN1 = P_CROM;
        }
        if ((c->kind == F_RAW || c->kind == F_E) && WINDOW1[0] != 0xAA) {
            remove_cart();
            message("Not a cartridge ROM");
            return 0;
        }
        if (d) {                        /* half a bank: C's first 4K stay */
            WIN0 = P_CROM;
            WIN1 = P_CROM + 1;
            if (d->size <= 4096) {
                u16 *s = (u16 *)WINDOW0, *t = (u16 *)WINDOW1, k;
                for (k = 2048; k; --k)
                    *t++ = *s++;
                file_open(d->clus);
                for (k = 0; k < (u16)d->size; k += 512)
                    if (file_next(WINDOW1 + 4096 + k))
                        goto bad;
            } else if (load(d->clus, d->size, P_CROM + 1))
                goto bad;
        }
        BANK_MASK = last;
    }
    if (sd_addr(1) != 1)
        has |= C_BYTES;
    CART = cart_has = has;
    for (i = 0; e->name[i]; ++i)
        cart[i] = e->name[i];
    if (e->grouped)
        --i;
    cart[i] = 0;
    message("");
    return 1;
bad:
    remove_cart();
    message("Can't read the file");
    return 0;
}

/* As if the power was off: no program may look like it is still there */
static void clear_ram(void)
{
    u8 i;
    clear_pages(P_AMS, 16);
    fill((void *)0xC000, 128, 0);
    ams_mode = mounted ? ams_want : 0;
    ams_fail = ams_hand = 0;
    AMS_MODE = ams_mode == 0 ? 0 : ams_mode == 1 ? 3 : 1;
    for (i = 0; i < 32; ++i) {
        ams_page_in[i] = i;
        ams_saved[i] = 0;
        AMS_TAG = ((u16)i << 8) | i;
        if (i < 16)
            AMS_REG(i) = 0x20 | i;
    }
}

/* ------------------------------------------------------------------------ */

static void vdp_reg(u8 r, u8 v)
{
    VDP_ADDR = (u16)v << 8;
    VDP_ADDR = (u16)(r | 0x80) << 8;
}

/* The F18A's reset leaves its palette alone.  [Reset] is to start with the
 * 9918A's colours: palette 0, as in ../../rtl/f18a/f18a_color.vhd.  The reset
 * that follows locks the F18A again and clears the registers. */
static const u16 pal0[16] = {
    0x000, 0x000, 0x2C3, 0x5D6, 0x54F, 0x76F, 0xD54, 0x4EF,
    0xF54, 0xF76, 0xDC3, 0xED6, 0x2B2, 0xC5C, 0xCCC, 0xFFF
};

static void palette(void)
{
    u8 i;

    (void)VDP_STAT;                     /* the next is a first byte */
    vdp_reg(57, 0x1C);                  /* unlock */
    vdp_reg(57, 0x1C);
    vdp_reg(50, 0);                     /* stop the GPU: it could write there too */
    vdp_reg(56, 0);
    vdp_reg(47, 0xC0);                  /* data to the palette, from 0 on */
    for (i = 0; i < 16; ++i) {
        VDP_DATA = pal0[i];
        VDP_DATA = pal0[i] << 8;
    }
}

/* From lib.s, with the TI stopped.  0: it goes on, 1: it is reset.  (Not a
 * u8: that comes back in R1's high byte with anything in the low one.) */
u16 menu(void)
{
    u8 k, r, go = 0;                    /* go: 1 resume, 2 reset */
    u8 why = (u8)WHY, cold = why & WHY_COLD;

    if (why & WHY_FLASH)
        flash_cmd();
    if (why & WHY_EE)
        save_ee();
    if (why & WHY_DSR)                  /* a program uses the disk */
        dsk_call();
    if ((why & WHY_AMS) && !ams_pages()) {
        ams_fail = 1;
        why |= WHY_MENU;
    }
    if (!(why & (WHY_MENU | WHY_COLD)))
        return 0;

    WHY = 0;
    if (cold) {
        started = 0;
        clear_ram();
        clear_pages(P_URAM, 2);             /* the speech ROM comes later, if there is one */
        clear_pages(P_SPCH + 2, 2);
        remove_cart();
        dsk_init();
        if (magic != MAGIC) {           /* the power was off */
            magic = MAGIC;
            for (r = 0; r < 3; ++r)
                seat[r].in = 0;
            ams_want = 0;
        }
    }
    new_cart = 0;
    msg = "";
    show_all();
    DISPLAY = 1;
    key_flush();
    if (cold || !mounted || (SPI_CTRL & CARD_OUT)) {
        mount();
        show_all();
    }

    if (SPI_CTRL & PAGE_ERR) {
        cart_again();
        message("The cartridge wasn't read: [Reset]");
    }

    if (ams_fail)
        message("AMS memory: the card isn't there");

    while (!go) {
        if (mounted && (SPI_CTRL & CARD_OUT)) {
            mounted = 0;
            for (r = 1; r <= 3; ++r)
                dsk_eject(r);
            n_ent = n_order = 0;
            cursor = top = 0;
            message("No SD card");
            show_info();
            show_list();
        }
        if (!mounted && (SPI_CTRL & (CARD_IN | CARD_OUT)) == (CARD_IN | CARD_OUT)) {
            r = (u8)FRAMES;             /* until it sits */
            while ((u8)((u8)FRAMES - r) < 20)
                ;
            mount();
            show_all();
        }
        k = key_get();
        if (!k)
            continue;
        r = cursor;
        switch (k) {
        case K_UP:   if (cursor) --cursor; else cursor = rows() - 1; break;
        case K_DOWN: if (cursor + 1 < rows()) ++cursor; else cursor = 0; break;
        case K_PGUP: cursor = cursor > LIST_N ? cursor - LIST_N : 0; break;
        case K_PGDN: cursor = cursor + LIST_N < rows() ? cursor + LIST_N : rows() - 1; break;
        case K_HOME: cursor = 0; break;
        case K_END:  cursor = rows() - 1; break;
        case K_TAB:                     /* the actions or the files, as they are */
            if (cursor >= N_DO) {
                back = cursor;
                cursor = 0;
            } else if (n_order) {
                cursor = N_DO + top;
                if (back > cursor && back < cursor + LIST_N && back < rows())
                    cursor = back;
            }
            break;
        case K_F5:
            mount();
            show_all();
            continue;
        case K_BS:
            if (mounted && depth) {
                --depth;
                read_dir();
                cursor = N_DO;
                top = 0;
                show_all();
            }
            continue;
        case K_ESC:
            go = started ? 1 : 2;
            break;
        case '1': case '2': case '3':
            drive = k - '1';
            show_info();
            continue;
        case '0':
            if (dsk[drive].sectors)
                dsk_eject(drive + 1);
            seat[drive].in = 0;
            message("");
            show_info();
            continue;
        case K_SPACE:
        case K_ENTER:
            if (cursor >= N_DO) {
                const struct entry *e = &ent[order[cursor - N_DO]];
                if (e->kind == F_UP || e->kind == F_DIR) {
                    if (e->kind == F_UP)
                        --depth;
                    else if (depth + 1 < DEPTH)
                        dir_clus[++depth] = e->clus;
                    message("");
                    read_dir();
                    cursor = n_order ? N_DO : 0;
                    top = 0;
                    show_all();
                } else if (e->kind == F_DSK || e->kind == F_DSKRO) {
                    message("");
                    put_disk(drive, e->name, e->clus, e->size, e->kind == F_DSKRO);
                    show_info();
                } else {
                    if (load_cart(cursor - N_DO)) {
                        new_cart = 1;
                        message(started ? "Loaded: [Reset] starts it" : "Loaded: ESC starts it");
                    }
                    show_info();
                }
                break;
            }
            switch (cursor) {
            case DO_GO:     go = started ? 1 : 2; break;
            case DO_RESET:  go = 2; break;
            case DO_NOCART:
                remove_cart();
                show_info();
                message("Removed: now [Reset] or ESC");
                break;
            case DO_AMS:
                if (!ams_file.size) {
                    message("No AMSPAGE.DAT (1M, in one piece)");
                    break;
                }
                if (++ams_want > (ams_file.size >= 1048576UL ? 2 : 1))
                    ams_want = 0;
                show_row(DO_AMS);
                message(ams_want == ams_mode ? "" : "Changes at the next start or [Reset]");
                break;
            case DO_SPEED:  OVERDRIVE = (OVERDRIVE & 1) ^ 1; show_row(DO_SPEED); break;
            }
            break;
        default:                        /* a letter: the next with it */
            if (n_order) {
                u8 i, at = cursor < N_DO ? n_order - 1 : cursor - N_DO;
                for (i = 0; i < n_order; ++i) {
                    if (++at == n_order)
                        at = 0;
                    if (upper(ent[order[at]].name[0]) == (char)k) {
                        cursor = N_DO + at;
                        break;
                    }
                }
            }
        }
        if (go && !sys_ok) {
            go = 0;
            message("994AROM.BIN, 994AGROM.BIN not found");
        }
        if (go == 2 && ams_want && !ams_file.sec)
            ams_want = 0;
        if (go == 2 && ams_want == 2 && ams_file.size < 1048576UL)
            ams_want = 1;
        if (go == 1 && ams_fail) {
            if (ams_pages())
                ams_fail = 0;
            else {
                go = 0;
                message(ams_file.sec ? "AMS memory: put the card back" : "The AMS memory is lost: [Reset]");
            }
        }
        if (cursor != r) {
            if (scroll())
                show_list();
            else {
                show_row(r);
                show_row(cursor);
            }
        }
    }
    /* a new cartridge finds clear memory */
    if (go == 2 && (new_cart || ams_want != ams_mode || ams_fail))
        clear_ram();
    if (go == 2)
        palette();
    key_released();
    DISPLAY = 0;
    started = 1;
    return go - 1;
}
