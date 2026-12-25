#!/usr/bin/env python3
"""The Phoenix C64 core's regression tests: run.py [-j n] [name ...]

First two states are made, NTSC and PAL, at the BASIC prompt with the test disk
in the drive; most tests go on from there.  About four minutes in all."""
import argparse
import array
import cmath
import math
import os
import re
import subprocess
import sys
import time
import wave
from concurrent.futures import ThreadPoolExecutor

here = os.path.dirname(os.path.abspath(__file__))
sim = os.path.dirname(here)
out = os.path.join(sim, 'out', 'tests')
roms = os.environ.get('C64_ROMS', '/mnt/d/emu/c64')
ROMS = ['C64/BASIC.ROM=%s/c64/basic' % roms, 'C64/KERNAL.ROM=%s/c64/kernal' % roms,
        'C64/CHARGEN.ROM=%s/c64/chargen' % roms, 'C64/DOS1541.ROM=%s/drives/dos1541' % roms]


def path(n):
    return os.path.join(out, n)


def card(name, files, *opts):
    subprocess.run([sys.executable, os.path.join(sim, 'mksd.py'), path(name), *opts, *ROMS,
                    *('C64/%s=%s' % (f, path(f)) for f in files)], check=True)


def run(name, *args, env=None):
    p = subprocess.run([os.path.join(sim, 'obj_dir', 'Vc64_phoenix'), '--quiet', '--text', '--ppm', path(name), *map(str, args)],
                       cwd=sim, capture_output=True, text=True, env={**os.environ, **(env or {})})
    with open(path(name + '.log'), 'w') as f:
        f.write(p.stderr + p.stdout)
    return p.returncode == 0, p.stdout


def state(m, *args, name, **k):
    return run(name, '--sd', path('main.img'), '--load', path(m + '.sav'), *args, **k)


def cart(n):
    def t():
        card(n + '.img', [n + '.CRT'], 'fat16')
        r = run(n, '--sd', path(n + '.img'), '--keys', '340:{DOWN}r', '--ms', 3000, '--until', 'PASS')
        os.remove(path(n + '.img'))
        return r[0]
    return t


def d64_of(img):
    """A.D64 out of a card image (it is in one piece)"""
    with open(path('A.D64'), 'rb') as f:
        ref = f.read()
    with open(path('main.img'), 'rb') as f:
        at = f.read().find(ref)
    with open(path(img), 'rb') as f:
        f.seek(at)
        return f.read(len(ref)), ref


def first(t):
    return sum(21 if x < 18 else 19 if x < 25 else 18 if x < 31 else 17 for x in range(1, t))


def save(env, name):
    def t():
        img = name + '.sdo'
        # (the DOS stops the motor 255 ticks after its last work; the poke makes that 2)
        ok, scr = state('ntsc', '--keys', '10:10 a=1234|save"new",8|', '--ms', 6300 if env else 5000, '--poke', '4550:1C048=02',
                        '--sd-out', path(img), name=name, env=env)
        ok = ok and 'SAVING NEW\nREADY.' in scr
        d, ref = d64_of(img)
        os.remove(path(img))
        e = d[(first(18) + 1) * 256 + 64:][:32]
        if e[2] != 0x82 or not e[5:].startswith(b'NEW\xA0'):
            return False
        s = d[(first(e[3]) + e[4]) * 256:][:256]
        # nothing else may change but the BAM
        same = sum(d[i:i + 256] != ref[i:i + 256] for i in range(0, len(d), 256))
        return ok and s[:2] == b'\0\x10' and b'A\xB21234' in s and same == 3
    return t


def fmt():
    """Formatting, the first tracks: their headers' ID and sectors must be right for the drive to go on.
    (The pokes: half the bytes of a track, which it takes seconds to find out.)"""
    state('ntsc', '--keys', '10:open1,8,15,"n:new,zz"|', '--ms', 7800, '--poke', '2600:1C621=04;;2600:1C622=0F',
          '--ram-out', path('format.ram'), name='format')
    with open(path('format.ram'), 'rb') as f:
        d = f.read()[0x20000:]
    # the 1541 fills a sector with 01, but for its first byte
    n = 0
    while d[n * 256 + 1:n * 256 + 256] == b'\x01' * 255:
        n += 1
    print('  (formatted so far: %d sectors)' % n)
    return n >= 21


def spectrum(a, f, rate=48000.0):
    """Amplitude at f Hz, with a Hann window"""
    n = len(a)
    s = sum(x * (0.5 - 0.5 * math.cos(2 * math.pi * i / n)) * cmath.exp(-2j * math.pi * f * i / rate) for i, x in enumerate(a))
    return abs(s) * 4 / n


