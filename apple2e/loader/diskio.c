/* Petit FatFs disk I/O for the Phoenix Apple IIe loader: SD card over the
 * loader's SPI port.  A NULL buffer forwards the data into the SRAM with
 * the hardware forward engine (at the address set with sram_target()).
 * disk_write_sector() writes a sector (for the disk images' changes).
 */

#include <string.h>
#include "pff/diskio.h"
#include "a2.h"

#define CMD0    0x40            /* GO_IDLE_STATE */
#define CMD8    (0x40 + 8)      /* SEND_IF_COND */
#define CMD16   (0x40 + 16)     /* SET_BLOCKLEN */
#define CMD12   (0x40 + 12)     /* STOP_TRANSMISSION */
#define CMD17   (0x40 + 17)     /* READ_SINGLE_BLOCK */
#define CMD18   (0x40 + 18)     /* READ_MULTIPLE_BLOCK */
#define CMD24   (0x40 + 24)     /* WRITE_BLOCK */
#define CMD55   (0x40 + 55)     /* APP_CMD */
#define CMD58   (0x40 + 58)     /* READ_OCR */
#define ACMD41  (0xC0 + 41)     /* SD_SEND_OP_COND (application command) */

static BYTE ctrl;               /* current A2_CTRL value */
static BYTE block_addr;         /* SDHC/SDXC: sector numbers, not byte offsets */

/* One-sector cache for buffered reads (directory and FAT), in the loader
 * RAM after the menu's directory listing.  Petit FatFs reads these a few bytes
 * at a time. */
#define CACHE ((BYTE *)0x6E00)
static DWORD cache_sector;
static BYTE cache_valid;

void __fastcall__ spi_read_block(BYTE *dst);
void __fastcall__ spi_write_block(const BYTE *src);

/* Where forwarded data goes in the SRAM (the address increments) */
void sram_target(DWORD a)
{
    A2_FWD_A0 = (BYTE)a;
    A2_FWD_A1 = (BYTE)(a >> 8);
    A2_FWD_A2 = (BYTE)(a >> 16);
}

/* Forget the cached sector (after a card change) */
void disk_forget(void)
{
    cache_valid = 0;
}

static BYTE xfer(BYTE b)
{
    A2_SPI_DATA = b;
    while (A2_CTRL & STAT_BUSY)
        ;
    return A2_SPI_DATA;
}

static void select(void)
{
    ctrl |= CTRL_SELECT;
    A2_CTRL = ctrl;
    xfer(0xFF);
}

static void deselect(void)
{
    ctrl &= ~CTRL_SELECT;
    A2_CTRL = ctrl;
    xfer(0xFF);                 /* release MISO */
}

/* Clock in n bytes with the forward engine, to the SRAM or nowhere. */
static void forward(UINT n, BYTE discard)
{
    if (!n)
        return;
    if (discard)
        A2_CTRL = ctrl | CTRL_DISCARD;
    A2_FWD_LO = (BYTE)n;
    A2_FWD_HI = (BYTE)(n >> 8);
    while (A2_CTRL & STAT_BUSY)
        ;
    A2_CTRL = ctrl;
}

static BYTE send_cmd(BYTE cmd, DWORD arg)
{
    BYTE n, r;

    if (cmd & 0x80) {           /* application command: CMD55 first */
        cmd &= 0x7F;
        r = send_cmd(CMD55, 0);
        if (r > 1)
            return r;
    }

    deselect();
    select();

    xfer(cmd);
    xfer(((BYTE *)&arg)[3]);    /* 6502 is little-endian; avoids long shifts */
    xfer(((BYTE *)&arg)[2]);
    xfer(((BYTE *)&arg)[1]);
    xfer(((BYTE *)&arg)[0]);
    xfer(cmd == CMD0 ? 0x95 : cmd == CMD8 ? 0x87 : 0x01);

    n = 10;
    do {
        r = xfer(0xFF);
    } while ((r & 0x80) && --n);
    return r;
}

