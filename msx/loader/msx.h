/* Phoenix MSX core: the loader's I/O ports, memory and functions.
 * See the comment at the top of ../rtl/msx_phoenix.v. */

#ifndef MSX_H
#define MSX_H

__sfr __at 0x00 SPI_DATA;     /* W: send a byte, R: the received byte */
__sfr __at 0x02 SPI_CTRL;     /* W: CTRL_*, R: STAT_* */
__sfr __at 0x03 CARD_CLR;     /* W: forget "card out" */
__sfr __at 0x04 WIN_BANK;     /* the window's 16K bank of the SRAM */
__sfr __at 0x05 SHOW;         /* bit0 display (and hold the sound), bit1 LED */
__sfr __at 0x06 FRAMES;
__sfr __at 0x07 KEY_CODE;     /* PS/2 scan code (reading takes it) */
__sfr __at 0x08 KEY_AVAIL;
__sfr __at 0x09 PAD;
__sfr __at 0x0A WHY;          /* R: WHY_*, W: clear */
__sfr __at 0x0B RET_LO;       /* the return address */
__sfr __at 0x0C RET_HI;
__sfr __at 0x0E MSX_RESET;    /* W: reset the MSX (doesn't return) */
__sfr __at 0x0F SLOT0;        /* bit0 there is a ROM at 8000 */
__sfr __at 0x10 CART1_TYPE;
__sfr __at 0x11 CART2_TYPE;
__sfr __at 0x12 CART1_BASE;
__sfr __at 0x13 CART2_BASE;
__sfr __at 0x14 CART1_MASK;
__sfr __at 0x15 CART2_MASK;
__sfr __at 0x16 BANK_SEL;     /* bit3 slot 2, bits 2-0 address / 8K */
__sfr __at 0x17 BANK_VAL;     /* bit7 there is ROM, bits 5-0 page */

#define OSD       ((BYTE *)0x7000)      /* 40 x 30 */
#define WINDOW    ((BYTE *)0x8000)      /* 16K */

#define CTRL_SELECT   0x01
#define CTRL_SLOW     0x02
#define STAT_BUSY     0x80
#define STAT_CARD     0x40
#define STAT_CARD_OUT 0x20

#define WHY_CALL   0x01       /* OUT to port 2F */
#define WHY_MENU   0x02
#define WHY_COLD   0x04
#define WHY_WARM   0x08

#define PAD_UP     0x01
#define PAD_DOWN   0x02
#define PAD_LEFT   0x04
#define PAD_RIGHT  0x08
#define PAD_FIRE1  0x10
#define PAD_FIRE2  0x20
#define PAD_MENU   0x40

/* SRAM, in 16K banks and in 8K pages */
#define BANK_RAM   0
#define BANK_BIOS  4
#define BANK_LOGO  6
#define BANK_DISK  7
#define PAGE_DISK  0x0E
#define PAGE_CARTS 0x12
#define CART_PAGES (0x40 - PAGE_CARTS)
#define PAGE_EMPTY 0x3F         /* the last one: FF, for an SCC alone in slot 2 */

/* Cartridge types (rtl) */
#define M_PLAIN   0
#define M_ASCII8  1
#define M_ASCII16 2
#define M_KONAMI  3
#define M_SCC     4

/* The MSX's registers, as crt0.s saves them */
struct regs {
    WORD hl2, de2, bc2, af2, iy, ix;
    BYTE l, h, e, d, c, b, f, a;
};
#define REGS ((volatile struct regs *)0xFFE4)
#define F_CARRY 0x01

/* The menu's keys (besides ASCII) */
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

/* files.c: files on the card, by their sectors */
#define MAX_EXT 16            /* pieces of a file, at most */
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
extern FATFS fs;
BYTE mount(void);
BYTE map_file(struct mapped *m, const char *p);      /* 0 = done, else MAP_* */
#define MAP_NONE   1
#define MAP_PIECES 2
DWORD sector_of(struct mapped *m, WORD s);           /* 0 = none */
BYTE load_pages(struct mapped *m, WORD from, WORD n, BYTE page);
BYTE card_ok(void);           /* mounts the card again after it was out */

/* diskio.c */
BYTE disk_read_sector(DWORD sector, BYTE *dst);      /* 0 = done */
BYTE disk_write_sector(DWORD sector, const BYTE *src);
void disk_forget(void);

/* keys.c */
BYTE key_menu(void);          /* next key for the menu, 0 = none */
void key_flush(void);

/* carts.c */
struct cart {
    char path[96];            /* "" = none */
    BYTE type, base, pages;
    WORD start;               /* the 8K blocks of the address space, bit = there */
    BYTE first;               /* the 8K block with the file's first page */
};
extern struct cart cart[2];
const char *cart_load(BYTE n, const char *p);        /* 0, or a message */
void cart_eject(BYTE n);
void cart_type(BYTE n, BYTE type);
void carts_prepare(void);     /* set the slots up for a reset */
extern const char * const type_names[];

/* disk.c */
extern char fd_path[2][96];   /* "" = no disk */
extern struct mapped fd[2];
extern BYTE disk_rom;         /* DISK.ROM is loaded */
const char *fd_insert(BYTE d, const char *p, BYTE rdo);
void fd_eject(BYTE d);
BYTE disk_patch(void);        /* the ROM in the SRAM; 1 = done */
void disk_call(BYTE pc);      /* pc: low byte of the return address, 40xx */

/* tape.c */
extern char tape_path[96];
extern struct mapped tape;
extern DWORD tape_pos;
const char *tape_insert(const char *p);
void tape_eject(void);
void tape_patch(void);        /* the BIOS in the SRAM */
void tape_call(BYTE pc);      /* pc: 00xx */

/* main.c */
void relocate(void);          /* after a card change: find the files again */

#endif
