; Test cartridge: header and start (GNU assembler for the 9900)
        .section .vectors,"ax"
        .byte   0xAA, 1, 1, 0
        .byte   0, 0
        .word   prog
        .byte   0, 0, 0, 0, 0, 0, 0, 0
prog:
        .byte   0, 0
        .word   start
        .byte   17
        .ascii  "PHOENIX CORE TEST"
        .even
        .text
        .globl  start
start:
        limi    0
        lwpi    0x8300
        li      r10, 0x83C0
        clr     @0x6000
        bl      @main
        jmp     .

; void ams(u16 on): bit 0 = its registers can be reached, bit 1 = it maps
        .globl  ams
ams:
        mov     r12, r0                 ; (C's)
        li      r12, 0x1E00
        mov     r1, r1
        swpb    r1
        ldcr    r1, 2
        mov     r0, r12
        b       *r11

; u16 timer(void): starts the 9901's timer at 3FFF, waits 1000 times round
; this loop (14 + 10 cycles in the console's 8-bit space with 2 waits a
; word more) and gives the count that is left
        .globl  timer
timer:
        clr     r12
        li      r0, 0x7FFF              ; clock mode, 3FFF
        ldcr    r0, 15
        sbz     0                       ; it runs
        li      r2, 1000
1:
        dec     r2
        jne     1b
        sbo     0                       ; the count is held
        stcr    r1, 15
        sbz     0
        srl     r1, 1
        b       *r11

; u16 rows(u16 column): the keyboard's rows, 0 = down, R12 >0006 on
; (bit 0 = CRU bit 3); column 8: Alpha Lock's line
        .globl  rows
rows:
        li      r12, 0x0024
        ci      r1, 8
        jeq     1f
        swpb    r1
        ldcr    r1, 3
        jmp     2f
1:
        sbz     3                       ; bit 21
2:
        li      r12, 0x0006
        clr     r0
        stcr    r0, 8
        li      r12, 0x0024
        sbo     3
        mov     r0, r1
        swpb    r1
        b       *r11
