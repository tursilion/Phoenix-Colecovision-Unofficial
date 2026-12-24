/* The NABU network adapter, on the HCCA.
 *
 * The classic adapter protocol (as in nabud by Jason R. Thorpe and Nick
 * Daniels' NabuNetworkEmulator): the NABU asks for segments of numbered
 * images; an image is a file in the source's folder, nnnnnn.PAK (the
 * original network's packets, as the cycles are kept) or nnnnnn.NAB (a
 * program, cut into packets here); with a program chosen in the menu,
 * image 1 is that program.  Image 7FFFFF is the time.  To boot a floppy
 * disk, image 1 is a small program that does it (fd_boot, in fdc.c).
 *
 * NHACP 0.1 (storage for CP/M and others): files in the source's folder,
 * opened, read and written by offset or block.  Up to MAX_FILES at once.
 *
 * The NABU sends one request at a time and waits for the answer, so this
 * is a plain loop: rx() waits for a byte (and does the keyboard and the
 * pads while it waits), tx() sends one.  When the NABU is reset, or the
 * menu is wanted, rx() and tx() leave with longjmp.
 */

#include <string.h>
#include <setjmp.h>
#include "pff/pff.h"
#include "nabu.h"

static jmp_buf jb;

static BYTE rx(void);
static void tx(BYTE b);

/* ------------------------------------------------------------------------ */
/* CRC-16/GENIBUS (poly 1021, init FFFF, inverted) */

static BYTE crc_thi[256], crc_tlo[256];
static BYTE crc_hi, crc_lo;

static void crc_table(void)
{
    WORD c;
    BYTE i, b;
    i = 0;
    do {
        c = (WORD)i << 8;
        for (b = 0; b < 8; ++b)
            c = (c & 0x8000) ? (c << 1) ^ 0x1021 : c << 1;
        crc_thi[i] = (BYTE)(c >> 8);
        crc_tlo[i] = (BYTE)c;
    } while (++i);
}

/* Send a packet byte: escaped, and into the CRC */
static void send_pkt(BYTE b)
{
    BYTE i = crc_hi ^ b;
    crc_hi = crc_lo ^ crc_thi[i];
    crc_lo = crc_tlo[i];
    if (b == 0x10)
        tx(0x10);
    tx(b);
}

static void send_crc(void)
{
    BYTE h = ~crc_hi, l = ~crc_lo;
    if (h == 0x10) tx(0x10);
    tx(h);
    if (l == 0x10) tx(0x10);
    tx(l);
}

/* ------------------------------------------------------------------------ */
/* Bytes on the HCCA */

static BYTE wait_hcca(BYTE out)
{
    for (;;) {
        if (out ? AD_HCCA_OUT != 0 : (AD_HCCA_STAT & HCCA_IN) != 0)
            return 1;
        if (AD_EVENTS & EV_RESET)
            longjmp(jb, 1);
        if (idle())
            longjmp(jb, 2);
    }
}

static BYTE rx(void)
{
    if (!(AD_HCCA_STAT & HCCA_IN))
        wait_hcca(0);
    return AD_HCCA_IN;
}

static void tx(BYTE b)
{
    if (AD_HCCA_OUT == 0)
        wait_hcca(1);
    AD_HCCA_OUT = b;
}

static void tx_ack(void)
{
    tx(0x10);
    tx(0x06);
}

static void tx_done(void)
{
    tx(0x10);
    tx(0xE1);
}

static void rx_n(BYTE *p, WORD n)
{
    while (n--)
        *p++ = rx();
}

/* ------------------------------------------------------------------------ */
/* Files */

static BYTE buf[512];
static char name[96];

/* name = the source's folder + / + f */
static void file_path(const char *f)
{
    strcpy(name, src_dir);
    if (name[0])
        strcat(name, "/");
    strncat(name, f, sizeof(name) - 1 - strlen(name));
}

static const char hex[] = "0123456789ABCDEF";

/* "nnnnnn.ext" */
static void image_name(char *s, DWORD n, const char *ext)
{
    BYTE i;
    for (i = 0; i < 6; ++i) {
        s[5 - i] = hex[(BYTE)n & 15];
        n >>= 4;
    }
    s[6] = '.';
    strcpy(s + 7, ext);
}

/* The files mapped lately (finding a big file's pieces takes a while):
 * CP/M opens its disk images again and again */
#define NCACHE 4
static struct mapped mc[NCACHE];
static char mc_name[NCACHE][40];
static BYTE mc_next;

