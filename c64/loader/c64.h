/* Phoenix C64 core: the loader's I/O registers.  See the comment at the top of
 * ../rtl/c64_phoenix.v. */

#ifndef C64_H
#define C64_H

#define IO(a) (*(volatile unsigned char *)(a))

#define L_SPI_DATA   IO(0x8800)
#define L_CTRL       IO(0x8801)
#define L_FWD_LO     IO(0x8802)
#define L_FWD_HI     IO(0x8803)
#define L_FWD_A0     IO(0x8804)
#define L_FWD_A1     IO(0x8805)
#define L_FWD_A2     IO(0x8806)
#define L_BANK       IO(0x8807)
#define L_KEY        IO(0x8808)
#define L_KEYF       IO(0x8809)
#define L_PAD        IO(0x880A)   /* W: display, LED */
#define L_REASON     IO(0x880B)
#define L_CONFIG     IO(0x880D)
#define L_START      IO(0x880E)
#define L_FRAME      IO(0x880F)
#define L_CART       IO(0x8810)
#define L_CBASE      IO(0x8811)
#define L_CMASK      IO(0x8812)
#define L_DISK       IO(0x8813)
#define L_ID1        IO(0x8814)
#define L_ID2        IO(0x8815)
#define L_DCLR       IO(0x8816)
#define L_WAKE       IO(0x8817)
#define L_DIRTY      ((volatile unsigned char *)0x8818)

#define OSD          ((unsigned char *)0x8000)
#define WINDOW       ((unsigned char *)0x6000)

#define CTRL_SELECT   0x01
#define CTRL_SLOW     0x02
#define CTRL_DISCARD  0x04
#define STAT_BUSY     0x80
#define STAT_CARD     0x40
#define STAT_CARD_OUT 0x20

#define PAD_UP     0x01
#define PAD_DOWN   0x02
#define PAD_LEFT   0x04
#define PAD_RIGHT  0x08
#define PAD_FIRE1  0x10
#define PAD_FIRE2  0x20
#define PAD_MENU   0x40

#define WHY_MENU   0x01
#define WHY_FLUSH  0x02
#define WHY_WAKE   0x04

#define CFG_PAL    0x01
#define CFG_8580   0x02
#define CFG_REU    0x04
#define CFG_SWAP   0x08
#define CFG_C64KEY 0x10

/* Menu keys */
#define K_UP     1
#define K_DOWN   2
#define K_PGUP   3
#define K_PGDN   4
#define K_HOME   5
#define K_END    6
#define K_ENTER  7
#define K_ESC    8
#define K_BACK   9
#define K_RUN    10
#define K_RESET  11
#define K_EJECT  12
#define K_NOCART 13
#define K_VIDEO  14
#define K_SID    15
#define K_REU    16
#define K_SWAP   17
#define K_CARD   18
#define K_NOPRG  19
#define K_START  20
#define K_LAYOUT 21

/* SRAM */
#define SRAM_BASIC   0x10000UL
#define SRAM_KERNAL  0x12000UL
#define SRAM_CHARGEN 0x14000UL
#define SRAM_DOS     0x18000UL
#define SRAM_DISK    0x20000UL

/* The loader's own RAM, above the C variables (boot.cfg) */
#define ENTRIES_AT 0x1C00     /* 256 x 13 */
#define ORDER_AT   0x2900
#define CACHE_AT   0x2A00

#endif
