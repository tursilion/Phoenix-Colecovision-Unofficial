#!/usr/bin/env python3
"""Tables for the Phoenix Atari 800XL core: the keyboard map and the palettes.

    gen_tables.py [path to MiSTer's gtia_palette.vhdl]

writes a8_keymap.hex, and with an argument a8_palette.hex as well."""
import re
import sys

# --- a8_keymap.hex: PS/2 code set 2 ({E0, code}) to POKEY's key codes.  Four rows of
# 512: the Atari's layout, then a PC's (US): plain, with Shift, with Ctrl.
# 80 + key code; +40 the Atari must see Shift, +100 it must not, +140 it must see
# Control and no Shift.  Without 80 the special keys below.
code = dict(zip('L J ; F1 F2 K + * O'.split(), range(9)))
code.update({'P': 10, 'U': 11, 'RET': 12, 'I': 13, '-': 14, '=': 15, 'V': 16, 'HELP': 17, 'C': 18, 'F3': 19, 'F4': 20,
             'B': 21, 'X': 22, 'Z': 23, '4': 24, '3': 26, '6': 27, 'ESC': 28, '5': 29, '2': 30, '1': 31, ',': 32, 'SPACE': 33,
             '.': 34, 'N': 35, 'M': 37, '/': 38, 'INV': 39, 'R': 40, 'E': 42, 'Y': 43, 'TAB': 44, 'T': 45, 'W': 46, 'Q': 47,
             '9': 48, '0': 50, '7': 51, 'BS': 52, '8': 53, '<': 54, '>': 55, 'F': 56, 'H': 57, 'D': 58, 'CAPS': 60, 'G': 61,
             'S': 62, 'A': 63})
ps2 = {0x1C: 'A', 0x32: 'B', 0x21: 'C', 0x23: 'D', 0x24: 'E', 0x2B: 'F', 0x34: 'G', 0x33: 'H', 0x43: 'I', 0x3B: 'J',
       0x42: 'K', 0x4B: 'L', 0x3A: 'M', 0x31: 'N', 0x44: 'O', 0x4D: 'P', 0x15: 'Q', 0x2D: 'R', 0x1B: 'S', 0x2C: 'T',
       0x3C: 'U', 0x2A: 'V', 0x1D: 'W', 0x22: 'X', 0x35: 'Y', 0x1A: 'Z', 0x16: '1', 0x1E: '2', 0x26: '3', 0x25: '4',
       0x2E: '5', 0x36: '6', 0x3D: '7', 0x3E: '8', 0x46: '9', 0x45: '0', 0x29: 'SPACE', 0x5A: 'RET', 0x15A: 'RET',
       0x66: 'BS', 0x0D: 'TAB', 0x76: 'ESC', 0x58: 'CAPS', 0x41: ',', 0x49: '.', 0x4A: '/', 0x14A: '/', 0x4C: ';',
       # the Atari's places: < > right of 0, - = right of P, + * right of ;
       0x4E: '<', 0x55: '>', 0x54: '-', 0x5B: '=', 0x52: '+', 0x5D: '*',
       # Alt, the Windows keys: the inverse video key; F1, F5: HELP
       0x11: 'INV', 0x111: 'INV', 0x11F: 'INV', 0x127: 'INV', 0x05: 'HELP', 0x03: 'HELP',
       # the numeric pad
       0x70: '0', 0x69: '1', 0x72: '2', 0x7A: '3', 0x6B: '4', 0x73: '5', 0x74: '6', 0x6C: '7', 0x75: '8', 0x7D: '9',
       0x79: '+', 0x7B: '-', 0x7C: '*', 0x71: '.'}
# with Control: cursor keys, insert, delete a character; with Shift: clear
forced = {0x175: '-~', 0x172: '=~', 0x16B: '+~', 0x174: '*~', 0x170: '>~', 0x171: 'BS~', 0x16C: '<^'}
# 1 BREAK (F11, End, the PC's Pause, whose code is E1 14 77), 2 menu (F12), 3 swap joysticks (Scroll Lock),
# 6 START (F4, F6), 7 SELECT (F3, F7), 8 OPTION (F2, F8), 9 Shift, A Control
special = {0x78: 1, 0x169: 1, 0x77: 1, 0x07: 2, 0x7E: 3, 0x0C: 6, 0x0B: 6, 0x04: 7, 0x83: 7,
           0x06: 8, 0x0A: 8, 0x12: 9, 0x59: 9, 0x14: 10, 0x114: 10}


def val(v):
    mod = {'^': 0x40, '!': 0x100, '~': 0x140}.get(v[-1], 0) if len(v) > 1 else 0
    return 0x80 | mod | code[v[:-1] if mod else v]


rom = [0] * 512
for k, v in {**ps2, **forced}.items():
    rom[k] = val(v)
for k, v in special.items():
    rom[k] = v
# The symbols by a PC's keys.  '^' after a key: with Shift, '!': without
plain = {0x4E: '-', 0x55: '=', 0x54: ',^', 0x5B: '.^', 0x5D: '+^', 0x52: '7^', 0x0E: 'INV'}
shift = {0x1E: '8^', 0x36: '*^', 0x3D: '6^', 0x3E: '*!', 0x46: '9^', 0x45: '0^', 0x4E: '-^', 0x55: '+!',
         0x54: ',^', 0x5B: '.^', 0x5D: '=^', 0x52: '2^', 0x4C: ';^', 0x41: '<!', 0x49: '>!', 0x0E: 'INV'}
rows = list(rom)
for over in plain, shift, {**plain, 0x54: ',', 0x5B: '.', 0x5D: '+', 0x52: ';'}:
    r = list(rom)
    for k, v in over.items():
        r[k] = val(v)
    rows += r
with open('a8_keymap.hex', 'w') as f:
    f.writelines('%03x\n' % b for b in rows)

# --- a8_palette.hex: NTSC's 256 colours, then PAL's (Altirra's defaults)
if len(sys.argv) > 1:
    src = open(sys.argv[1]).read()
    pal = re.findall(r'when X"(..)" =>\s*R_next <= X"(..)";\s*G_next <= X"(..)";\s*B_next <= X"(..)";', src)
    assert len(pal) == 512
    half = [[p for p in pal[n:n + 256]] for n in (256, 0)]
    with open('a8_palette.hex', 'w') as f:
        for h in half:
            assert [int(p[0], 16) for p in h] == list(range(256))
            f.writelines('%s%s%s\n' % p[1:] for p in h)
    for name, t in ('blue', (0, 155, 203)), ('orange', (200, 80, 20)):
        print(name, sorted((sum((int(half[0][h * 16 + 8][i + 1], 16) - t[i]) ** 2 for i in range(3)), h) for h in range(16))[:3])
