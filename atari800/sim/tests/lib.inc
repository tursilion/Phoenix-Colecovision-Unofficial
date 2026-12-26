; Shared by the test programs: text on the OS's screen (SAVMSC)
SAVMSC = $58
ptr    = $CB
pos    = $CD
tmp    = $CE

; Print the string after the JSR (ASCII, 0 at the end) at pos in row 2
.macro  say     s
        jsr     print
        .byte   s, 0
.endmacro

print:  pla
        sta     ptr
        pla
        sta     ptr+1
@next:  inc     ptr
        bne     @1
        inc     ptr+1
@1:     ldy     #0
        lda     (ptr),y
        beq     @done
        jsr     putc
        jmp     @next
@done:  lda     ptr+1
        pha
        lda     ptr
        pha
        rts

putc:   cmp     #$60
        bcs     @2
        sec
        sbc     #$20
@2:     pha
        lda     pos
        clc
        adc     #82
        tay
        pla
        sta     (SAVMSC),y
        inc     pos
        rts

hex:    pha
        lsr
        lsr
        lsr
        lsr
        jsr     @1
        pla
        and     #15
@1:     cmp     #10
        bcc     @2
        adc     #6
@2:     adc     #$30
        jmp     putc