def sound():
    ok, _ = state('ntsc', '--inject', path('SOUND.PRG'), '--ms', 1200, '--until', 'PASS', '--wav', path('sound.wav'), name='sound')
    with wave.open(path('sound.wav')) as w:
        a = array.array('h', w.readframes(w.getnframes()))
    begin = next(i for i, x in enumerate(a) if abs(x) > 200)
    seg = lambda n: a[begin + n * 4805 + 1500:begin + n * 4805 + 4500]      # (6 frames; its middle)
    harm = [[spectrum(seg(n), 440 * h) for h in (1, 2, 3, 4, 5, 6, 7)] for n in range(7)]
    for n, h in zip(('saw', 'triangle', 'pulse', 'noise', 'low pass', 'band pass', 'high pass'), harm):
        print('  %-10s' % n, ' '.join('%6.0f' % x for x in h))
    saw, tri, pul, noi, low, band, high = harm
    near = lambda x, y, tol=0.12: abs(x / y - 1) < tol
    checks = [saw[0] > 500,
              near(saw[1], saw[0] / 2), near(saw[2], saw[0] / 3), near(saw[4], saw[0] / 5),
              tri[1] < tri[0] / 50, near(tri[2], tri[0] / 9, 0.2),
              pul[1] < pul[0] / 50, near(pul[2], pul[0] / 3),
              # the pitch: the next bins are lower
              all(spectrum(seg(0), 440 + d) < saw[0] for d in (-8, 8)),
              low[4] / low[0] < 0.6 * saw[4] / saw[0], high[0] / high[4] < 0.6 * saw[0] / saw[4],
              band[0] < saw[0] and band[6] < saw[6] * 1.5]
    at = begin + 7 * 4805 + 800
    d = a[at:at + 3000]
    digi = [spectrum(d, f) for f in (900, 1000, 1100)]
    print('  samples    ', ' '.join('%6.0f' % x for x in digi))
    checks.append(digi[1] > 500 and digi[1] > 5 * max(digi[0], digi[2]))
    print('  peak', max(map(abs, a)), checks)
    return ok and all(checks)


def ram_of(name, at, n):
    with open(path(name + '.ram'), 'rb') as f:
        f.seek(at)
        return f.read(n)


def keys():
    """Every symbol by a PC's keys, in BASIC's quotes; Shift released before the key, and keys that overlap;
    then some with the C64's layout"""
    typed = '"!@#$%^&*()-=+[];:\',.<>/?`~_{LBRACE}{RBRACE}{BAR}\\Aa'
    want = bytes([0x22, 0x21, 0x00, 0x23, 0x24, 0x25, 0x1E, 0x26, 0x2A, 0x28, 0x29, 0x2D, 0x3D, 0x2B, 0x1B, 0x1D, 0x3B, 0x3A,
                  0x27, 0x2C, 0x2E, 0x3C, 0x3E, 0x2F, 0x3F, 0x1F, 0x5E, 0x5D, 0x7A, 0x40, 0x69, 0x1C, 0x41, 0x01])
    typed += '{x12 1E 00 F0 12 00 F0 1E 00}b'                       # @ b
    typed += '{x12 3E 00 1C 00 F0 3E 00 F0 1C F0 12 00}c'           # * Shift-A c
    typed += '{x11 54 00 F0 54 F0 11 00}d'                          # Commodore-@ d
    want += bytes([0x00, 0x02, 0x2A, 0x41, 0x03, 0x64, 0x04])
    ok, _ = state('ntsc', '--keys', '10:' + typed, '--ms', 4500, '--ram-out', path('keys.ram'), name='keys')
    s = ram_of('keys', 0x400, 1000)
    at = s.find(b'\x22')
    got = s[at:at + len(want)]
    if got != want:
        print('  keys: got ', got.hex(' '), '\n  keys: want', want.hex(' '))
    # the C64's: Shift-2, and the keys right of P, L
    state('ntsc', '--keys', "10:{F12};;350:k{ESC};;800:{x12 1E 00 F0 1E F0 12 00}[];'-=", '--ms', 1800,
          '--ram-out', path('keys.ram'), name='keys2')
    s = ram_of('keys', 0x400, 1000)
    two = bytes([0x22, 0x00, 0x2A, 0x3A, 0x3B, 0x2B, 0x2D])
    if two not in s:
        print('  keys: not found, the C64 layout', s[s.find(b'\x22'):][:8].hex(' '))
    return got == want and two in s


def menu():
    """Enter only inserts; T takes a program out again; Esc starts what is in"""
    a = run('menu', '--sd', path('main.img'), '--keys', '340:{DOWN}{DOWN}{ENTER};;900:t;;1100:{ENTER};;1500:{ESC}', '--ms', 6000,
            '--until', 'PASS')[0]
    b, scr = run('menu2', '--sd', path('main.img'), '--keys', '340:{DOWN}{DOWN}{ENTER};;900:t;;1100:{ESC}', '--ms', 5500, '--until', 'PASS')
    return a and not b and 'READY.' in scr


