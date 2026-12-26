/* Phoenix Atari 800XL core: the I/O processor's registers.  See the comment at the
 * top of ../rtl/atari_phoenix.v. */

#ifndef A8_H
#define A8_H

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
#define L_RUN        IO(0x880B)
#define L_REQCLR     IO(0x880C)
#define L_CONFIG     IO(0x880D)
#define L_LINES      IO(0x880E)   /* W: OPTION */
#define L_OPTION     IO(0x880E)
#define L_FRAME      IO(0x880F)
#define L_CKIND      IO(0x8810)
#define L_CMASK      IO(0x8811)
#define L_CSEL       IO(0x8812)
#define L_PORTB      IO(0x8813)
#define L_TRAP       IO(0x8814)
#define L_UDATA      IO(0x8815)
#define L_USTAT      IO(0x8816)
#define L_UDIV       IO(0x8816)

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

#define RUN_GO     0x01
#define RUN_RESET  0x02
#define RUN_NMI    0x04
#define REQ_MENU   0x02

#define CFG_PAL    0x01
#define CFG_800    0x02
#define CFG_128K   0x04
#define CFG_SWAP   0x08
#define CFG_KEYS   0x10
#define CFG_FAST   0x20
#define CFG_ARTI   0x40
#define CFG_BAS800 0x80
#define CFG_52     (CFG_800 | CFG_128K)
#define CFG_START  (CFG_PAL | CFG_800 | CFG_128K | CFG_BAS800)  /* change at a cold start only */

#define U_READY    0x01
#define U_BUSY     0x02
#define U_ERROR    0x04
#define U_COMMAND  0x08

/* SRAM */
#define SRAM_XLOS    0x20000UL
#define SRAM_BASIC   0x24000UL
#define SRAM_STUB    0x26000UL
#define SRAM_52      0x28000UL    /* the 5200's ROM */
#define SRAM_OSB     0x29800UL
#define SRAM_MCU     0x2C000UL
#define SRAM_CART    0x40000UL

/* The I/O processor's own RAM, above the C variables (boot.cfg) */
#define ENTRIES_AT 0x2400     /* 256 x 13 */
#define ORDER_AT   0x3100
#define CACHE_AT   0x3200
#define CACHE      ((unsigned char *)CACHE_AT)

#define STAT_LED   2

#endif
