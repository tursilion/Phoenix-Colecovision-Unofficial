; BYTE *scan(BYTE *p, WORD n);   (SDCC, sdcccall 1: HL, DE; returns DE)
; The address after the next 32h (LD (nn),A) in the n bytes at p, or 0.

        .module scan
        .globl  _scan

        .area   _CODE

_scan:
        ld      b, d
        ld      c, e
        ld      a, b
        or      a, c
        jr      z, 1$
        ld      a, #0x32
        cpir
        ex      de, hl
        ret     z
1$:     ld      de, #0
        ret
