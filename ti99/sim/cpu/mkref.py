#!/usr/bin/env python3
"""Make ref_cpu.cpp: Classic99's CPU (by Tursi) as a class of its own, for
the lockstep test.  Reads Classic99's source, copies nothing into the repo."""
import sys, re
src = sys.argv[1]
t = open(src + '/cpu9900.cpp', encoding='latin-1').read().replace('\r', '')
h = open(src + '/cpu9900.h', encoding='latin-1').read().replace('\r', '')
h = h[:h.index('// a few overrides for the F18A GPU')]
a = t.index('// we set skip_interrupt to 2')
b = t.index('// debug only opcodes, enabled with enableDebugOpcodes')
b = t.rindex('////////////////////////////////', 0, b)
b = t.rindex('}', 0, b) + 1
c = t.index('void CPU9900::buildcpu()')
d = t.index('GPUF18A::GPUF18A()')
d = t.rindex('}', 0, d) + 1
body = t[a:b] + '\n' + t[c:d]
missing = [m for m in re.findall(r'void (op_\w+)\(\);', h)
           if 'void CPU9900::%s()' % m not in body]
stubs = '\n'.join('void CPU9900::%s() {}' % m for m in missing)
open(sys.argv[2], 'w').write(
    '#include "ref_shim.h"\n' + h + '\nextern CPU9900 * volatile pCurrentCPU;\n'
    + body + '\n' + stubs + '\n#include "ref_api.inc"\n')
