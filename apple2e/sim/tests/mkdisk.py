#!/usr/bin/env python3
"""Make the test disk TEST.DSK (DOS 3.3 order) from the assembled boot
program, and the nibble stream it writes (wdata.inc).

    mkdisk.py inc  out.inc            the 6-and-2 nibbles of the test sector
    mkdisk.py disk boot.bin out.dsk   the disk: boot.bin in physical sectors 0..n
    mkdisk.py check img.dsk           check the written sector (track 0, physical 5)
"""
import sys

GCR = [0x96, 0x97, 0x9A, 0x9B, 0x9D, 0x9E, 0x9F, 0xA6, 0xA7, 0xAB, 0xAC, 0xAD, 0xAE, 0xAF, 0xB2, 0xB3,
       0xB4, 0xB5, 0xB6, 0xB7, 0xB9, 0xBA, 0xBB, 0xBC, 0xBD, 0xBE, 0xBF, 0xCB, 0xCD, 0xCE, 0xCF, 0xD3,
       0xD6, 0xD7, 0xD9, 0xDA, 0xDB, 0xDC, 0xDD, 0xDE, 0xDF, 0xE5, 0xE6, 0xE7, 0xE9, 0xEA, 0xEB, 0xEC,
       0xED, 0xEE, 0xEF, 0xF2, 0xF3, 0xF4, 0xF5, 0xF6, 0xF7, 0xF9, 0xFA, 0xFB, 0xFC, 0xFD, 0xFE, 0xFF]
DOS_LSEC = [0x0, 0x7, 0xE, 0x6, 0xD, 0x5, 0xC, 0x4, 0xB, 0x3, 0xA, 0x2, 0x9, 0x1, 0x8, 0xF]
SWAP = [0, 2, 1, 3]
WSEC = 5                      # physical sector written by the test


def pattern():
    return bytes(((i * 7) & 255) ^ 0x5A for i in range(256))


def encode(p):
    vals = []
    for k in range(86):
        vals.append(SWAP[p[k] & 3] | SWAP[p[k + 86] & 3] << 2 | SWAP[p[(k + 172) & 255] & 3] << 4)
    for i in range(256):
        vals.append(p[i] >> 2)
    out, prev = [], 0
    for v in vals:
        out.append(GCR[v ^ prev])
        prev = v
    out.append(GCR[prev])
    return out


def main():
    if sys.argv[1] == 'inc':
        n = encode(pattern())
        with open(sys.argv[2], 'w') as f:
            for i in range(0, len(n), 16):
                f.write('        .byte ' + ','.join('$%02X' % b for b in n[i:i + 16]) + '\n')
    elif sys.argv[1] == 'disk':
        code = open(sys.argv[2], 'rb').read()
        img = bytearray(143360)
        for i in range(0, len(code), 256):
            phys = i // 256
            img[DOS_LSEC[phys] * 256:DOS_LSEC[phys] * 256 + 256] = code[i:i + 256].ljust(256, b'\0')
        # recognisable data in the other sectors of track 1
        for s in range(16):
            img[4096 + s * 256:4096 + s * 256 + 256] = bytes([s]) * 256
        open(sys.argv[3], 'wb').write(img)
    elif sys.argv[1] == 'check':
        img = open(sys.argv[2], 'rb').read()
        got = img[DOS_LSEC[WSEC] * 256:DOS_LSEC[WSEC] * 256 + 256]
        ok = got == pattern()
        print('written sector: %s' % ('OK' if ok else 'WRONG'))
        if not ok:
            print(got[:32].hex(), pattern()[:32].hex())
        sys.exit(0 if ok else 1)


main()