static BYTE map_cached(struct mapped *m)
{
    BYTE i;
    for (i = 0; i < NCACHE; ++i)
        if (mc_name[i][0] && !strcmp(mc_name[i], name)) {
            memcpy(m, &mc[i], sizeof(*m));
            return 0;
        }
    if (map_file(m, name))
        return 1;
    if (strlen(name) < sizeof(mc_name[0])) {
        i = mc_next;
        mc_next = (mc_next + 1) & (NCACHE - 1);
        memcpy(&mc[i], m, sizeof(*m));
        strcpy(mc_name[i], name);
    }
    return 0;
}

/* ------------------------------------------------------------------------ */
/* The classic protocol: images */

static struct mapped img;
static DWORD img_num = 0xFFFFFFFFUL;
static BYTE img_pak;
static BYTE img_boot;                   /* it is fd_boot, not a file */

static BYTE load_image(DWORD n)
{
    char f[12];
    if (n == img_num)
        return 1;
    img_num = 0xFFFFFFFFUL;
    img_boot = 0;
    if (n == 1 && src_kind == SRC_DISK) {
        img_boot = 1;
        img_pak = 0;
        img.size = fd_boot_size;
        img_num = n;
        return 1;
    }
    if (!card_ok())
        return 0;
    if (n == 1 && src_kind == SRC_PROGRAM) {
        file_path(src_file);
        img_pak = 0;
    } else {
        image_name(f, n, "PAK");
        file_path(f);
        img_pak = 1;
        if (map_file(&img, name)) {
            image_name(f, n, "NAB");
            file_path(f);
            img_pak = 0;
        } else {
            img_num = n;
            return 1;
        }
    }
    if (map_file(&img, name))
        return 0;
    img_num = n;
    return 1;
}

/* Send bytes off..off+n-1 of the image as packet bytes */
static BYTE send_part(DWORD off, WORD n)
{
    WORD part, i;
    while (n) {
        part = 512 - ((WORD)off & 511);
        if (part > n)
            part = n;
        if (img_boot)
            memcpy(buf, fd_boot + (BYTE)off, part);
        else if (mapped_read(&img, off, buf, part))
            return 1;
        for (i = 0; i < part; ++i)
            send_pkt(buf[i]);
        off += part;
        n -= part;
    }
    return 0;
}

static void unauthorized(void)
{
    BYTE a[2];
    tx(0x90);
    rx_n(a, 2);
}

static BYTE authorized(void)
{
    BYTE a[2];
    tx(0x91);
    rx_n(a, 2);
    if (a[0] != 0x10 || a[1] != 0x06)
        return 0;
    crc_hi = crc_lo = 0xFF;
    return 1;
}

static void send_header(DWORD image, BYTE seg, WORD off, BYTE last)
{
    send_pkt((BYTE)(image >> 16));
    send_pkt((BYTE)(image >> 8));
    send_pkt((BYTE)image);
    send_pkt(seg);
    send_pkt(0x01);                     /* owner */
    send_pkt(0x7F);                     /* tier */
    send_pkt(0xFF);
    send_pkt(0xFF);
    send_pkt(0xFF);
    send_pkt(0x7F);                     /* mystery */
    send_pkt(0x80);
    send_pkt((seg == 0 ? 0xA1 : 0x20) | (last ? 0x10 : 0x00));
    send_pkt(seg);                      /* segment, little-endian */
    send_pkt(0);
    send_pkt((BYTE)(off >> 8));         /* offset, big-endian */
    send_pkt((BYTE)off);
}

static WORD clock_frames;
static BYTE clock_last;
static BYTE clk_s, clk_m, clk_h;

/* The time: no clock on the board, so it counts from 00:00 at power-on */
static void send_time(void)
{
    static const BYTE t[4] = { 0x02, 0x02, 1, 84 };
    BYTE i, f = AD_FRAME;
    clock_frames += (BYTE)(f - clock_last);
    clock_last = f;
    while (clock_frames >= 60) {
        clock_frames -= 60;
        if (++clk_s == 60) {
            clk_s = 0;
            if (++clk_m == 60) {
                clk_m = 0;
                if (++clk_h == 24)
                    clk_h = 0;
            }
        }
    }
    if (!authorized())
        return;
    send_header(0x7FFFFFUL, 0, 0, 1);
    for (i = 0; i < 4; ++i)
        send_pkt(t[i]);
    send_pkt(1);                        /* January 1st */
    send_pkt(1);
    send_pkt(clk_h);
    send_pkt(clk_m);
    send_pkt(clk_s);
    send_crc();
    tx_done();
}

