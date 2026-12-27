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
        .ascii  "PHOENIX PAGE TEST"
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

; void bank(u16 page): 12 bits in the address, 4 (Gigacart) in the data
        .globl  bank
bank:
        mov     r1, r2
        srl     r2, 4                   ; page >> 12 in the high byte
        andi    r2, 0x0F00
        andi    r1, 0x0FFF
        a       r1, r1
        mov     r2, @0x6000(r1)
        b       *r11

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
