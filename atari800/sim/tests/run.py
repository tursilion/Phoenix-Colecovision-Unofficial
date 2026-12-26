#!/usr/bin/env python3
"""The Phoenix Atari 800XL core's regression tests: run.py [-j n] [name ...]

Most begin at power-on and choose what they need in the menu; those that type go on
from a saved state at BASIC's prompt.  See acid.py for the Acid800 suite."""
import argparse
import array
import cmath
import math
import os
import shutil
import subprocess
import sys
import wave
from concurrent.futures import ThreadPoolExecutor

here = os.path.dirname(os.path.abspath(__file__))
sim = os.path.dirname(here)
out = os.path.join(sim, 'out', 'tests')
roms = os.environ.get('A8_ROMS', '/mnt/d/emu/atari8')
ROMS = ['ATARI800/%s.ROM=%s/%s.ROM' % (n, roms, n) for n in ('ATARIXL', 'ATARIBAS', 'ATARIOSB')]
ALTIRRA = os.path.join(here, '..', '..', 'ext', 'Atari800_MiSTer', 'altirra')
ROM52 = os.environ.get('A8_ROM52', os.path.join(ALTIRRA, 'altirraos-5200.rom'))
path = lambda n: os.path.join(out, n)


def card(name, files, *opts, roms=ROMS):
    """files: names in the out dir, or name=path"""
    subprocess.run([sys.executable, os.path.join(sim, 'mksd.py'), path(name + '.img'), *(opts or ('fat16', '--size-mb', '17')), *roms,
                    *('ATARI800/%s' % f if '=' in f else 'ATARI800/%s=%s' % (f, path(f)) for f in files)], check=True)


def run(name, *args, img=None, env=None):
    p = subprocess.run([os.path.join(sim, 'obj_dir', 'Vatari_phoenix'), '--quiet', '--text', '--ppm', path(name + '_'),
                        '--sd', path((img or name) + '.img'), *map(str, args)],
                       cwd=sim, capture_output=True, text=True, errors='replace', env={**os.environ, **(env or {})})
    with open(path(name + '.log'), 'w') as f:
        f.write(p.stderr + p.stdout)
    return p.returncode == 0, p.stdout


def picture(name):
    """(width, height, function (x, y) -> (r, g, b))"""
    with open(path(name + '_last.ppm'), 'rb') as f:
        _, w, h, _ = f.readline().split()
        d = f.read()
    w, h = int(w), int(h)
    return w, h, lambda x, y: tuple(d[(y * w + x) * 3:][:3])


def prog(name, files, keys, until='PASS', ms=6000, opts=(), at=340, **k):
    def t():
        card(name, files, *opts)
        r = run(name, '--keys', '%d:%s' % (at, keys), '--ms', ms, '--until', until, **k)
        os.remove(path(name + '.img'))
        return r[0]
    return t


def state(m, *args, name, **k):
    return run(name, '--load', path(m + '.sav'), *args, img='main', **k)


def disk_in(img, ref):
    """The disk image ref in a card image, which has it in one piece"""
    with open(path(ref), 'rb') as f:
        r = f.read()
    with open(img, 'rb') as f:
        d = f.read()
    at = d.find(r[:4096])
    return d[at:at + len(r)], r


def sio(name, keys, env=None, ms=16000, frag=False):
    def t():
        card(name, ['SIO.ATR'])
        shuffle = [sys.executable, os.path.join(here, 'shuffle.py')]
        if frag:
            subprocess.run([*shuffle, path(name + '.img'), 'SIO.ATR'], check=True, stdout=subprocess.DEVNULL)
        ok, scr = run(name, '--keys', '340:' + keys, '--ms', ms, '--until', 'PASS|BAD', '--sd-out', path(name + '.sdo'), env=env)
        d, ref = disk_in(path(name + '.sdo'), 'SIO.ATR')
        if frag:
            subprocess.run([*shuffle, '-x', path(name + '.sdo'), 'SIO.ATR', path(name + '.atr')], check=True)
            with open(path(name + '.atr'), 'rb') as f:
                d = f.read()
        os.remove(path(name + '.sdo'))
        sec = lambda x, n: x[16 + (n - 1) * 128:][:128]
        want = {401: bytes((0xA0 + i) & 255 for i in range(128)), 720: bytes((0x33 + i) & 255 for i in range(128))}
        same = all(sec(d, n) == want.get(n, sec(ref, n)) for n in range(1, 721)) and d[:16] == ref[:16]
        print('  ' + name, [x.strip() for x in scr.split('\n') if 'SIO' in x], 'on the card: %s' % ('right' if same else 'WRONG'))
        return ok and 'PASS' in scr and same
    return t


