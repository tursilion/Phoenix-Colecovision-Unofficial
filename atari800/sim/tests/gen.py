#!/usr/bin/env python3
"""Makes the test disks, program and cartridges: gen.py <out dir>.  Needs cc65."""
import os
import struct
import subprocess
import sys

here = os.path.dirname(os.path.abspath(__file__))
out = sys.argv[1]
os.makedirs(out, exist_ok=True)
p = lambda n: os.path.join(out, n)


def asm(name, cfg):
    with open(p(name + '.cfg'), 'w') as f:
        f.write(cfg)
    subprocess.run(['ca65', '-o', p(name + '.o'), os.path.join(here, name + '.s')], check=True)
    subprocess.run(['ld65', '-C', p(name + '.cfg'), '-Ln', p(name + '.lbl'), '-o', p(name + '.bin'), p(name + '.o')], check=True)
    with open(p(name + '.bin'), 'rb') as f:
        return f.read()


def write(name, d):
    with open(p(name), 'wb') as f:
        f.write(d)


def atr(data, size=128):
    n = len(data) >> 4
    return struct.pack('<HHHH8x', 0x296, n & 0xFFFF, size, n >> 16) + data


# --- disks
boot = asm('sio', '''MEMORY { M: start = $0700, size = $0800, file = %O; }
SEGMENTS { BOOT: load = M; CODE: load = M; RODATA: load = M, optional = yes; }''')
assert len(boot) <= 16 * 128, len(boot)
disk = b''.join(bytes((n * 7 + i) & 255 for i in range(128)) for n in range(1, 721))
disk = boot + disk[len(boot):]
write('SIO.ATR', atr(disk))

# --- a program
code = asm('prog', '''MEMORY { M: start = $2400, size = $0400, file = %O; I: start = $0, size = 2, file = %O; R: start = 0, size = 2, file = %O; }
SEGMENTS { CODE: load = M; RODATA: load = M, optional = yes; INITAD: load = I; RUNAD: load = R; }''')
init, runad, code = code[-4:-2], code[-2:], code[:-4]
seg = lambda a, d: struct.pack('<HH', a, a + len(d) - 1) + d
big = bytearray((i * 11 + (i >> 8)) & 255 for i in range(0x2800))
big[0] = (big[0] - sum(big)) & 255
write('PROG.XEX', b'\xFF\xFF' + seg(0x2400, code) + seg(0x2E2, init) + b'\xFF\xFF' + seg(0xD302, b'\x38') + seg(0xA000, b'\x5A' * 40)
      + seg(0xFFF0, bytes(10)) + seg(0x4800, bytes(big)) + seg(0x2E0, runad))

# --- cartridges
page = asm('cart', '''MEMORY { A: start = $BC00, size = $0100, file = %O, fill = yes; B: start = $2000, size = $02FA, file = %O, fill = yes; H: start = $BFFA, size = 6, file = %O; }
SEGMENTS { PAGE: load = A; RAMCODE: load = B; CODE: load = B; TABLE: load = B; HEAD: load = H; }''')
assert len(page) == 1024
with open(p('cart.lbl')) as f:
    entry = next(int(x.split()[1], 16) for x in f if x.split()[2] == '.table')
R = lambda a: (1, a, 0)
W = lambda a, v: (2, a, v)
C = lambda *v: [(3, a, x) for a, x in zip(range(0x8010, 0xC000, 0x1000), v) if x is not None]
RAM = lambda *a: [(4, x, 0) for x in a]


