#!/usr/bin/env python3
"""Make the test disk (160K, ADAM disk image layout) or check it.

  mkdisk.py disk boot.bin TEST.DSK   block 0 = boot.bin, block 1 starts
                                     with "BLOCK 1!", block 2 zeros
  mkdisk.py check TEST.DSK           block 2 must be the boot block with
                                     "WRITTEN!" at offset 1016

A disk image keeps each 4K track's 512-byte sectors in the drive's
interleave order: the image sector for logical sector s is
(s & ~7) | IL[s & 7]."""
import sys

IL = [0, 5, 2, 7, 4, 1, 6, 3]
SIZE = 160 * 1024


def put_block(img, b, data):
    data = data.ljust(1024, b'\0')
    for h in range(2):
        s = b * 2 + h
        f = (s & ~7) | IL[s & 7]
        img[f * 512:(f + 1) * 512] = data[h * 512:(h + 1) * 512]


def get_block(img, b):
    out = b''
    for h in range(2):
        s = b * 2 + h
        f = (s & ~7) | IL[s & 7]
        out += img[f * 512:(f + 1) * 512]
    return out


if sys.argv[1] == 'disk':
    img = bytearray(SIZE)
    put_block(img, 0, open(sys.argv[2], 'rb').read())
    put_block(img, 1, b'BLOCK 1!' + bytes(range(256)) * 3)
    open(sys.argv[3], 'wb').write(img)
else:
    img = open(sys.argv[2], 'rb').read()
    b2 = get_block(img, 2)
    if b2[1016:1024] != b'WRITTEN!' or b2[0] != 0xF3:
        sys.exit('block 2 was not written: %r' % b2[1016:1024])
    print('block 2 written: OK')
