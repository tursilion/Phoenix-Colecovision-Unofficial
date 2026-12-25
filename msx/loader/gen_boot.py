#!/usr/bin/env python3
"""Make boot_code.c from boot.bin (pasmo bootsect.asm bootsect.bin)."""
d = open('bootsect.bin', 'rb').read()
with open('boot_code.c', 'w') as f:
    f.write('/* Made from bootsect.asm by gen_boot.py */\n#include "pff/pff.h"\n\nconst BYTE boot_code[] = {')
    for i, b in enumerate(d):
        f.write(('\n    ' if i % 12 == 0 else ' ') + '0x%02X,' % b)
    f.write('\n};\nconst BYTE boot_size = sizeof(boot_code);\n')
