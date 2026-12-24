#!/usr/bin/env python3
"""Check fdctest's results: fdccheck.py ram.bin card.img disk1.img disk2.img
(the card after the run; the images as they were put on it)."""
import sys

from pyfatfs.PyFatFS import PyFatFS

ram = open(sys.argv[1], 'rb').read()
d1 = open(sys.argv[3], 'rb').read()
d2 = open(sys.argv[4], 'rb').read()
bad = 0


def check(what, got, want):
    global bad
    if got != want:
        bad += 1
        g, w = (x.hex() if isinstance(x, bytes) else str(x) for x in (got, want))
        print('%s: %s, wanted %s' % (what, g[:80], w[:80]))


def sec(trk, side, s):
    return ((trk * 2 + side) * 5 + s - 1) * 1024


names = ['id', 'index', 'restore', 'read', 'seek', 'read last', 'step out', 'track register',
         'write', 'read back', 'read several', 'read address', 'force interrupt', 'sector 6',
         'format', 'read formatted', 'read track', 'restore 2', 'write protected', 'read 2',
         'side 1 of a one-sided disk', 'no drive', 'single density', 'lost data', 'lost write', 'done']
want = bytes([0x10, 0x02, 0x24, 0, 0x20, 0, 0x20, 78, 0, 0, 0x10, 0, 0, 0x10,
              0, 0, 0, 0x64, 0x40, 0, 0x10, 0x10, 0x10, 0x04, 0x04, 0xAA])
for i, n in enumerate(names):
    check('status, ' + n, ram[0xE000 + i:0xE001 + i], want[i:i + 1])
pattern = bytes(((((a & 255) ^ (a >> 8)) + (a & 255)) & 255) for a in range(0x6000, 0x6400))
check('first sector', ram[0x4000:0x4400], d1[:1024])
check('last sector', ram[0x4400:0x4800], d1[-1024:])
check('written sector', ram[0x4800:0x4C00], pattern)
check('two sectors', ram[0x5000:0x5800], d1[sec(78, 0, 4):sec(78, 0, 4) + 2048])
check('address', ram[0x6C00:0x6C04], bytes([78, 0, 1, 3]))
check('formatted', ram[0x4C00:0x5000], b'\xE5' * 1024)
check('parameter block', ram[0x5800 + 14:0x5800 + 21], bytes([0x19, 0x0F, 0x2D, 0x1A, 2, 0x28, 0]))
check('disk 2', ram[0x5C00:0x6000], d2[:1024])

new = bytearray(d1)
new[sec(78, 0, 3):sec(78, 0, 4)] = pattern
new[sec(40, 0, 1):sec(40, 0, 1) + 5120] = b'\xE5' * 5120
fs = PyFatFS(sys.argv[2], read_only=True)
check('disk 1 on the card is as expected', fs.readbytes('/NABU/DISKS/ONE.DSK') == bytes(new), True)
check('disk 2 on the card is unchanged', fs.readbytes('/NABU/DISKS/TWO.DSK') == d2, True)
print('FAILED' if bad else 'OK: floppy controller, %d results' % len(names))
sys.exit(1 if bad else 0)
