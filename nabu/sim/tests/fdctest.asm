; Tests the floppy controller (pasmo): a .nabu program that uses the
; WD2797's commands the way CP/M's drivers do.  Drive 1: an 800K disk;
; drive 2: a read-only 200K disk.  Every test puts its status at E000 on;
; the data is checked by fdccheck.py in the RAM and on the card.

        org     0x140D
        db      0, 0, 0
        di
        ld      sp, 0xF000
        ld      ix, 0xE000
        ld      a, 14
        out     (0x41), a
        xor     a
        out     (0x40), a

        ld      a, 2            ; drive 1
        out     (0xCF), a
        ld      a, 0xD0
        out     (0xC0), a

        in      a, (0xCF)       ; 0: the card's id
        call    put
        ld      de, 0           ; 1: is there a disk (index pulses)
idx:    in      a, (0xC0)
        and     2
        jr      nz, idx1
        dec     de
        ld      a, d
        or      e
        jr      nz, idx
idx1:   call    put

        ld      a, 0x09         ; 2: restore
        call    cmd
        call    put
        ld      a, 1            ; 3: read track 0, sector 1
        out     (0xC2), a
        ld      hl, 0x4000
        ld      a, 0x88
        call    rd
        call    put

        ld      a, 79           ; 4: seek 79 with verify
        out     (0xC3), a
        ld      a, 0x1D
        call    cmd
        call    put
        ld      a, 5            ; 5: the last sector, side 1
        out     (0xC2), a
        ld      hl, 0x4400
        ld      a, 0x8A
        call    rd
        call    put
        ld      a, 0x71         ; 6: step out; 7: the track register
        call    cmd
        call    put
        in      a, (0xC1)
        call    put

        ld      hl, 0x6000      ; a pattern
pat:    ld      a, l
        xor     h
        add     a, l
        ld      (hl), a
        inc     hl
        ld      a, h
        cp      0x64
        jr      nz, pat
        ld      a, 3            ; 8: write track 78, sector 3; 9: read it
        out     (0xC2), a
        ld      hl, 0x6000
        ld      a, 0xA8
        call    wr
        call    put
        ld      hl, 0x4800
        ld      a, 0x88
        call    rd
        call    put

        ld      a, 4            ; 10: read sectors 4 on (two, then "not found")
        out     (0xC2), a
        ld      hl, 0x5000
        ld      a, 0x98
        call    rd
        call    put
        ld      hl, 0x6C00      ; 11: read address
        ld      a, 0xC0
        call    rd
        call    put
        ld      a, 0xD0         ; 12: stop a command in the middle
        call    stop
        call    put
        ld      a, 78           ; (read address changed only the sector reg.)
        out     (0xC1), a
        ld      a, 6            ; 13: there is no sector 6
        out     (0xC2), a
        ld      hl, 0x4F80
        ld      a, 0x88
        call    rd
        call    put

        ld      a, 40           ; 14: format track 40; 15: read it
        out     (0xC3), a
        ld      a, 0x19
        call    cmd
        ld      hl, 0x6000
        ld      a, 0xF0
        call    wrfmt
        call    put
        ld      a, 5
        out     (0xC2), a
        ld      hl, 0x4C00
        ld      a, 0x88
        call    rd
        call    put

        ld      a, 0x09         ; 16: read track 0 (the parameter block)
        call    cmd
        ld      hl, 0x5800
        ld      a, 0xE0
        call    rd
        call    put

        ld      a, 4            ; drive 2
        out     (0xCF), a
        ld      a, 0x09         ; 17: restore: write protected
        call    cmd
        call    put
        ld      a, 1            ; 18: write: write protected
        out     (0xC2), a
        ld      hl, 0x6000
        ld      a, 0xA8
        call    wr
        call    put
        ld      hl, 0x5C00      ; 19: read; 20: it has no side 1
        ld      a, 0x88
        call    rd
        call    put
        ld      hl, 0x4F80
        ld      a, 0x8A
        call    rd
        call    put
        xor     a               ; 21: no drive
        out     (0xCF), a
        ld      hl, 0x4F80
        ld      a, 0x88
        call    rd
        call    put
        ld      a, 3            ; 22: single density
        out     (0xCF), a
        ld      hl, 0x4F80
        ld      a, 0x88
        call    rd
        call    put
        ld      a, 2            ; 23: data that nobody takes: lost data
        out     (0xCF), a
        ld      a, 0xC0
        call    cmd1a
        call    put
        ld      a, 40           ; 24: a write that sends nothing (the disk
        out     (0xC1), a       ;     doesn't change)
        ld      a, 0x09
        call    cmd
        ld      a, 2
        out     (0xC2), a
        ld      a, 0xA8
        call    cmd1a
        call    put
        ld      a, 0xAA         ; done
        call    put
        ld      a, 0x02         ; a green screen
        out     (0xA1), a
        ld      a, 0x87
        out     (0xA1), a
        halt

put:    ld      (ix+0), a
        inc     ix
        ret

; A type I command; A = the status without the index bit
cmd:    out     (0xC0), a
cmd1:   in      a, (0xC0)
        rra
        jr      c, cmd1
        in      a, (0xC0)
        and     0xFD
        ret

; Command A, without its data; A = the status
cmd1a:  out     (0xC0), a
ca1:    in      a, (0xC0)
        rra
        jr      c, ca1
        in      a, (0xC0)
        ret

; Command A, bytes to HL; A = the status
rd:     out     (0xC0), a
        ld      c, 0xC3
rd1:    in      a, (0xC0)
        rra
        jr      nc, rd2
        rra
        jr      nc, rd1
        ini
        jr      rd1
rd2:    in      a, (0xC0)
        ret

wr:     out     (0xC0), a
        ld      c, 0xC3
wr1:    in      a, (0xC0)
        rra
        jr      nc, rd2
        rra
        jr      nc, wr1
        outi
        jr      wr1

; Write track: only 4Es
wrfmt:  out     (0xC0), a
wf1:    in      a, (0xC0)
        rra
        jr      nc, rd2
        rra
        jr      nc, wf1
        ld      a, 0x4E
        out     (0xC3), a
        jr      wf1

; Start reading sector 1, take 10 bytes and stop it
stop:   push    af
        in      a, (0xC1)
        push    af
        ld      a, 78
        out     (0xC1), a
        ld      a, 1
        out     (0xC2), a
        ld      a, 0x88
        out     (0xC0), a
        ld      hl, 0x4F80
        ld      de, 10
        ld      c, 0xC3
st1:    in      a, (0xC0)
        and     2
        jr      z, st1
        ini
        dec     e
        jr      nz, st1
        pop     af
        pop     af
        out     (0xC0), a
        in      a, (0xC0)
        ret
