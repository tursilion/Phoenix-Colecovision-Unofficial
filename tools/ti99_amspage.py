#!/usr/bin/env python3
"""Make AMSPAGE.DAT, the TI-99/4A core's page file for more than 128K of AMS.

    ti99_amspage.py [AMSPAGE.DAT] [--512]

Copy it to the SD card (its root, or the TI99 folder).  1M, or 512K with
--512.  What is in it doesn't matter: the core clears its memory itself."""
import sys

args = [a for a in sys.argv[1:] if a != '--512']
if len(args) > 1 or (args and args[0].startswith('-')):
    sys.exit(__doc__)
name = args[0] if args else 'AMSPAGE.DAT'
size = 0x80000 if '--512' in sys.argv else 0x100000
with open(name, 'xb') as f:         # (never over a file that is there)
    f.write(bytes(size))
print(f'{name}: {size} bytes')
