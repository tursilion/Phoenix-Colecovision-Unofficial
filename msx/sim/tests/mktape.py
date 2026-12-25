#!/usr/bin/env python3
"""mktape.py out.cas: a tape with an ASCII BASIC program that loads and runs
a machine code program behind it, which writes TAPEDONE at D800."""
import sys

MARK = bytes([0x1F, 0xA6, 0xDE, 0xBA, 0xCC, 0x13, 0x7D, 0x74])
out = bytearray()


def block(data):
    out.extend(b'\0' * (-len(out) % 8) + MARK + data)


text = b'10 PRINT"TAPE"\r\n20 BLOAD"CAS:",R\r\n30 PRINT"BACK"\r\n'
text += b'40 REM ' + b'x' * 200 + b'\r\n50 END\r\n'       # two blocks of 256
block(b'\xEA' * 10 + b'PROG  ')
text += b'\x1A' * (256 - len(text) % 256)
for i in range(0, len(text), 256):
    block(text[i:i + 256])

at = 0xD000
code = bytes([0x21, 0x0F, 0xD0, 0x11, 0x00, 0xD8, 0x06, 0x08,    # LD HL,data; DE,D800; B,8
              0x7E, 0x2F, 0x12, 0x23, 0x13, 0x10, 0xF9])         # LD A,(HL);CPL;LD (DE),A;INC..;DJNZ
code += b'\xC9'
code = code[:1] + bytes([0x10]) + code[2:] + bytes(b ^ 0xFF for b in b'TAPEDONE')
end = at + len(code) - 1
block(b'\xD0' * 10 + b'CODE  ')
block(bytes([at & 255, at >> 8, end & 255, end >> 8, at & 255, at >> 8]) + code)
open(sys.argv[1], 'wb').write(out)
