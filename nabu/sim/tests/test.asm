; Test program for the Phoenix NABU core's simulation (pasmo).
;
; A .nabu program: the ROM loads it at 140D and starts it at 140F.  It
; writes "NABU" at E100, turns the screen green, and then runs on
; interrupts (mode 2, through the priority encoder): the keyboard's
; bytes go to E000 on (without the keyboard's 94/95 status bytes), the
; VDP's frames are counted at E200.

        org     0x140D
        db      0, 0

start:  di
        ld      sp, 0xF000
        ld      a, 'N'
        ld      (0xE100), a
        ld      a, 'A'
        ld      (0xE101), a
        ld      a, 'B'
        ld      (0xE102), a
        ld      a, 'U'
        ld      (0xE103), a
        ld      hl, 0xE000
        ld      (ptr), hl
        xor     a
        ld      (0xE200), a
        ld      (0xE201), a

        ; VDP: register 7 = 0x02 (green backdrop), register 1 = 0xE0
        ; (16K, display on, interrupts on)
        ld      a, 0x02
        out     (0xA1), a
        ld      a, 0x87
        out     (0xA1), a
        ld      a, 0xE0
        out     (0xA1), a
        ld      a, 0x81
        out     (0xA1), a

        ; interrupt vectors at F100: 2 x (7 - line)
        ld      hl, isr_none
        ld      (0xF100), hl            ; 7 HCCA in
        ld      (0xF102), hl            ; 6 HCCA out
        ld      hl, isr_kbd
        ld      (0xF104), hl            ; 5 keyboard
        ld      hl, isr_vdp
        ld      (0xF106), hl            ; 4 VDP
        ld      hl, isr_none
        ld      (0xF108), hl
        ld      (0xF10A), hl
        ld      (0xF10C), hl
        ld      (0xF10E), hl
        ld      a, 0xF1
        ld      i, a
        im      2

        ; AY: port A out (R7 bit 6), R14 = keyboard + VDP
        ld      a, 7
        out     (0x41), a
        ld      a, 0x7F
        out     (0x40), a
        ld      a, 14
        out     (0x41), a
        ld      a, 0x30
        out     (0x40), a
        in      a, (0xA1)               ; clear a pending VDP interrupt
        ei
idle:   halt
        jr      idle

isr_kbd:
        push    af
        push    hl
        in      a, (0x90)
        cp      0x94
        jr      z, kbd_x
        cp      0x95
        jr      z, kbd_x
        ld      hl, (ptr)
        ld      (hl), a
        inc     hl
        ld      (ptr), hl
kbd_x:  pop     hl
        pop     af
        ei
        reti

isr_vdp:
        push    af
        push    hl
        in      a, (0xA1)
        ld      hl, (0xE200)
        inc     hl
        ld      (0xE200), hl
        pop     hl
        pop     af
        ei
        reti

isr_none:
        ei
        reti

ptr:    dw      0