def basic():
    ok, s = state('basic', '--keys', '10:?6*7:?"<>A-+="|', '--ms', 1500, '--until', '\n  42', '--after', 80, name='basic')
    return ok and '<>A-+=' in s


def keys_atari():
    # the Atari's places: the keys right of 0 are < >, [ is -, ] is =
    ok, s = state('basic', '--keys', "10:{F12};;200:k{ESC};;400:?~x22 -=[]{BS}~x22|".replace('~x22', "{x12 1E 00 F0 1E F0 12 00}"), '--ms', 2000, '--until', '\n  <>-=', '--after', 10, name='keys_atari')
    return '<>-' in s


def stick():
    # joystick 1 left with its button, joystick 2 up; START
    ok, s = state('basic', '--keys', '10:?stick(0);stick(1);strig(0);strig(1);peek(53279)|', '--joy', '10:2054', '--ms', 4500,
                  '--until', '1114016', name='stick')
    print('  stick:', [x.strip() for x in s.split('\n')][-24:][:8])
    return '1114016' in s


def swap():
    ok, s = state('basic', '--keys', '10:{x7E 00 F0 7E}?stick(0);stick(1)|', '--joy', '10:0004', '--ms', 1600, '--until', '\n  1511', '--after', 20, name='swap')
    return ok


def menu():
    """The menu stays until it is left; then the Atari goes on where it was"""
    card('menu', ['SIO.ATR', 'PROG.XEX', 'C8K.ROM'])
    ok, s = run('menu', '--load', path('basic.sav'), '--keys', '10:x=12|;;200:{F12};;260:{DOWN};;330:|;;400:{DOWN};;430:2;;480:e', '--ms', 600, img='menu')
    a = 'E Drive 1   (empty)' in s and 'C8K.ROM' in s and 'Enter open, insert' in s and 'Atari RESET' in s
    ok, s = run('menu', '--load', path('basic.sav'), '--keys', '10:x=12|;;200:{F12};;260:{DOWN}|{F12};;420:?x|', '--ms', 1500, '--until', '\n  12', '--after', 60, img='menu')
    os.remove(path('menu.img'))
    return a and ok


def reset():
    """W in the menu is the Atari's RESET key: BASIC's program stays"""
    ok, s = state('basic', '--keys', '10:10 ?78|;;700:{F12};;900:w;;1800:list|', '--ms', 3200, '--until', '10 ? 78|10 PRINT 78', name='reset')
    return ok


def cold():
    """G in the menu is a power-on, and the OS starts again (it hung after a false NMI)"""
    ok, s = state('basic', '--keys', '10:10 ?78|;;600:{F12};;800:g', '--ms', 3400, '--until', 'nothing', name='cold')
    return s.count('READY') == 1 and '78' not in s


def no_nmi():
    """No NMI at the second start: the OS's first instructions run, vector $FFFA isn't read"""
    ok, s = state('basic', '--keys', '10:{F12};;200:g', '--ms', 900, '--bus', 3000, '--bus-from', 250, name='no_nmi')
    bus = [x.split()[0] for x in s.split('\n') if len(x.split()) == 3]
    return 'FFFC' in bus and 'FFFA' not in bus[bus.index('FFFC'):]


def button():
    """The board's reset button: the menu, and the Atari starts from there"""
    ok, s = state('basic', '--keys', '10:10 ?78|;;900:{ESC}', '--reset', 600, '--ms', 3600, '--until', 'nothing', name='button')
    return s.count('READY') == 1 and '78' not in s


