#!/usr/bin/env python3
# cmp_pins.py model.rec core.rec: first difference of the chips' pins (tb -rec,
# tb_core -pins), aligned at the first ZERO/port activity after reset.
import sys
import numpy as np
def load(f):
    d=np.frombuffer(open(f,'rb').read()[8:],np.uint8).reshape(-1,3)
    return (d[:,1].astype(int) | ((d[:,0]>>7)<<8).astype(int) | (d[:,2].astype(int)<<9))
a,b=load(sys.argv[1]),load(sys.argv[2])
def events(x):
    i=np.flatnonzero(np.diff(x))+1
    return i, x[i]
ia,va=events(a); ib,vb=events(b)
print('first events model',[(int(i),hex(v)) for i,v in zip(ia[:6],va[:6])]); print('first events core ',[(int(i),hex(v)) for i,v in zip(ib[:6],vb[:6])])
if not len(ib): sys.exit('core: no activity')
n=min(len(va),len(vb)); same=va[:n]==vb[:n]; dt=np.diff(ia[:n])==np.diff(ib[:n])
fv=int(np.argmin(same)) if not same.all() else n; ft=int(np.argmin(dt)) if not dt.all() else n
print(f'{n} events; values equal up to {fv}, timing equal up to {ft}')
k=min(fv,ft)
if k<n:
    for j in range(max(0,k-3),min(n,k+5)): print(j,'model',int(ia[j]-ia[0]),hex(va[j]),' core',int(ib[j]-ib[0]),hex(vb[j]))
