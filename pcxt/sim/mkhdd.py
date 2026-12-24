#!/usr/bin/env python3
"""Make a bootable FreeDOS hard disk image, and SD card images holding it.

    mkhdd.py hdd OUT.IMG [--size-mb N] [--heads H] NAME=file ...
        MBR + one active FAT16 partition with the FreeDOS boot sector,
        KERNEL.SYS and COMMAND.COM (pass them as files), geometry H heads
        (default 255) x 63 sectors.

    mkhdd.py floppy OUT.IMA [--size-kb 1440|720|360] NAME=file ...
        a FAT12 floppy image; bootable FreeDOS if KERNEL.SYS is given.

    mkhdd.py card OUT.IMG fat16|fat32 [--mbr] [--size-mb N] NAME=file ...
        an SD card image (a FAT volume, optionally partitioned) with files.

Needs mkfs.fat and the pyfatfs Python package (tools/python/setup.sh).
"""
import os
import struct
import subprocess
import sys
import tempfile

from pyfatfs.PyFatFS import PyFatFS

HERE = os.path.dirname(os.path.abspath(__file__))


def opt(name, default):
    if name in sys.argv:
        return int(sys.argv[sys.argv.index(name) + 1])
    return default


def files_arg():
    return [a.split('=', 1) for a in sys.argv[3:] if '=' in a]


def fat_volume(path, fat, sectors, hidden=0, heads=255, files=()):
    args = ['mkfs.fat', '-F', fat[3:], '-C', path, str(sectors // 2)]
    if hidden:
        args[1:1] = ['-h', str(hidden), '-g', '%d/63' % heads, '-M', '0xF8']
    subprocess.run(args, check=True, stdout=subprocess.DEVNULL)
    fs = PyFatFS(path)
    for name, src in files:
        if '/' in name:
            fs.makedirs('/' + name.rsplit('/', 1)[0], recreate=True)
        with open(src, 'rb') as f:
            fs.writebytes('/' + name, f.read())
    fs.close()


def chs(lba, heads, spt=63):
    c = lba // (heads * spt)
    h = (lba // spt) % heads
    s = lba % spt + 1
    if c > 1023:
        c, h, s = 1023, heads - 1, spt
    return bytes([h, s | (c >> 8) << 6, c & 0xFF])


def hdd(out):
    size_mb = opt('--size-mb', 32)
    heads = opt('--heads', 255)
    total = size_mb * 2048
    cyl = heads * 63
    total -= total % cyl                    # whole cylinders
    start = 63
    with tempfile.TemporaryDirectory() as tmp:
        part = os.path.join(tmp, 'part.img')
        fat_volume(part, 'fat16', total - start, hidden=start, heads=heads, files=files_arg())
        data = bytearray(open(part, 'rb').read())
    # FreeDOS boot sector with mkfs.fat's BPB
    boot = bytearray(open(os.path.join(HERE, 'fdboot16.bin'), 'rb').read())
    boot[3:62] = data[3:62]
    boot[0x24] = 0x80                       # drive number
    data[0:512] = boot
    mbr = bytearray(open(os.path.join(HERE, 'mbr.bin'), 'rb').read()) + bytes(66)
    end = start + len(data) // 512 - 1
    entry = bytes([0x80]) + chs(start, heads) + bytes([0x06]) + chs(end, heads) + \
        struct.pack('<II', start, len(data) // 512)
    mbr[446:462] = entry
    mbr[510:512] = b'\x55\xAA'
    with open(out, 'wb') as f:
        f.write(mbr + bytes(512 * (start - 1)) + data)


def floppy(out):
    size_kb = opt('--size-kb', 1440)
    with tempfile.TemporaryDirectory() as tmp:
        img = os.path.join(tmp, 'fd.img')
        subprocess.run(['mkfs.fat', '-F', '12', '-C', img, str(size_kb)], check=True,
                       stdout=subprocess.DEVNULL)
        fs = PyFatFS(img)
        for name, src in [a.split('=', 1) for a in sys.argv[3:] if '=' in a]:
            with open(src, 'rb') as f:
                fs.writebytes('/' + name, f.read())
        fs.close()
        data = bytearray(open(img, 'rb').read())
    boot = bytearray(open(os.path.join(HERE, 'fdboot12.bin'), 'rb').read())
    boot[3:62] = data[3:62]
    boot[0x24] = 0x00                       # drive A:
    data[0:512] = boot
    with open(out, 'wb') as f:
        f.write(data)


def card(out, fat):
    size_mb = opt('--size-mb', 64 if fat == 'fat32' else 32)
    with tempfile.TemporaryDirectory() as tmp:
        part = os.path.join(tmp, 'part.img')
        fat_volume(part, fat, size_mb * 2048, files=files_arg())
        data = open(part, 'rb').read()
    if '--mbr' in sys.argv:
        start = 2048
        entry = struct.pack('<B3sB3sII', 0, b'\0\0\0', 0x0C if fat == 'fat32' else 0x06,
                            b'\0\0\0', start, len(data) // 512)
        sector0 = bytearray(512)
        sector0[446:462] = entry
        sector0[510:512] = b'\x55\xAA'
        data = bytes(sector0) + bytes(512 * (start - 1)) + data
    with open(out, 'wb') as f:
        f.write(data)


if __name__ == '__main__':
    if sys.argv[1] == 'hdd':
        hdd(sys.argv[2])
    elif sys.argv[1] == 'floppy':
        floppy(sys.argv[2])
    else:
        card(sys.argv[2], sys.argv[3])
