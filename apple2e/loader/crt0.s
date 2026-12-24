; Phoenix Apple IIe loader startup.
;
; reset: power-on (the core starts the CPU in the loader's map); runs
;        main(), which starts the Apple and never returns.
; nmi:   the core's NMI from the running Apple (disk menu, or changed
;        tracks to write back), already in the loader's map.  Saves the
;        Apple's registers, runs nmi_main() on the loader's own stack, then
;        returns to the Apple: the PC and P the NMI pushed (onto the
;        Apple's stack) are put on the loader's stack at the same place,
;        and the RTI after A2_RETURN switches the map back.

        .export     __STARTUP__ : absolute = 1
        .import     zerobss, copydata, _main, _nmi_main
        .import     __RAM_START__, __RAM_SIZE__, __CSTACK_START__, __CSTACK_SIZE__

        .include    "zeropage.inc"

A2_PUSH_P   = $A80B
A2_PUSH_PCL = $A80C
A2_PUSH_PCH = $A80D
A2_RETURN   = $A80E

        .segment    "STARTUP"

reset:  sei
        cld
        ldx     #$FF
        txs
        jsr     csp
        jsr     zerobss
        jsr     copydata
        jsr     _main
@hang:  jmp     @hang

csp:    lda     #<(__CSTACK_START__ + __CSTACK_SIZE__)
        sta     sp
        lda     #>(__CSTACK_START__ + __CSTACK_SIZE__)
        sta     sp+1
        rts

nmi:    sta     save_a
        stx     save_x
        sty     save_y
        tsx
        stx     save_s
        ldx     #$FF
        txs
        cld
        jsr     csp
        jsr     _nmi_main
        ldx     save_s
        txs
        lda     A2_PUSH_P
        sta     $0101,x
        lda     A2_PUSH_PCL
        sta     $0102,x
        lda     A2_PUSH_PCH
        sta     $0103,x
        sta     A2_RETURN
        ldy     save_y
        ldx     save_x
        lda     save_a
        rti

irq:    rti

        .bss
save_a: .res    1
save_x: .res    1
save_y: .res    1
save_s: .res    1

        .segment    "VECTORS"
        .word       nmi, reset, irq
