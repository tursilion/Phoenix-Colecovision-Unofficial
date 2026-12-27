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
        .ascii  "PHOENIX SID TEST "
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

; void cru(u16 base): a CRU bit written (0)
        .globl  cru
cru:
        mov     r12, r0
        mov     r1, r12
        sbz     0
        mov     r0, r12
        b       *r11

; void crurd(u16 base): a CRU bit read
        .globl  crurd
crurd:
        mov     r12, r0
        mov     r1, r12
        tb      0
        mov     r0, r12
        b       *r11
