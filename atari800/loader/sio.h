/* The disk drives, and what the Atari asks for through the page D1xx */

#ifndef SIO_H
#define SIO_H

#include "pff/pff.h"

/* An open file: the part of FATFS that is about it */
struct file {
    DWORD part[5];
};

struct drive {
    BYTE in;                    /* there is a disk */
    BYTE wp, rdo;
    BYTE head;                  /* the header's size: 16 (.ATR) or 0 */
    BYTE padded;                /* double density: the first three sectors take 256 bytes, too */
    UINT size;                  /* of a sector: 128 or 256 */
    UINT sectors;
    struct file f;
    char path[80];
    char name[13];
};

#define DRIVES 2
extern struct drive drives[DRIVES];

/* A program (.XEX) for the next cold start.  prog_state: 0 none or it runs, 1 it
 * will come, 2 it is being loaded */
extern BYTE prog_state;
extern struct file prog_file;

extern BYTE cart_kind;          /* the machine's cartridge, 0 = none */
extern BYTE run_cfg;            /* what it runs with */
extern FATFS fs;

void use_file(struct file *f);          /* makes it the open file; 0: none */
void grab_file(struct file *f);         /* f = the file that pf_open() opened */
const char *insert_disk(struct drive *d, const char *p, const char *name, BYTE rdo);
BYTE mount(void);                       /* 1: ok; then relocate() */
void relocate(void);                    /* find the open files on the card again */
BYTE card_ok(void);                     /* it is the one we know, or it is now */

void put_stub(void);
void trap(void);                        /* the Atari waits */
void sio_poll(void);                    /* a command on the serial bus? */
void sio_reset(void);

extern char prog_path[96];
extern const char *note;

#endif
