#!/usr/bin/env python3
"""rtl/tms5200_tab.hex: the TMS5200's tables, as US patent 4,335,277 and
MAME's tms5110r (BSD-3-Clause) give them."""
import re, sys
t = open(sys.argv[1]).read()
def tab(name, n):
    b = t[t.index('#define ' + name):]
    b = re.sub(r'/\*.*?\*/', '', b, flags=re.S)
    r = [[int(x, 0) for x in re.split(r'[,\s\\]+', m) if x]
         for m in re.findall(r'\{([^}]*)\}', b)[:n]]
    return r
rom = [0] * 512
def put(a, v): rom[a:a + len(v)] = v
k = tab('TI_2801_2501E_LPC', 10)
assert [len(x) for x in k] == [32, 32, 16, 16, 16, 16, 16, 8, 8, 8]
p, = tab('TI_2501E_PITCH', 1); e, = tab('TI_028X_LATER_ENERGY', 1)
c, = tab('TI_LATER_CHIRP', 1)
assert len(p) == 64 and len(e) == 16 and len(c) == 52 and not any(c[32:])
put(0, p); put(64, k[0]); put(96, k[1])
for i in range(5): put(128 + 16 * i, k[2 + i])
put(208, e)
for i in range(3): put(224 + 8 * i, k[7 + i])
put(256, c[:32])
open(sys.argv[2], 'w').write(''.join('%03x\n' % (v & 0x3FF) for v in rom))
