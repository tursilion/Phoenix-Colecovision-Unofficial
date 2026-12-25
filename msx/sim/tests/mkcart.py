#!/usr/bin/env python3
"""mkcart.py type out.rom: the test cartridge (cart.asm) as each kind."""
import os
import subprocess
import sys
import tempfile

kind, out = int(sys.argv[1]), sys.argv[2]
here = os.path.dirname(os.path.abspath(__file__))
with tempfile.TemporaryDirectory() as tmp:
    src = os.path.join(tmp, 'cart.asm')
    with open(src, 'w') as f:
        f.write('KIND equ %d\n' % kind + open(os.path.join(here, 'cart.asm')).read())
    subprocess.run(['pasmo', src, os.path.join(tmp, 'c.bin')], check=True)
    code = open(os.path.join(tmp, 'c.bin'), 'rb').read()
assert len(code) < 0x1FF0
pages = {0: 4, 1: 16, 2: 16, 3: 16, 4: 16, 5: 6, 6: 2}[kind]
rom = bytearray(b'\xFF' * (pages * 8192))
for p in range(pages):
    if p == (2 if kind == 5 else 0) or (kind == 2 and p % 2 == 0):
        rom[p * 8192:p * 8192 + len(code)] = code
    rom[p * 8192 + 0x1FF0] = p
    rom[p * 8192 + 0x1FF1] = p ^ 0xFF
if kind == 5:                       # its header is at 4000: nothing at 0
    rom[0:2] = b'\0\0'
open(out, 'wb').write(rom)
