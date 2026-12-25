#!/usr/bin/env python3
"""Check the loader's size: the ROM, and room for the stack above the
variables (it starts at FFE0)."""
import re
import sys

rom_end = ram_end = 0
for m in re.finditer(r'^(_\w+)\s+([0-9A-F]{8})\s+([0-9A-F]{8}) =', open(sys.argv[1]).read(), re.M):
    end = int(m[2], 16) + int(m[3], 16)
    if int(m[3], 16) == 0 or m[1].startswith('_HEADER'):
        continue
    if end <= 0xC000:
        rom_end = max(rom_end, end)
    else:
        ram_end = max(ram_end, end)
size = int(sys.argv[2])
print('ROM: %d of %d bytes; variables end at %04X' % (rom_end, size, ram_end))
if rom_end > size or ram_end > 0xF800:
    sys.exit('too big')
