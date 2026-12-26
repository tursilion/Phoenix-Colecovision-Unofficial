; A boot disk (128 byte sectors, 720) that tests the drives: gen.py makes the image.
; Sector n's byte i is n * 7 + i, from sector 100 on.
        .include "lib.inc"

DDEVIC = $0300
SIOV   = $E459
BUF    = $3000
CRITIC = $42
IRQEN  = $D20E
IRQST  = $D20E
SKCTL  = $D20F
SEROUT = $D20D
SERIN  = $D20D
AUDF3  = $D204
AUDC3  = $D205
AUDF4  = $D206
AUDC4  = $D207
AUDCTL = $D208
STIMER = $D209
SKRES  = $D20A
PBCTL  = $D303
NMIEN  = $D40E

        .segment "BOOT"
        .byte   0, 16
        .word   $0700, rts1
start:  lda     #0
        sta     pos
        say     "SIO "
        jmp     begin
rts1:   rts

        .code
.macro  dcb     dev, cmd, dir, len, aux
        ldx     #11
        jsr     setdcb
        .byte   dev, 1, cmd, dir, <BUF, >BUF, 7, 0, <len, >len, <aux, >aux
.endmacro
.macro  expect  status
        cpy     #status
        beq     *+5
        jmp     bad
.endmacro

setdcb: pla
        sta     ptr
        pla
        sta     ptr+1
        ldy     #12
@1:     lda     (ptr),y
        sta     DDEVIC-1,y
        dey
        bne     @1
        clc
        lda     ptr
        adc     #12
        tax
        lda     ptr+1
        adc     #0
        pha
        txa
        pha
        jmp     SIOV

bad:    tya
        jsr     hex
badd:   say     " BAD"
@1:     jmp     @1

; is the buffer the sector A * 7?
check:  ldx     #0
@1:     cmp     BUF,x
        bne     @no
        clc
        adc     #1
        inx
        bpl     @1
        rts
@no:    ldy     #0
        jmp     bad
fill:   ldx     #0
@1:     sta     BUF,x
        clc
        adc     #1
        inx
        bpl     @1
        rts

begin:  dcb     $31, 'S', $40, 4, 0
        expect  1
        lda     BUF
        and     #$A8                    ; not write protected, single density
        bne     badd
        say     "S"
        dcb     $31, 'R', $40, 128, 300
        expect  1
        lda     #<(300*7)
        jsr     check
        dcb     $31, 'R', $40, 128, 720
        expect  1
        lda     #<(720*7)
        jsr     check
        say     "R"
        lda     #$A0
        jsr     fill
        dcb     $31, 'P', $80, 128, 401
        expect  1
        lda     #$33
        jsr     fill
        dcb     $31, 'W', $80, 128, 720
        expect  1
        jsr     fill
        dcb     $31, 'R', $40, 128, 401
        expect  1
        lda     #$A0
        jsr     check
        dcb     $31, 'R', $40, 128, 720
        expect  1
        lda     #$33
        jsr     check
        dcb     $31, 'R', $40, 128, 400
        lda     #<(400*7)
        jsr     check
        dcb     $31, 'R', $40, 128, 402
        lda     #<(402*7)
        jsr     check
        say     "W"
        dcb     $31, 'R', $40, 128, 721
        expect  139
        dcb     $31, 'Z', $40, 128, 1
        expect  139
        say     "N"
        dcb     $31, 'N', $40, 12, 0
        expect  1
        lda     BUF
        cmp     #40
        bne     badj
        lda     BUF+3
        cmp     #18
        bne     badj
        lda     BUF+7
        cmp     #128
        bne     badj
        say     "P"
        dcb     $32, 'S', $40, 4, 0
        expect  138
        say     "2"
        dcb     $31, '?', $40, 1, 0
        expect  1
        lda     BUF
        cmp     #8
        beq     hs
badj:   jmp     badd

; Now with POKEY's divisor 8, by hand
hs:     say     "?"
        lda     #0
        sta     NMIEN
        sei
        lda     #4
        sta     retry
@try:   jsr     hsread
        bcc     @ok
        ldx     #40
        jsr     delay
        dec     retry
        bne     @try
        ldy     #1
        jmp     bad
@ok:    lda     #<(333*7)
        jsr     check
        cli
        lda     #$40
        sta     NMIEN
        lda     $10
        sta     IRQEN
        say     "H"
        dcb     $31, 'R', $40, 128, 334  ; back to the normal speed
        expect  1
        lda     #<(334*7)
        jsr     check
        say     " PASS"
@end:   jmp     @end

retry:  .byte   0
sum:    .byte   0
cmd:    .byte   $31, 'R', <333, >333, $31+'R'+<333+>333

delay:  ldy     #0                      ; X x 1.3ms (0.7ms without a picture)
@1:     dey
        bne     @1
        dex
        bne     delay
        rts

hsread: lda     #$28
        sta     AUDCTL
        lda     #8
        sta     AUDF3
        lda     #0
        sta     AUDF4
        lda     #$A0
        sta     AUDC3
        sta     AUDC4
        lda     #$23
        sta     SKCTL
        sta     SKRES
        lda     #$34
        sta     PBCTL
        ldx     #1
        jsr     delay
        lda     #0
        sta     IRQEN
        lda     #$10
        sta     IRQEN
        ldx     #0
        lda     cmd
        sta     SEROUT
@out:   inx
@w:     lda     IRQST
        and     #$10
        bne     @w
        sta     IRQEN
        lda     #$10
        sta     IRQEN
        lda     cmd,x
        sta     SEROUT
        cpx     #4
        bne     @out
@w2:    lda     IRQST                   ; the last one has begun
        and     #$10
        bne     @w2
@w3:    lda     IRQST                   ; and all is out
        and     #$08
        bne     @w3
        sta     IRQEN
        lda     #$13
        sta     SKCTL
        sta     SKRES
        lda     #$20
        sta     IRQEN
        lda     #$3C
        sta     PBCTL
        jsr     get
        bcs     @no
        cmp     #'A'
        bne     @no
        jsr     get
        bcs     @no
        cmp     #'C'
        bne     @no
        lda     #0
        sta     sum
        ldx     #0
@in:    jsr     get
        bcs     @no
        sta     BUF,x
        clc
        adc     sum
        adc     #0
        sta     sum
        inx
        bpl     @in
        jsr     get
        bcs     @no
        cmp     sum
        bne     @no
        clc
        rts
@no:    sec
        rts

get:    txa
        pha
        ldy     #0
        ldx     #40
@w:     lda     IRQST
        and     #$20
        beq     @got
        dey
        bne     @w
        dex
        bne     @w
        pla
        tax
        sec
        rts
@got:   ldy     SERIN
        lda     #0
        sta     IRQEN
        lda     #$20
        sta     IRQEN
        pla
        tax
        tya
        clc
        rts