static void packet_request(void)
{
    BYTE m[4];
    BYTE seg, last;
    DWORD image, off;
    WORD len;

    tx_ack();
    rx_n(m, 4);
    seg = m[0];
    image = m[1] | ((WORD)m[2] << 8) | ((DWORD)m[3] << 16);
    tx(0xE4);                           /* confirmed */

    if (image == 0x7FFFFFUL) {
        if (seg == 0)
            send_time();
        else
            unauthorized();
        return;
    }
    if (!load_image(image)) {
        unauthorized();
        return;
    }

    last = 0;
    if (img_pak) {
        /* the packets are in the file, each after a 2-byte length */
        off = (DWORD)seg * 1011 + 2;
        len = 1009;
        if (off >= img.size || img.size - off < 18) {
            unauthorized();
            return;
        }
        if (off + len >= img.size) {
            len = (WORD)(img.size - off);
            last = 1;
        }
        if (!authorized())
            return;
        send_part(off, len - 2);        /* the CRC is made again */
    } else {
        off = (DWORD)seg * 991;
        len = 991;
        if (off >= img.size) {
            unauthorized();
            return;
        }
        if (off + len >= img.size) {
            len = (WORD)(img.size - off);
            last = 1;
        }
        if (!authorized())
            return;
        send_header(image, seg, (WORD)off, last);
        send_part(off, len);
    }
    send_crc();
    tx_done();
}

/* ------------------------------------------------------------------------ */
/* NHACP 0.1 */

#define MAX_FILES 6

/* The NABU names its files (descriptors 00-FE); slot i holds nf_id[i] */
static struct mapped nf[MAX_FILES];
static BYTE nf_open[MAX_FILES];
static BYTE nf_id[MAX_FILES];
static DWORD nf_pos[MAX_FILES];

static BYTE rq[1100];                   /* the request after its length */
static WORD rq_len;

#define NH_ENOTSUP 1
#define NH_EPERM   2
#define NH_ENOENT  3
#define NH_EIO     4
#define NH_EBADF   5
#define NH_EINVAL  11
#define NH_ENFILE  12

static void tx16(WORD v)
{
    tx((BYTE)v);
    tx((BYTE)(v >> 8));
}

static void tx32(DWORD v)
{
    tx16((WORD)v);
    tx16((WORD)(v >> 16));
}

static WORD get16(const BYTE *p)
{
    return p[0] | ((WORD)p[1] << 8);
}

static DWORD get32(const BYTE *p)
{
    return get16(p) | ((DWORD)get16(p + 2) << 16);
}

static void nh_error(WORD code)
{
    tx16(4);
    tx(0x82);
    tx16(code);
    tx(0);                              /* no message */
}

static void nh_ok(void)
{
    tx16(1);
    tx(0x81);
}

static void nh_value32(DWORD v)
{
    tx16(5);
    tx(0x89);
    tx32(v);
}

static void nh_close_all(void)
{
    memset(nf_open, 0, sizeof(nf_open));
}

/* The slot of descriptor fd, MAX_FILES if none */
static BYTE nh_slot(BYTE fd)
{
    BYTE i;
    for (i = 0; i < MAX_FILES; ++i)
        if (nf_open[i] && nf_id[i] == fd)
            break;
    return i;
}

static struct mapped *nh_file(BYTE fd)
{
    BYTE i = nh_slot(fd);
    return i < MAX_FILES ? &nf[i] : 0;
}

static void nh_hello(void)
{
    static const char id[] = "Phoenix NABU";
    BYTE session = rq[0];       /* (stored there by nhacp()) */
    BYTE i;
    if (rq_len < 8 || memcmp(rq + 2, "ACP", 3) || get16(rq + 5) != 0x0001 || get16(rq + 7))
        return;                         /* not for us: no answer */
    nh_close_all();
    tx16(1 + 1 + 2 + 1 + sizeof(id) - 1);
    tx(0x80);
    tx(session == 0xFF ? 1 : session);
    tx16(0x0001);
    tx(sizeof(id) - 1);
    for (i = 0; i < sizeof(id) - 1; ++i)
        tx(id[i]);
}