def spectrum(a, f, rate=48000.0):
    """Amplitude at f Hz, with a Hann window"""
    n = len(a)
    s = sum(x * (0.5 - 0.5 * math.cos(2 * math.pi * i / n)) * cmath.exp(-2j * math.pi * f * i / rate) for i, x in enumerate(a))
    return abs(s) * 4 / n


def sound():
    ok, s = state('basic', '--keys', '10:sound 0,121,10,8|', '--ms', 1300, '--wav', path('sound.wav'), name='sound')
    with wave.open(path('sound.wav')) as w:
        a = array.array('h', w.readframes(w.getnframes()))[-9600:]
    f = 1789772.5 * 1.0003 / 28 / 2 / 122       # 261.96Hz
    h = {k: spectrum(a, f * k) for k in (1, 2, 3, 5)}
    off = max(spectrum(a, f + d) for d in (-12, 12))
    print('  sound: %.1fHz' % f, {k: round(v) for k, v in h.items()}, 'beside it %d' % off, 'mean %.0f' % (sum(a) / len(a)))
    return h[1] > 800 and off < h[1] / 10 and abs(h[3] / h[1] * 3 - 1) < 0.15 and h[2] < h[1] / 20 and abs(sum(a) / len(a)) < 300


def pal():
    card('pal', [])
    ok, s = run('pal', '--keys', '340:v{ESC}', '--ms', 3500, '--until', 'READY', '--after', 100)
    w, h, at = picture('pal')
    with open(path('pal.log')) as f:
        clocks = 'frame 1080000 clocks' in f.read()
    print('  pal:', w, h, at(60, 200), at(60, 20), at(4, 200))
    return ok and h == 576 and clocks and at(60, 200)[2] > 100 and at(60, 20) == (0, 0, 0) and at(4, 200) == (0, 0, 0)


def ntsc_picture():
    state('basic', '--ms', 60, name='shot')
    w, h, at = picture('shot')
    left = next(x for x in range(w) if at(x, 200) != (0, 0, 0))
    right = next(x for x in range(w - 1, 0, -1) if at(x, 200) != (0, 0, 0))
    top = next(y for y in range(h) if at(300, y) != (0, 0, 0))
    bottom = next(y for y in range(h - 1, 0, -1) if at(300, y) != (0, 0, 0))
    print('  picture:', left, right, top, bottom, at(300, 200))
    return (left, right, top, bottom) == (40, 679, 48, 431)


def led():
    """Steady when nothing goes on"""
    state('basic', '--ms', 300, name='led')
    with open(path('led.log')) as f:
        return 'activity LED: 0 changes' in f.read()


def nocard():
    ok, s = run('nocard', '--ms', 60, '--no-card', img='main')
    return 'Insert an SD card' in s


def noroms():
    card('noroms', [], roms=[])
    ok, s = run('noroms', '--ms', 300, '--until', 'needs the file ATARIXL.ROM')
    return ok


def c52(name, file, keys='{DOWN}r', until='C52 PASS', ms=3500, roms=ROMS + ['ATARI800/ATARI52.ROM=' + ROM52], **k):
    """A 5200's cartridge"""
    def t():
        card(name, [file], roms=roms)
        r = run(name, '--keys', '340:' + keys, '--ms', ms, '--until', until, **k)
        os.remove(path(name + '.img'))
        return r[0]
    return t


def pads52():
    """The 5200's sticks, triggers, keypads: at rest, then all pushed"""
    card('f_pads', ['F32.A52'], roms=ROMS + ['ATARI800/ATARI52.ROM=' + ROM52])
    show = lambda s: [' '.join(x.split()) for x in s.split('\n') if x.strip()][-4:]
    ok, a = run('f_pads', '--keys', '340:' + D + 'r', '--ms', 3000)
    # 1: up, left, both buttons, keypad 5; 2: down, right, keypad 9
    ok2, b = run('f_pads2', '--keys', '340:' + D + 'r', '--joy', '2300:%X' % (0b110101 | 0b001010 << 6 | (~9 & 15) << 16 | (~13 & 15) << 20), '--ms', 3000, img='f_pads')
    # the keyboard's 7
    ok3, c = run('f_pads3', '--keys', '340:' + D + 'r;;2600:{x3D}', '--ms', 3000, img='f_pads')
    os.remove(path('f_pads.img'))
    print('  pads:', show(a), show(b), show(c))
    return ('70 70 70 70 01 01' in ' '.join(show(a)) and '99 08' in ' '.join(show(a)) and '0F 0F D2 D2 00 01' in ' '.join(show(b))
            and '0A 00' in show(b)[-2] and '05 08' in show(b)[-1] and '07 08' in ' '.join(show(c)))


