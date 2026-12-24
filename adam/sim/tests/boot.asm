; Test disk for the Phoenix ADAM simulation.
;
; EOS loads block 0 to C800h and jumps to it.  This block talks to the
; AdamNet devices through their DCBs (as EOS's lowest level does), which
; tests the net CPU without the rest of EOS:
;   - reads block 1 of disk 1 into D000h and checks its signature,
;   - writes block 2 of disk 1 from C800h (this block, the signature
;     written into it at the end),
;   - reads keys from the keyboard and stores them at E000h.
; The screen is the backdrop colour only (display blanked): medium green
; when the read and the write worked, dark red when one did not; each key
; then changes the colour.
;
; pasmo boot.asm boot.bin

PCB     equ     0FEC0h          ; EOS's PCB; its DCBs follow, 21 bytes each,
                                ; the device in byte 16
VDPC    equ     0BFh

        org     0C800h

start:  di
        ld      sp, 0C7F0h
        ld      a, 80h          ; 16K, display off
        ld      e, 1
        call    vreg
        ld      a, 4            ; dark blue while working
        ld      e, 7
        call    vreg

        ld      a, 1
        call    finddcb
        ld      (dcbkbd), ix
        ld      a, 4
        call    finddcb
        ld      (dcbdsk), ix

        ; read block 1 into D000h
        ld      hl, 0D000h
        ld      de, 1
        ld      a, 4
        call    dskcmd
        cp      80h
        jr      nz, fail
        ld      hl, 0D000h
        ld      de, sig1
        ld      b, 8
chk:    ld      a, (de)
        cp      (hl)
        jr      nz, fail
        inc     hl
        inc     de
        djnz    chk

        ; write block 2 from C800h, with "WRITTEN!" at C800h + 1016
        ld      hl, sig2
        ld      de, 0C800h + 1016
        ld      bc, 8
        ldir
        ld      hl, 0C800h
        ld      de, 2
        ld      a, 3
        call    dskcmd
        cp      80h
        jr      nz, fail

        ld      a, 2            ; medium green: disk read and write worked
        jr      keys
fail:   ld      a, 6            ; dark red
keys:   ld      e, 7
        call    vreg
        ld      ix, 0E000h
        ld      c, 2
kloop:  ld      hl, (dcbkbd)
        ld      (hl), 0
        inc     hl
        ld      de, kbuf
        ld      (hl), e
        inc     hl
        ld      (hl), d
        inc     hl
        ld      (hl), 1         ; one byte
        inc     hl
        ld      (hl), 0
        ld      hl, (dcbkbd)
        ld      (hl), 4         ; read
kwait:  ld      a, (hl)
        or      a
        jp      p, kwait
        cp      80h
        jr      nz, kloop       ; no key (8Ch)
        ld      a, (kbuf)
        ld      (ix + 0), a
        inc     ix
        inc     c
        ld      a, c
        and     0Fh
        ld      e, 7
        call    vreg
        jr      kloop

; A = command, HL = buffer, DE = block: run it on disk 1, again while the
; drive says 9Bh (busy).  Returns the status in A.
dskcmd: ld      (cmd), a
dsk1:   ld      ix, (dcbdsk)
        ld      (ix + 0), 0
        ld      (ix + 1), l
        ld      (ix + 2), h
        ld      (ix + 3), 0
        ld      (ix + 4), 4     ; 1024 bytes
        ld      (ix + 5), e
        ld      (ix + 6), d
        ld      (ix + 7), 0
        ld      (ix + 8), 0
        ld      a, (cmd)
        ld      (ix + 0), a
dwait:  ld      a, (ix + 0)
        or      a
        jp      p, dwait
        cp      9Bh
        jr      z, dsk1
        ret

; IX = the DCB of device A (the screen goes red and it stops if none)
finddcb:
        ld      ix, PCB + 4
        ld      b, 15
        ld      de, 21
fd1:    cp      (ix + 16)
        ret     z
        add     ix, de
        djnz    fd1
        ld      a, 6
        ld      e, 7
        call    vreg
        halt

; VDP register E = A
vreg:   out     (VDPC), a
        ld      a, e
        or      80h
        out     (VDPC), a
        ret

sig1:   db      "BLOCK 1!"
sig2:   db      "WRITTEN!"
cmd:    db      0
kbuf:   db      0
dcbkbd: dw      0
dcbdsk: dw      0
