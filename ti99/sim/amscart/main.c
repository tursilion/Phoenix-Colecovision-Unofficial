/* Test cartridge for a big AMS (512K, 1M; 128K too): finds its size, fills
 * all of it, then goes on for ever with a page anywhere, looked at and
 * sometimes written anew.  The program is in ROM; a table of what each page
 * has is at 2000 (page 2). */
typedef unsigned char u8;
typedef unsigned int u16;
#define VDPWD (*(volatile u8 *)0x8C00)
#define VDPWA (*(volatile u8 *)0x8C02)
#define VDPST (*(volatile u8 *)0x8802)
#define W(a)  (*(volatile u16 *)(a))
#define REG(r) W(0x4000 + ((r) << 1))
#define SEED  ((volatile u16 *)0x2000)

void ams(u16 on);
void make(u16 *p, u16 first, u16 n);
u16  look(u16 *p, u16 first, u16 n);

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

static void show(u16 row, const char *name, u16 v)
{
    u8 i;
    at(row * 32 + 1);
    put(name);
    at(row * 32 + 22);
    for (i = 0; i < 4; ++i) {
        u8 d = (u8)(v >> 12);
        VDPWD = d < 10 ? '0' + d : 'A' - 10 + d;
        v <<= 4;
    }
}

static const u8 win[8] = {10, 11, 12, 13, 14, 15, 3, 10};

static u16 *map(u8 w, u16 p)
{
    REG(w) = p << 8;
    return (u16 *)((u16)w << 12);
}

int main(void)
{
    u16 i, n, bad = 0, r = 0xACE1, p, pass, s;
    u16 *a;
    at(0);
    for (i = 0; i < 768; ++i)
        VDPWD = ' ';
    at(33);
    put("PHOENIX AMS TEST");
    ams(0);
    W(0xA800) = 0x1234;                 /* what is there with the map off */
    W(0xFFFE) = 0x5678;
    W(0x3000) = 0x9ABC;
    ams(1);
    for (i = 0; i < 16; ++i)
        REG(i) = i << 8;
    ams(3);
    if (W(0xA800) != 0x1234 || W(0xFFFE) != 0x5678 || W(0x3000) != 0x9ABC) ++bad;
    for (i = 256; i; ) {                /* its size */
        a = map(10, --i);
        a[2047] = i;
    }
    for (n = 0; n < 256 && map(11, n)[2047] == n; ++n) ;
    show(3, "PAGES (4K)", n);
    for (p = 0; p < n; ++p)             /* fill it */
        if (p != 2) {
            SEED[p] = p * 0x0101 + 7;
            make(map(win[p & 7], p), SEED[p], 2048);
            show(4, "FILLED", p);
        }
    show(5, "BAD (MAP OFF)", bad);
    for (pass = 1; ; ++pass) {
        show(7, "PASS", pass);
        for (i = 0; i < 256; ++i) {
            r = (r >> 1) ^ (r & 1 ? 0xB400 : 0);
            p = r & (n - 1);
            if (r & 0x1000)             /* half of them near each other */
                p = (pass * 16 + (p & 31)) & (n - 1);
            if (p == 2)
                continue;
            a = map(win[(r >> 8) & 7], p);
            if (look(a, SEED[p], 2048)) {
                if (!bad++)
                    show(11, "FIRST BAD PAGE", p);
            }
            if ((r & 0x0C00) == 0) {
                s = SEED[p] + 0x3579;
                SEED[p] = s;
                make(a, s, 2048);
            }
            if (!(i & 7)) {
                show(8, "LOOKED AT", i);
                show(9, "BAD PAGES", bad);
            }
        }
        ams(1);                         /* off and on: page 2 is the table's */
        W(0x3002) = SEED[5];
        ams(3);
        REG(3) = 3 << 8;
        SEED[3] = SEED[3];
        if (W(0x3002) != SEED[5]) ++bad;
        make((u16 *)0x3000, SEED[3], 2048);
    }
}
