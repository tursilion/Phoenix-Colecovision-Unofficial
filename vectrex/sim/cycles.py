#!/usr/bin/env python3
# cycles.py file.ops ...: compare instruction lengths (tb -ops) with the
# 6809 datasheet.
import sys
from collections import defaultdict
RMW = [6]*14 + [3, 6]                       # direct page column 0x (0E = JMP)
def idx(p):
    if not p & 0x80: return 1
    m, ind = p & 0x0F, p & 0x10
    b = {0:2,1:3,2:2,3:3,4:0,5:1,6:1,8:1,9:4,0xB:4,0xC:1,0xD:5,0xF:2}.get(m)
    if b is None: return None
    return b + (3 if ind else 0)
bits = lambda v: bin(v).count('1')
def push(p): return sum(1 for i in range(4) if p>>i&1) + 2*sum(1 for i in range(4,8) if p>>i&1)
def mem(op, page):                          # 80-FF: base for imm, dir, idx, ext
    lo, hiB = op & 0x0F, op >= 0xC0
    if page: 
        t = {3:(5,7,7,8),0xC:(5,7,7,8),0xE:(4,6,6,7),0xF:(0,6,6,7)}[lo]
    elif lo == 3: t = (4,6,6,7)
    elif not hiB and lo == 0xC: t = (4,6,6,7)
    elif not hiB and lo == 0xD: t = (7,7,7,8)
    elif lo in (0xC,0xD,0xE,0xF): t = (3,5,5,6)
    else: t = (2,4,4,5)
    return t[op>>4 & 3]
def expect(b):
    op, page = b[0], 0
    if op in (0x10,0x11): page, op, b = op, b[1], b[1:]
    if page and 0x20 <= op < 0x30: return {5,6}
    if op == 0x3F: return {20 if page else 19}
    if op >= 0x80:
        c = mem(op, page)
        if (op>>4 & 3) == 2:
            e = idx(b[1]); return {c+e} if e is not None else None
        return {c}
    if op < 0x10: return {RMW[op]}
    if op < 0x20: return {0x12:{2},0x13:None,0x16:{5},0x17:{9},0x19:{2},0x1A:{3},0x1C:{3},0x1D:{2},0x1E:{8},0x1F:{6}}.get(op)
    if op < 0x30: return {3}
    if op < 0x34: e = idx(b[1]); return {4+e} if e is not None else None
    if op < 0x38: return {5+push(b[1])}
    if op < 0x40: return {0x39:{5},0x3A:{3},0x3B:{6,15},0x3D:{11}}.get(op)
    if op < 0x60: return {2}
    if op < 0x70:
        e = idx(b[1]); return {(3 if op == 0x6E else 6)+e} if e is not None else None
    return {4 if op == 0x7E else 7}
tot = bad = 0; seen = set(); wrong = defaultdict(int); unk = defaultdict(int)
for f in sys.argv[1:]:
    for l in open(f):
        w = l.split(); b = [int(x,16) for x in w[:4]]; c, n = int(w[5]), int(w[6])
        e = expect(b); tot += n
        seen.add((b[0], b[1]) if b[0] in (0x10,0x11) else b[0])
        if e is None: unk[tuple(b[:3])] += n
        elif c not in e: bad += n; wrong[('%02x %02x %02x'%tuple(b[:3]), c, tuple(e))] += n
print(f'{tot} instructions, {len(seen)} different opcodes, {bad} with the wrong length, {sum(unk.values())} not in the table')
for k, n in sorted(wrong.items(), key=lambda x: -x[1])[:30]: print('  ', k[0], 'took', k[1], 'should be', k[2], 'x', n)
for k, n in list(unk.items())[:10]: print('   not in table: %02x %02x %02x' % k, 'x', n)
