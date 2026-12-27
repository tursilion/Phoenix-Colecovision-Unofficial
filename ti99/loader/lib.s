; Start-up, entry and exit of the overlay, and the routines that C is not
; right for.  (GNU assembler for the 9900.)

        .equ    CWS,    0xC100          ; C's workspace
        .equ    LWS,    0xC120          ; the TI's WP, PC, ST after LOAD
        .equ    STACK,  0xFFF8

        .section .vectors,"ax"
        .globl  start
        .byte   0xC1, 0x00              ; reset: CWS.  (.word swaps the bytes
        .word   start                   ; of a constant, not of an address)
        .byte   0xC1, 0x20              ; LOAD (read at FFFC): LWS
        .word   load

        .text
        .even
start:
        li      r10, STACK
        li      r1, __data_start        ; initial values
        li      r2, __data_end
        li      r3, __data_load
        jmp     2f
1:
        mov     *r3+, *r1+
2:
        c       r1, r2
        jl      1b
        li      r1, __bss_start
        li      r2, __bss_end
        jmp     4f
3:
        clr     *r1+
4:
        c       r1, r2
        jl      3b
        jmp     run

load:
        lwpi    CWS                     ; the TI is stopped
        li      r10, STACK
run:
        bl      @menu                   ; 0: go on, else reset the TI
        mov     r1, r1
        jne     reset
        lwpi    LWS
        clr     @0x7814                 ; why: done
        mov     @0x7816, r0             ; (any write arms the exit)
        clr     @0x7816
        rtwp
reset:
        clr     @0x7818
        jmp     .

; void spi_read_block(u8 *dst)
        .globl  spi_read_block
spi_read_block:
        mov     @0x7802, r0             ; start the first word
        li      r2, 0x7802
        li      r0, 51                  ; 255 words, 5 at a time
1:
        mov     *r2, *r1+
        mov     *r2, *r1+
        mov     *r2, *r1+
        mov     *r2, *r1+
        mov     *r2, *r1+
        dec     r0
        jne     1b
        mov     @0x7800, *r1            ; the last: no more after it
        b       *r11

; void spi_write_block(const u8 *src)
        .globl  spi_write_block
spi_write_block:
        li      r2, 0x7806
        li      r0, 64
1:
        mov     *r1+, *r2
        mov     *r1+, *r2
        mov     *r1+, *r2
        mov     *r1+, *r2
        dec     r0
        jne     1b
        b       *r11

; void fill(void *dst, u16 words, u16 value)
        .globl  fill
fill:
        mov     r3, *r1+
        dec     r2
        jne     fill
        b       *r11

; void *memcpy(void *dst, const void *src, u16 n) and memset, for the compiler
        .globl  memcpy
memcpy:
        mov     r1, r0
        mov     r3, r3
        jeq     2f
1:
        movb    *r2+, *r0+
        dec     r3
        jne     1b
2:
        b       *r11
        .globl  memset
memset:
        mov     r1, r0
        swpb    r2
        mov     r3, r3
        jeq     2f
1:
        movb    r2, *r0+
        dec     r3
        jne     1b
2:
        b       *r11

; u32 >> n (value R1:R2, count R3).  The compiler's own (gcc patch 1.35,
; lib1funcs.asm: __lshrsi3, and __ashrsi3 for signed ones) is wrong for
; counts below 16: it moves the low word's bits down into the low word
; instead of the high word's ("mov r2, r15" for "mov r1, r15").  No signed
; version here: the loader has no use for one, and the Makefile checks that
; neither is linked from the library.
        .globl  __lshrsi3
__lshrsi3:
        mov     r3, r0
        jeq     3f
        ci      r0, 16
        jhe     2f
        srl     r2, 0
        mov     r1, r3
        srl     r1, 0
        neg     r0                      ; (the shift uses its low 4 bits)
        sla     r3, 0
        soc     r3, r2
        b       *r11
2:
        mov     r1, r2
        clr     r1
        ai      r0, -16
        jeq     3f
        srl     r2, 0
3:
        b       *r11
