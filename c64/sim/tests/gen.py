#!/usr/bin/env python3
"""Make the test files in ../out/tests: .PRG from the .s files (cc65), cartridges, a disk."""
import os
import struct
import subprocess
import sys

here = os.path.dirname(os.path.abspath(__file__))
out = os.path.join(here, '..', 'out', 'tests')
os.makedirs(out, exist_ok=True)


def asm(name):
    o = os.path.join(out, name + '.o')
    p = os.path.join(out, name.upper() + '.PRG')
    subprocess.run(['ca65', '-I', here, '-o', o, os.path.join(here, name + '.s')], check=True)
    subprocess.run(['ld65', '-C', os.path.join(here, 'prg.cfg'), '-o', p, o], check=True)
    with open(p, 'rb') as f:
        d = f.read()
    with open(p, 'wb') as f:
        f.write(d[:-0x2000] if len(d) > 0x2000 else d)      # (no cartridge part)


def crt(name, typ, exrom, game, chips):
    h = b'C64 CARTRIDGE   ' + struct.pack('>IHHBB6x', 0x40, 0x100, typ, exrom, game) + name.encode().ljust(32, b'\0')
    for bank, addr, data in chips:
        h += b'CHIP' + struct.pack('>IHHHH', 16 + len(data), 0, bank, addr, len(data)) + data
    with open(os.path.join(out, name + '.CRT'), 'wb') as f:
        f.write(h)


def show(r):
    """Code at $C000 + len(r): X = 'P' or 'F' (screen codes); let the KERNAL set up the picture, show PASS or FAIL"""
    r += bytes([0x8A, 0x48, 0x20, 0x84, 0xFF, 0xA9, 0x04, 0x8D, 0x88, 0x02, 0x20, 0x81, 0xFF, 0x78])   # IOINIT, CINT
    r += bytes([0x68, 0xAA, 0xA0, 0x03, 0xE0, 0x10, 0xF0, 0x02, 0xA0, 0x07])      # ldy #3 / cpx #'P' / beq / ldy #7
    at = len(r) + 1
    r += bytes([0xB9, 0, 0xC0, 0x99, 0x00, 0x04, 0x88, 0x30, 0x04, 0xC0, 0x03, 0xD0, 0xF3])
    # (FAIL's four go to $0404: the loop ends at Y = 3 or -1)
    r += bytes([0x4C, 0, 0xC0]); r[-2] = len(r) - 3
    r[at] = len(r)
    r += bytes([0x10, 0x01, 0x13, 0x13, 0x06, 0x01, 0x09, 0x0C])


def banked(count, io, typ, name, both=False, mask=0xFF, game=1):
    """Bank 0 copies a routine to RAM that selects every bank and looks at its number."""
    code = bytearray()
    code += bytes([0x78, 0xA2, 0xFF, 0x9A, 0xD8])                       # sei, stack
    code += bytes([0xA9, 0x37, 0x85, 0x01, 0xA9, 0x2F, 0x85, 0x00])     # the 6510's port: first the data
    # copy $8100-$81FF to $C000 and go there
    code += bytes([0xA2, 0x00, 0xBD, 0x00, 0x81, 0x9D, 0x00, 0xC0, 0xE8, 0xD0, 0xF7, 0x4C, 0x00, 0xC0])
    r = bytearray()
    r += bytes([0xA0, count - 1])                       # ldy #count-1
    loop = len(r)
    if io == 'index':
        r += bytes([0x99, 0x00, 0xDE])                  # sta $DE00,y
    elif io == 'read':
        r += bytes([0xB9, 0x00, 0xDE])                  # lda $DE00,y
    elif io == 'funplay':
        r += bytes([0xB9, 0xF0, 0xC0, 0x8D, 0x00, 0xDE])  # lda table,y / sta $DE00
    else:
        r += bytes([0x98, 0x09, 0x80 if io == 'ocean' else 0, 0x8D, 0x00, 0xDE])
    r += bytes([0x98, 0xCD, 0xFF, 0x9F, 0xD0, 0x00])    # tya / cmp $9FFF / bne bad
    bad1 = len(r)
    if both:
        r += bytes([0xCD, 0xFF, 0xBF, 0xD0, 0x00])      # cmp $BFFF / bne bad
        bad2 = len(r)
    r += bytes([0x88, 0x10, 0])                         # dey / bpl loop
    r[-1] = (loop - len(r)) & 0xFF
    r += bytes([0xA2, 0x10, 0xD0, 0x02])                # ldx #'P' / bne show
    b = len(r)
    r += bytes([0xA2, 0x06])                            # bad: ldx #'F'
    r[bad1 - 1] = b - bad1
    if both:
        r[bad2 - 1] = b - bad2
    show(r)
    r = r.ljust(0xF0, b'\0') + bytes(((i & 7) << 3) | (i >> 3) for i in range(16))
    chips = []
    for n in range(count):
        d = bytearray([0xEE] * 0x2000)
        d[0:9] = struct.pack('<HH', 0x8009, 0x8009) + b'\xC3\xC2\xCD80'
        d[9:9 + len(code)] = code
        d[0x100:0x100 + len(r)] = r
        d[0x1FFF] = n
        num = (((n & 7) << 3) | (n >> 3)) if io == 'funplay' else n
        chips.append((num, 0x8000, bytes(d)))
    crt(name, typ, 0, 0 if both else 1, chips)


for s in sorted(os.listdir(here)):
    if s.endswith('.s'):
        asm(s[:-2])
