/* Phoenix TI-99/4A loader: the overlay's hardware (../rtl/ti_phoenix.v) */
#ifndef TI_H
#define TI_H

typedef unsigned char u8;
typedef unsigned int u16;       /* 16 bits on the 9900 */
#ifdef HOST_TEST
typedef unsigned int u32;
#else
typedef unsigned long u32;
#endif

#define PORT(n)     (*(volatile u16 *)(0x7800 + (n)))
#define SPI_BYTE    PORT(0x00)  /* W: send one; R: the last bytes received */
#define SPI_CTRL    PORT(0x04)
#define SPI_SELECT  1
#define SPI_SLOW    2
#define CARD_SEEN   4           /* W: forget that the card was out */
#define CARD_IN     0x40        /* R */
#define CARD_OUT    0x20
#define PAGE_ERR    0x10        /* a page of the cartridge couldn't be read */
#define WIN0        PORT(0x08)  /* SRAM page at 8000 */
#define WIN1        PORT(0x0A)  /* and at A000 */
#define DISPLAY     PORT(0x0C)
#define FRAMES      PORT(0x0E)
#define KEY_CODE    PORT(0x10)
#define PAD         PORT(0x12)
#define WHY         PORT(0x14)
#define WHY_DSR     1
#define WHY_MENU    2
#define WHY_COLD    4
#define WHY_EE      8           /* UberGROM's EEPROM was written */
#define WHY_FLASH   16          /* a command for its flash */
#define WHY_AMS     32          /* an AMS page isn't there */
#define BANK_MASK   PORT(0x1A)
#define CART        PORT(0x1C)  /* W: what the cartridge has */
#define C_ROM       1
#define C_PAGED     2           /* ROM from the card */
#define C_UBER      4
#define C_GIGA      8
#define C_GROM      16
#define C_BYTES     32          /* the card counts bytes */
#define OVERDRIVE   PORT(0x1E)
#define ROM_AT      PORT(0x20)  /* the files' first sectors, high and low word */
#define ROM_AT_L    PORT(0x22)
#define GROM_AT     PORT(0x24)
#define GROM_AT_L   PORT(0x26)

#define AMS_MODE    PORT(0x28)  /* W: 0 128K, 1 1M, 3 512K */
#define AMS_REG(r)  PORT(0x40 + ((r) << 1))     /* W: 20 + a frame */
#define AMS_THERE   0x2000      /* R; bits 12-8 the frame, 7-0 the register */
#define AMS_TAG     PORT(0x60)  /* W: frame, page; R of the chosen frame: */
#define AMS_DIRTY   0x8000
#define AMS_USED    0x4000
#define AMS_SEL     PORT(0x62)  /* W: choose a frame; +100: forget it was used */

#define VDP_STAT    PORT(0x82)  /* R: the F18A, a byte in the high half */
#define VDP_DATA    PORT(0x84)  /* W */
#define VDP_ADDR    PORT(0x86)  /* W */

#define OSD         ((u8 *)0x7000)
#define WINDOW0     ((u8 *)0x8000)
#define WINDOW1     ((u8 *)0xA000)

/* SRAM pages (8K) */
#define P_AMS       0
#define P_ROM       16
#define P_GROM      17
#define P_URAM      22          /* the speech ROM's first half, or UberGROM's RAM; 23: 1C00 flash registers, 1E00 a buffer */
#define P_EE        24          /* its EEPROM or a Gigacart's GROM; 1000: the DSR */
#define P_CGROM     25
#define P_CROM      30
#define P_SPCH      60          /* the first half with an UberGROM; 62: the second */

/* sd.c.  0 = it worked */
u8 sd_init(void);
u8 sd_read(u32 sector, u8 *dst);
u8 sd_write(u32 sector, const u8 *src);
u8 sd_read8(u32 sector, u8 *dst);           /* 4K at once */
u8 sd_write8(u32 sector, const u8 *src);    /* the card may be busy afterwards */
void sd_ready(void);            /* until it isn't */
u32 sd_addr(u32 sector);        /* as the card wants it */

/* lib.s */
void spi_read_block(u8 *dst);   /* 512 bytes */
void spi_write_block(const u8 *src);
void fill(void *dst, u16 words, u16 value);

/* fat.c */
struct dirent {
    u32 clus;
    u32 size;
    u8  attr;
    char name[128];             /* long name if it has one */
};
#define A_DIR 0x10
extern struct dirent de;        /* what dir_next() found */
u8  fat_mount(void);            /* 0 = it worked */
void dir_open(u32 clus);        /* 0 = the root */
u8  dir_next(void);             /* 1 = one more, 0 = no more, 2 = error */
void file_open(u32 clus);
u8  file_next(u8 *dst);         /* the next sector.  0 = it worked */

struct frag {                   /* a piece of a file: from its block "at" on */
    u16 at;
    u32 sec;
};
u8  file_frags(u32 clus, u16 blocks, struct frag *f, u8 max);  /* how many, 0 = error */

u8  file_whole(u32 clus, u32 blocks, u32 *sec);     /* 1: in one piece, from *sec on */

/* dsk.c */
#define N_FRAG 24
struct drive {
    u16 sectors;                /* of 256 bytes; 0: no disk */
    u8  ro;
    u8  n_frag;
    struct frag frag[N_FRAG];
};
extern struct drive dsk[3];
void dsk_init(void);
void dsk_call(void);
void dsk_eject(u8 n);
u8  dsk_insert(u8 n, u32 clus, u32 size, u8 ro);

/* keys.c */
enum { K_NONE, K_UP, K_DOWN, K_PGUP, K_PGDN, K_HOME, K_END, K_ENTER, K_ESC,
       K_BS, K_F5, K_SPACE, K_TAB };            /* or a letter or digit */
u8  key_get(void);
void key_flush(void);
void key_released(void);        /* wait until nothing is held */

#endif
