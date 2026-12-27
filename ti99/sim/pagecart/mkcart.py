#!/usr/bin/env python3
"""The test cartridges of the pages: mkcart.py program.bin start folder

TIPAGE8.BIN (4M), TIUBER8.BIN (512K) with TIUBERG.BIN and TIUBERE.BIN,
TIGIGA8.BIN (128M; only with --giga), TIHUGE8.BIN (512M; with --huge)."""
import array
import struct
import sys

prog = open(sys.argv[1], 'rb').read()
start = int(sys.argv[2], 16)
out = sys.argv[3] + '/'
assert len(prog) <= 0x1700
prog = prog.ljust(0x1700, b'\0')

# Every row is a piece of one long round: i * 1235
seq = array.array('H', (i * 0x1235 & 0xFFFF for i in range(65536 + 1144)))
if sys.byteorder == 'little':
    seq.byteswap()
seq = seq.tobytes()
inv = pow(0x1235, -1, 65536)


def page(kind, mask, p):
    j = (p * 0x6C1B & 0xFFFF) * inv & 0xFFFF
    d = prog + struct.pack('>HHH', kind, mask, p) + bytes(10) + seq[j * 2:j * 2 + 1144 * 2]
    assert len(d) == 8192
    return d


def rom(name, kind, n, last=None):
    with open(out + name, 'wb') as f:
        for p in range(n):
            f.write(page(kind, n - 1, p))
        if last:
            f.seek(-256, 2)
            f.write(last)


rom('TIPAGE8.BIN', 0, 512)
rom('TIUBER8.BIN', 1, 64)
g = bytearray()
for n in range(15):
    g += bytes((n * 37 + o * 91 + (o >> 8) * 13) & 255 for o in range(8192))
assert all(g[n * 8192] != 0xAA for n in range(15))
open(out + 'TIUBERG.BIN', 'wb').write(g + b'\xFF' * 8192)
ee = bytearray(4096)
ee[0], ee[1] = 1, 0xFE


def put(base, addr, v):
    o = 2 + base * 16 + (addr >> 13)
    ee[o], ee[o + 8] = v, v ^ 0xFF


for b in range(15):
    put(b, 0x8000, 0x10 + b)            # its GROM page
put(2, 0xA000, 0x00)                    # RAM
put(3, 0xA000, 0x01)
put(0, 0xC000, 0x20)                    # EEPROM
put(1, 0xC000, 0x70)                    # timer
put(15, 0xE000, 0x60)                   # flash
open(out + 'TIUBERE.BIN', 'wb').write(ee)
if '--giga' in sys.argv or '--huge' in sys.argv:
    # GPL: DST @8300,8302  DST @8302,0460  DST @8304,start  XML F0
    name = b'PAGE TEST FROM GROM'
    h = bytes((0xAA, 1, 1, 0, 0, 0, 0x80, 0x0C, 0, 0, 0, 0))
    code = 0x800C + 5 + len(name)
    h += struct.pack('>HHB', 0, code, len(name)) + name
    h += bytes.fromhex('BF008302BF020460BF04') + struct.pack('>H', start) + b'\x0F\xF0\x0B'
    h = bytearray(h.ljust(256, b'\xFF'))
    h[240] = 0x3C
    if '--giga' in sys.argv:
        rom('TIGIGA8.BIN', 2, 16384, bytes(h))
    if '--huge' in sys.argv:
        rom('TIHUGE8.BIN', 2, 65536, bytes(h))
