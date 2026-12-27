#!/usr/bin/env python3
"""Make PAGEFILE.DAT, the PC/XT core's page file for 640K of memory.

    xt_pagefile.py [PAGEFILE.DAT]

Copy it to the SD card (its root, or the PCXT folder).  640K; what is in it
doesn't matter."""
import sys

if len(sys.argv) > 2 or sys.argv[1:2] and sys.argv[1].startswith('-'):
    sys.exit(__doc__)
name = sys.argv[1] if len(sys.argv) > 1 else 'PAGEFILE.DAT'
with open(name, 'xb') as f:         # (never over a file that is there)
    f.write(bytes(0xA0000))
print(f'{name}: {0xA0000} bytes')
