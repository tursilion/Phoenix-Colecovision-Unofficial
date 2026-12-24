#!/usr/bin/env python3
"""mkinc.py FILE LABEL N   - db lines (N bytes each) for MASM
   mkinc.py --lanes BIN    - bios0..3.hex, one byte lane each"""
import sys

if sys.argv[1] == '--lanes':
    data = open(sys.argv[2], 'rb').read()
    for lane in range(4):
        with open('bios%d.hex' % lane, 'w') as f:
            f.writelines('%02x\n' % b for b in data[lane::4])
else:
    data = open(sys.argv[1], 'rb').read()
    label, n = sys.argv[2], int(sys.argv[3])
    for i in range(0, len(data), n):
        chunk = ', '.join('0%02xh' % b for b in data[i:i + n])
        print('%-15s db      %s' % (label if i == 0 else '', chunk))
