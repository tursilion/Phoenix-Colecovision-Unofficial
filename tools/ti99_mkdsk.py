#!/usr/bin/env python3
"""Make a TI disk image (sector dump) with BASIC programs and files in it.

    ti99_mkdsk.py out.dsk sectors NAME=program.txt ... [NAME:file ...]

=  a TI BASIC program as text (only the keywords below), tokenised
:  a file for the disk as it is (PROGRAM type)
    ti99_mkdsk.py -l image.dsk    lists a disk (and checks its bitmap)
"""
import re
import struct
import sys

TOK = {'IF': 0x84, 'GOTO': 0x86, 'GOSUB': 0x87, 'RETURN': 0x88, 'END': 0x8B, 'FOR': 0x8C, 'INPUT': 0x92,
       'RESTORE': 0x94, 'NEXT': 0x96, 'DELETE': 0x99, 'PRINT': 0x9C, 'CALL': 0x9D, 'OPEN': 0x9F, 'CLOSE': 0xA0,
       'RUN': 0xA9, 'THEN': 0xB0, 'TO': 0xB1, 'EOF': 0xCA, 'LEN': 0xD5, 'REC': 0xDE, 'VARIABLE': 0xF3, 'RELATIVE': 0xF4,
       'INTERNAL': 0xF5, 'OUTPUT': 0xF7, 'UPDATE': 0xF8, 'APPEND': 0xF9, 'FIXED': 0xFA,
       ',': 0xB3, ';': 0xB4, ':': 0xB5, ')': 0xB6, '(': 0xB7, '&': 0xB8, '=': 0xBE, '<': 0xBF, '>': 0xC0,
       '+': 0xC1, '-': 0xC2, '*': 0xC3, '/': 0xC4, '#': 0xFD}


def program(text, top=0x37D7):
    lines = []
    for l in text.splitlines():
        if not l.strip():
            continue
        num, rest = l.split(None, 1)
        out, last = b'', ''
        for s, w, n, p in re.findall(r'"([^"]*)"|([A-Z][A-Z0-9]*\$?)|(\d+)|(\S)', rest):
            if w in TOK or p:
                out += bytes([TOK[w or p]])
            elif w:
                out += b'\xC8' + bytes([len(w)]) + w.encode() if last == 'CALL' else w.encode()
            elif n:
                out += b'\xC9' + struct.pack('>H', int(n)) if last in ('THEN', 'GOTO', 'GOSUB') \
                    else b'\xC8' + bytes([len(n)]) + n.encode()
            else:
                out += b'\xC7' + bytes([len(s)]) + s.encode()
            last = w or p
        lines.append((int(num), bytes([len(out) + 1]) + out + b'\0'))
    lines.sort(reverse=True)
    body = b''.join(l for _, l in lines)
    at = top - len(body) + 1
    end = at - 1
    start = end - 4 * len(lines) + 1
    table = b''
    for n, l in lines:
        table += struct.pack('>HH', n, at + 1)
        at += len(l)
    return struct.pack('>HHHH', end ^ start, end, start, top) + table + body


def make(out, sectors, files):
    d = bytearray(sectors * 256)
    d[0:10] = b'TESTDISK  '
    spt = 18 if sectors > 720 else 9
    d[10:20] = struct.pack('>HB3sBBBB', sectors, spt, b'DSK', 0x20, 40, 2, 2 if spt == 18 else 1)
    for i in range(56, 256):
        d[i] = 0xFF if i - 56 >= sectors // 8 else 0
    if sectors & 7:
        d[56 + sectors // 8] = 0xFF << (sectors & 7) & 0xFF
    used = [0, 1]
    data = 34
    for k, (name, x) in enumerate(sorted(files.items())):
        n = (len(x) + 255) // 256
        fdr = 2 + k
        d[256 + 2 * k:258 + 2 * k] = struct.pack('>H', fdr)
        p = bytearray(256)
        p[0:10] = name.ljust(10).encode()
        p[12] = 1
        p[14:16] = struct.pack('>H', n)
        p[16] = len(x) & 255
        p[28:31] = bytes([data & 255, data >> 8 | (n - 1) << 4 & 0xF0, (n - 1) >> 4])
        d[fdr * 256:fdr * 256 + 256] = p
        d[data * 256:data * 256 + len(x)] = x
        used += [fdr] + list(range(data, data + n))
        data += n
    for s in used:
        d[56 + s // 8] |= 1 << (s & 7)
    open(out, 'wb').write(d)


def show(f):
    d = open(f, 'rb').read()
    total = d[10] << 8 | d[11]
    use = {0, 1}
    print(f'{f}: "{d[:10].decode("latin1")}", {total} sectors')
    for i in range(127):
        s = d[256 + 2 * i] << 8 | d[257 + 2 * i]
        if not s:
            break
        p = d[s * 256:s * 256 + 256]
        use.add(s)
        k = 0
        for c in range(28, 256, 3):
            a, l = p[c] | (p[c + 1] & 15) << 8, p[c + 1] >> 4 | p[c + 2] << 4
            if not a:
                break
            use |= set(range(a, a + l + 1 - k))
            k = l + 1
        n = p[14] << 8 | p[15]
        print(f'  {p[:10].decode("latin1")} type {p[12]:02X} {n:4d} sectors, record length {p[17]},'
              f' eof {p[16]}, records {p[18] | p[19] << 8}{"" if n == k else "  RUNS WRONG"}')
    bits = {i for i in range(total) if d[56 + i // 8] >> (i & 7) & 1}
    print('  the bitmap is ' + ('right' if bits == use else f'WRONG: {sorted(bits ^ use)[:20]}'))


if __name__ == '__main__':
    if sys.argv[1] == '-l':
        for f in sys.argv[2:]:
            show(f)
    else:
        fs = {}
        for a in sys.argv[3:]:
            if '=' in a:
                name, f = a.split('=', 1)
                fs[name] = program(open(f).read())
            else:
                name, f = a.split(':', 1)
                fs[name] = open(f, 'rb').read()
        make(sys.argv[1], int(sys.argv[2]), fs)
