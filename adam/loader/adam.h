/* Phoenix ADAM core: the net CPU's I/O registers.
 * See the comment at the top of ../rtl/adam_phoenix.v. */

#ifndef ADAM_H
#define ADAM_H

#define IO(a) (*(volatile unsigned char *)(a))

#define AD_SPI_DATA   IO(0x8800)  /* R: received byte, W: transfer byte */
#define AD_CTRL       IO(0x8801)  /* W: control, R: status */
#define AD_FWD_LO     IO(0x8802)
#define AD_FWD_HI     IO(0x8803)  /* starts the forward engine */
#define AD_FWD_A0     IO(0x8804)  /* forward SRAM address, bits 7:0 */
#define AD_FWD_A1     IO(0x8805)
#define AD_FWD_A2     IO(0x8806)
#define AD_BANK       IO(0x8807)  /* 8K SRAM bank at $6000 */
#define AD_KEY        IO(0x8808)  /* R: PS/2 scan code (reading takes it) */
#define AD_KEY_AVAIL  IO(0x8809)  /* R: bit0 a scan code is there */
#define AD_PAD        IO(0x880A)
#define AD_SHOW       IO(0x880B)  /* W: bit0 display, bit1 hold the ADAM, bit2 LED */
#define AD_RESET      IO(0x880C)  /* W: 1 computer reset, 2 cartridge reset, bit7 keep */
#define AD_EVENTS     IO(0x880D)  /* R: events, W: clear */
#define AD_FRAME      IO(0x880E)  /* R: frame counter */
#define AD_CARD_CLR   IO(0x880F)  /* W: clear "card out" */
#define AD_CART_PORT  IO(0x8810)  /* W: bit0 the cartridge is the one in the port */
#define AD_CART_A0    IO(0x8811)  /* W: cartridge port address, while held */
#define AD_CART_A1    IO(0x8812)
#define AD_CART_D     IO(0x8813)  /* R: the byte there */

#define OSD           ((unsigned char *)0x8000)  /* 40 x 30 */
#define WINDOW        ((unsigned char *)0x6000)  /* 8K, bank = SRAM address >> 13 */

/* AD_CTRL write bits */
#define CTRL_SELECT   0x01
#define CTRL_SLOW     0x02
#define CTRL_DISCARD  0x04

/* AD_CTRL read bits */
#define STAT_BUSY     0x80
#define STAT_CARD     0x40
#define STAT_CARD_OUT 0x20

/* AD_PAD bits */
#define PAD_UP     0x01
#define PAD_DOWN   0x02
#define PAD_LEFT   0x04
#define PAD_RIGHT  0x08
#define PAD_FIRE1  0x10
#define PAD_FIRE2  0x20
#define PAD_MENU   0x40

/* AD_SHOW bits */
#define SHOW_OSD   0x01
#define SHOW_HOLD  0x02
#define SHOW_LED   0x04

/* AD_RESET values */
#define RESET_COMPUTER  1
#define RESET_CARTRIDGE 2
#define RESET_KEEP      0x80

/* AD_EVENTS bits */
#define EV_NETRESET 0x01

/* SRAM */
#define SRAM_RAM    0x00000UL     /* intrinsic RAM, by Z80 address */
#define SRAM_WRITER 0x10000UL
#define SRAM_EOS    0x18000UL
#define SRAM_OS7    0x1A000UL
#define SRAM_CART   0x20000UL

/* The menu's keys (from keys.c, besides ASCII) */
#define K_BS     0x08
#define K_TAB    0x09
#define K_ENTER  0x0D
#define K_ESC    0x1B
#define K_DEL    0x7F
#define K_UP     0xE0
#define K_DOWN   0xE1
#define K_LEFT   0xE2
#define K_RIGHT  0xE3
#define K_PGUP   0xE4
#define K_PGDN   0xE5
#define K_HOME   0xE6
#define K_END    0xE7
#define K_F5     0xE8
#define K_F12    0xE9
#define K_CAD    0xEA         /* Ctrl+Alt+Del */

/* keys.c */
void key_poll(void);          /* PS/2 codes into the queues */
BYTE key_menu(void);          /* next key for the menu, 0 = none */
BYTE key_adam(void);          /* next key for the ADAM, 0 = none */
BYTE key_adam_count(void);
void key_flush(void);
extern BYTE key_hot;          /* K_F12 or K_CAD seen while the ADAM runs */
extern BYTE key_mode;         /* 1: keys go to the menu */

/* net.c */
void net_reset(void);         /* PCB and DCBs to their power-on state */
void net_poll(void);          /* serve the DCBs once */

/* main.c: the media */
#define DEV_DISK1 0
#define DEV_DISK2 1
#define DEV_TAPE1 2
#define DEV_TAPE2 3
#define NDEV      4

BYTE media_present(BYTE d);
WORD media_blocks(BYTE d);
BYTE media_read(BYTE d, DWORD block, WORD addr);       /* 0 = done */
BYTE media_write(BYTE d, DWORD block, WORD addr);

#endif
