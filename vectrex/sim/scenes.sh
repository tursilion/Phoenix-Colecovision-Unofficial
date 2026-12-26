#!/bin/bash
# Play the recorded scenes upright and turned: ./scenes.sh [reference prefix]
# Compares upright with out/<reference>_<scene> pictures, turned with upright.
set +m; q=()
for a in blink:900 mine:330 intro:330 sweep:330 ssaplay:600 ssamenu:600 title:330; do IFS=: read r m <<< $a
  ./obj_beam/Vbeam_test -play out/$r.rec -look 1 -ms $m -o out/up_$r > out/up_$r.txt & q+=($!)
  ./obj_beam/Vbeam_test -play out/$r.rec -look 1 -ms $m -rot 10 -o out/rt_$r > out/rt_$r.txt & q+=($!)
done
wait "${q[@]}"
for f in out/up_*.txt out/rt_*.txt; do echo "$f $(grep -v 'outside' $f | tr '\n' ' ')$(grep -c outside $f) frames with light outside"; done
python3 - ${1:-chk} <<'P'
import numpy as np,glob,os,sys
from PIL import Image
L=lambda f:np.array(Image.open(f)).astype(float)
num=lambda f:int(f[-7:-4])
for n in 'blink mine intro sweep ssaplay ssamenu title'.split():
    f=f'out/up_{n}_%03d.pgm'; last=max(map(num,glob.glob(f'out/up_{n}_*.pgm')))-1; f=f%last
    o=f.replace('up_',sys.argv[1]+'_'); a=L(f); s=n+': '
    if os.path.exists(o): b=L(o); s+='upright vs before: rms %.2f max %d; '%(np.sqrt(((a-b)**2).mean()),abs(a-b).max())
    s+='turned, light by frame: '+' '.join('%.1f'%L(f'out/rt_{n}_%03d.pgm'%i).mean() for i in range(1,13))
    t=L(f.replace('up_','rt_')); r=np.array(Image.fromarray(np.rot90(t,-1).astype(np.uint8)).resize((432,576),Image.LANCZOS)).astype(float)
    print(s,'| match with upright %.3f, mean %.1f vs %.1f'%(np.corrcoef(r.ravel(),a.ravel())[0,1],r.mean(),a.mean()))
P
