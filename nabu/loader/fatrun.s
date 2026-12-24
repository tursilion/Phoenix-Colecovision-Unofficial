; The inner loop of pf_extents() for FAT32: follows the links of a file's
; consecutive clusters through a FAT sector (cc65's 32-bit arithmetic is
; far too slow for this, cluster by cluster).
;
; In:  fr_ptr = the FAT entry of cluster fr_clst, fr_n = entries to look at
; Out: A = how many entries held "the next cluster" (fr_clst + 1); fr_clst
;      is the last of those clusters (the one whose entry broke the run, or
;      the last looked at)

        .export     _fat32_run, _fr_clst, _fr_n, _fr_ptr
        .importzp   ptr1

        .bss
_fr_clst: .res 4
_fr_n:    .res 1
_fr_ptr:  .res 2

        .code

_fat32_run:
        lda     _fr_ptr
        sta     ptr1
        lda     _fr_ptr+1
        sta     ptr1+1
        ldx     #0
@loop:  cpx     _fr_n
        beq     @done
        inc     _fr_clst                ; clst + 1, taken back if no match
        bne     @cmp
        inc     _fr_clst+1
        bne     @cmp
        inc     _fr_clst+2
        bne     @cmp
        inc     _fr_clst+3
@cmp:   ldy     #0
        lda     (ptr1),y
        cmp     _fr_clst
        bne     @undo
        iny
        lda     (ptr1),y
        cmp     _fr_clst+1
        bne     @undo
        iny
        lda     (ptr1),y
        cmp     _fr_clst+2
        bne     @undo
        iny
        lda     (ptr1),y
        and     #$0F
        cmp     _fr_clst+3
        bne     @undo
        inx
        clc
        lda     ptr1
        adc     #4
        sta     ptr1
        bcc     @loop
        inc     ptr1+1
        bra     @loop
@undo:  lda     _fr_clst                ; clst - 1
        bne     @u0
        lda     _fr_clst+1
        bne     @u1
        lda     _fr_clst+2
        bne     @u2
        dec     _fr_clst+3
@u2:    dec     _fr_clst+2
@u1:    dec     _fr_clst+1
@u0:    dec     _fr_clst
@done:  txa
        ldx     #0
        rts

; The same for FAT16 (2-byte entries; fr_n up to 255)

        .export     _fat16_run

        .code

_fat16_run:
        lda     _fr_ptr
        sta     ptr1
        lda     _fr_ptr+1
        sta     ptr1+1
        ldx     #0
@loop:  cpx     _fr_n
        beq     @done
        inc     _fr_clst                ; clst + 1, taken back if no match
        bne     @cmp
        inc     _fr_clst+1
@cmp:   lda     (ptr1)
        cmp     _fr_clst
        bne     @undo
        ldy     #1
        lda     (ptr1),y
        cmp     _fr_clst+1
        bne     @undo
        inx
        clc
        lda     ptr1
        adc     #2
        sta     ptr1
        bcc     @loop
        inc     ptr1+1
        bra     @loop
@undo:  lda     _fr_clst                ; clst - 1
        bne     @u0
        dec     _fr_clst+1
@u0:    dec     _fr_clst
@done:  txa
        ldx     #0
        rts