def loud():
    ok, _ = state('ntsc', '--inject', path('LOUD.PRG'), '--ms', 1200, '--until', 'PASS', '--wav', path('loud.wav'), name='loud')
    with wave.open(path('loud.wav')) as w:
        a = array.array('h', w.readframes(w.getnframes()))
    begin = next(i for i, x in enumerate(a) if abs(x) > 200)
    parts = [a[begin + 1500:begin + 7500], a[begin + 9500:begin + 15500]]
    step = [max(abs(x - y) for x, y in zip(p, p[1:])) for p in parts]
    peak = [max(map(abs, p)) for p in parts]
    print('  loud: peak', peak, 'largest step', step)
    # (a triangle of 220Hz goes through 4 x peak in 218 samples)
    return ok and all(p > 8000 and s < p * 4 / 218 * 1.5 for s, p in zip(step, peak))


TESTS = {
    'loud': loud,
    'keys': keys,
    'menu': menu,
    'sound': sound,
    'chips-ntsc': lambda: state('ntsc', '--inject', path('CHIPS.PRG'), '--ms', 1500, '--until', 'PASS', name='chips-ntsc')[0],
    'chips-pal': lambda: state('pal', '--inject', path('CHIPS.PRG'), '--ms', 1500, '--until', 'PASS', name='chips-pal')[0],
    'reu': lambda: state('ntsc', '--keys', '10:{F12};;350:u{ESC}', '--inject', path('REU.PRG'), '--ms', 1500, '--until', 'PASS', name='reu')[0],
    'input': lambda: state('ntsc', '--keys', '1080:{F12};;1450:{ESC};;1600:x', '--inject', path('INPUT.PRG'),
                           '--joy', '750:1;;850:500;;890:0;;950:20;;1020:0', '--ms', 2000, '--until', 'PASS', name='input')[0],
    'dir': lambda: state('ntsc', '--keys', '10:load"$",8|;;2400:list|', '--ms', 4500, '--until', '584 BLOCKS FREE', name='dir')[0],
    'load-pal': lambda: state('pal', '--keys', '10:load"*",8,1|;;2800:run|', '--ms', 4500, '--until', 'PASS', name='load-pal')[0],
    'save': save({}, 'save'),
    'save-slow': save({'SDSLOW': '250,60,3'}, 'save-slow'),
    'format': fmt,
}
for n in ('CART8K', 'CART16K', 'EPYX', 'OCEAN128', 'OCEAN256', 'MAGIC64', 'MAGIC128', 'GS128', 'DINAMIC', 'FUNPLAY'):
    TESTS[n.lower()] = cart(n)


def main():
    ap = argparse.ArgumentParser()
    ap.add_argument('-j', type=int, default=8)
    ap.add_argument('--keep', action='store_true', help="use the last run's states")
    ap.add_argument('names', nargs='*')
    a = ap.parse_args()
    names = [n for n in TESTS if not a.names or any(re.search(x, n) for x in a.names)]
    os.makedirs(out, exist_ok=True)
    subprocess.run([sys.executable, os.path.join(here, 'gen.py')], check=True)
    failed = []

    def one(n, f):
        t = time.time()
        try:
            ok = f()
        except Exception as e:
            print('  %s: %r' % (n, e))
            ok = False
        print('%-12s %s  (%.0fs)' % (n, 'ok' if ok else 'FAILED', time.time() - t), flush=True)
        if not ok:
            failed.append(n)

    with ThreadPoolExecutor(a.j) as ex:
        waits = []
        if not a.keep:
            card('main.img', ['A.D64', 'B.T64', 'CHIPS.PRG'], 'fat32')
            boot = lambda m, v: run(m, '--sd', path('main.img'), '--keys', '340:%s{DOWN}{ENTER};;800:{ESC}' % v, '--ms', 4200,
                                    '--until', 'READY.', '--after', 60, '--save', path(m + '.sav'))[0]
            waits = [ex.submit(one, 'boot-ntsc', lambda: boot('ntsc', '')), ex.submit(one, 'boot-pal', lambda: boot('pal', 'v'))]
        early = [ex.submit(one, n, TESTS[n]) for n in names if os.path.exists(path(n.upper() + '.CRT'))]
        for w in waits:
            w.result()
        if any(n.startswith('boot') for n in failed):
            sys.exit('no state to go on from')
        for w in [ex.submit(one, n, TESTS[n]) for n in names if not os.path.exists(path(n.upper() + '.CRT'))] + early:
            w.result()
    print('all passed' if not failed else 'FAILED: ' + ' '.join(failed))
    sys.exit(bool(failed))


main()
