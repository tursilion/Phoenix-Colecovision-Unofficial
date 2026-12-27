#!/usr/bin/env python3
"""ref_model.inc from Classic99's SpeechDll; copies nothing into the repo."""
import re, sys
d = sys.argv[1] + '/'
rd = lambda f: open(d + f, encoding='latin-1').read().replace('\r', '')
o = ''
for f in ('mame_wannabe.h', 'spchrom.h', 'spchrom.cpp', 'tms5220.h', 'tms5220.cpp'):
    o += re.sub(r'#include "(mame_wannabe|spchrom|tms5220)\.h"|#pragma once|#define fatalerror.*', '', rd(f))
o = o.replace('#include "tms5110r.hxx"', rd('tms5110r.hxx'))
n = o.count('#define FAST_START_HACK 1')
o = o.replace('#define FAST_START_HACK 1', '')          # as the real chip
a = 'this_sample = lattice_filter();'
assert n == 1 and o.count(a) == 1
o = o.replace(a, a + ' raw = this_sample;')
open(sys.argv[2], 'w').write(o)
