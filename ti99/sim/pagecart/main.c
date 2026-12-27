/* Test cartridge for the pages from the SD card: ROM only, UberGROM and
 * Gigacart.  Every ROM page has this program, its kind, and from 7700 on a
 * row of numbers of its own.  Results on the screen; it goes on for ever. */
typedef unsigned char u8;
typedef unsigned int u16;
#define VDPWD (*(volatile u8 *)0x8C00)
#define VDPWA (*(volatile u8 *)0x8C02)
#define VDPST (*(volatile u8 *)0x8802)
#define W(a)  (*(volatile u16 *)(a))
#define KIND  W(0x7700)         /* 0 ROM only, 1 UberGROM, 2 Gigacart */
#define MASK  W(0x7702)
#define PAGE  W(0x7704)
#define ROW   0x7710
#define N_ROW 1144              /* words */

void bank(u16 page);
u16  look(u16 p, u16 want, u16 n);

static void at(u16 a)
{
    VDPWA = (u8)a;
    VDPWA = (u8)(a >> 8) | 0x40;
}

static void put(const char *s)
{
    while (*s)
        VDPWD = *s++;
}

static void hex(u16 v)
{
    u8 i;
    for (i = 0; i < 4; ++i) {
        u8 d = (u8)(v >> 12);
        VDPWD = d < 10 ? '0' + d : 'A' - 10 + d;
        v <<= 4;
    }
}

static void show(u16 row, const char *name, u16 v)
{
    at(row * 32 + 1);
    put(name);
    at(row * 32 + 20);
    hex(v);
}

static void result(u16 row, const char *name, u16 bad)
{
    at(row * 32 + 1);
    put(name);
    at(row * 32 + 20);
    if (bad) {
        put("BAD ");
        hex(bad);
    } else
        put("OK      ");
}

/* UberGROM: the base is in the address */
static void gset(u16 a)
{
    *(volatile u8 *)0x9C02 = (u8)(a >> 8);
    *(volatile u8 *)0x9C02 = (u8)a;
}
#define GRD(base)    (*(volatile u8 *)(0x9800 + ((base) << 2)))
#define GWD(base, d) (*(volatile u8 *)(0x9C00 + ((base) << 2)) = (d))

/* A page of the ROM: its number and k words of its row */
static u16 rom_page(u16 p, u16 r)
{
    u16 o = r & 1023;           /* (120 words: to 1143) */
    bank(p);
    if (PAGE != p)
        return 0x8000 | (PAGE & 0x3FFF);
    return look(ROW + (o << 1), p * 0x6C1B + o * 0x1235, 120);
}

/* A page of the GROM: 48 bytes from o on */
static u16 grom_page(u16 n, u16 o)
{
    u16 bad = 0;
    u8 k;
    o &= 0x1E7F;                /* (the last 256 are the flash test's) */
    gset(0x8000 + o);
    for (k = 48; k; --k) {
        if (GRD(n) != (u8)(n * 37 + o * 91 + (o >> 8) * 13))
            ++bad;
        ++o;
    }
    return bad;
}

static u16 ram(void)
{
    u16 i, bad = 0;
    gset(0x8123);                       /* the console's GROMs are one ahead */
    i = *(volatile u8 *)0x9802 << 8;
    i |= *(volatile u8 *)0x9802;
    if (i != 0x8124) ++bad;
    gset(0x8123);
    GRD(2);
    i = *(volatile u8 *)0x9802 << 8;
    i |= *(volatile u8 *)0x9802;
    if (i != 0x8125) ++bad;
    gset(0xA000);
    for (i = 0; i < 0x2000; ++i)
        GWD(2, (u8)(i + (i >> 8)));
    gset(0xA000);
    for (i = 0; i < 0x2000; ++i)        /* 1C00 on: nothing */
        GWD(3, (u8)(~i - (i >> 7)));
    gset(0xA000);
    for (i = 0; i < 0x2000; ++i)
        if (GRD(2) != (u8)(i + (i >> 8))) ++bad;
    gset(0xA000);
    for (i = 0; i < 0x2000; ++i)
        if (GRD(3) != (i < 0x1C00 ? (u8)(~i - (i >> 7)) : 0)) ++bad;
    return bad;
}

static void ee_key(u8 k)                /* 55, AA, 5A to base 15's FFFF */
{
    gset(0xFFFF);
    GWD(15, 0x55);
    gset(0xFFFF);
    GWD(15, 0xAA);
    gset(0xFFFF);
    GWD(15, k);
}

static u16 ee_get(u16 a)
{
    gset(0xC000 + a);
    return GRD(0);
}

static void ee_put(u16 a, u8 d)
{
    gset(0xC000 + a);
    GWD(0, d);
}