static void nh_open(const BYTE *p)
{
    BYTE fd = p[0], l = p[3], i;
    WORD flags = get16(p + 1);
    char f[40];

    if (l >= sizeof(f) || rq_len < 5 + l) {
        nh_error(NH_EINVAL);
        return;
    }
    memcpy(f, p + 4, l);
    f[l] = 0;
    if (fd == 0xFF) {                   /* any descriptor: the lowest free */
        for (fd = 0; nh_slot(fd) < MAX_FILES; ++fd)
            ;
    } else if ((i = nh_slot(fd)) < MAX_FILES)
        nf_open[i] = 0;                 /* it is opened again */
    for (i = 0; i < MAX_FILES && nf_open[i]; ++i)
        ;
    if (i == MAX_FILES) {
        nh_error(NH_ENFILE);
        return;
    }
    if (!card_ok()) {
        nh_error(NH_EIO);
        return;
    }
    file_path(f);
    if (map_cached(&nf[i])) {
        nh_error(NH_ENOENT);            /* (no new files: Petit FatFs can't make them) */
        return;
    }
    if ((flags & 7) == 0)
        nf[i].rdo = 1;                  /* opened read-only */
    nf_open[i] = 1;
    nf_id[i] = fd;
    nf_pos[i] = 0;
    tx16(6);
    tx(0x83);
    tx(fd);
    tx32(nf[i].size);
}

/* DATA-BUFFER with n bytes of file m from off (zeros past the end, up to
 * pad bytes in all) */
static void nh_data(struct mapped *m, DWORD off, WORD n, WORD pad)
{
    WORD part, i;
    tx16(3 + pad);
    tx(0x84);
    tx16(pad);
    while (n) {
        part = 512 - ((WORD)off & 511);
        if (part > n)
            part = n;
        if (mapped_read(m, off, buf, part))
            memset(buf, 0, part);       /* (too late for an error) */
        for (i = 0; i < part; ++i)
            tx(buf[i]);
        off += part;
        n -= part;
        pad -= part;
    }
    while (pad--)
        tx(0);
}

/* The bytes of file m that there are from off, at most n */
static WORD avail(struct mapped *m, DWORD off, WORD n)
{
    if (off >= m->size)
        return 0;
    if (m->size - off < n)
        return (WORD)(m->size - off);
    return n;
}

static void nh_get(const BYTE *p, BYTE block)
{
    struct mapped *m = nh_file(p[0]);
    DWORD off = get32(p + 1);
    WORD n = get16(p + 5), a;
    if (!m) {
        nh_error(NH_EBADF);
        return;
    }
    if (n > 1024) {
        nh_error(NH_EINVAL);
        return;
    }
    if (block)
        off *= n;
    a = avail(m, off, n);
    /* a block past the end is empty; a part block is filled with zeros */
    nh_data(m, off, a, block ? (a ? n : 0) : a);
}

static void nh_put(const BYTE *p, BYTE block)
{
    struct mapped *m = nh_file(p[0]);
    DWORD off = get32(p + 1);
    WORD n = get16(p + 5);
    if (!m) {
        nh_error(NH_EBADF);
        return;
    }
    if (rq_len < 8 + n) {
        nh_error(NH_EINVAL);
        return;
    }
    if (block)
        off *= n;
    if (m->rdo) {
        nh_error(NH_EPERM);
        return;
    }
    if (avail(m, off, n) != n) {
        nh_error(NH_EINVAL);            /* (files can't grow) */
        return;
    }
    if (!card_ok() || mapped_write(m, off, p + 7, n)) {
        nh_error(NH_EIO);
        return;
    }
    nh_ok();
}

static void nh_read(const BYTE *p)
{
    BYTE fd = nh_slot(p[0]);
    struct mapped *m = nh_file(p[0]);
    WORD n = get16(p + 3), a;
    if (!m) {
        nh_error(NH_EBADF);
        return;
    }
    if (n > 1024) {
        nh_error(NH_EINVAL);
        return;
    }
    a = avail(m, nf_pos[fd], n);
    nh_data(m, nf_pos[fd], a, a);
    nf_pos[fd] += a;
}

static void nh_write(const BYTE *p)
{
    BYTE fd = nh_slot(p[0]);
    struct mapped *m = nh_file(p[0]);
    WORD n = get16(p + 3);
    if (!m) {
        nh_error(NH_EBADF);
        return;
    }
    if (rq_len < 6 + n || avail(m, nf_pos[fd], n) != n) {
        nh_error(NH_EINVAL);
        return;
    }
    if (m->rdo) {
        nh_error(NH_EPERM);
        return;
    }
    if (!card_ok() || mapped_write(m, nf_pos[fd], p + 5, n)) {
        nh_error(NH_EIO);
        return;
    }
    nf_pos[fd] += n;
    nh_ok();
}

