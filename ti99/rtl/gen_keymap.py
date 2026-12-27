#!/usr/bin/env python3
"""ti_keymap.hex: Tursi's PS/2 keyboard adapter's tables (Scancodes.h of
KeyboardGCC, used with permission) as a ROM for ti_keys.v.
512 entries: 0 plain, 128 shifted, 256 after E0.  Each: valid, row, column
of the first key, the same of the second."""
import re, sys
t = open(sys.argv[1], encoding='latin-1').read()
rom = [0] * 512
for n, name in enumerate(('flat', 'shift', 'extend')):
    b = t[t.index('scan2ti994a%s[128][4]' % name):]
    b = b[b.index('{') + 1:b.index('};')]
    rows = re.findall(r'\{\s*(-?\d+),\s*(-?\d+),\s*(-?\d+),\s*(-?\d+)\s*\}', b)
    assert len(rows) == 128, (name, len(rows))
    for i, r in enumerate(rows):
        r = [int(x) for x in r]
        k = lambda a, c: 0x40 | a << 3 | c if a >= 0 else 0
        rom[n * 128 + i] = k(r[0], r[1]) << 7 | k(r[2], r[3])
open(sys.argv[2], 'w').write(''.join('%04x\n' % v for v in rom))