DSTATUS disk_initialize(void)
{
    BYTE n, ocr[4];
    WORD tmr;

    ctrl = CTRL_SLOW;
    A2_CTRL = ctrl;
    block_addr = 0;
    cache_valid = 0;

    if (!(A2_CTRL & STAT_CARD))
        return STA_NODISK;

    for (n = 10; n; --n)        /* 80 clocks with CS deasserted */
        xfer(0xFF);

    if (send_cmd(CMD0, 0) != 1) {
        deselect();
        return STA_NOINIT;
    }

    if (send_cmd(CMD8, 0x1AA) == 1) {
        /* SD v2 */
        for (n = 0; n < 4; ++n)
            ocr[n] = xfer(0xFF);
        if (ocr[2] != 0x01 || ocr[3] != 0xAA) {
            deselect();
            return STA_NOINIT;
        }
        for (tmr = 10000; tmr && send_cmd(ACMD41, 1UL << 30); --tmr)
            ;
        if (!tmr || send_cmd(CMD58, 0) != 0) {
            deselect();
            return STA_NOINIT;
        }
        for (n = 0; n < 4; ++n)
            ocr[n] = xfer(0xFF);
        block_addr = (ocr[0] & 0x40) ? 1 : 0;
    } else {
        /* SD v1 */
        for (tmr = 10000; tmr && send_cmd(ACMD41, 0); --tmr)
            ;
        if (!tmr || send_cmd(CMD16, 512) != 0) {
            deselect();
            return STA_NOINIT;
        }
    }

    deselect();
    ctrl = 0;                   /* full speed */
    A2_CTRL = ctrl;
    return 0;
}

/* Send CMD17 and wait for the data token. */
/* The card takes sector numbers (SDHC), not byte offsets */
BYTE disk_block_addr(void)
{
    return block_addr;
}

static BYTE start_read(DWORD sector)
{
    WORD tmr;
    BYTE r;

    if (!block_addr)
        sector <<= 9;
    if (send_cmd(CMD17, sector) != 0)
        return 0;
    tmr = 40000U;
    do {
        r = xfer(0xFF);
    } while (r == 0xFF && --tmr);
    return r == 0xFE;
}

DRESULT disk_readp(BYTE *buff, DWORD sector, UINT offset, UINT count)
{
    DRESULT res = RES_ERROR;
    WORD rest;

    if (buff) {
        /* Buffered read, through the cache. */
        if (!cache_valid || cache_sector != sector) {
            cache_valid = 0;
            if (!start_read(sector)) {
                deselect();
                return RES_ERROR;
            }
            spi_read_block(CACHE);
            forward(2, 1);              /* CRC */
            deselect();
            cache_sector = sector;
            cache_valid = 1;
        }
        memcpy(buff, CACHE + offset, count);
        return RES_OK;
    }

    /* Forward to the SRAM. */
    if (start_read(sector)) {
        rest = 514 - offset - count;    /* bytes after the data, with CRC */
        forward(offset, 1);
        forward(count, 0);
        forward(rest, 1);
        res = RES_OK;
    }

    deselect();
    return res;
}

/* Write one sector from src.  Returns 0 if it worked. */
BYTE disk_write_sector(DWORD sector, const BYTE *src)
{
    WORD tmr;
    BYTE r;

    if (cache_valid && cache_sector == sector)
        cache_valid = 0;
    if (!block_addr)
        sector <<= 9;
    if (send_cmd(CMD24, sector) != 0) {
        deselect();
        return 1;
    }
    xfer(0xFF);
    xfer(0xFE);                         /* data token */
    spi_write_block(src);
    xfer(0xFF);                         /* CRC (not checked) */
    xfer(0xFF);
    r = xfer(0xFF);                     /* data response */
    if ((r & 0x1F) != 0x05) {
        deselect();
        return 2;
    }
    tmr = 60000U;                       /* busy while the card writes */
    while (xfer(0xFF) == 0 && --tmr)
        ;
    deselect();
    return tmr ? 0 : 3;
}

/* Read count sectors from sector on into the SRAM (at the forward
 * address), with one multiple-block read.  Returns 0 if it worked. */
BYTE disk_read_multi(DWORD sector, UINT count)
{
    WORD tmr;
    BYTE r;

    if (!block_addr)
        sector <<= 9;
    if (send_cmd(CMD18, sector) != 0) {
        deselect();
        return 1;
    }
    while (count--) {
        tmr = 40000U;
        do {
            r = xfer(0xFF);
        } while (r == 0xFF && --tmr);
        if (r != 0xFE) {
            deselect();
            return 2;
        }
        forward(512, 0);
        forward(2, 1);                  /* CRC */
    }
    /* stop: CMD12, a stuff byte, R1, then busy until the card is ready */
    xfer(CMD12);
    xfer(0); xfer(0); xfer(0); xfer(0);
    xfer(0x61);
    xfer(0xFF);
    tmr = 10;
    while ((xfer(0xFF) & 0x80) && --tmr)
        ;
    tmr = 60000U;
    while (xfer(0xFF) == 0 && --tmr)
        ;
    deselect();
    return 0;
}
