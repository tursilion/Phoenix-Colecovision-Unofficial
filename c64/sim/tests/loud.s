; Three voices in step, as loud as they get: triangles first straight, then through the
; filter (low pass, open).  run.py looks for jumps: triangles have none.
        .include "lib.inc"
        START
        sei
        lda #0
        sta $D011
        ldx #$18
@c:     sta $D400,x
        dex
        bpl @c
        lda #$F0
        sta $D406
        sta $D40D
        sta $D414
        lda #$08                ; the test bit: all from 0
        jsr ctl
        lda #>3602              ; 220Hz
        sta $D401
        sta $D408
        sta $D40F
        lda #$0F
        sta $D418
        lda #$11
        jsr ctl
        jsr wait
        lda #$FF
        sta $D416
        lda #$07
        sta $D417
        lda #$1F
        sta $D418
        jsr wait
        jmp pass
ctl:    sta $D404
        sta $D40B
        sta $D412
        rts
wait:   ldy #10
@w:     jsr line0
        dey
        bne @w
        rts
        LIBRARY
