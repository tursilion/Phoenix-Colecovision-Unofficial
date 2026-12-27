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
        .ascii  "PHOENIX AMS TEST "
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

; u16 look(u16 *p, u16 want, u16 n): how many words of the row differ
        .globl  look
look:
        clr     r0
1:
        c       *r1+, r2
        jeq     2f
        inc     r0
2:
        ai      r2, 0x1235
        dec     r3
        jne     1b
        mov     r0, r1
        b       *r11
; void make(u16 *p, u16 first, u16 n): a row for look
        .globl  make
make:
        mov     r2, *r1+
        ai      r2, 0x1235
        dec     r3
        jne     make
        b       *r11

; void ams(u16 on): bit 0 = its registers can be reached, bit 1 = it maps
        .globl  ams
ams:
        mov     r12, r0                 ; (C's)
        li      r12, 0x1E00
        swpb    r1
        ldcr    r1, 2
        mov     r0, r12
        b       *r11
