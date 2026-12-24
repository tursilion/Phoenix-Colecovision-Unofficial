#!/usr/bin/env python3
"""Make the video tables for pcxt_video.v.

  font8x8.hex     2048 bytes, the CGA 8x8 character ROM (256 chars x 8 rows),
                  taken from the second (normal weight) half of the Graphics
                  Gremlin's cga.hex.
  dac_default.hex 256 x 18 bits {R6,G6,B6}, the IBM VGA/MCGA default palette
                  (16 CGA colours, 16 greys, 9 blocks of 24 hues, 8 black).

Usage: gen_tables.py <cga.hex> <outdir>
"""
import os
import sys


def default_palette():
    pal = [(0, 0, 0), (0, 0, 42), (0, 42, 0), (0, 42, 42),
           (42, 0, 0), (42, 0, 42), (42, 21, 0), (42, 42, 42),
           (21, 21, 21), (21, 21, 63), (21, 63, 21), (21, 63, 63),
           (63, 21, 21), (63, 21, 63), (63, 63, 21), (63, 63, 63)]
    greys = [0, 5, 8, 11, 14, 17, 20, 24, 28, 32, 36, 40, 45, 50, 56, 63]
    pal += [(g, g, g) for g in greys]
    levels = [(0, 16, 31, 47, 63), (31, 39, 47, 55, 63), (45, 49, 54, 58, 63),
              (0, 7, 14, 21, 28), (14, 17, 21, 24, 28), (20, 22, 24, 26, 28),
              (0, 4, 8, 12, 16), (8, 10, 12, 14, 16), (11, 12, 13, 15, 16)]
    # hue wheel as level indices (r, g, b): blue, magenta, red, yellow, green, cyan
    wheel = [(0, 0, 4), (1, 0, 4), (2, 0, 4), (3, 0, 4), (4, 0, 4), (4, 0, 3),
             (4, 0, 2), (4, 0, 1), (4, 0, 0), (4, 1, 0), (4, 2, 0), (4, 3, 0),
             (4, 4, 0), (3, 4, 0), (2, 4, 0), (1, 4, 0), (0, 4, 0), (0, 4, 1),
             (0, 4, 2), (0, 4, 3), (0, 4, 4), (0, 3, 4), (0, 2, 4), (0, 1, 4)]
    for lv in levels:
        pal += [(lv[r], lv[g], lv[b]) for r, g, b in wheel]
    pal += [(0, 0, 0)] * 8
    assert len(pal) == 256
    return pal


def main():
    src, out = sys.argv[1], sys.argv[2]
    data = bytes(int(t, 16) for t in open(src).read().split())
    assert len(data) == 4096, len(data)
    font = data[2048:]
    with open(os.path.join(out, 'font8x8.hex'), 'w') as f:
        f.writelines('%02x\n' % b for b in font)
    with open(os.path.join(out, 'font8x8.bin'), 'wb') as f:
        f.write(font)
    pal = default_palette()
    with open(os.path.join(out, 'dac_default.hex'), 'w') as f:
        f.writelines('%05x\n' % (r << 12 | g << 6 | b) for r, g, b in pal)
    # the same table as bytes for the BIOS (mode set reloads it)
    with open(os.path.join(out, 'dac_default.bin'), 'wb') as f:
        f.write(bytes(c for rgb in pal for c in rgb))


if __name__ == '__main__':
    main()
