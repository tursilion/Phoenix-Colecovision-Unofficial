/* SD card over the overlay's SPI ports */
#include "ti.h"

#define CMD(n)  (0x40 + (n))
#define ACMD41  (0x80 | CMD(41))

static u8 ctrl;
static u8 block_addr;           /* SDHC: sector numbers, not byte offsets */

static u8 xfer(u8 b)
{
    SPI_BYTE = b;
    return (u8)SPI_BYTE;        /* (waits for it) */
}

static void select(u8 on)
{
    ctrl = on ? ctrl | SPI_SELECT : ctrl & ~SPI_SELECT;
    SPI_CTRL = ctrl;
    xfer(0xFF);
}

/* Clock in bytes until one is (same) or isn't (!same) FF, or 2 seconds */
static u8 wait_ff(u8 same)
{
    u8 t = (u8)FRAMES, r;
    for (;;) {
        r = xfer(0xFF);
        if ((r == 0xFF) == same)
            return r;
        if ((u8)((u8)FRAMES - t) > 120)
            return r;
    }
}

static u8 send_cmd(u8 cmd, u32 arg)
{
    union { u32 l; u8 b[4]; } a;
    u8 n, r;

    if (cmd & 0x80) {
        cmd &= 0x7F;
        r = send_cmd(CMD(55), 0);
        if (r > 1)
            return r;
    }
    a.l = arg;
    select(0);
    select(1);
    if (cmd != CMD(0) && wait_ff(1) != 0xFF)
        return 0xFF;
    xfer(cmd);
    for (n = 0; n < 4; ++n)
#ifdef HOST_TEST
        xfer(a.b[3 - n]);
#else
        xfer(a.b[n]);
#endif
    xfer(cmd == CMD(0) ? 0x95 : cmd == CMD(8) ? 0x87 : 0x01);
    n = 10;
    do
        r = xfer(0xFF);
    while ((r & 0x80) && --n);
    return r;
}

static u8 start_card(void)
{
    u8 n, t, ocr[4], v2;

    for (n = 0; n < 10; ++n)    /* 80 clocks, not selected */
        xfer(0xFF);
    if (send_cmd(CMD(0), 0) != 1 && send_cmd(CMD(0), 0) != 1)
        return 1;
    v2 = send_cmd(CMD(8), 0x1AAUL) == 1;
    if (v2) {
        for (n = 0; n < 4; ++n)
            ocr[n] = xfer(0xFF);
        if (ocr[2] != 0x01 || ocr[3] != 0xAA)
            return 1;
    }
    t = (u8)FRAMES;
    while (send_cmd(ACMD41, v2 ? 0x40000000UL : 0UL) != 0)
        if ((u8)((u8)FRAMES - t) > 120)
            return 1;
    if (v2) {
        if (send_cmd(CMD(58), 0) != 0)
            return 1;
        for (n = 0; n < 4; ++n)
            ocr[n] = xfer(0xFF);
        block_addr = (ocr[0] & 0x40) != 0;
    } else if (send_cmd(CMD(16), 512) != 0)
        return 1;
    return 0;
}

u8 sd_init(void)
{
    u8 r;
    ctrl = SPI_SLOW;
    SPI_CTRL = ctrl | CARD_SEEN;
    block_addr = 0;
    if (!(SPI_CTRL & CARD_IN))
        return 1;
    r = start_card();
    select(0);
    ctrl = 0;
    SPI_CTRL = ctrl;
    return r;
}

/* Both try three times: a card may still be busy, and miss a command */

u8 sd_read(u32 sector, u8 *dst)
{
    u8 n = 3, r = 1;
    if (!block_addr)
        sector <<= 9;
    do {
        if (send_cmd(CMD(17), sector) == 0 && wait_ff(0) == 0xFE) {
            spi_read_block(dst);
            xfer(0xFF);         /* the CRC */
            xfer(0xFF);
            r = 0;
        }
        select(0);
    } while (r && --n && !(SPI_CTRL & CARD_OUT));
    return r;
}

u8 sd_write(u32 sector, const u8 *src)
{
    u8 n = 3, r = 1;
    if (!block_addr)
        sector <<= 9;
    do {
        if (send_cmd(CMD(24), sector) == 0) {
            xfer(0xFF);
            xfer(0xFE);
            spi_write_block(src);
            xfer(0xFF);         /* the CRC */
            xfer(0xFF);
            if ((xfer(0xFF) & 0x1F) == 0x05) {
                xfer(0xFF);     /* (it may take a moment to say it's busy) */
                xfer(0xFF);
                if (wait_ff(1) == 0xFF)
                    r = 0;
            }
        }
        select(0);
    } while (r && --n && !(SPI_CTRL & CARD_OUT));
    return r;
}

/* CMD12, in the middle of what the card sends */
static void stop_read(void)
{
    u8 n;
    xfer(CMD(12));
    for (n = 0; n < 4; ++n)
        xfer(0);
    xfer(0x01);
    xfer(0xFF);                 /* (a byte of the data may still come) */
    n = 10;
    while ((xfer(0xFF) & 0x80) && --n)
        ;
    wait_ff(1);
}

u8 sd_read8(u32 sector, u8 *dst)
{
    u8 n = 3, r = 1, k;
    if (!block_addr)
        sector <<= 9;
    do {
        if (send_cmd(CMD(18), sector) == 0) {
            u8 *p = dst;
            for (k = 8; k && wait_ff(0) == 0xFE; --k) {
                spi_read_block(p);
                p += 512;
                xfer(0xFF);     /* the CRC */
                xfer(0xFF);
            }
            r = k;
            stop_read();
        }
        select(0);
    } while (r && --n && !(SPI_CTRL & CARD_OUT));
    return r;
}

u8 sd_write8(u32 sector, const u8 *src)
{
    u8 n = 3, r = 1, k;
    if (!block_addr)
        sector <<= 9;
    do {
        if (send_cmd(CMD(25), sector) == 0) {
            const u8 *p = src;
            xfer(0xFF);
            for (k = 8; k; --k) {
                xfer(0xFC);
                spi_write_block(p);
                p += 512;
                xfer(0xFF);     /* the CRC */
                xfer(0xFF);
                if ((xfer(0xFF) & 0x1F) != 0x05)
                    break;
                xfer(0xFF);     /* (it may take a moment to say it's busy) */
                xfer(0xFF);
                if (wait_ff(1) != 0xFF)
                    break;
            }
            r = k;
            xfer(0xFD);         /* the end */
            xfer(0xFF);
        }
        select(0);
    } while (r && --n && !(SPI_CTRL & CARD_OUT));
    return r;
}

void sd_ready(void)
{
    select(1);
    wait_ff(1);
    select(0);
}

u32 sd_addr(u32 sector)
{
    return block_addr ? sector : sector << 9;
}
