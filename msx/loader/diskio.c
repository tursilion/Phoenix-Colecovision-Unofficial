/* Petit FatFs disk I/O for the Phoenix MSX loader: SD card over the
 * overlay's SPI port.  disk_read_sector() and disk_write_sector() move whole
 * sectors, for the ROM, disk and tape images.
 */

#include <string.h>
#include "pff/diskio.h"
#include "msx.h"

#define CMD0    0x40            /* GO_IDLE_STATE */
#define CMD8    (0x40 + 8)      /* SEND_IF_COND */
#define CMD16   (0x40 + 16)     /* SET_BLOCKLEN */
#define CMD17   (0x40 + 17)     /* READ_SINGLE_BLOCK */
#define CMD24   (0x40 + 24)     /* WRITE_BLOCK */
#define CMD55   (0x40 + 55)     /* APP_CMD */
#define CMD58   (0x40 + 58)     /* READ_OCR */
#define ACMD41  (0xC0 + 41)     /* SD_SEND_OP_COND (application command) */

static BYTE ctrl;               /* current SPI_CTRL value */
static BYTE block_addr;         /* SDHC/SDXC: sector numbers, not byte offsets */

/* One-sector cache for buffered reads (directory, FAT and tapes).  Petit
 * FatFs reads these a few bytes at a time. */
static BYTE cache[512];
static DWORD cache_sector;
static BYTE cache_valid;

/* spi.s */
void spi_read_block(BYTE *dst);
void spi_write_block(const BYTE *src);
BYTE spi_token(void);           /* the first byte that isn't FF, or FF */
BYTE spi_ready(void);           /* until the card isn't busy: FF, or not */

/* Forget the cached sector (after a card change) */
void disk_forget(void)
{
    cache_valid = 0;
}

static BYTE xfer(BYTE b)
{
    SPI_DATA = b;
    while (SPI_CTRL & STAT_BUSY)
        ;
    return SPI_DATA;
}

static void select(void)
{
    ctrl |= CTRL_SELECT;
    SPI_CTRL = ctrl;
    xfer(0xFF);
}

static void deselect(void)
{
    ctrl &= ~CTRL_SELECT;
    SPI_CTRL = ctrl;
    xfer(0xFF);                 /* release MISO */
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
    if (cmd != CMD0 && spi_ready() != 0xFF)
        return 0xFF;

    xfer(cmd);
    xfer(((BYTE *)&arg)[3]);    /* little-endian; avoids long shifts */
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
    SPI_CTRL = ctrl;
    block_addr = 0;
    cache_valid = 0;

    if (!(SPI_CTRL & STAT_CARD))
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
    SPI_CTRL = ctrl;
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

/* Read one sector to dst.  Returns 0 if it worked. */
BYTE disk_read_sector(DWORD sector, BYTE *dst)
{
    BYTE ok = start_read(sector);
    if (ok) {
        spi_read_block(dst);
        xfer(0xFF);                     /* CRC (not checked) */
        xfer(0xFF);
    }
    deselect();
    return !ok;
}

DRESULT disk_readp(BYTE *buff, DWORD sector, UINT offset, UINT count)
{
    if (!cache_valid || cache_sector != sector) {
        cache_valid = 0;
        if (disk_read_sector(sector, cache))
            return RES_ERROR;
        cache_sector = sector;
        cache_valid = 1;
    }
    memcpy(buff, cache + offset, count);
    return RES_OK;
}

/* Write one sector from src.  Returns 0 if it worked. */
BYTE disk_write_sector(DWORD sector, const BYTE *src)
{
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
    for (r = 8; r; --r)                 /* some cards are busy a bit later */
        xfer(0xFF);
    r = spi_ready();                    /* busy while the card writes */
    deselect();
    return r == 0xFF ? 0 : 3;
}
