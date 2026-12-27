/* Test cartridge for the TI-99/4A core: RAM, AMS, ROM banks, GROM, 9901.
 * Everything in the scratchpad; results on the screen. */
typedef unsigned char u8;
typedef unsigned int u16;
#define VDPWD (*(volatile u8 *)0x8C00)
#define VDPWA (*(volatile u8 *)0x8C02)
#define VDPRD (*(volatile u8 *)0x8800)
#define VDPST (*(volatile u8 *)0x8802)
#define GRMRD (*(volatile u8 *)0x9800)
#define GRMRA (*(volatile u8 *)0x9802)
#define GRMWA (*(volatile u8 *)0x9C02)
#define W(a)  (*(volatile u16 *)(a))
#define B(a)  (*(volatile u8 *)(a))

void ams(u16 on);
u16 timer(void);
u16 rows(u16 column);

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

static void result(u8 row, const char *name, u16 bad, u16 info)
{
    at((u16)row * 32 + 1);
    put(name);
    at((u16)row * 32 + 16);
    if (bad) {
        put("BAD ");
        hex(bad);
    } else
        put("OK      ");
    put(" ");
    hex(info);
}

/* The address itself, then its complement, in a..b */
static u16 ram(u16 a, u16 b)
{
    u16 p, bad = 0;
    p = a;
    do { W(p) = p ^ 0x5A5A; p += 2; } while (p != b);
    p = a;
    do { if (W(p) != (p ^ 0x5A5A)) ++bad; W(p) = ~p; p += 2; } while (p != b);
    p = a;
    do { if (W(p) != (u16)~p) ++bad; p += 2; } while (p != b);
    return bad;
}

static u16 bytes(void)          /* a byte write leaves the other alone */
{
    u16 bad = 0;
    W(0xA000) = 0x1234;
    B(0xA000) = 0x56;
    if (W(0xA000) != 0x5634) ++bad;
    B(0xA001) = 0x78;
    if (W(0xA000) != 0x5678) ++bad;
    return bad;
}

static u16 ams_test(u16 *pages)
{
    u16 p, bad = 0, n = 0;
    ams(0);
    if (W(0x4004) != 0) ++bad;          /* no registers yet */
    for (p = 0x20; p < 0x100; p += 0x20) /* unmapped: a mark in each page */
        W((p << 7) | 0x800) = 0;
    ams(1);
    for (p = 0; p < 16; ++p)
        W(0x4000 + (p << 1)) = p << 8;
    for (p = 0; p < 16; ++p)
        if (B(0x4000 + (p << 1)) != (u8)p) ++bad;
    ams(3);
    for (p = 0; p < 32; ++p) {          /* through 3000 */
        W(0x4006) = p << 8;
        W(0x3000) = 0xA500 | p;
        W(0x3FFE) = ~p;
    }
    for (p = 0; p < 32; ++p) {          /* and seen at E000 */
        W(0x401C) = (31 - p) << 8;
        if (W(0xE000) == (0xA500 | (31 - p)) && W(0xEFFE) == (u16)~(31 - p)) ++n;
    }
    ams(1);                             /* map off: the 32K as it was */
    if (W(0xA000) != 0xA50A || W(0x2000) != 0xA502 || W(0x3000) != 0xA503 || W(0xF000) != 0xA50F) ++bad;
    ams(0);
    *pages = n;
    return bad + (n != 32);
}

static u16 banks(u16 *n)
{
    u16 b, bad = 0, k = 0;
    for (b = 0; b < 32; ++b) {
        W(0x6000 + (b << 1)) = 0;       /* (all banks have this code) */
        if (W(0x7FFC) == b) ++k; else ++bad;
    }
    for (b = 32; b; ) {
        --b;
        W(0x6000 + (b << 1)) = 0;
        if (W(0x7FFC) != b) ++bad;
    }
    W(0x6000) = 0;
    *n = k;
    return bad;
}

static u16 gaddr(void)
{
    u16 h = GRMRA;
    return h << 8 | GRMRA;
}

static void gset(u16 a)
{
    GRMWA = (u8)(a >> 8);
    GRMWA = (u8)a;
}

static u16 grom(u16 *sum)
{
    u16 bad = 0, i, s = 0;
    gset(0x0000);
    if (GRMRD != 0xAA) bad |= 1;        /* the console's header */
    gset(0x1FFE);
    if (gaddr() != 0x1FFF) bad |= 2;
    gset(0x1FFF);                       /* wraps inside the chip */
    if (gaddr() != 0x0000) bad |= 4;
    gset(0x1FFF);
    i = GRMRD;
    if (GRMRD != 0xAA) bad |= 8;
    gset(0x0000);
    for (i = 0; i < 0x1800; ++i)
        s += GRMRD;
    *sum = s;
    if (gaddr() != 0x1801) bad |= 16;
    return bad;
}

static u16 vdp(void)
{
    u16 i, bad = 0;
    at(0x3000);
    for (i = 0; i < 1024; ++i)
        VDPWD = (u8)(i ^ (i >> 5));
    VDPWA = 0x00;
    VDPWA = 0x30;
    for (i = 0; i < 1024; ++i)
        if (VDPRD != (u8)(i ^ (i >> 5))) ++bad;
    return bad;
}

static u16 frame(void)                  /* loops from one interrupt flag to the next */
{
    u16 n = 0;
    while (!(VDPST & 0x80)) ;
    while (!(VDPST & 0x80)) ++n;
    return n;
}

int main(void)
{
    u16 i, v, t;
    at(0);
    for (i = 0; i < 768; ++i)
        VDPWD = ' ';
    at(34);
    put("PHOENIX TI-99/4A CORE TEST");
    result(12, "VDP RAM", vdp(), 0x0400);
    result(4, "RAM 2000", ram(0x2000, 0x4000), 0x2000);
    result(5, "RAM A000", ram(0xA000, 0x0000), 0x6000);
    result(6, "BYTES", bytes(), 0);
    i = ams_test(&v);
    result(8, "AMS PAGES", i, v);
    i = banks(&v);
    result(9, "ROM BANKS", i, v);
    i = grom(&v);
    result(11, "GROM", i, v);
    t = 0x3FFF - timer();
    /* 1000 x (DEC 10 + JNE 10 and 2 x 4 for the 8-bit ROM) / 64 = 437 */
    if (t < 200)
        result(14, "OVERDRIVE", 0, t);
    else
        result(14, "TIMER", (u16)(t - 436) > 3, t);
    result(15, "FRAME LOOPS", 0, frame());
    at(18 * 32 + 1);
    put("DONE.  KEYS, JOYSTICKS, ALPHA:");
    for (;;)                            /* rows by column; columns 6 and 7: joysticks */
        for (i = 0; i < 9; ++i) {
            at(20 * 32 + 1 + i * 3);
            v = rows(i) & 0xFF;
            for (t = 4; t < 8; t += 4) {
                u8 d = (u8)v >> 4;
                VDPWD = d < 10 ? '0' + d : 'A' - 10 + d;
                d = (u8)v & 15;
                VDPWD = d < 10 ? '0' + d : 'A' - 10 + d;
            }
        }
}
