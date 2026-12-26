; The end of every 4K page of a test cartridge: gen.py adds the table and page numbers.
; Table: 1, address: read it; 2, address, value: write; 3, address, value: is it there?
; 4, address: is there RAM?  0: the end.
        .include "lib.inc"
RAM = $2000
p   = $D0
q   = $D2
        .export table
        .segment "PAGE"                 ; (runs at BC00)
        .assert * = $BC00, error
run:    ldx     #0
@1:     lda     $BD00,x
        sta     RAM,x
        lda     $BE00,x
        sta     RAM+$100,x
        lda     $BF00,x
        sta     RAM+$200,x
        inx
        bne     @1
        jmp     RAM
init:   rts

        .segment "RAMCODE"              ; (from BD00, runs at 2000)
        sei                             ; (the OS doesn't like cartridges that go)
        lda     #0
        sta     $D40E
        sta     pos
        sta     num
        say     "CART "
        lda     #<table
        sta     p
        lda     #>table
        sta     p+1
@next:  ldy     #1
        lda     (p),y
        sta     q
        iny
        lda     (p),y
        sta     q+1
        inc     num
        ldy     #0
        lda     (p),y
        beq     @pass
        cmp     #2
        bcc     @read
        beq     @write
        cmp     #4
        beq     @ram
        lda     (q),y
        ldy     #3
        cmp     (p),y
        bne     @bad
@adv:   clc
        lda     p
        adc     #4
        sta     p
        bcc     @next
        inc     p+1
        bne     @next
@read:  lda     (q),y
        jmp     @adv
@write: ldy     #3
        lda     (p),y
        ldy     #0
        sta     (q),y
        jmp     @adv
@ram:   lda     #$5A
        sta     (q),y
        cmp     (q),y
        bne     @bad
        lda     #$A7
        sta     (q),y
        cmp     (q),y
        bne     @bad
        beq     @adv
@bad:   pha
        lda     num
        jsr     hex
        say     " "
        pla
        jsr     hex
        say     " BAD"
@end:   jmp     @end
@pass:  say     "PASS"
        jmp     @end
num:    .byte   0
        .segment "TABLE"
table:
        .segment "HEAD"
        .word   run
        .byte   0, 4
        .word   init
