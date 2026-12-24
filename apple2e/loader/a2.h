/* Phoenix Apple IIe core: the loader's I/O registers (overlay mode).
 * See the comment at the top of ../rtl/a2_phoenix.v. */

#ifndef A2_H
#define A2_H

#define IO(a) (*(volatile unsigned char *)(a))

#define A2_SPI_DATA   IO(0xA800)  /* R: received byte, W: transfer byte */
#define A2_CTRL       IO(0xA801)  /* W: control, R: status */
#define A2_FWD_LO     IO(0xA802)
#define A2_FWD_HI     IO(0xA803)  /* starts the forward engine */
#define A2_FWD_A0     IO(0xA804)  /* forward SRAM address, bits 7:0 */
#define A2_FWD_A1     IO(0xA805)
#define A2_FWD_A2     IO(0xA806)
#define A2_BANK       IO(0xA807)  /* 8K SRAM bank at $8000 */
#define A2_KEY        IO(0xA808)  /* R: key, 0 = none */
#define A2_PAD        IO(0xA809)
#define A2_REASON     IO(0xA80A)  /* R: why the loader runs; W: bit0 display, bit1 LED */
#define A2_PUSH_P     IO(0xA80B)
#define A2_PUSH_PCL   IO(0xA80C)
#define A2_PUSH_PCH   IO(0xA80D)
#define A2_RETURN     IO(0xA80E)
#define A2_START      IO(0xA80F)  /* W: reset and run the Apple; bit0 cold */
#define A2_CR_LO      IO(0xA810)
#define A2_CR_HI      IO(0xA811)
#define A2_CR_DATA    IO(0xA812)
#define A2_DISKS      IO(0xA813)
#define A2_DSEL       IO(0xA814)
#define A2_DCLR       IO(0xA815)
#define A2_DSTAT      IO(0xA816)
#define A2_FRAME      IO(0xA817)  /* R: frame counter, W: clear "card out" */
#define A2_DIRTY      ((volatile unsigned char *)0xA818)  /* 5 bytes */

#define OSD           ((unsigned char *)0xA000)  /* 40 x 30 */
#define WINDOW        ((unsigned char *)0x8000)  /* 8K, bank = SRAM address >> 13 */

/* A2_CTRL write bits */
#define CTRL_SELECT   0x01
#define CTRL_SLOW     0x02
#define CTRL_DISCARD  0x04

/* A2_CTRL read bits */
#define STAT_BUSY     0x80
#define STAT_CARD     0x40
#define STAT_CARD_OUT 0x20

/* A2_PAD bits */
#define PAD_UP     0x01
#define PAD_DOWN   0x02
#define PAD_LEFT   0x04
#define PAD_RIGHT  0x08
#define PAD_FIRE1  0x10
#define PAD_FIRE2  0x20
#define PAD_MENU   0x40

/* A2_REASON bits */
#define WHY_MENU   0x01
#define WHY_FLUSH  0x02

/* A2_DISKS bits */
#define DSK_LOADED(d) (0x01 << (d))
#define DSK_WP(d)     (0x04 << (d))
#define DSK_PO(d)     (0x10 << (d))

/* Keys */
#define K_LEFT   0x08
#define K_TAB    0x09
#define K_DOWN   0x0A
#define K_UP     0x0B
#define K_ENTER  0x0D
#define K_RIGHT  0x15
#define K_ESC    0x1B
#define K_DEL    0x7F
#define K_F5     0x85
#define K_F12    0x8C
#define K_PGUP   0x8D
#define K_PGDN   0x8E
#define K_HOME   0x8F
#define K_END    0x90

/* SRAM */
#define SRAM_ROM    0x20000UL
#define SRAM_DISK2  0x24000UL
#define SRAM_DRIVE0 0x28000UL
#define SRAM_DRIVE1 0x4B000UL
#define IMAGE_SIZE  143360UL

#endif
