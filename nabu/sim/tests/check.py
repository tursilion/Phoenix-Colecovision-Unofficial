#!/usr/bin/env python3
"""Check the test program's results in the NABU's RAM (tb --ram)."""
import sys

d = open(sys.argv[1], 'rb').read()
ok = True
if d[0xE100:0xE104] != b'NABU':
    print('not loaded: E100 = %r' % d[0xE100:0xE104])
    ok = False
keys = d[0xE000:0xE008]
want = b'ab\x80\xb8'
if keys[:4] != want:
    print('keyboard: %s, wanted %s' % (keys.hex(), want.hex()))
    ok = False
frames = d[0xE200] | d[0xE201] << 8
if frames < 10:
    print('VDP interrupts: %d' % frames)
    ok = False
print('OK: loaded, keys %s, %d frames' % (keys[:4].hex(), frames) if ok else 'FAILED')
sys.exit(0 if ok else 1)
