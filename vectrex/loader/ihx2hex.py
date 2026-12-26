#!/usr/bin/env python3
"""Turn the loader's Intel hex (code at 0000-3FFF) into the boot ROM's
$readmemh file (16K)."""
import sys

rom = bytearray(b'\xff' * 0x4000)
for line in open(sys.argv[1]):
    line = line.strip()
    if not line.startswith(':'):
        continue
    b = bytes.fromhex(line[1:])
    n, addr, typ = b[0], (b[1] << 8) | b[2], b[3]
    if typ != 0:
        continue
    if addr + n > 0x4000:
        sys.exit('loader byte at %04X' % (addr + n - 1))
    rom[addr:addr + n] = b[4:4 + n]
with open(sys.argv[2], 'w') as f:
    f.writelines('%02x\n' % x for x in rom)
