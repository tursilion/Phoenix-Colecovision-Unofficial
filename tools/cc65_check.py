#!/usr/bin/env python3
"""Look for a cc65 2.18 optimizer bug in the assembly it generates.

    cc65_check.py [cc65 flags] -- file.c ...

Use the flags of the loader's Makefile (-Cl matters), and run it in the
loader's folder:

    ../../tools/cc65_check.py -Oirs --cpu 65C02 -- *.c pff/*.c

With the optimizer on, "--x" tested against zero is wrong for a 16-bit x
that is static or global (with -Cl, every local is): when the low byte is
0 the loop ends, whatever the high byte is.  60000 tries become 96.

        sbc #$01 / sta x / bcs L / dec x+1 / ora x+1 / L: bne ...

Prints the functions that have it; the exit code is 1 if there are any.
"""
import os
import re
import subprocess
import sys
import tempfile


def check(asm):
    lines = [l.strip() for l in asm.splitlines()]
    proc, found = '?', []
    for i, l in enumerate(lines[:-3]):
        if l.startswith('.proc'):
            proc = l.split()[1].rstrip(':').lstrip('_')
        m = re.match(r'bcs\s+(\w+)', l)
        if (m and lines[i + 1].startswith('dec') and lines[i + 2].startswith('ora')
                and re.match(m.group(1) + r':\s*(j?bne|j?beq|jne|jeq)\b', lines[i + 3])):
            found.append(proc)
    return found


def main():
    if '--' not in sys.argv:
        sys.exit(__doc__)
    n = sys.argv.index('--')
    flags, files = sys.argv[1:n], sys.argv[n + 1:]
    bad = 0
    with tempfile.TemporaryDirectory() as d:
        out = os.path.join(d, 'x.s')
        for f in files:
            subprocess.run(['cc65', '-t', 'none', *flags, '-o', out, f], check=True)
            with open(out) as s:
                for proc in check(s.read()):
                    print('%s: %s(): 16-bit countdown tests only the low byte' % (f, proc))
                    bad = 1
    print('%d files checked%s' % (len(files), '' if bad else ', none has it'))
    return bad


sys.exit(main())
