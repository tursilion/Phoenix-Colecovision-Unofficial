; The REU: store, fetch, swap, compare, fixed addresses, speed
        .include "lib.inc"
        START
        sei
        lda #0
        sta $D011               ; no bad lines
        lda #$5A
        sta $DF02
        lda $DF02
        cmp #$5A
        CHECK 1
        ; a pattern at 4000-4FFF
        ldx #0
        lda #$40
        sta $FC
        lda #0
        sta $FB
        ldy #0
@p:     tya
        eor $FC
        adc #$35
        sta ($FB),y
        iny
        bne @p
        inc $FC
        lda $FC
        cmp #$50
        bne @p
        ; to the REU at 1F800 (goes on at 00000 of the 128K, in the next bank)
        jsr setup
        lda #$B0
        sta tcmd
        jsr line0
        jsr line0
        jsr tstart
        lda tcmd
        sta $DF01
        jsr tstop
        sta $02
        stx $03
        lda $DF00
        and #$60
        cmp #$40
        CHECK 2
        ; about 4096 cycles
        lda $03
        cmp #$10
        CHECK 3
        ; and back to 5000
        jsr setup
        lda #$50
        sta $DF03
        lda #$B1
        sta $DF01
        lda #$40
        sta $FC
        lda #$50
        sta $FE
        lda #0
        sta $FD
        jsr compare
        CHECK 4
        ; compare: the same, then not
        jsr setup
        lda #$50
        sta $DF03
        lda #$B3
        sta $DF01
        lda $DF00
        and #$60
        cmp #$40
        CHECK 5
        inc $5234
        lda #$B3
        sta $DF01
        lda $DF00
        and #$20
        cmp #$20
        CHECK 6
        lda $DF02               ; autoload: back at the start
        cmp #$00
        CHECK 7
        dec $5234
        ; swap 5000 (cleared) with the REU
        ldx #0
        txa
@c:     sta $5000,x
        inx
        bne @c
        jsr setup
        lda #$50
        sta $DF03
        lda #$B2
        sta $DF01
        jsr compare
        CHECK 8
        jsr setup
        lda #$60
        sta $DF03
        lda #$B1
        sta $DF01
        ldx #0
        txa
@o:     ora $6000,x
        inx
        bne @o
        cmp #0
        CHECK 9
        ; fill: a fixed REU address
        jsr setup
        lda #$70
        sta $DF03
        lda #$40
        sta $DF0A
        ldx #$77
        stx $7000
        lda #1
        sta $DF07
        lda #0
        sta $DF08
        lda #$B0
        sta $DF01
        jsr setup
        lda #$70
        sta $DF03
        lda #$B1
        sta $DF01
        lda $7FFF
        cmp #$77
        CHECK $10
        lda $7000
        cmp #$77
        CHECK $11
        lda #0
        sta $DF0A
        ; the start by a write to FF00
        jsr setup
        lda $DF00               ; (forget the last transfer's end)
        lda #$A1
        sta $DF01
        lda $DF00
        and #$40
        CHECK $12
        lda $FF00
        sta $FF00
        lda $DF00
        and #$40
        cmp #$40
        CHECK $13
        lda #$1B
        sta $D011
        jmp pass

setup:  lda #0
        sta $DF02
        sta $DF04
        sta $DF07
        lda #$40
        sta $DF03
        lda #$F8
        sta $DF05
        lda #1
        sta $DF06
        lda #$10
        sta $DF08
        rts
compare:
        lda #$40
        sta $FC
        lda #$50
        sta $FE
        lda #0
        sta $FB
        sta $FD
        tay
@l:     lda ($FB),y
        cmp ($FD),y
        bne @x
        iny
        bne @l
        inc $FC
        inc $FE
        lda $FC
        cmp #$50
        bne @l
@x:     rts
tcmd:   .byte 0
        LIBRARY