# The ColecoVision keypads' codes, pins 4..1
CV = dict(zip('0123456789*# ', (12, 7, 11, 6, 8, 9, 14, 3, 1, 13, 5, 10, 15)))


def alt52(name, steps, want, keys='', ms=3000):
    """The ColecoVision keypads' alt mode.  steps: (ms, both controllers' keys); want: the codes of the 5200's keys"""
    def t():
        card(name, ['F32.A52'], roms=ROMS + ['ATARI800/ATARI52.ROM=' + ROM52])
        joy = ';;'.join('%d:%X' % (at, (~CV[k[0]] & 15) << 16 | (~CV[k[1]] & 15) << 20) for at, k in steps)
        ok, s = run(name, '--keys', '340:' + D + 'r' + keys, '--joy', joy, '--ms', ms)
        os.remove(path(name + '.img'))
        got = [x.split()[:1] for x in s.split('\n') if x.strip()][-2:]
        print('  ' + name, got, 'for', want)
        return got == [[w] for w in want]
    return t


def altirra():
    d = os.path.join(here, '..', '..', 'ext', 'Atari800_MiSTer', 'altirra')
    card('altirra', ['SIO.ATR'], roms=['ATARI800/ALTIRRXL.ROM=%s/altirraos-xl.rom' % d, 'ATARI800/ALTIRBAS.ROM=%s/atbasic.rom' % d])
    ok, s = run('altirra', '--keys', '340:{ESC}', '--ms', 4000, '--until', 'Ready|READY')
    ok2, s = run('altirra2', '--keys', '340:{DOWN}r', '--ms', 6000, '--until', 'PASS|BAD', img='altirra')
    return ok and ok2 and 'PASS' in s


def dos_short():
    """An image that is shorter than its header says"""
    with open('%s/Dos 2.5.atr' % roms, 'rb') as f:
        d = f.read()
    with open(path('SHORT.ATR'), 'wb') as f:
        f.write(d[:16 + 361 * 128 + 50])
    return prog('dos_short', ['SHORT.ATR'], D + 'r', until='DISK OPERATING', ms=9000)()


