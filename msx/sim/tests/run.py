#!/usr/bin/env python3
"""The functional tests, with the quick simulator (make FAST=1).

    run.py [-j jobs] [test ...]        (make test runs all)

Each test boots the core with a card made here, types, and checks the
screen, the MSX's RAM or the card.  Tests that need the MSX's own ROMs
(MSX_ROMS=folder with MSX.ROM and DISK.ROM) are skipped without them.
"""
import concurrent.futures
import math
import os
import subprocess
import sys
import tempfile
import wave
import struct

HERE = os.path.dirname(os.path.abspath(__file__))
SIM = os.path.dirname(HERE)
OUT = os.path.join(SIM, 'out')
ROMS = os.environ.get('MSX_ROMS', '')
CBIOS = os.environ.get('CBIOS', '')
KINDS = ['plain32', 'ascii8', 'ascii16', 'konami', 'konamiscc', 'plain48', 'plain16']
CARTTEST_KEYS = ('banks', 'ROM write', 'RAM', 'PSG', 'VRAM', 'PPI', 'speed', 'SCC memory',
                 'key A', 'space', 'joystick')


def run(*cmd, **kw):
    subprocess.run([str(c) for c in cmd], check=True, **kw)


def path(name):
    return os.path.join(OUT, name)


def card(name, fat, *files, opts=()):
    run(sys.executable, os.path.join(SIM, 'mksd.py'), path(name), fat, *opts, *files)


def files():
    """The test files and the cards."""
    os.makedirs(OUT, exist_ok=True)
    for i in range(7):
        run(sys.executable, os.path.join(HERE, 'mkcart.py'), i, path('T%d.ROM' % i))
    run(sys.executable, os.path.join(HERE, 'mktape.py'), path('T.CAS'))
    run('pasmo', os.path.join(HERE, 'dos.asm'), path('MSXDOS.SYS'))
    open(path('BLANK.DSK'), 'wb').write(bytes(737280))
    open(path('BLANK1.DSK'), 'wb').write(bytes(368640))
    # a disk as the core's FORMAT leaves it
    boot = open(os.path.join(SIM, '../loader/bootsect.bin'), 'rb').read()
    dsk = bytearray(737280)
    dsk[:len(boot)] = boot
    dsk[510:512] = b'\x55\xAA'
    dsk[512:515] = dsk[2048:2051] = b'\xF9\xFF\xFF'
    open(path('F.DSK'), 'wb').write(dsk)
    open(path('G.DSK'), 'wb').write(dsk)
    open(path('A.BAS'), 'wb').write(b'10 PRINT"HEL";"LO"\r\n\x1A')
    dsk_py = os.path.join(HERE, 'dsk.py')
    run(sys.executable, dsk_py, 'put', path('F.DSK'), 'A.BAS', path('A.BAS'))
    run(sys.executable, dsk_py, 'put', path('G.DSK'), 'MSXDOS.SYS', path('MSXDOS.SYS'))
    carts = ['MSX/T%d.ROM=%s' % (i, path('T%d.ROM' % i)) for i in range(7)]
    card('cbios.img', 'fat16', 'MSX/CBIOS.ROM=%s/cbios_main_msx1.rom' % CBIOS,
         'MSX/CBLOGO.ROM=%s/cbios_logo_msx1.rom' % CBIOS, *carts)
    if ROMS:
        bios, disk = ROMS + '/MSX.ROM', ROMS + '/DISK.ROM'
        card('disk32.img', 'fat32', 'MSX/MSX.ROM=' + bios, 'MSX/DISK.ROM=' + disk,
             'MSX/A.DSK=' + path('BLANK.DSK'), 'MSX/T.CAS=' + path('T.CAS'), 'MSX/T6.ROM=' + path('T6.ROM'))
        card('disk1.img', 'fat16', 'MSX/MSX.ROM=' + bios, 'MSX/DISK.ROM=' + disk, 'MSX/A.DSK=' + path('BLANK1.DSK'))
        card('disk16.img', 'fat16', 'MSX.ROM=' + bios, 'DISK.ROM=' + disk, 'F.DSK=' + path('F.DSK'),
             'G.DSK=' + path('G.DSK') + ',ro', opts=['--mbr'])


def sim(name, img, ms, *opts, env=None):
    e = dict(os.environ, **(env or {}))
    r = subprocess.run([os.path.join(SIM, 'obj_fast/Vmsx_phoenix'), '--sd', path(img), '--ms', str(ms),
                        '--menu-gap', '10', '--ram', path(name + '.ram'), '--text', *opts],
                       cwd=SIM, env=e, stdout=subprocess.PIPE, stderr=subprocess.PIPE, timeout=500)
    open(path(name + '.txt'), 'wb').write(r.stdout)
    open(path(name + '.log'), 'wb').write(r.stderr)
    return r.returncode, r.stdout.decode()


def want(screen, *texts):
    at, bad = 0, []
    for t in texts:
        p = screen.find(t, at)
        if p < 0:
            bad.append(t)
        else:
            at = p + len(t)
    return 'not on the screen: %r' % bad if bad else ''


