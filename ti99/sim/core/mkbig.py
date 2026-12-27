#!/usr/bin/env python3
"""A big FAT32 card image, quickly (mksd.py takes minutes for 128M files).

    mkbig.py out.img size_mb NAME.EXT=file[,ro][,split] ...

Everything goes in the folder TI99 (8.3 names).  split puts a gap in the
middle of the file.  KB=32 in the environment: clusters of 32K."""
import os
import struct
import subprocess
import sys

out, mb = sys.argv[1], int(sys.argv[2])
CS = int(os.environ.get('KB', '4')) * 1024     # a cluster
with open(out, 'wb') as f:
    f.truncate(mb << 20)
subprocess.run(['mkfs.fat', '-F', '32', '-s', str(CS // 512), out], check=True, stdout=subprocess.DEVNULL)
with open(out, 'r+b') as f:
    b = f.read(512)
    res, nfat, fatsz = struct.unpack_from('<H', b, 14)[0], b[16], struct.unpack_from('<I', b, 36)[0]
    data = (res + nfat * fatsz) * 512
    fat = {3: 0x0FFFFFFF}
    d = b''
    nxt = 4

    def ent(name, attr, clus, size):
        n, _, e = name.partition('.')
        return (n.ljust(8) + e.ljust(3)).encode() + bytes((attr,)) + bytes(8) \
            + struct.pack('<HHHHI', clus >> 16, 0, 0x5C21, clus & 0xFFFF, size)

    f.seek(data)
    f.write(ent('TI99', 0x10, 3, 0))
    for a in sys.argv[3:]:
        name, src = a.split('=')
        src, *opt = src.split(',')
        with open(src, 'rb') as g:
            body = g.read()
        n = (len(body) + CS - 1) // CS
        cl = list(range(nxt, nxt + n))
        if 'split' in opt:
            cl = cl[:n // 2] + [c + 1 for c in cl[n // 2:]]
        nxt = cl[-1] + 2
        h = len(body) if 'split' not in opt else n // 2 * CS
        f.seek(data + (cl[0] - 2) * CS)
        f.write(body[:h])
        if h < len(body):
            f.seek(data + (cl[n // 2] - 2) * CS)
            f.write(body[h:])
        for c, m in zip(cl, cl[1:]):
            fat[c] = m
        fat[cl[-1]] = 0x0FFFFFFF
        d += ent(name, 0x21 if 'ro' in opt else 0x20, cl[0], len(body))
    assert len(d) <= CS
    f.seek(data + CS)
    f.write(d)
    t = bytearray(fatsz * 512)
    f.seek(res * 512)
    t[:12] = f.read(12)
    for c, m in fat.items():
        struct.pack_into('<I', t, c * 4, m)
    for k in range(nfat):
        f.seek((res + k * fatsz) * 512)
        f.write(t)
