#!/usr/bin/env python3
"""Make msx_keymap.hex: PS/2 scan codes (set 2) to the MSX keyboard matrix.

512 bytes, address = {E0 prefix, scan code}; a byte is 80h + row * 8 + bit,
or 0 for a key the MSX doesn't have.  The matrix is the international one
(as C-BIOS's scancodes_us.asm); the keys keep their places on a US keyboard.
"""

ROWS = [
    ['0', '1', '2', '3', '4', '5', '6', '7'],
    ['8', '9', '-', '=', '\\', '[', ']', ';'],
    ["'", '`', ',', '.', '/', 'DEAD', 'A', 'B'],
    list('CDEFGHIJ'), list('KLMNOPQR'), list('STUVWXYZ'),
    ['SHIFT', 'CTRL', 'GRAPH', 'CAPS', 'CODE', 'F1', 'F2', 'F3'],
    ['F4', 'F5', 'ESC', 'TAB', 'STOP', 'BS', 'SELECT', 'RETURN'],
    ['SPACE', 'HOME', 'INS', 'DEL', 'LEFT', 'UP', 'DOWN', 'RIGHT'],
    ['N*', 'N+', 'N/', 'N0', 'N1', 'N2', 'N3', 'N4'],
    ['N5', 'N6', 'N7', 'N8', 'N9', 'N-', 'N,', 'N.'],
]

KEYS = {
    0x45: '0', 0x16: '1', 0x1E: '2', 0x26: '3', 0x25: '4', 0x2E: '5', 0x36: '6', 0x3D: '7',
    0x3E: '8', 0x46: '9', 0x4E: '-', 0x55: '=', 0x5D: '\\', 0x61: '\\', 0x54: '[', 0x5B: ']',
    0x4C: ';', 0x52: "'", 0x0E: '`', 0x41: ',', 0x49: '.', 0x4A: '/',
    0x1C: 'A', 0x32: 'B', 0x21: 'C', 0x23: 'D', 0x24: 'E', 0x2B: 'F', 0x34: 'G', 0x33: 'H',
    0x43: 'I', 0x3B: 'J', 0x42: 'K', 0x4B: 'L', 0x3A: 'M', 0x31: 'N', 0x44: 'O', 0x4D: 'P',
    0x15: 'Q', 0x2D: 'R', 0x1B: 'S', 0x2C: 'T', 0x3C: 'U', 0x2A: 'V', 0x1D: 'W', 0x22: 'X',
    0x35: 'Y', 0x1A: 'Z',
    0x12: 'SHIFT', 0x59: 'SHIFT', 0x14: 'CTRL', 0x11: 'GRAPH', 0x58: 'CAPS',
    0x05: 'F1', 0x06: 'F2', 0x04: 'F3', 0x0C: 'F4', 0x03: 'F5',
    0x83: 'SELECT',                                     # F7
    0x0A: 'STOP',                                       # F8
    0x01: 'DEAD',                                       # F9
    0x09: 'N,',                                         # F10
    0x76: 'ESC', 0x0D: 'TAB', 0x66: 'BS', 0x5A: 'RETURN', 0x29: 'SPACE',
    0x7C: 'N*', 0x79: 'N+', 0x70: 'N0', 0x69: 'N1', 0x72: 'N2', 0x7A: 'N3', 0x6B: 'N4',
    0x73: 'N5', 0x74: 'N6', 0x6C: 'N7', 0x75: 'N8', 0x7D: 'N9', 0x7B: 'N-', 0x71: 'N.',
    # with the E0 prefix
    0x114: 'CTRL', 0x111: 'CODE', 0x14A: 'N/', 0x15A: 'RETURN',
    0x16C: 'HOME', 0x170: 'INS', 0x171: 'DEL', 0x16B: 'LEFT', 0x175: 'UP', 0x172: 'DOWN',
    0x174: 'RIGHT',
    0x169: 'SELECT',                                    # End
    0x17D: 'STOP',                                      # Page Up
}

rom = [0] * 512
for code, key in KEYS.items():
    for r, row in enumerate(ROWS):
        if key in row:
            rom[code] = 0x80 | r << 3 | row.index(key)
            break
    else:
        raise SystemExit('no key ' + key)
with open('msx_keymap.hex', 'w') as f:
    f.writelines('%02x\n' % b for b in rom)
