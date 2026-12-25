; A BASIC start line, and the result on the screen.  Programs jump to pass, or
; to fail with a number in A.
.macro START
        .segment "LOADADDR"
        .word $0801
        .code
        .word next, 10
        .byte $9E, "2061", 0
next:   .word 0
.endmacro

.macro CHECK n
        beq :+
        lda #n
        jmp fail
:
.endmacro

.macro LIBRARY
; (screen codes; all in capitals)
pass:   jsr $FF84               ; the CIAs as BASIC wants them: the keyboard works again
        ldx #3
@l:     lda ptxt,x
        sta $0400,x
        lda #1
        sta $D800,x
        dex
        bpl @l
        cli
        rts
ptxt:   .byte $10, $01, $13, $13
fail:   pha
        jsr $FF84
        ldx #3
@l:     lda ftxt,x
        sta $0400,x
        dex
        bpl @l
        lda #' '
        sta $0404
        pla
        pha
        lsr
        lsr
        lsr
        lsr
        jsr digit
        sta $0405
        pla
        and #15
        jsr digit
        sta $0406
        cli
        rts
digit:  cmp #10
        bcc @n
        sbc #9
        rts
@n:     ora #$30
        rts
ftxt:   .byte $06, $01, $09, $0C
; a byte in A as hex at $0408+X
hex:    pha
        lsr
        lsr
        lsr
        lsr
        jsr digit
        sta $0408,x
        inx
        pla
        and #15
        jsr digit
        sta $0408,x
        inx
        rts
; time from start to stop: 65535 - TBTA..., in X (high), A (low)
tstart: lda #$FF
        sta $DD04
        sta $DD05
        lda #$11
        sta $DD0E
        rts
tstop:  lda #0
        sta $DD0E
        lda $DD04
        eor #$FF
        pha
        lda $DD05
        eor #$FF
        tax
        pla
        rts
; wait for raster line 0 (bit 8 clear)
line0:  bit $D011
        bpl line0
@w:     bit $D011
        bmi @w
        rts
.endmacro
