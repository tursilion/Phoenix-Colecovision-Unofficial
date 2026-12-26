/* Phoenix Vectrex core: the loader's hardware (rtl/vectrex_phoenix.v,
   vectrex_sd.v) and memory. */

#ifndef PHOENIX_H
#define PHOENIX_H

#include "pff/pff.h"

#define REG(a) (*(volatile unsigned char *)(a))

#define PH_SPI_DATA   REG(0xC000)  /* W: transfer a byte; R: the last byte received */
#define PH_CTRL       REG(0xC001)  /* W: b0 select, b1 slow; R: status */
#define PH_BANK       REG(0xC002)  /* W: the cartridge's 8K bank at CART */
#define PH_START      REG(0xC003)  /* W: start the game, b0 = 64K cartridge */
/*                        0xC00F      R: the last byte received, and the next transfer starts */

#define PH_CTRL_SELECT   0x01
#define PH_CTRL_SLOW     0x02
#define PH_CTRL_FAST     0x00

#define PH_STAT_BUSY     0x80
#define PH_STAT_CARD     0x40

#define CART          ((BYTE *)0x6000)
#define BANK_SIZE     0x2000

/* The loader's RAM is SRAM at 4000-5FFF; its variables (C880-C9FF, Makefile) and
   stack (below CBEA) are in the Vectrex's RAM, clear of the system ROM's and of
   the random seed at C87D. */
#define ENTRIES       ((struct entry *)0x4000)  /* 200 x 35 bytes */
#define ORDER         ((BYTE *)0x5C00)          /* 200 bytes, sorted entry numbers */
#define SECTOR_CACHE  ((BYTE *)0x5E00)          /* 512 bytes */

/* vec.s */
extern const char *vt_s;        /* text, ends with a byte with bit 7 set */
extern signed char vt_y, vt_x;
extern BYTE vt_bright;
void vec_init(void);            /* the system's RAM and the 6522 */
void vec_frame(void);           /* wait for the next frame, read the controls */
void vec_print(void);           /* vt_s at vt_y, vt_x */
void spi_read_block(BYTE *dst); /* 512 bytes */
void fill_ff(BYTE *dst, UINT count);

#define VEC_BUTTONS   REG(0xC811)               /* newly pressed: b0-b3 = player 1's 1-4 */
#define VEC_JOY_X     (*(volatile signed char *)0xC81B)
#define VEC_JOY_Y     (*(volatile signed char *)0xC81C)
#define VEC_TEXT_H    REG(0xC82A)
#define VEC_TEXT_W    REG(0xC82B)
#define VEC_COLD      (*(volatile UINT *)0xCBFE) /* 7321: not a cold start */

#endif
