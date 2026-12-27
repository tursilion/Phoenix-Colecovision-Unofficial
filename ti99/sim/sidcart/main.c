/* Test cartridge for the SID Master 99 card's chip: for the ears.  Each
 * step is on the screen; it goes on for ever. */
typedef unsigned char u8;
typedef unsigned int u16;
#define VDPWD (*(volatile u8 *)0x8C00)
#define VDPWA (*(volatile u8 *)0x8C02)
#define VDPST (*(volatile u8 *)0x8802)
#define PSG   (*(volatile u8 *)0x8400)
#define SID(n) (*(volatile u8 *)(0x5800 + ((n) << 1)))

void cru(u16 base);
void crurd(u16 base);

static const u16 scale[8] = {4389, 4927, 5530, 5859, 6577, 7382, 8286, 8779};   /* C4-C5 */

static void step(const char *s)
{
    u8 i;
    VDPWA = 0xA1;                       /* row 5 */
    VDPWA = 0x40;
    for (i = 30; i; --i)
        VDPWD = *s ? *s++ : ' ';
}

static void wait(u16 frames)
{
    while (frames--)
        while (!(VDPST & 0x80)) ;
}

static void quiet(void)
{
    u8 i;
    for (i = 0; i < 25; ++i)
        SID(i) = 0;
    PSG = 0x9F;
}

static void freq(u8 voice, u16 f)       /* voice: 0, 7, 14 */
{
    SID(voice) = (u8)f;
    SID(voice + 1) = (u8)(f >> 8);
}

/* A scale: the control register without its gate */
static void play(u8 voice, u8 ctl)
{
    u8 i;
    SID(24) = 15;
    SID(voice + 2) = 0;
    SID(voice + 3) = 8;
    SID(voice + 5) = 0x09;
    SID(voice + 6) = 0xA6;
    for (i = 0; i < 8; ++i) {
        freq(voice, scale[i]);
        SID(voice + 4) = ctl | 1;
        wait(10);
        SID(voice + 4) = ctl;
        wait(5);
    }
    wait(20);
    quiet();
}

int main(void)
{
    u16 i;
    u8 k;
    VDPWA = 0;
    VDPWA = 0x40;
    for (i = 0; i < 768; ++i)
        VDPWD = ' ';
    for (;;) {
        cru(0x0024);                    /* the keyboard's: the card is there */
        quiet();
        step("VOICE 1 TRIANGLE");
        play(0, 0x10);
        step("VOICE 2 SAWTOOTH");
        play(7, 0x20);
        step("VOICE 3 PULSE");
        play(14, 0x40);
        step("VOICE 1 NOISE");
        play(0, 0x80);

        step("SOUND CHIP A, THEN SID A");
        PSG = 0x8E;                     /* 440Hz */
        PSG = 0x0F;
        PSG = 0x90;
        wait(40);
        PSG = 0x9F;
        SID(24) = 15;
        SID(3) = 8;
        SID(6) = 0xF0;
        freq(0, 7382);
        SID(4) = 0x41;
        wait(40);
        quiet();
        wait(20);

        step("FILTER DOWN, UP");
        SID(23) = 0xF1;
        SID(24) = 0x1F;
        SID(6) = 0xF0;
        freq(0, 1845);
        SID(4) = 0x21;
        for (k = 255; k; --k) {
            SID(22) = k;
            wait(k & 1);
        }
        for (; k != 255; ++k) {
            SID(22) = k;
            wait(k & 1);
        }
        quiet();
        wait(20);

        step("CHORD");
        SID(24) = 15;
        for (k = 0; k < 21; k += 7) {
            SID(k + 5) = 0x9A;
            SID(k + 6) = 0xAA;
            freq(k, k == 0 ? 4389 : k == 7 ? 5530 : 6577);
            SID(k + 4) = 0x11;
        }
        wait(80);
        for (k = 0; k < 21; k += 7)
            SID(k + 4) = 0x10;
        wait(60);
        quiet();

        SID(24) = 15;
        SID(6) = 0xF0;
        freq(0, 7382);
        SID(4) = 0x11;
        step("CRU READ: TONE GOES ON");
        crurd(0x1E00);
        wait(60);
        step("CARD OFF: SILENCE");
        cru(0x1E00);
        wait(60);
        step("CARD ON: STILL SILENCE");
        cru(0x0024);
        wait(60);
        step("CARD OFF, WRITES: SILENCE");
        cru(0x1E00);
        SID(24) = 15;
        SID(6) = 0xF0;
        freq(0, 7382);
        SID(4) = 0x11;
        wait(60);
    }
}
