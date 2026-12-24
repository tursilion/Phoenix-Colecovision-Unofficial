#!/usr/bin/env python3
"""Make adam_font.hex (the on-screen display font, 128 chars x 8 rows, MSB =
left pixel) from the menu font in ../../nes/loader/font.c (ASCII 32-122),
with {|}~ added.  Usage: gen_font.py [font.c] [out.hex]"""
import re, sys

src = sys.argv[1] if len(sys.argv) > 1 else '../../nes/loader/font.c'
out = sys.argv[2] if len(sys.argv) > 2 else 'adam_font.hex'
body = open(src).read().split('{', 1)[1].split('}', 1)[0]
body = re.sub(r'/\*.*?\*/', '', body, flags=re.S)
vals = [int(v, 16) for v in re.findall(r'0x[0-9A-Fa-f]+', body)]
font = [0] * (128 * 8)
for i, v in enumerate(vals):
    font[32 * 8 + i] = v
extra = {
    '{': [0x18, 0x20, 0x20, 0x40, 0x20, 0x20, 0x18, 0x00],
    '|': [0x20, 0x20, 0x20, 0x20, 0x20, 0x20, 0x20, 0x00],
    '}': [0x60, 0x10, 0x10, 0x08, 0x10, 0x10, 0x60, 0x00],
    '~': [0x00, 0x00, 0x68, 0xB0, 0x00, 0x00, 0x00, 0x00],
}
for ch, rows in extra.items():
    font[ord(ch) * 8:ord(ch) * 8 + 8] = rows
with open(out, 'w') as f:
    for v in font:
        f.write('%02x\n' % v)