static void nh_seek(const BYTE *p)
{
    BYTE fd = nh_slot(p[0]);
    struct mapped *m = nh_file(p[0]);
    long off = (long)get32(p + 1);
    long base;
    if (!m) {
        nh_error(NH_EBADF);
        return;
    }
    base = p[5] == 0 ? 0 : p[5] == 1 ? (long)nf_pos[fd] : (long)m->size;
    off += base;
    if (off < 0) {
        nh_error(NH_EINVAL);
        return;
    }
    nf_pos[fd] = (DWORD)off;
    nh_value32(nf_pos[fd]);
}

static void nh_info(const BYTE *p)
{
    static const char dt[] = "19840101000000";
    struct mapped *m = nh_file(p[0]);
    BYTE i;
    if (!m) {
        nh_error(NH_EBADF);
        return;
    }
    tx16(1 + 14 + 2 + 4 + 1);
    tx(0x86);
    for (i = 0; i < 14; ++i)
        tx(dt[i]);
    tx16(m->rdo ? 0x0001 : 0x0003);    /* readable, writable */
    tx32(m->size);
    tx(0);                              /* name */
}

static void nh_date(void)
{
    static const char dt[] = "19840101000000";
    BYTE i;
    tx16(15);
    tx(0x85);
    for (i = 0; i < 14; ++i)
        tx(dt[i]);
}

static void nhacp(void)
{
    BYTE session = rx();
    BYTE type;
    const BYTE *p;
    WORD l;

    l = rx();
    l |= (WORD)rx() << 8;
    rq_len = l;
    if (l == 0 || l > sizeof(rq) - 1) {
        while (l--)                     /* too long: skip it */
            rx();
        nh_error(NH_EINVAL);
        return;
    }
    rx_n(rq + 1, l);                    /* rq[1] is the type */
    rq[0] = session;
    type = rq[1];
    p = rq + 2;
    switch (type) {
    case 0x00: nh_hello(); break;
    case 0x01: nh_open(p); break;
    case 0x02: nh_get(p, 0); break;
    case 0x03: nh_put(p, 0); break;
    case 0x04: nh_date(); break;
    case 0x05:                          /* FILE-CLOSE: no answer */
        if ((l = nh_slot(p[0])) < MAX_FILES)
            nf_open[l] = 0;
        break;
    case 0x07: nh_get(p, 1); break;
    case 0x08: nh_put(p, 1); break;
    case 0x09: nh_read(p); break;
    case 0x0A: nh_write(p); break;
    case 0x0B: nh_seek(p); break;
    case 0x0C: nh_info(p); break;
    case 0xEF: nh_close_all(); break;   /* GOODBYE: no answer */
    default:   nh_error(NH_ENOTSUP); break;
    }
}

/* ------------------------------------------------------------------------ */

void adapter_reset(void)
{
    BYTE i;
    img_num = 0xFFFFFFFFUL;
    nh_close_all();
    for (i = 0; i < NCACHE; ++i)
        mc_name[i][0] = 0;
}

static BYTE crc_ready;

void adapter_run(void)
{
    BYTE m, d[2];

    if (!crc_ready) {
        crc_table();
        crc_ready = 1;
    }
    switch (setjmp(jb)) {
    case 2:
        return;                         /* the menu */
    case 1:                             /* the NABU was reset */
        AD_EVENTS = EV_RESET;
        key_nabu_reset();
        fdc_reset();
        nh_close_all();
        break;
    default:
        break;
    }

    for (;;) {
        m = rx();
        switch (m) {
        case 0x80:                      /* RESET */
            tx_ack();
            tx(0xE4);
            break;
        case 0x81:                      /* the "mystery" message */
            tx_ack();
            rx_n(d, 2);
            tx(0xE4);
            break;
        case 0x82:                      /* GET-STATUS */
            tx_ack();
            m = rx();
            if (m == 0x01 || m == 0x1E) {
                tx(0x1F);               /* signal: yes */
                tx_done();
            }
            break;
        case 0x83:                      /* START-UP */
            tx_ack();
            tx(0xE4);
            break;
        case 0x84:
            packet_request();
            break;
        case 0x85:                      /* CHANGE-CHANNEL */
            tx_ack();
            rx_n(d, 2);
            tx(0xE4);
            break;
        case 0x8F:
            nhacp();
            break;
        default:
            break;
        }
    }
}