DOS = 'DOS25.ATR=%s/Dos 2.5.atr' % roms
D = '{DOWN}'
tests = {
    'basic': basic, 'keys_atari': keys_atari, 'stick': stick, 'swap': swap, 'menu': menu, 'reset': reset, 'cold': cold, 'no_nmi': no_nmi, 'button': button, 'sound': sound,
    'f_32k': c52('f_32k', 'F32.A52'), 'f_1chip': c52('f_1chip', 'F16.CAR'), 'f_2chips': c52('f_2chips', 'F16T.CAR'),
    'f_1chip_raw': c52('f_1chip_raw', 'F16.A52'), 'f_2chips_raw': c52('f_2chips_raw', 'F16T.A52'), 'f_8k': c52('f_8k', 'F8.CAR'), 'f_4k': c52('f_4k', 'F4.A52'),
    'f_bbsb': c52('f_bbsb', 'FBB.CAR'), 'f_super64': c52('f_super64', 'FSC64.CAR'), 'f_super256': c52('f_super256', 'FSC256.A52', ms=4500), 'f_pads': pads52,
    'f_alt1': alt52('f_alt1', ((2100, '* '), (2200, '  '), (2300, '10')), ('0C', '02')),
    'f_alt2': alt52('f_alt2', ((2000, '* '), (2100, ' *'), (2200, '  '), (2300, '23')), ('08', '04')),
    'f_alt0': alt52('f_alt0', ((2100, ' *'), (2200, '  '), (2300, '#0')), ('01', '03')),
    'f_alt4': alt52('f_alt4', ((2100, '**'), (2200, '  '), (2300, '4#')), ('0B', '01')),
    'f_alt_twice': alt52('f_alt_twice', ((2000, '**'), (2100, '  '), (2200, '* '), (2300, '  '), (2400, '11')), ('0F', '0C')),
    'f_alt_held': alt52('f_alt_held', ((2000, '**'), (2600, ' *'), (2700, '1*')), ('0C', '99'), ms=3100),
    'f_alt_menu': alt52('f_alt_menu', ((2300, '* '), (2400, '  '), (2700, '19')), ('0F', '05'), keys=';;2100:{F12};;2550:{ESC}', ms=3200),
    'f_alt_restart': alt52('f_alt_restart', ((2100, '**'), (2200, '  '), (4300, '13')), ('0F', '0D'), keys=';;2300:{F12};;2500:g', ms=4900),
    'picture': ntsc_picture, 'led': led, 'pal': pal, 'nocard': nocard, 'noroms': noroms, 'altirra': altirra,
    'sio_fast': sio('sio_fast', D + 'r'),
    'sio_bus': sio('sio_bus', 'f' + D + 'r'),
    'sio_pal': sio('sio_pal', 'vf' + D + 'r'),
    'sio_slowcard': sio('sio_slowcard', D + 'r', env={'SDSLOW': '250,120,6'}),
    'dos': prog('dos', [DOS], D + 'r', until='DISK OPERATING', ms=9000),
    'sio_frag': sio('sio_frag', D + 'r', frag=True),
    'dos_short': dos_short,
    'prog': prog('prog', ['PROG.XEX'], D + 'r', until='XEX IPBS PASS'),
    'prog_bus': prog('prog_bus', ['PROG.XEX'], 'f' + D + 'r', until='XEX IPBS PASS'),
    'prog_fat32': prog('prog_fat32', ['PROG.XEX'], D + 'r', until='XEX IPBS PASS', opts=('fat32', '--mbr'), at=400),
    'osb': prog('osb', [], 'mm{ESC}', until='READY', ms=5000),
    'osb_reset': prog('osb_reset', [], 'mm{ESC};;3600:10 ?78|;;4300:{F12};;4500:w;;5500:list|', until='10 ? 78|10 PRINT 78', ms=7500),
    'osb_sio': prog('osb_sio', ['SIO.ATR'], 'mm' + D + 'r', until='PASS', ms=9000),
    'xe': prog('xe', ['PROG.XEX'], 'm' + D + 'r', until='XEX IPBS PASS'),
}
tests.update({'cart_' + f.split('.')[0].lower(): prog(f.split('.')[0].lower(), [f], D + 'r', until='CART PASS')
              for f in (sorted(os.listdir(out)) if os.path.isdir(out) else []) if f[0] == 'C' and f.endswith(('.CAR', '.ROM'))})

if __name__ == '__main__':
    ap = argparse.ArgumentParser()
    ap.add_argument('-j', type=int, default=12)
    ap.add_argument('-l', action='store_true', help='list them')
    ap.add_argument('names', nargs='*')
    a = ap.parse_args()
    if a.l:
        print(' '.join(tests))
        sys.exit()
    if not a.names:
        print('making the state at BASIC\'s prompt', flush=True)
        card('main', [])
        ok, s = run('main', '--keys', '340:{ESC}', '--ms', 3500, '--until', 'READY', '--after', 60, '--save', path('basic.sav'))
        assert ok, s
    names = a.names or list(tests)
    with ThreadPoolExecutor(a.j) as ex:
        def one(n):
            try:
                r = tests[n]()
            except Exception as e:
                r = False
                print(' ', n, repr(e))
            print('%-14s %s' % (n, 'ok' if r else 'FAILED'), flush=True)
            return r
        res = list(ex.map(one, names))
    print('%d of %d ok' % (sum(res), len(res)))
    sys.exit(not all(res))
