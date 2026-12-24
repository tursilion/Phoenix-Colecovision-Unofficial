; Test cartridge for the cartridge port in the simulation.
;
; A ColecoVision cartridge whose header starts with 55 AA: OS-7 jumps
; straight to the address at 800Ah.  It writes "CART" to 7000h (the 24K of
; RAM under OS-7 in game mode) and turns the screen medium green.
;
; pasmo cart.asm cart.rom

        org     8000h
        db      55h, 0AAh
        dw      0, 0, 0, 0
        dw      start

start:  di
        ld      sp, 7400h
        ld      hl, sig
        ld      de, 7000h
        ld      bc, 4
        ldir
        ld      a, 80h          ; display off
        out     (0BFh), a
        ld      a, 81h
        out     (0BFh), a
        ld      a, 02h          ; backdrop medium green
        out     (0BFh), a
        ld      a, 87h
        out     (0BFh), a
loop:   jr      loop

sig:    db      "CART"