def cart(name, typ, k, table, header=True):
    t = b''.join(struct.pack('<BHB', *x) for x in table) + bytes(4)
    pg = bytearray(page)
    at = 0x100 + entry - 0x2000
    assert at + len(t) <= 0x3FA, name
    pg[at:at + len(t)] = t
    d = b''
    n4 = max(k // 4, 1)
    for i in range(n4):
        b = bytearray(0xC00)
        b[0x10] = i
        d += bytes(b) + pg
    d = d[-k * 1024:]
    if header:
        d = b'CART' + struct.pack('>III', typ, sum(d) & 0xFFFFFFFF, 0) + d
    write(name, d)


none = [None, None]
off = RAM(0xA010, 0xB010)
offall = RAM(0x8010, 0x9010) + off
cart('C8K.ROM', 1, 8, C(*none, 0, 1) + RAM(0x8010, 0x9010), header=False)
cart('C16K.CAR', 2, 16, C(0, 1, 2, 3))
cart('C4K.CAR', 58, 4, C(*none, 0, 0))
cart('C034M.CAR', 3, 16, [x for a, b in ((0, 0), (4, 2), (3, 1), (7, 1), (1, 0)) for x in [R(0xD500 + a)] + C(*none, b if a != 1 else None, 3)] + [R(0xD508)] + off)
cart('C043M.CAR', 45, 16, [x for a, b in ((0, 0), (4, 1), (3, 2), (7, 2)) for x in [R(0xD500 + a)] + C(*none, b, 3)] + [R(0xD508)] + off)
cart('CM091.CAR', 15, 16, [x for a, b in ((0, 1), (1, 3), (9, 2)) for x in [R(0xD500 + a)] + C(*none, b, 0)] + [R(0xD508)] + off)
for name, typ, base, inv, k in (('CWILL64', 8, 0xD500, 0, 64), ('CWILL32', 22, 0xD500, 0, 32), ('CEXPR', 9, 0xD570, 7, 64), ('CDIAM', 10, 0xD5D0, 7, 64), ('CSDX', 11, 0xD5E0, 7, 64)):
    cart(name + '.CAR', typ, k, [x for b in (0, 3, 1, k // 8 - 1) for x in [R(base + (b ^ inv))] + C(*none, 2 * b, 2 * b + 1)] + [R(base + 8)] + off)
for name, typ, k in (('CXEGS32', 12, 32), ('CXEGS128', 14, 128), ('CXEGS256', 23, 256), ('CSXEG64', 34, 64)):
    n = k // 4
    t = [x for b in (0, 1, k // 8 - 2, 2) for x in [W(0xD500, b)] + C(2 * b, 2 * b + 1, n - 2, n - 1)]
    cart(name + ('.ROM' if typ == 12 else '.CAR'), typ, k, t + ([W(0xD500, 0x80)] + offall if typ == 34 else []), header=typ != 12)
for name, typ, k in (('CMEGA32', 27, 32), ('CMEGA256', 30, 256)):
    cart(name + '.CAR', typ, k, [x for b in (0, 1, k // 16 - 1) for x in [W(0xD5F3, b)] + C(4 * b, 4 * b + 1, 4 * b + 2, 4 * b + 3)] + [W(0xD500, 0x80)] + offall)
cart('CATRAX.CAR', 17, 128, [x for b in (0, 5, 15) for x in [W(0xD500, b)] + C(*none, 2 * b, 2 * b + 1)] + [W(0xD500, 0x80)] + off)
cart('CMAX.CAR', 41, 128, [x for b in (0, 5, 15) for x in [R(0xD500 + b)] + C(*none, 2 * b, 2 * b + 1)] + [R(0xD510)] + off)
cart('CTURBO.CAR', 50, 64, [x for b in (0, 5, 7) for x in [R(0xD500 + b)] + C(*none, 2 * b, 2 * b + 1)] + [R(0xD510)] + off)
cart('CBB.CAR', 18, 40, C(None, None, 8, 9) + [R(0x8FF7), R(0x9FF9)] + C(1, 7, 8, 9) + [R(0x8FF6)] + C(0, 7) + [R(0x9FF8)] + C(0, 6))
cart('CBLIZ.CAR', 40, 16, C(0, 1, 2, 3) + [W(0xD500, 0)] + offall)
cart('CSIC.CAR', 54, 128, RAM(0x8010, 0x9010) + [x for b in (0, 1, 7) for x in [W(0xD500, 0x20 | b), (3, 0xD500, 0x20 | b)] + C(4 * b, 4 * b + 1, 4 * b + 2, 4 * b + 3)] + [W(0xD500, 0x40)] + offall)

# --- the 5200's
page = asm('cart52', '''MEMORY { A: start = $BC00, size = $0100, file = %O, fill = yes; B: start = $2000, size = $02BA, file = %O, fill = yes; H: start = $BFFA, size = 6, file = %O; }
SEGMENTS { PAGE: load = A; RAMCODE: load = B; TABLE: load = B; HEAD: load = H; }''')
page = page[:-6] + b'\xFF' * 0x40 + page[-6:]          # (BFC0-BFFF switch banks)
assert len(page) == 1024
with open(p('cart52.lbl')) as f:
    entry = next(int(x.split()[1], 16) for x in f if x.split()[2] == '.table')
# what is in the pages 4000-BFFF
P = lambda *v: [(3, a, x) for a, x in zip(range(0x4010, 0xC000, 0x1000), v) if x is not None]


def cart52(name, typ, k, table, calls=None):
    """calls: the page that the program seems to call"""
    t = b''.join(struct.pack('<BHB', *x) for x in table) + bytes(4)
    pg = bytearray(page)
    at = 0x100 + entry - 0x2000
    assert at + len(t) <= 0x3BA, (name, at + len(t))
    pg[at:at + len(t)] = t
    d = b''
    for i in range(k // 4):
        b = bytearray(0xC00)
        b[0x10] = i
        if calls:
            b[0x100:0x130] = bytes((0x20, 0x34, calls)) * 16
        d += bytes(b) + pg
    if typ:
        d = b'CART' + struct.pack('>III', typ, sum(d) & 0xFFFFFFFF, 0) + d
    write(name, d)


one, two = P(0, 1, 2, 3, 0, 1, 2, 3), P(0, 1, 0, 1, 2, 3, 2, 3)
cart52('F32.A52', 0, 32, P(*range(8)))
cart52('F16.CAR', 6, 16, one)
cart52('F16T.CAR', 16, 16, two)
cart52('F16.A52', 0, 16, one, 0x81)
cart52('F16T.A52', 0, 16, two, 0x45)
cart52('F8.CAR', 19, 8, P(0, 1, 0, 1, 0, 1, 0, 1))
cart52('F4.A52', 0, 4, P(*[0] * 8))
cart52('FBB.CAR', 7, 40, P(None, None, None, None, 8, 9, 8, 9) + [x for a, b in ((0x4FF6, 0), (0x4FF9, 3), (0x4FF7, 1), (0x4FF8, 2)) for x in (R(a), (3, 0x4010, b))]
       + [x for a, b in ((0x5FF6, 4), (0x5FF9, 7), (0x5FF7, 5), (0x5FF8, 6)) for x in (R(a), (3, 0x5010, b))])
for name, typ, k in (('FSC64.CAR', 71, 64), ('FSC256.A52', 0, 256)):
    n = k // 32
    cart52(name, typ, k, P(*range(8 * n - 8, 8 * n)) + [x for b in (0, n - 1, n // 2, 1) for x in
           (R(0xBFC0 | (b >> 2) << 2), R(0xBFD0 | (b & 3) << 2), (3, 0x4010, 8 * b), (3, 0xB010, 8 * b + 7))] + [R(0xBFE0), (3, 0x8010, 8 * n - 4)])
