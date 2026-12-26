; The end of every 4K page of a 5200 test cartridge (cart.s is the computers').
; It goes through gen.py's table, like cart.s, and then shows what the controllers do:
; pots 0-3, triggers 1 and 2, and for each controller its key and upper button.
SCREEN = $1000
RAM    = $2000
p      = $D0
q      = $D2
pos    = $D4
sel    = $D5
        .export table
        .segment "PAGE"                 ; (runs at BC00)
        .assert * = $BC00, error
run:    ldx     #0
@1:     lda     $BD00,x                 ; (from BFC0 on this changes a Super Cart's bank:
        sta     RAM,x                   ; every one has this page)
        lda     $BE00,x
        sta     RAM+$100,x
        lda     $BF00,x
        sta     RAM+$200,x
        inx
        bne     @1
        jmp     RAM

        .segment "RAMCODE"              ; (from BD00, runs at 2000)
        sei
        cld
        ldx     #$FF
        txs
        lda     #0
        sta     $D40E                   ; NMIEN
        sta     $E80E                   ; IRQEN
        sta     pos
        sta     $58                     ; for the testbench: here is the screen
        lda     #>SCREEN
        sta     $59
        lda     #0
        tax
@2:     sta     SCREEN,x
        sta     SCREEN+$100,x
        sta     SCREEN+$200,x
        sta     SCREEN+$2C0,x
        inx
        bne     @2
        lda     #<dlist
        sta     $D402
        lda     #>dlist
        sta     $D403
        lda     #$22
        sta     $D400
        lda     #$F8                    ; the characters are in the BIOS
        sta     $D409
        lda     #2
        sta     $D401
        lda     #$0E
        sta     $C017
        lda     #$94
        sta     $C018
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
        ldy     #0
        lda     (p),y
        beq     @pass
        cmp     #1
        beq     @read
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
@bad:   pha
        lda     q+1
        jsr     hex
        pla
        jsr     hex
        ldx     #bad-pass
        .byte   $2C
@pass:  ldx     #0
@3:     lda     pass,x
        beq     @io
        jsr     putc
        inx
        bne     @3

@io:    lda     #2                      ; the keys' scan without debouncing, like the BIOS:
        sta     $E80F                   ; a key is at four places of it
        lda     #0
        sta     sel
@frame: lda     sel                     ; whose keypad, and the sticks are on
        ora     #4
        sta     $C01F
        sta     $E80B                   ; POTGO
        ldx     #4                      ; four frames for the keys
@4:     lda     #0                      ; forget the key's interrupt (they are off in the CPU)
        sta     $E80E
        lda     #$40
        sta     $E80E
@4a:    lda     $D40B
        bne     @4a
@5:     lda     $D40B
        beq     @5
        dex
        bne     @4
        lda     #80
        sta     pos
        ldx     #0
@6:     lda     $E800,x
        jsr     hex
        jsr     space
        inx
        cpx     #4
        bne     @6
        lda     $C010
        jsr     hex
        jsr     space
        lda     $C011
        jsr     hex
        ldx     sel
        lda     where,x
        sta     pos
        lda     $E80E                   ; a key: its code / 2, or 99
        and     #$40
        bne     @none
        lda     $E809
        lsr     a
        and     #15
        .byte   $2C
@none:  lda     #$99
        jsr     hex
        jsr     space
        lda     $E80F
        and     #8                      ; 0: the upper button
        jsr     hex
        lda     sel
        eor     #1
        sta     sel
        jmp     @frame

hex:    pha
        lsr     a
        lsr     a
        lsr     a
        lsr     a
        jsr     digit
        pla
        and     #15
digit:  cmp     #10
        bcc     @1
        adc     #6
@1:     adc     #'0'
putc:   sec
        sbc     #$20
        ldy     pos
        sta     SCREEN,y
        inc     pos
        rts
space:  inc     pos
        rts

where:  .byte   120, 160
pass:   .byte   "C52 PASS", 0
bad:    .byte   " BAD", 0
dlist:  .byte   $70, $70, $70, $42
        .word   SCREEN
        .res    23, 2
        .byte   $41
        .word   dlist
        .segment "TABLE"
table:
        .segment "HEAD"
        .byte   0, 0, 0, $FF            ; BFFD = FF: no title, begin at once
        .word   run
