/* Phoenix NABU core: the net CPU's I/O registers.
 * See the comment at the top of ../rtl/nabu_phoenix.v. */

#ifndef NABU_H
#define NABU_H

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
#define AD_SHOW       IO(0x880B)  /* W: bit0 display, bit1 hold the NABU, bit2 LED */
#define AD_RESET      IO(0x880C)  /* W: reset the NABU, bit7 keep */
#define AD_EVENTS     IO(0x880D)  /* R: events, W: clear */
#define AD_FRAME      IO(0x880E)  /* R: frame counter */
#define AD_CARD_CLR   IO(0x880F)  /* W: clear "card out" */
#define AD_HCCA_OUT   IO(0x8810)  /* W: byte to the NABU; R: free room / 4 */
#define AD_HCCA_STAT  IO(0x8811)  /* R: bit0 a byte from the NABU, bit1 all sent */
#define AD_HCCA_IN    IO(0x8812)  /* R: byte from the NABU (reading takes it) */
#define AD_KBD        IO(0x8813)  /* W: keyboard byte; R: bit0 the queue is full */
#define AD_JOY1       IO(0x8814)  /* R: left, down, right, up, fire */
#define AD_JOY2       IO(0x8815)
#define AD_ROM8K      IO(0x8816)  /* W: bit0 the ROM is 8K */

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

/* AD_RESET bits */
#define RESET_KEEP 0x80

/* AD_EVENTS bits */
#define EV_RESET   0x01

/* AD_HCCA_STAT bits */
#define HCCA_IN    0x01
#define HCCA_IDLE  0x02

/* SRAM */
#define SRAM_RAM   0x00000UL
#define SRAM_ROM   0x10000UL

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
void key_poll(void);          /* PS/2 codes: NABU keys out, menu keys queued */
BYTE key_menu(void);          /* next key for the menu, 0 = none */
void key_flush(void);
void key_nabu_reset(void);    /* the NABU was reset: start the keyboard again */
extern BYTE key_hot;          /* K_F12 or K_CAD seen while the NABU runs */
extern BYTE key_mode;         /* 1: keys go to the menu */

/* adapter.c */
void adapter_run(void);       /* serve the NABU; returns when the menu should open */
void adapter_reset(void);     /* forget the open files (after the source changed) */

/* main.c: the source of the programs */
#define SRC_NONE    0
#define SRC_PROGRAM 1         /* one .NAB file is image 1 */
#define SRC_CYCLE   2         /* a folder of nnnnnn.PAK files */

extern BYTE src_kind;
extern char src_dir[80];      /* folder of the source (and the NHACP storage) */
extern char src_file[13];     /* the program's file name */

BYTE idle(void);              /* keys, pads, menu button; 1 = open the menu */

/* files: map a file to its card sectors */
#define MAX_EXT 16

struct extent {
    DWORD sector;
    WORD n;                   /* sectors */
};

struct mapped {
    BYTE next;                /* extents */
    BYTE rdo;
    DWORD size;
    struct extent ext[MAX_EXT];
};

BYTE map_file(struct mapped *m, const char *p);           /* 0 = done */
BYTE mapped_read(struct mapped *m, DWORD off, BYTE *dst, WORD n);
BYTE mapped_write(struct mapped *m, DWORD off, const BYTE *src, WORD n);
BYTE card_ok(void);

#endif
