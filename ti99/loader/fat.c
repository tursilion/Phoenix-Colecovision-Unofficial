/* A small FAT16 and FAT32 reader with long file names */
#include "ti.h"

static u8  fat32;
static u8  csize;               /* sectors in a cluster */
static u8  cshift;              /* and its logarithm */
static u32 fat_base, data_base, root;   /* root: sector, or cluster (FAT32) */
static u16 root_secs;

static u8  buf[512];            /* the directory's sector */
static u8  fbuf[512];           /* the FAT's */
static u32 fbuf_sec;

struct dirent de;

static u16 le16(const u8 *p)
{
    return (u16)p[0] | (u16)p[1] << 8;
}

static u32 le32(const u8 *p)
{
    return (u32)le16(p + 2) << 16 | le16(p);
}

static u8 is_fat(void)
{
    if (buf[510] != 0x55 || buf[511] != 0xAA || le16(buf + 11) != 512)
        return 0;
    return buf[13] != 0 && buf[16] != 0;
}

u8 fat_mount(void)
{
    u32 start = 0, n;
    u16 rs;
    u8  c;

    fbuf_sec = 0xFFFFFFFFUL;
    if (sd_init())
        return 1;
    if (sd_read(0, buf))
        return 2;
    if (!is_fat()) {
        if (buf[510] != 0x55 || buf[511] != 0xAA)
            return 3;
        start = le32(buf + 454);        /* the first partition */
        if (sd_read(start, buf))
            return 2;
        if (!is_fat())
            return 3;
    }
    csize = buf[13];
    cshift = 0;
    for (c = csize; c > 1; c >>= 1)
        ++cshift;
    rs = le16(buf + 17);                /* root directory entries */
    fat32 = rs == 0;
    fat_base = start + le16(buf + 14);
    n = le16(buf + 22);
    if (n == 0)
        n = le32(buf + 36);
    data_base = fat_base;
    for (c = buf[16]; c; --c)
        data_base += n;
    if (fat32) {
        root = le32(buf + 44);
        root_secs = 0;
    } else {
        root = data_base;
        root_secs = (rs + 15) >> 4;
        data_base += root_secs;
    }
    return 0;
}

static u32 clus_sec(u32 c)
{
    return data_base + ((c - 2) << cshift);
}

/* The cluster after c, or 0 */
static u32 next_clus(u32 c)
{
    u32 s = fat_base + (c >> (fat32 ? 7 : 8));
    u16 o = (u16)c & (fat32 ? 127 : 255);
    if (s != fbuf_sec) {
        fbuf_sec = 0xFFFFFFFFUL;
        if (sd_read(s, fbuf))
            return 0;
        fbuf_sec = s;
    }
    if (fat32) {
        c = le32(fbuf + (o << 2)) & 0x0FFFFFFFUL;
        if (c >= 0x0FFFFFF7UL)
            return 0;
    } else {
        c = le16(fbuf + (o << 1));
        if (c >= 0xFFF7UL)
            return 0;
    }
    return c < 2 ? 0 : c;
}

/* A chain of sectors */
struct chain {
    u32 clus;                   /* 0: the FAT16 root directory */
    u32 sec;
    u16 left;                   /* sectors left in this cluster */
};

static void chain_start(struct chain *k, u32 clus)
{
    k->clus = clus;
    if (clus) {
        k->sec = clus_sec(clus);
        k->left = csize;
    } else {
        k->sec = root;
        k->left = root_secs;
    }
}

/* The next sector of k to dst: 0 worked, 1 the end, 2 error */
static u8 chain_read(struct chain *k, u8 *dst)
{
    if (k->left == 0) {
        if (k->clus == 0)
            return 1;
        k->clus = next_clus(k->clus);
        if (k->clus == 0)
            return 1;
        k->sec = clus_sec(k->clus);
        k->left = csize;
    }
    if (sd_read(k->sec, dst))
        return 2;
    ++k->sec;
    --k->left;
    return 0;
}

static struct chain file, dir;
static u16 dir_ofs;
static char lfn[256];
static u8  lfn_sum, lfn_next;   /* lfn_next: the part that comes next, 0 = whole */
static u8  lfn_ok;

void file_open(u32 clus)
{
    chain_start(&file, clus);
}

u8 file_next(u8 *dst)
{
    return chain_read(&file, dst);
}

/* Where a file is on the card */
u8 file_frags(u32 clus, u16 blocks, struct frag *f, u8 max)
{
    u16 at = 0;
    u8  n = 0;
    u32 next = 0, s;

    for (;;) {
        if (clus < 2)
            return 0;
        s = clus_sec(clus);
        if (n == 0 || s != next) {
            if (n == max)
                return 0;
            f->at = at;
            f->sec = s;
            ++f;
            ++n;
        }
        next = s + csize;
        if (blocks <= csize)
            return n;
        blocks -= csize;
        at += csize;
        clus = next_clus(clus);
    }
}

