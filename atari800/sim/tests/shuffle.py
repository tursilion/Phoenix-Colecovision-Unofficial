#!/usr/bin/env python3
"""shuffle.py card.img NAME.EXT...: fragments files of a FAT16 card (no partitions) made by mksd.py:
their clusters change places, so that the chain jumps about.
shuffle.py -x card.img NAME.EXT out: takes a file from such a card."""
import random
import struct
import sys

extract = sys.argv[1] == '-x'
args = sys.argv[1 + extract:]
img = args[0]
with open(img, 'rb') as f:
    d = bytearray(f.read())
bps, spc, res, nf, nroot = struct.unpack_from('<HBHBH', d, 11)
spf = struct.unpack_from('<H', d, 22)[0]
fat, root = res * bps, (res + nf * spf) * bps
data, cl = root + nroot * 32, spc * bps
at = lambda c: data + (c - 2) * cl
get = lambda c: struct.unpack_from('<H', d, fat + c * 2)[0]


def chain(c):
    r = []
    while 2 <= c < 0xFFF0:
        r.append(c)
        c = get(c)
    return r


def entries(area):
    for o in area:
        if d[o] in (0, 0xE5) or d[o + 11] == 15:
            continue
        yield o
        if d[o + 11] & 16 and d[o] != 0x2E:
            c = struct.unpack_from('<H', d, o + 26)[0]
            yield from entries([at(x) + i for x in chain(c) for i in range(0, cl, 32)])


for name in args[1:2] if extract else args[1:]:
    n = name.upper().split('.')
    key = (n[0].ljust(8) + n[1].ljust(3)).encode()
    o = next(o for o in entries(range(root, data, 32)) if d[o:o + 11] == key)
    old = chain(struct.unpack_from('<H', d, o + 26)[0])
    if extract:
        size = struct.unpack_from('<I', d, o + 28)[0]
        with open(args[2], 'wb') as f:
            f.write(b''.join(d[at(c):at(c) + cl] for c in old)[:size])
        sys.exit()
    new = old[:]
    random.Random(1).shuffle(new)
    parts = [bytes(d[at(c):at(c) + cl]) for c in old]
    for c, p in zip(new, parts):
        d[at(c):at(c) + cl] = p
    for c, nx in zip(new, new[1:] + [0xFFFF]):
        for k in range(nf):
            struct.pack_into('<H', d, fat + k * spf * bps + c * 2, nx)
    struct.pack_into('<H', d, o + 26, new[0])
    print(name, len(old), 'clusters:', new[:8], '...')
with open(img, 'wb') as f:
    f.write(d)