def pitch(name, a, b, hz):
    w = wave.open(path(name + '.wav'))
    r, ch, n = w.getframerate(), w.getnchannels(), w.getnframes()
    d = struct.unpack('<%dh' % (n * ch), w.readframes(n))[::ch][int(a * r):int(b * r)][::4]
    mean = sum(d) / max(len(d), 1)

    def level(f):
        k = 2 * math.pi * f * 4 / r
        return abs(sum((x - mean) * complex(math.cos(k * i), math.sin(k * i)) for i, x in enumerate(d)))
    best = max(range(300, 900), key=level)
    return '' if abs(best - hz) <= 3 and max(d) - min(d) > 1000 else 'sound at %dHz, not %d (level %d)' % (best, hz, max(d) - min(d))


def t_cart(i):
    up = '{' * (6 - i)
    rc, _ = sim('cart%d' % i, 'cbios.img', 6000, '--until', 'DONE!', '--keys', '500:&%sR,4400:a,4600: ' % up,
                '--joy', '4800:8,5000:10,5200:0', '--wav', path('cart%d.wav' % i))
    d = open(path('cart%d.ram' % i), 'rb').read()[0xE000:0xE050]
    bad = [n for k, n in enumerate(CARTTEST_KEYS) if d[8 + k] != 1]
    if d[:8] != b'CARTTEST' or rc:
        bad.insert(0, 'did not run to the end')
    if i in (1, 4) and not bad:
        bad = [x for x in [pitch('cart%d' % i, 4.2, 4.4, 440)] if x]
    return ', '.join(bad)


def t_basic():
    s = sim('basic', 'disk32.img', 5000, '--keys', '500:`,2300:print 6',
            '--type', '3600:*7|10 print stick(2);strig(2);strig(4);strig(0)|run|',
            '--joy', '3700:13400')[1]
    return want(s, '28815 Bytes free', 'print 6*7', ' 42', 'run', ' 7 -1 -1 -1')


def t_sound():
    s = sim('sound', 'disk32.img', 4000, '--keys', '500:`', '--wav', path('sound.wav'),
            '--type', '2300:play"v15l1o4a"|')[1]
    return want(s, 'play') or pitch('sound', 3.0, 3.3, 440)


def t_tape():
    rc, s = sim('tape', 'disk32.img', 5500, '--keys', '500:&{|`', '--type', '2500:||~run"cas:"|')
    ram = open(path('tape.ram'), 'rb').read()
    return want(s, 'Found:PROG', 'TAPE', 'BACK') or ('' if ram[0xD800:0xD808] == b'TAPEDONE' else 'no code')


def t_format(name='format', img='disk32.img'):
    """A blank disk (720K, on FAT32; 360K, on FAT16), on a slow card: format, save, load."""
    s = sim(name, img, 7200, '--sd-out', path(name + '_out.img'), '--keys', '500:}}}|`',
            '--type', '2500:||~call format|~a~ ~|10 print"HE";"LLO"|save"a.bas"|new|load"a.bas"|run|',
            env={'SDSLOW': '100,5,4'})[1]
    bad = want(s, 'Format complete', 'load"a.bas"', 'HELLO')
    if not bad:
        dsk = path(name + '_out.dsk')
        run(sys.executable, os.path.join(HERE, 'dsk.py'), 'extract', path(name + '_out.img') + ':MSX/A.DSK', dsk)
        if subprocess.run(['fsck.fat', '-n', dsk], stdout=subprocess.DEVNULL).returncode > 1:
            bad = 'fsck finds errors'
    return bad


def t_drives():
    """Two drives on FAT16, B write protected; start from the core's boot sector."""
    s = sim('drives', 'disk16.img', 7000, '--sd-out', path('drives_out.img'), '--keys', '500:&{|}4|`',
            '--type', '2500:||~run"a.bas"|save"b:c.bas"|~save"d.bas"|~files|')[1]
    return want(s, 'run"a.bas"', 'HELLO', 'write protected', 'files', 'A       .BAS D       .BAS')


def t_dos():
    rc, _ = sim('dos', 'disk16.img', 5000, '--until', 'DOSBOOTS', '--keys', '500:&|`')
    return 'MSXDOS.SYS did not start' if rc else ''


def t_swap():
    """The menu while the MSX runs: back to it, then a cartridge, and its reset."""
    rc, _ = sim('swap', 'disk32.img', 7000, '--until', 'CARTTEST',
                '--keys', '500:`,2500:~,2700:`,2900:~,3100:&|`')
    return 'the cartridge did not start' if rc else ''


TESTS = {'cart_' + k: (lambda i=i: t_cart(i)) for i, k in enumerate(KINDS)}
OWN = {'basic': t_basic, 'sound': t_sound, 'tape': t_tape, 'format': t_format,
       'format360': lambda: t_format('format360', 'disk1.img'), 'drives': t_drives,
       'dos': t_dos, 'swap': t_swap}


def main():
    args = sys.argv[1:]
    jobs = 8
    if args[:1] == ['-j']:
        jobs = int(args[1])
        args = args[2:]
    files()
    tests = dict(TESTS)
    if ROMS:
        tests.update(OWN)
    else:
        print('MSX_ROMS is not set: only the tests with C-BIOS')
    if args:
        tests = {k: tests[k] for k in args}

    def one(k):
        try:
            return k, tests[k]()
        except Exception as e:
            return k, 'stopped: %r' % e
    failed = 0
    with concurrent.futures.ThreadPoolExecutor(jobs) as ex:
        for k, bad in ex.map(one, tests):
            print('%-16s %s' % (k, 'FAILED: ' + bad if bad else 'ok'), flush=True)
            failed += bool(bad)
    print('%d of %d failed' % (failed, len(tests)) if failed else 'all %d ok' % len(tests))
    sys.exit(bool(failed))


main()
