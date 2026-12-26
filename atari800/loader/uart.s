; The serial bus, from the disk drives' side.
;
; unsigned char __fastcall__ uart_recv(unsigned char *dst);
;     u_len bytes (0: 256) and their checksum: 1, or 0 after an error or 0.1s
;     without a byte
; void __fastcall__ uart_send(const unsigned char *src);
;     u_len bytes (0: 256) and their checksum
; void __fastcall__ uart_byte(unsigned char b);
; void __fastcall__ wait_lines(unsigned char n);    n x 32us

        .export     _uart_recv, _uart_send, _uart_byte, _wait_lines, _u_len
        .importzp   ptr1, tmp1, tmp2, tmp3

DATA  = $8815
STAT  = $8816
LINES = $880E

        .bss
_u_len: .res    1

        .code

; A byte: C clear, in A.  C set: none.  Keeps Y.
get:    lda     #40
        sta     tmp3
        ldx     #0
@wait:  lda     STAT
        lsr
        bcs     @got
        dex
        bne     @wait
        dec     tmp3
        bne     @wait
        sec
        rts
@got:   lda     DATA
        clc
        rts

add:    clc                             ; to the checksum
        adc     tmp1
        adc     #0
        sta     tmp1
        rts

_uart_recv:
        sta     ptr1
        stx     ptr1+1
        ldy     #0
        sty     tmp1
@loop:  jsr     get
        bcs     @bad
        sta     (ptr1),y
        jsr     add
        iny
        cpy     _u_len
        bne     @loop
        jsr     get
        bcs     @bad
        cmp     tmp1
        bne     @bad
        lda     STAT
        and     #4
        bne     @bad
        lda     #1
        ldx     #0
        rts
@bad:   lda     #0
        tax
        rts

_uart_send:
        sta     ptr1
        stx     ptr1+1
        ldy     #0
        sty     tmp1
@loop:  lda     (ptr1),y
        jsr     add
        lda     (ptr1),y
        jsr     _uart_byte
        iny
        cpy     _u_len
        bne     @loop
        lda     tmp1
_uart_byte:
        pha
@wait:  lda     STAT
        and     #$12                    ; (nothing takes it while the bus is in reset)
        cmp     #$12
        beq     @wait
        pla
        sta     DATA
        rts

_wait_lines:
        tax
        beq     @done
@next:  lda     LINES
@same:  cmp     LINES
        beq     @same
        dex
        bne     @next
@done:  rts
