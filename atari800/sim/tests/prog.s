; A program (.XEX) in several segments: gen.py puts them together
        .include "lib.inc"
        .export start
SUM = $6000                             ; 10K, across the self test's place, whose sum is 0
        .code
init:   inc     inits
        rts
inits:  .byte   0
start:  lda     #0
        sta     pos
        say     "XEX "
        lda     inits                   ; INITAD was called once
        cmp     #1
        bne     bad
        say     "I"
        lda     $D302                   ; a segment wrote to the PIA
        and     #$3F
        cmp     #$38
        bne     bad
        lda     #$3C
        sta     $D302
        say     "P"
        lda     $A000                   ; and one to where BASIC would be
        cmp     #$5A
        bne     bad
        lda     $D01F                   ; OPTION isn't held down any more
        cmp     #7
        bne     bad
        say     "B"
        lda     #0
        sta     ptr
        lda     #$48
        sta     ptr+1
        ldx     #40
        ldy     #0
        sty     tmp
@1:     lda     tmp
        clc
        adc     (ptr),y
        sta     tmp
        iny
        bne     @1
        inc     ptr+1
        dex
        bne     @1
        lda     tmp
        bne     bad
        lda     $244                    ; COLDST
        bne     bad
        say     "S PASS"
@end:   jmp     @end
bad:    say     " BAD"
@stop:  jmp     @stop
        .segment "INITAD"
        .word   init
        .segment "RUNAD"
        .word   start
