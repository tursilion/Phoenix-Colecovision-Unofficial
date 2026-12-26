/* Petit FatFs disk I/O for the Phoenix Atari 800XL core: SD card over the
 * loader's SPI port.  A NULL buffer forwards the data into the SRAM with
 * the hardware forward engine (at the address set with sram_target()).
 * Everything else goes through a cache of one sector: disk_cache() gets a sector
 * into it, disk_cache_write() writes it back (for the disk images' changes).
 */

#include <string.h>
#include "pff/diskio.h"
#include "a8.h"

#define CMD0    0x40            /* GO_IDLE_STATE */
#define CMD8    (0x40 + 8)      /* SEND_IF_COND */
#define CMD16   (0x40 + 16)     /* SET_BLOCKLEN */
#define CMD17   (0x40 + 17)     /* READ_SINGLE_BLOCK */
#define CMD24   (0x40 + 24)     /* WRITE_BLOCK */
#define CMD55   (0x40 + 55)     /* APP_CMD */
#define CMD58   (0x40 + 58)     /* READ_OCR */
#define ACMD41  (0xC0 + 41)     /* SD_SEND_OP_COND (application command) */

static BYTE ctrl;               /* current L_CTRL value */
static BYTE block_addr;         /* SDHC/SDXC: sector numbers, not byte offsets */

/* The cache is at CACHE_AT in our RAM, which is in the SRAM: the forward engine
 * fills it, too. */
static DWORD cache_sector;
static BYTE cache_valid;

void __fastcall__ spi_write_block(const BYTE *src);
BYTE spi_token(void);
BYTE spi_ready(void);

/* Where forwarded data goes in the SRAM (the address increments) */
static DWORD fwd_at;

void sram_target(DWORD a)
{
    fwd_at = a;
}

/* Forget the cached sector (after a card change) */
void disk_forget(void)
{
    cache_valid = 0;
}

static BYTE xfer(BYTE b)
{
    L_SPI_DATA = b;
    while (L_CTRL & STAT_BUSY)
        ;
    return L_SPI_DATA;
}

static void select(void)
{
    ctrl |= CTRL_SELECT;
    L_CTRL = ctrl;
    xfer(0xFF);
}

static void deselect(void)
{
    ctrl &= ~CTRL_SELECT;
    L_CTRL = ctrl;
    xfer(0xFF);                 /* release MISO */
}

static void clock_in(UINT n)
{
    L_FWD_LO = (BYTE)n;
    L_FWD_HI = (BYTE)(n >> 8);
    while (L_CTRL & STAT_BUSY)
        ;
    L_CTRL = ctrl;
}

/* Clock in n bytes with the forward engine: nowhere, or to the SRAM at a. */
static void discard(UINT n)
{
    if (!n)
        return;
    L_CTRL = ctrl | CTRL_DISCARD;
    clock_in(n);
}

static void forward(DWORD a, UINT n)
{
    L_FWD_A0 = (BYTE)a;
    L_FWD_A1 = (BYTE)(a >> 8);
    L_FWD_A2 = (BYTE)(a >> 16);
    clock_in(n);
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
    L_CTRL = ctrl;
    block_addr = 0;
    cache_valid = 0;

    if (!(L_CTRL & STAT_CARD))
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
    L_CTRL = ctrl;
    return 0;
}

/* Send CMD17 and wait for the data token. */
static BYTE start_read(DWORD sector)
{
    if (!block_addr)
        sector <<= 9;
    if (send_cmd(CMD17, sector) != 0)
        return 0;
    return spi_token() == 0xFE;
}

/* Get a sector into the cache.  Returns 0 if it worked. */
BYTE disk_cache(DWORD sector)
{
    if (cache_valid && cache_sector == sector)
        return 0;
    cache_valid = 0;
    if (!start_read(sector)) {
        deselect();
        return 1;
    }
    forward(SRAM_MCU + CACHE_AT, 512);
    discard(2);                         /* CRC */
    deselect();
    cache_sector = sector;
    cache_valid = 1;
    return 0;
}

DRESULT disk_readp(BYTE *buff, DWORD sector, UINT offset, UINT count)
{
    if (buff) {
        if (disk_cache(sector))
            return RES_ERROR;
        memcpy(buff, CACHE + offset, count);
        return RES_OK;
    }

    /* Forward to the SRAM. */
    if (!start_read(sector)) {
        deselect();
        return RES_ERROR;
    }
    discard(offset);
    forward(fwd_at, count);
    fwd_at += count;
    discard(514 - offset - count);      /* the rest, with the CRC */
    deselect();
    return RES_OK;
}

/* Write the cached sector back.  Returns 0 if it worked. */
BYTE disk_cache_write(void)
{
    BYTE r;
    DWORD sector = cache_sector;

    if (!cache_valid)
        return 1;
    cache_valid = 0;
    if (!block_addr)
        sector <<= 9;
    if (send_cmd(CMD24, sector) != 0) {
        deselect();
        return 1;
    }
    xfer(0xFF);
    xfer(0xFE);                         /* data token */
    spi_write_block(CACHE);
    xfer(0xFF);                         /* CRC (not checked) */
    xfer(0xFF);
    r = xfer(0xFF);                     /* data response */
    if ((r & 0x1F) != 0x05) {
        deselect();
        return 2;
    }
    /* Busy while it writes.  Some cards show it only a few bytes later. */
    for (r = 8; r; --r)
        xfer(0xFF);
    r = spi_ready();
    deselect();
    cache_valid = r;
    return r ? 0 : 3;
}
