#!/usr/bin/env python3
# cmp_pics.py verilog.pgm model.pgm ...: the model picture nearest to the Verilog's
import sys
import numpy as np
from PIL import Image
L=lambda f:np.array(Image.open(f)).astype(float)
a=L(sys.argv[1]); r=[]
for f in sys.argv[2:]:
    b=L(f)
    for dx in range(-2,3):
        for dy in range(-2,3):
            d=(np.roll(np.roll(a,dy,0),dx,1)-b)[8:-8,8:-8]
            r.append((np.sqrt((d**2).mean()),dx,dy,f,abs(d).max(),a.sum()/b.sum()))
r.sort(); q=r[0]
print('%s: rms %.2f, worst pixel %d of 255, shift (%d,%d), light %.3f, against %s'%(sys.argv[1],q[0],q[4],q[1],q[2],q[5],q[3]))
