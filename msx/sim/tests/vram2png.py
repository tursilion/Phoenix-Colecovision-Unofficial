#!/usr/bin/env python3
"""vram2png.py vram.bin out.png: the picture in a --vram file (graphics 1
and 2, and sprites)."""
import struct
import sys
import zlib

d = open(sys.argv[1], 'rb').read()
v, r = d[:16384], d[16384:]
PAL = [(0, 0, 0), (0, 0, 0), (33, 200, 66), (94, 220, 120), (84, 85, 237), (125, 118, 252), (212, 82, 77),
       (66, 235, 245), (252, 85, 84), (255, 121, 120), (212, 193, 84), (230, 206, 128), (33, 176, 59),
       (201, 91, 186), (204, 204, 204), (255, 255, 255)]
g2 = r[0] & 2
back = r[7] & 15
pic = [[back] * 256 for _ in range(192)]
nt = (r[2] & 15) << 10
for y in range(192):
    for x in range(256):
        n = v[nt + (y >> 3) * 32 + (x >> 3)]
        if g2:
            n |= (y >> 6) << 8
            p = v[((r[4] & 4) << 11) + (((n << 3) | y & 7) & ((r[4] & 3) << 11 | 0x7FF))]
            c = v[((r[3] & 0x80) << 6) + (((n << 3) | y & 7) & ((r[3] & 0x7F) << 6 | 0x3F))]
        else:
            p = v[((r[4] & 7) << 11) + n * 8 + (y & 7)]
            c = v[(r[3] << 6) + (n >> 3)]
        pic[y][x] = (c >> 4 if p & 0x80 >> (x & 7) else c & 15) or back
sat, pat = (r[5] & 0x7F) << 7, (r[6] & 7) << 11
sprites = []
for i in range(32):
    s = v[sat + i * 4:sat + i * 4 + 4]
    if s[0] == 208:
        break
    sprites.append(s)
size, mag = (16 if r[1] & 2 else 8), 1 + (r[1] & 1)
for y0, x0, n, c in reversed(sprites):
    y0 = (y0 + 1) & 255
    y0 -= 256 if y0 > 224 else 0
    x0 -= 32 if c & 0x80 else 0
    for y in range(size * mag):
        for x in range(size * mag):
            a = pat + (n & 0xFC if size == 16 else n) * 8 + y // mag + (16 if x // mag > 7 else 0)
            if v[a & 0x3FFF] & 0x80 >> (x // mag & 7) and 0 <= y0 + y < 192 and 0 <= x0 + x < 256 and c & 15:
                pic[y0 + y][x0 + x] = c & 15
raw = b''.join(b'\0' + b''.join(bytes(PAL[p]) * 2 for p in row) for row in pic for _ in (0, 1))
out = b'\x89PNG\r\n\x1a\n'
for t, b in ((b'IHDR', struct.pack('>IIBBBBB', 512, 384, 8, 2, 0, 0, 0)), (b'IDAT', zlib.compress(raw)), (b'IEND', b'')):
    out += struct.pack('>I', len(b)) + t + b + struct.pack('>I', zlib.crc32(t + b))
open(sys.argv[2], 'wb').write(out)
