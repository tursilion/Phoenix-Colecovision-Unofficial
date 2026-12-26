#!/usr/bin/env python3
"""ppm2png.py in.ppm out.png - for the testbench's 640x480 P6 frames."""
import struct
import sys
import zlib


def main():
    data = open(sys.argv[1], 'rb').read()
    head, _, pix = data.partition(b'\n')
    _, w, h, _ = head.split()
    w, h = int(w), int(h)
    raw = b''.join(b'\0' + pix[y * w * 3:(y + 1) * w * 3] for y in range(h))

    def chunk(t, d):
        return struct.pack('>I', len(d)) + t + d + struct.pack('>I', zlib.crc32(t + d))
    png = b'\x89PNG\r\n\x1a\n' + chunk(b'IHDR', struct.pack('>IIBBBBB', w, h, 8, 2, 0, 0, 0)) + \
        chunk(b'IDAT', zlib.compress(raw, 6)) + chunk(b'IEND', b'')
    open(sys.argv[2], 'wb').write(png)


if __name__ == '__main__':
    main()