/* The first 127 numbers in fbuf (FAT32) are c + 1, c + 2... */
static u16 counts_up(u16 c)
{
    const u16 *p = (const u16 *)fbuf;
    u16 hi = p[1], n;
    for (n = 127; n; --n) {
        ++c;
        if (p[0] != (u16)((c << 8) | (c >> 8)) || p[1] != hi)
            return 0;
        p += 2;
    }
    return 1;
}

u8 file_whole(u32 clus, u32 blocks, u32 *sec)
{
    if (clus < 2)
        return 0;
    *sec = clus_sec(clus);
    while (blocks > csize) {
        if (next_clus(clus) != clus + 1)
            return 0;
        /* A big file: a whole sector of the FAT that counts up, quickly
         * (its last number, in the next round, may need a carry) */
        if (fat32 && !((u16)clus & 127) && blocks > (u32)csize << 7 && counts_up((u16)clus)) {
            clus += 127;
            blocks -= ((u32)csize << 7) - csize;
        } else {
            ++clus;
            blocks -= csize;
        }
    }
    return 1;
}

void dir_open(u32 clus)
{
    if (clus == 0 && fat32)
        clus = root;
    chain_start(&dir, clus);
    dir_ofs = 512;
    lfn_ok = 0;
}

static void lfn_part(const u8 *e)
{
    static const u8 at[13] = {1, 3, 5, 7, 9, 14, 16, 18, 20, 22, 24, 28, 30};
    u8  seq = e[0] & 0x1F, i;
    u16 c, o;

    if (e[0] & 0x40) {
        fill(lfn, 128, 0);
        lfn_sum = e[13];
        lfn_next = seq;
        lfn_ok = 1;
    }
    if (!lfn_ok || seq == 0 || seq != lfn_next || e[13] != lfn_sum || seq > 19) {
        lfn_ok = 0;
        return;
    }
    --lfn_next;
    o = (u16)(seq - 1) * 13;
    for (i = 0; i < 13; ++i) {
        c = le16(e + at[i]);
        if (c == 0)
            break;
        if (o < 255)
            lfn[o] = c < 0x20 || c > 0x7E ? '?' : (char)c;
        ++o;
    }
}

static u8 lfn_matches(const u8 *e)
{
    u8 s = 0, i;
    if (!lfn_ok || lfn_next != 0)
        return 0;
    for (i = 0; i < 11; ++i)
        s = (u8)((u8)(s << 7) | (u8)(s >> 1)) + e[i];
    return s == lfn_sum;
}

static void short_name(const u8 *e)
{
    u8 i, o = 0;
    for (i = 0; i < 11; ++i) {
        u8 c = e[i];
        if (i == 8 && e[8] != ' ')
            de.name[o++] = '.';
        if (c == ' ')
            continue;
        /* NT's flags for lower case */
        if (c >= 'A' && c <= 'Z' && (e[12] & (i < 8 ? 0x08 : 0x10)))
            c += 32;
        de.name[o++] = c < 0x20 || c > 0x7E ? '?' : (char)c;
    }
    de.name[o] = 0;
}

/* The long name into de.name; if it doesn't fit, its end is kept */
static void long_name(void)
{
    u16 n = 0, i, o;
    while (n < 255 && lfn[n])
        ++n;
    o = 0;
    for (i = 0; i < n; ++i) {
        if (n > 127 && i == 110)
            i = n - 17;
        de.name[o++] = lfn[i];
    }
    de.name[o] = 0;
}

u8 dir_next(void)
{
    const u8 *e;
    u8 r;
    for (;;) {
        if (dir_ofs == 512) {
            r = chain_read(&dir, buf);
            if (r)
                return r == 1 ? 0 : 2;
            dir_ofs = 0;
        }
        e = buf + dir_ofs;
        dir_ofs += 32;
        if (e[0] == 0)
            return 0;
        if (e[0] == 0xE5) {
            lfn_ok = 0;
            continue;
        }
        if ((e[11] & 0x3F) == 0x0F) {
            lfn_part(e);
            continue;
        }
        if (e[0] == '.' || (e[11] & 0x0A)) {    /* ., .., hidden, a label */
            lfn_ok = 0;
            continue;
        }
        if (lfn_matches(e))
            long_name();
        else
            short_name(e);
        lfn_ok = 0;
        de.attr = e[11];
        de.size = le32(e + 28);
        de.clus = le16(e + 26);
        if (fat32)
            de.clus |= (u32)(le16(e + 20) & 0x0FFF) << 16;
        return 1;
    }
}