/* Counts the starts in the EEPROM */
static u16 eeprom(u16 *starts)
{
    u16 bad = 0, n;
    if (ee_get(0) != 1 || ee_get(1) != 0xFE) bad |= 1;
    ee_put(0x210, 0x77);
    if (ee_get(0x210) == 0x77) bad |= 2;        /* it was locked */
    n = ee_get(0x200) << 8;
    n |= ee_get(0x201);
    if (((ee_get(0x202) << 8) | ee_get(0x203)) != (u16)~n)
        n = 0;                          /* the first time */
    ++n;
    ee_key(0x5A);
    ee_put(0x200, (u8)(n >> 8));
    ee_put(0x201, (u8)n);
    ee_put(0x202, (u8)~(n >> 8));
    ee_put(0x203, (u8)~n);
    if (ee_get(0x201) != (u8)n) bad |= 4;
    /* Rolling over the 8K: base 1 has GROM page 1 at 8000, RAM at A000 */
    ee_put(1, 0xFA);
    ee_put(0, 5);
    gset(0xBFFF);
    GRD(2);
    if (GRD(0) != 5) bad |= 8;          /* C000: the EEPROM's first byte */
    ee_put(0, 1);
    ee_put(1, 0xFE);
    gset(0xBFFF);
    GRD(2);
    gset(0xF800);
    if (GRD(15) != 1) bad |= 16;        /* always there */
    ee_key(0);                          /* locked again */
    ee_put(0x210, 0x77);
    if (ee_get(0x210) == 0x77) bad |= 32;
    *starts = n;
    return bad;
}

static void flash(u8 cmd)               /* page 14, its last 256 bytes */
{
    gset(0xE100);
    GWD(15, 31);
    gset(0xE104);
    GWD(15, 14);
    gset(0xE101);
    GWD(15, cmd);
    GWD(15, ~cmd);
}

static u16 flash_test(u16 n)
{
    u16 i, bad = 0;
    flash(0x31);
    gset(0xE103);
    if (GRD(15) != 0) return 0x100;
    gset(0x9F00);
    for (i = 0; i < 256; ++i)
        if (GRD(14) != 0xFF) ++bad;
    gset(0xE000);
    for (i = 0; i < 256; ++i)
        GWD(15, (u8)(i * 3 + n));
    flash(0xD2);
    gset(0xE103);
    if (GRD(15) != 0) return 0x200;
    gset(0x9F00);
    for (i = 0; i < 256; ++i)
        if (GRD(14) != (u8)(i * 3 + n)) ++bad;
    gset(0xE104);                       /* there is no page 15 */
    GWD(15, 15);
    gset(0xE102);
    GWD(15, 0x2D);
    gset(0xE103);
    if (GRD(15) != 3) bad |= 0x400;
    return bad;
}

static u16 ticks(void)
{
    u16 l;
    gset(0xC020);
    l = GRD(1);
    return (GRD(1) << 8) | l;
}

static void frame(void)
{
    while (!(VDPST & 0x80)) ;
}

int main(void)
{
    u16 i, v, r, pass, bad, first, mask;
    at(0);
    for (i = 0; i < 768; ++i)
        VDPWD = ' ';
    at(33);
    put("PHOENIX PAGE TEST: ");
    put(KIND == 0 ? "ROM ONLY" : KIND == 1 ? "UBERGROM" : "GIGACART");
    mask = MASK;
    show(3, "LAST ROM PAGE", mask);
    if (KIND == 1) {
        result(5, "GROM RAM", ram());
        result(6, "EEPROM", eeprom(&v));
        show(7, "STARTS SO FAR", v);
        result(8, "FLASH", flash_test(v));
        frame();                        /* (an old flag) */
        frame();
        i = ticks();
        for (r = 6; r; --r)
            frame();
        i = ticks() - i;                /* 6 frames: 782 */
        result(9, "TIMER", (u16)(i - 772) > 20 ? i : 0);
    }
    if (KIND == 2) {
        gset(0x8000);
        v = GRD(0);
        gset(0x9F00);
        for (i = 0; i < 256; ++i) {
            if (i == 0 && GRD(0) != 0xAA) v = 0;
            else if (i == 240 && GRD(0) != 0x3C) v = 0;
            else if (i != 0 && i != 240) GRD(0);
        }
        result(5, "GROM", v != 0xAA);
    }
    bad = first = 0;
    r = 0xACE1;
    for (pass = 1; ; ++pass) {
        show(11, "PASS", pass);
        for (i = 0; i < 1024; ++i) {
            r = (r >> 1) ^ (r & 1 ? 0xB400 : 0);
            /* 512 in a row, 512 anywhere */
            v = i < 512 ? (i + (pass - 1) * 512) & mask : r & mask;
            if (rom_page(v, r)) {
                if (!bad++) first = v;
                result(14, "FIRST BAD PAGE", first);
                show(15, "ITS NUMBER", PAGE);
            }
            if (KIND == 1 && grom_page((r >> 8) % 15, r)) {
                if (!bad++) first = 0xF000 | ((r >> 8) % 15);
                result(14, "FIRST BAD PAGE", first);
            }
            if (!(i & 15)) {
                show(12, i < 512 ? "IN A ROW " : "ANYWHERE ", v);
                result(13, "BAD PAGES", bad);
            }
        }
    }
}
