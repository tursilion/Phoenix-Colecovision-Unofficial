#!/usr/bin/env python3
"""bin2hex.py in.bin out.hex: 16-bit words for $readmemh, filled to 28K"""
import sys
d = open(sys.argv[1], 'rb').read()
assert len(d) <= 28672, 'the loader is too big: %d bytes' % len(d)
print('loader: %d of 28672 bytes' % len(d))
d += bytes(28672 - len(d))
open(sys.argv[2], 'w').write(''.join('%04x\n' % (d[i] << 8 | d[i + 1]) for i in range(0, len(d), 2)))
