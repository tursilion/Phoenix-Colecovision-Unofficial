#!/usr/bin/env python3
"""Tables for the Phoenix C64 core: the SID's cutoff frequencies and the keyboard map."""
import math

# --- c64_sidfc.hex: 2 pi fc / 1MHz x 65536 for FC/4; the 6581's 512, then the 8580's
curve = [(0, 220), (256, 260), (512, 420), (768, 1000), (1024, 2700), (1280, 5600),
         (1536, 9400), (1792, 12800), (2048, 15000)]


def f6581(x):
    for (a, fa), (b, fb) in zip(curve, curve[1:]):
        if a <= x <= b:
            t = (x - a) / (b - a)
            return math.exp(math.log(fa) * (1 - t) + math.log(fb) * t)


def f8580(x):
    return 30 + x * 12500 / 2048


with open('c64_sidfc.hex', 'w') as f:
    for fn in (f6581, f8580):
        for i in range(512):
            f.write('%04x\n' % round(2 * math.pi * fn(i * 4) / 1e6 * 65536))

# --- c64_keymap.hex: PS/2 code set 2 ({E0, code}) to the C64's matrix.
# 80 + key number (column on port A x 8 + row on port B), +40 with shift;
# +100 without shift; 01 RESTORE, 02 menu, 03 swap joysticks, 04 Delete (resets with
# Ctrl+Alt).  Four rows: the C64's layout, then a PC's (US): plain, Shift, Commodore.
rows = ['DEL RET CRSR_R F7 F1 F3 F5 CRSR_D', '3 W A 4 Z S E LSHIFT', '5 R D 6 C F T X', '7 Y G 8 B H U V',
        '9 I J 0 M K O N', '+ P L - . : @ ,', 'POUND * ; HOME RSHIFT = UPARROW /', '1 LEFTARROW CTRL 2 SPACE CBM Q STOP']
num = {k: c * 8 + r for c, line in enumerate(rows) for r, k in enumerate(line.split())}
ps2 = {0x1C: 'A', 0x32: 'B', 0x21: 'C', 0x23: 'D', 0x24: 'E', 0x2B: 'F', 0x34: 'G', 0x33: 'H', 0x43: 'I', 0x3B: 'J',
       0x42: 'K', 0x4B: 'L', 0x3A: 'M', 0x31: 'N', 0x44: 'O', 0x4D: 'P', 0x15: 'Q', 0x2D: 'R', 0x1B: 'S', 0x2C: 'T',
       0x3C: 'U', 0x2A: 'V', 0x1D: 'W', 0x22: 'X', 0x35: 'Y', 0x1A: 'Z', 0x16: '1', 0x1E: '2', 0x26: '3', 0x25: '4',
       0x2E: '5', 0x36: '6', 0x3D: '7', 0x3E: '8', 0x46: '9', 0x45: '0', 0x29: 'SPACE', 0x5A: 'RET', 0x15A: 'RET',
       0x66: 'DEL', 0x0E: 'LEFTARROW', 0x4E: '+', 0x55: '-', 0x5D: '=', 0x54: '@', 0x5B: '*', 0x4C: ':', 0x52: ';',
       0x41: ',', 0x49: '.', 0x4A: '/', 0x14A: '/', 0x170: 'POUND', 0x16C: 'HOME', 0x76: 'STOP', 0x0D: 'CTRL',
       0x14: 'CTRL', 0x114: 'CTRL', 0x11: 'CBM', 0x11F: 'CBM', 0x12: 'LSHIFT', 0x59: 'RSHIFT',
       0x05: 'F1', 0x04: 'F3', 0x03: 'F5', 0x83: 'F7', 0x174: 'CRSR_R', 0x172: 'CRSR_D', 0x169: 'UPARROW',
       # the numeric pad
       0x70: '0', 0x69: '1', 0x72: '2', 0x7A: '3', 0x6B: '4', 0x73: '5', 0x74: '6', 0x6C: '7', 0x75: '8', 0x7D: '9',
       0x79: '+', 0x7B: '-', 0x7C: '*', 0x71: '.'}
shifted = {0x06: 'F1', 0x0C: 'F3', 0x0B: 'F5', 0x0A: 'F7', 0x16B: 'CRSR_R', 0x175: 'CRSR_D'}
special = {0x17D: 1, 0x78: 1, 0x07: 2, 0x01: 3, 0x171: 4}   # PgUp, F11; F12; F9; Delete
rom = [0] * 512
for k, v in ps2.items():
    rom[k] = 0x80 | num[v]
for k, v in shifted.items():
    rom[k] = 0xC0 | num[v]
for k, v in special.items():
    rom[k] = v

# The symbols by a PC's keys.  What a C64 doesn't have gives the graphics
# characters whose own keys went away: { } _ | ~ are Shift with @ * - pound up-arrow.
# '^' after a key: with Shift, '!': without
plain = {0x0E: 'LEFTARROW', 0x4E: '-', 0x55: '=', 0x54: ':^', 0x5B: ';^', 0x5D: 'POUND', 0x4C: ';', 0x52: '7^'}
shift = {0x0E: 'UPARROW^', 0x4E: '-^', 0x55: '+!', 0x54: '@^', 0x5B: '*^', 0x5D: 'POUND^', 0x4C: ':!', 0x52: '2^',
         0x1E: '@!', 0x36: 'UPARROW!', 0x3D: '6^', 0x3E: '*!', 0x46: '8^', 0x45: '9^'}
cbm = {0x0E: 'LEFTARROW', 0x4E: '-', 0x55: '+', 0x54: '@', 0x5B: '*', 0x5D: 'POUND', 0x4C: ';', 0x52: ':'}
rows4 = list(rom)
for over in plain, shift, cbm:
    r = list(rom)
    for k, v in over.items():
        mod = 0x40 if v[-1] == '^' else 0x100 if v[-1] == '!' else 0
        r[k] = 0x80 | mod | num[v[:-1] if mod else v]
    rows4 += r
with open('c64_keymap.hex', 'w') as f:
    f.writelines('%03x\n' % b for b in rows4)
