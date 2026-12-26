#!/usr/bin/env python3
"""prefix.py file.v top: give all modules of file.v but top the prefix top_, so that
several of GHDL's outputs can be used together."""
import re
import sys

name, top = sys.argv[1:]
s = open(name).read()
for m in set(re.findall(r'^module (\\?\S+)', s, re.M)) - {top}:
    s = re.sub(r'(?<![\w.$])%s(?![\w$])(?=\s+(\S+\s*)?\(|\s*$)' % re.escape(m), '%s_%s' % (top, m.lstrip('\\')), s, flags=re.M)
# (GHDL makes names out of an escaped one: a port called output)
s = re.sub(r'(\w)\\output\b', r'\1output', s)
open(name, 'w').write(s)