banked(1, 'none', 0, 'CART8K')
banked(16, 'ocean', 5, 'OCEAN128', both=True)
banked(32, 'ocean', 5, 'OCEAN256', both=True)
# 16K: both halves are there, and BASIC isn't
def start_code(r):
    d = bytearray([0xEE] * 0x2000)
    code = bytes([0x78, 0xA2, 0xFF, 0x9A, 0xD8, 0xA9, 0x37, 0x85, 0x01, 0xA9, 0x2F, 0x85, 0x00,
                  0xA2, 0x00, 0xBD, 0x00, 0x81, 0x9D, 0x00, 0xC0, 0xE8, 0xD0, 0xF7, 0x4C, 0x00, 0xC0])
    d[0:9] = struct.pack('<HH', 0x8009, 0x8009) + b'\xC3\xC2\xCD80'
    d[9:9 + len(code)] = code
    d[0x100:0x100 + len(r)] = r
    return d


def checks(*c):
    """(address, value): code that compares them, and shows the result"""
    r = bytearray()
    bad = []
    for x in c:
        if isinstance(x, bytes):
            r += x
            continue
        r += bytes([0xAD, x[0] & 255, x[0] >> 8, 0xC9, x[1], 0xD0, 0])
        bad.append(len(r))
    r += bytes([0xA2, 0x10, 0xD0, 0x02])
    for b in bad:
        r[b - 1] = len(r) - b
    r += bytes([0xA2, 0x06])
    show(r)
    return r


d = start_code(checks((0x9FFF, 0x81), (0xA000, 0xA2), (0xBFFF, 0xA3)))
d[0x1FFF] = 0x81
crt('CART16K', 0, 0, 0, [(0, 0x8000, bytes(d) + b'\xA2' + b'\0' * 0x1FFE + b'\xA3')])
# Epyx FastLoad: the ROM goes away 512 cycles after its last use, and comes back
# with a read of $DE00; its last page is always at $DF00
wait = bytes([0xA2, 0, 0xCA, 0xD0, 0xFD])            # 1280 cycles
d = start_code(checks(bytes([0xA9, 0x55, 0x8D, 0x00, 0x90]), (0x9000, 0xEE), wait, (0x9000, 0x55), (0xDFFF, 0x66),
                      bytes([0xAD, 0x00, 0xDE]), (0x9000, 0xEE), wait, (0x9000, 0x55)))
d[0x1FFF] = 0x66
crt('EPYX', 10, 0, 1, [(0, 0x8000, bytes(d))])
banked(8, 'none', 19, 'MAGIC64')
banked(16, 'none', 19, 'MAGIC128')
banked(16, 'index', 15, 'GS128')
banked(16, 'read', 17, 'DINAMIC')
banked(16, 'funplay', 7, 'FUNPLAY')


# A disk: HELLO (prints PASS) first, and 100 blocks of numbers, NUMBERS
def sectors(t):
    return 21 if t < 18 else 19 if t < 25 else 18 if t < 31 else 17


def d64(files):
    first = [0]
    for t in range(1, 36):
        first.append(first[-1] + sectors(t))
    img = bytearray(first[-1] * 256)
    used = {(18, 0), (18, 1)}
    free = [(t, s) for t in list(range(17, 0, -1)) + list(range(19, 36)) for s in range(sectors(t))]
    at = lambda t, s: (first[t - 1] + s) * 256
    dirs = at(18, 1)
    img[dirs + 1] = 0xFF
    for i, (name, data) in enumerate(files):
        blocks = [data[k:k + 254] for k in range(0, len(data), 254)]
        chain = []
        t = None
        while len(chain) < len(blocks):             # interleave 10, as the drive does
            if t is None or not any(x[0] == t for x in free):
                t, s = free[0]
            else:
                s = (chain[-1][1] + 10) % sectors(t)
                while (t, s) not in free:
                    s = (s + 1) % sectors(t)
            free.remove((t, s))
            chain.append((t, s))
        used.update(chain)
        for k, (ts, b) in enumerate(zip(chain, blocks)):
            link = chain[k + 1] if k + 1 < len(chain) else (0, len(b) + 1)
            img[at(*ts):at(*ts) + 2 + len(b)] = bytes(link) + b
        e = dirs + i * 32
        img[e + 2:e + 5] = bytes([0x82, *chain[0]])
        img[e + 5:e + 21] = name.encode().ljust(16, b'\xA0')
        img[e + 30:e + 32] = struct.pack('<H', len(chain))
    bam = at(18, 0)
    img[bam:bam + 4] = bytes([18, 1, 0x41, 0])
    for t in range(1, 36):
        bits = sum(1 << s for s in range(sectors(t)) if (t, s) not in used)
        img[bam + t * 4:bam + t * 4 + 4] = bytes([bin(bits).count('1')]) + bits.to_bytes(3, 'little')
    img[bam + 0x90:bam + 0xAB] = b'TEST DISK'.ljust(16, b'\xA0') + b'\xA0\xA0' + b'A7' + b'\xA0' + b'2A' + b'\xA0' * 4
    return bytes(img)


hello = struct.pack('<HHH', 0x0801, 0x0810, 10) + b'\x99"\x93PASS"\0\0\0'
numbers = struct.pack('<H', 0x4000) + bytes((i * 7 + (i >> 8)) & 0xFF for i in range(20000))
with open(os.path.join(out, 'A.D64'), 'wb') as f:
    f.write(d64([('HELLO', hello), ('NUMBERS', numbers)]))
with open(os.path.join(out, 'CHIPS.PRG'), 'rb') as f:
    prg = f.read()
end = 0x801 + len(prg) - 2
with open(os.path.join(out, 'B.T64'), 'wb') as f:
    f.write(b'C64 tape image file'.ljust(32, b'\0') + struct.pack('<HHHH', 0x101, 1, 1, 0) + b'TEST'.ljust(24) +
            struct.pack('<BBHHHIL', 1, 0x82, 0x801, end, 0, 0x60, 0) + b'CHIPS'.ljust(16) + prg[2:])
