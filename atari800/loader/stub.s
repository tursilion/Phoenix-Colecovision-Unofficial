; The code the Atari sees in the page D1xx: main.c puts it into the SRAM and patches
; it (native, poke_d, poke_a).
;
; $D1F0 W: a request for the I/O processor; bit 7 is 1 until it is done
; $D1F1 R: its answer

        .export _stub, _stub_size

REQ    = $D1F0
ANSWER = $D1F1

        .rodata
_stub:
        .org    $D100
        jmp     sio                     ; D100: from SIOV
native: jmp     $0000                   ; D103: the OS's own SIO routine
poke:   lda     #0                      ; D106: a byte for D0xx-D7xx
        sta     $D000                   ; D108

; D10B: load a program (from the boot sector that the I/O processor makes up)
xex:    lda     #2
        sta     REQ
@wait:  bit     REQ
        bmi     @wait
        lda     ANSWER
        beq     init
        cmp     #2
        beq     poke
        jsr     run
@end:   jmp     @end
run:    jmp     ($02E0)
init:   jsr     @init
        jmp     xex
@init:  jmp     ($02E2)

; The answer is the status of the operation (Y, DSTATS), or 0: use the serial bus
sio:    lda     #1
        sta     REQ
@wait:  bit     REQ
        bmi     @wait
        ldy     ANSWER
        beq     native
        sty     $0303
        cpy     #0                      ; (N is the status's bit 7)
        rts
        .reloc
_stub_size:
        .byte   <(_stub_size - _stub)
