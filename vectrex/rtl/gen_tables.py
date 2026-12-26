#!/usr/bin/env python3
# The beam's tables (hex files for $readmemh).  Light is counted in units of
# 1/8 of the model's (sim/tb.cpp); a pixel is a 6-bit code of it.
#
# "gen_tables.py model" makes the model's picture instead, for comparing with it.
import math, sys
KNEE = 224
def lin8(c): return c*c if c <= KNEE else KNEE*KNEE*2**((c-KNEE)/10)
def enc8(L): return math.sqrt(L) if L <= KNEE*KNEE else min(255, KNEE+10*math.log2(L/(KNEE*KNEE)))
def out(n, v, d):
    with open(n, 'w') as f: f.write(''.join(f'%0{d}x\n' % x for x in v))
dec = [0] + [round(lin8(c*4+3)/8) for c in range(1, 64)]
out('vx_dec.hex', dec, 4)
out('vx_thr.hex', [0] + [(dec[c-1]+dec[c]+1)//2 for c in range(1, 64)], 4)      # least light of a code
# The light shown for a code: bright pixels are held back, or their spot is several
# pixels wide and all bright lines look the same.  SOFT = the light shown as half,
# BRIGHT = the overall brightness.
MODEL = 'model' in sys.argv[1:]
SOFT, BRIGHT = 12000, 0.65
lit = dec if MODEL else [round(BRIGHT*L/(1+L/SOFT)) for L in dec]
out('vx_lit.hex', lit, 4)
# A pixel's code by display frames since it was drawn.  The first two are full, so
# that games down to 25 Hz are steady.  Then it goes: moving objects would have
# trails, and Clean Sweep's player blinks for only three frames.
FADE = (1, 1, 0.5, 0.1) if MODEL else (1, 1, 0.03, 0)
def near(L): return min(range(64), key=lambda c: abs(lit[c]-L))
out('vx_fade.hex', [near(lit[c]*k) for k in FADE for c in range(64)], 2)
# beam energy a clock by brightness voltage (DAC steps); then for the picture on its
# side, where a line is 1.25 times as long
GAIN, CUT, GAM = 1100, 8, 1.5
out('vx_z.hex', [0 if z <= CUT else min(2047, round(k*GAIN*((z-CUT)/(0x5F-CUT))**GAM)) for k in (1, 1.25) for z in range(128)], 3)
# light (17 bits, as exponent and 6 bits of mantissa) to video level
t = []
for i in range(1024):
    e, m = i >> 6, i & 63                     # e = 0: light = m; else (64+m) << (e-1)
    L = m if e == 0 else (64+m+0.5)*2**(e-1)
    t.append(min(255, round(enc8(L*8))))
out('vx_tone.hex', t, 2)
