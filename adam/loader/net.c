/* AdamNet: the master 6801's side of the ADAM's command blocks.
 *
 * EOS talks to the peripherals through blocks in the Z80's intrinsic
 * RAM.  The PCB (processor control block, FEC0h after a reset):
 *   0 command/status   1-2 its own address   3 the number of DCBs
 * and after it the DCBs (device control blocks), 21 bytes each:
 *   0 command/status   1-2 buffer   3-4 length   5-8 block number
 *   9 device number (unit)          16 device (node) code
 *   17-18 maximum message length    19 device type   20 node status
 * The node is byte 16 and the unit byte 9: 1 keyboard, 2 printer, 4-7
 * disk drives 1-4, 8 the data pack drives (unit 0 drive 1, unit 1 drive 2).
 *
 * A command is written into byte 0: 1 status, 2 soft reset, 3 write,
 * 4 read.  The master does it and writes the result: 80h done, 8Ch a
 * short keyboard read, 9Bh not now (busy, or nothing there).  Writing a
 * command into the PCB's byte 0 (1 sync, 2 sync, 3 move the PCB to the
 * address in bytes 1-2) gets 80h + the command.
 *
 * Disk and data pack drives answer a read of a block other than the one
 * asked for just before with 9Bh and move nothing; EOS asks again, and
 * then gets it.  (ADAM CP/M's boot depends on that: it reads ahead into
 * memory it is still using.)  Writes are done at once.
 */

#include <string.h>
#include "pff/pff.h"
#include "adam.h"

#define NDCB     15
#define DCB_SIZE 21

#define CMD_STATUS 1
#define CMD_SRESET 2
#define CMD_WRITE  3
#define CMD_READ   4

#define RSP_OK     0x80
#define RSP_SHORT  0x8C
#define RSP_BUSY   0x9B
#define RSP_ERROR  0x96         /* block not on the medium */

static WORD pcb;
static DWORD last_block[NDEV];
static BYTE cur_bank = 0xFF;

/* The Z80's intrinsic RAM through the window */
static BYTE peek(WORD a)
{
    BYTE b = (BYTE)(a >> 13);
    if (b != cur_bank) {
        cur_bank = b;
        AD_BANK = b;
    }
    return WINDOW[a & 0x1FFF];
}

static void poke(WORD a, BYTE v)
{
    BYTE b = (BYTE)(a >> 13);
    if (b != cur_bank) {
        cur_bank = b;
        AD_BANK = b;
    }
    WINDOW[a & 0x1FFF] = v;
}

/* Other code moves the window too */
void net_window_moved(void)
{
    cur_bank = 0xFF;
}

static WORD peekw(WORD a)
{
    return peek(a) | ((WORD)peek(a + 1) << 8);
}

void net_reset(void)
{
    BYTE i, j;
    WORD d;

    pcb = 0xFEC0;
    poke(pcb, 0);
    poke(pcb + 1, 0xC0);
    poke(pcb + 2, 0xFE);
    poke(pcb + 3, NDCB);
    for (i = 0; i < NDCB; ++i) {
        d = pcb + 4 + i * DCB_SIZE;
        for (j = 0; j < DCB_SIZE; ++j)
            poke(d + j, 0);
        poke(d + 16, i);
    }
    for (i = 0; i < NDEV; ++i)
        last_block[i] = 0xFFFFFFFFUL;
}

/* A block device's command */
static BYTE block_cmd(BYTE dev, WORD d, BYTE cmd)
{
    DWORD block;
    WORD buf;

    switch (cmd) {
    case CMD_STATUS:
        poke(d + 17, 0x00);                 /* 1K blocks */
        poke(d + 18, 0x04);
        poke(d + 19, 0x01);
        return RSP_OK;
    case CMD_SRESET:
        last_block[dev] = 0xFFFFFFFFUL;
        return RSP_OK;
    case CMD_READ:
    case CMD_WRITE:
        if (!media_present(dev))
            return RSP_BUSY;
        block = peek(d + 5) | ((WORD)peek(d + 6) << 8) | ((DWORD)peek(d + 7) << 16) | ((DWORD)peek(d + 8) << 24);
        buf = peekw(d + 1);
        if (cmd == CMD_READ && block != last_block[dev]) {
            last_block[dev] = block;
            return RSP_BUSY;
        }
        last_block[dev] = 0xFFFFFFFFUL;
        if (block >= media_blocks(dev))
            return RSP_ERROR;
        cmd = cmd == CMD_READ ? media_read(dev, block, buf) : media_write(dev, block, buf);
        net_window_moved();
        return cmd ? RSP_ERROR : RSP_OK;
    default:
        return RSP_OK;
    }
}

static BYTE keyboard_cmd(WORD d, BYTE cmd)
{
    WORD buf, len, n;
    BYTE k;

    switch (cmd) {
    case CMD_STATUS:
    case CMD_SRESET:
        poke(d + 17, 0x01);
        poke(d + 18, 0x00);
        poke(d + 19, 0x00);
        return RSP_OK;
    case CMD_READ:
        buf = peekw(d + 1);
        len = peekw(d + 3);
        for (n = 0; n < len && (k = key_adam()) != 0; ++n)
            poke(buf + n, k);
        return n < len ? RSP_SHORT : RSP_OK;
    case CMD_WRITE:
        return RSP_BUSY;
    default:
        return RSP_OK;
    }
}

static BYTE printer_cmd(WORD d, BYTE cmd)
{
    switch (cmd) {
    case CMD_STATUS:
    case CMD_SRESET:
        poke(d + 17, 0x01);
        poke(d + 18, 0x00);
        poke(d + 19, 0x00);
        return RSP_OK;
    case CMD_READ:
        return RSP_BUSY;
    default:                                /* a write: thrown away */
        return RSP_OK;
    }
}

static void dcb_cmd(WORD d, BYTE cmd)
{
    BYTE node = peek(d + 16) & 0x0F;
    BYTE unit = peek(d + 9) & 0x0F;
    BYTE dev = 0xFF, r;

    if (node >= 4 && node <= 5 && unit == 0)
        dev = node - 4;                     /* disks 1, 2 */
    else if (node == 8 && unit <= 1)
        dev = DEV_TAPE1 + unit;

    if (dev != 0xFF) {
        /* node status: 0 medium in, 3 none (tapes: drive 2 in the high nibble) */
        if (node == 8)
            poke(d + 20, (media_present(DEV_TAPE1) ? 0 : 3) | (media_present(DEV_TAPE2) ? 0 : 0x30));
        else
            poke(d + 20, media_present(dev) ? 0 : 3);
        r = block_cmd(dev, d, cmd);
    } else if (node == 1 && unit == 0)
        r = keyboard_cmd(d, cmd);
    else if (node == 2 && unit == 0)
        r = printer_cmd(d, cmd);
    else
        r = RSP_BUSY;                       /* no such device */
    poke(d, r);
}

void net_poll(void)
{
    BYTE c, i;
    WORD d;

    c = peek(pcb);
    if (c && c < 0x80) {
        if (c == 3) {                       /* move the PCB */
            pcb = peekw(pcb + 1);
            poke(pcb, 0x83);
        } else if (c <= 2)
            poke(pcb, 0x80 | c);
    }

    d = pcb + 4;
    for (i = 0; i < NDCB; ++i, d += DCB_SIZE) {
        c = peek(d);
        if (c && c < 0x80)
            dcb_cmd(d, c);
    }
}
