; Known sounds, 6 frames (0.1s) each; run.py measures them
        .include "lib.inc"
        START
        sei
        lda #0
        sta $D011
        ldx #$18
@c:     sta $D400,x
        dex
        bpl @c
        lda #<7204              ; 440Hz at 1.0247MHz (NTSC here)
        sta $D400
        lda #>7204
        sta $D401
        lda #$08                ; 50%
        sta $D403
        lda #$00
        sta $D405
        lda #$F0
        sta $D406
        lda #0
        sta step
@next:  ldx step
        lda ctl,x
        beq @digi
        sta $D404
        lda fil,x
        sta $D417
        lda vol,x
        sta $D418
        lda cut,x
        sta $D416
        ldy #6
@w:     jsr line0
        dey
        bne @w
        inc step
        bne @next
        ; samples: the volume 0 and 15, 512 cycles each: 1001Hz
@digi:  lda #$08
        sta $D404
        lda #0
        sta $D417
        ldy #100
@d:     lda #15
        jsr half
        lda #0
        jsr half
        dey
        bne @d
        lda #$1B
        sta $D011
        jmp pass
half:   sta $D418               ; 4
        ldx #98                 ; 2 + 98 x 5 - 1
@h:     dex
        bne @h
        nop
        rts                     ; 6 + the JSR 6, LDA 2, and DEY/BNE 5 every second time
step:   .byte 0
;            saw  tri  pulse noise low  band high
ctl:    .byte $21, $11, $41, $81, $21, $21, $21, 0
fil:    .byte 0, 0, 0, 0, $01, $01, $01
vol:    .byte $0F, $0F, $0F, $0F, $1F, $2F, $4F
cut:    .byte 0, 0, 0, 0, $60, $60, $60       ; 6581: about 1kHz
        LIBRARY
