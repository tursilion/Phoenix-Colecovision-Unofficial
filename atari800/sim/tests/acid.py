#!/usr/bin/env python3
"""Runs the Acid800 test suite's programs (Avery Lee's, virtualdub.org/altirra.html), each by itself.

    acid.py [-j n] [-o out dir] <Acid800-1.2/out/Release/Acid800/standalone> [test ...]

The machine boots once with a program in; its state just before the program comes from the card is
where every test begins, with another file in the same place of the card."""
import argparse
import os
import subprocess
import sys
from concurrent.futures import ThreadPoolExecutor

here = os.path.dirname(os.path.abspath(__file__))
sim = os.path.dirname(here)
roms = os.environ.get('A8_ROMS', '/mnt/d/emu/atari8')
SIZE = 12000
ap = argparse.ArgumentParser()
ap.add_argument('-j', type=int, default=12)
ap.add_argument('-o', default=os.path.join(sim, 'out', 'acid'))
ap.add_argument('--pal', action='store_true')
ap.add_argument('dir')
ap.add_argument('tests', nargs='*')
a = ap.parse_args()
os.makedirs(a.o, exist_ok=True)
p = lambda n: os.path.join(a.o, n)
exe = os.path.join(sim, 'obj_dir', 'Vatari_phoenix')


def card(name, src):
    with open(src, 'rb') as f:
        d = f.read()
    while len(d) < SIZE:                # filled up with segments that go nowhere (the ROM at C000-CFFF,
        n = min(SIZE - len(d) - 4, 4096)        # not beyond: D0xx-D7xx is the hardware)
        if 0 < SIZE - len(d) - 4 - n < 5:
            n -= 8
        d += bytes([0, 0xC0, (n - 1) & 255, 0xC0 + (n - 1 >> 8)]) + bytes(n)
    with open(p(name + '.xex'), 'wb') as f:
        f.write(d)
    subprocess.run([sys.executable, os.path.join(sim, 'mksd.py'), p(name + '.img'), 'fat16', '--size-mb', '17',
                    'ATARI800/ATARIXL.ROM=%s/ATARIXL.ROM' % roms, 'ATARI800/DISK.ATR=' + p('disk.atr'), 'ATARI800/PROG.XEX=' + p(name + '.xex')], check=True)


def run(name):
    card(name, os.path.join(a.dir, name + '.xex'))
    r = subprocess.run([exe, '--quiet', '--sd', p(name + '.img'), '--load', p('boot.sav'), '--ms', '9000', '--until',
                        'Pass|FAIL|ERROR|Skipped', '--after', '40', '--text', '--ppm', p(name + '_')], cwd=sim, capture_output=True, text=True)
    os.remove(p(name + '.img'))
    os.remove(p(name + '.xex'))
    with open(p(name + '.txt'), 'w') as f:
        f.write(r.stdout + r.stderr)
    lines = [x.strip() for x in r.stdout.split('\n') if x.strip()]
    ok = ''.join(lines).endswith('Pass')        # (the word can go on in the next line)
    print('%-26s %s' % (name, 'pass' if ok else 'FAIL  ' + ' / '.join(lines)[:200]), flush=True)
    return ok


tests = a.tests or sorted(f[:-4] for f in os.listdir(a.dir) if f.endswith('.xex') and not f.startswith('mod_') and '65c816' not in f)
with open(p('disk.atr'), 'wb') as f:             # some tests talk to a drive
    f.write(bytes([0x96, 2, 0x80, 0x16, 0x80]) + bytes(11 + 720 * 128))
card('boot', os.path.join(a.dir, tests[0] + '.xex'))
subprocess.run([exe, '--quiet', '--sd', p('boot.img'), '--keys', '250:%s{DOWN}{ENTER}{DOWN}r' % ('v' if a.pal else ''), '--ms', '1700',
                '--save', p('boot.sav')], cwd=sim, check=True, stderr=subprocess.DEVNULL)
with ThreadPoolExecutor(a.j) as ex:
    r = list(ex.map(run, tests))
print('%d of %d passed' % (sum(r), len(r)))
