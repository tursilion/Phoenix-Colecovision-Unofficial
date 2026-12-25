; Phoenix C64 loader startup.
;
; reset: power-on; main() starts the machine and never returns.
; nmi:   the core stopped the C64 and the 1541, and this is the 1541's CPU,
;        already in the loader's map (so in the loader's zero page and stack).
;        The PC and P the NMI pushed are in the 1541's own page 1, seen here
;        through the SRAM window; they go onto the loader's stack for the RTI,
;        after which the core switches the map back.

        .export     __STARTUP__ : absolute = 1
        .import     zerobss, copydata, _main, _nmi_main
        .import     __CSTACK_START__, __CSTACK_SIZE__

        .include    "zeropage.inc"

L_BANK   = $8807
L_RETURN = $880C
DRVPAGE1 = $6100                ; SRAM 1C100 in the window
DRVBANK  = $0E                  ; 1C000 / 2000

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
        lda     #DRVBANK
        sta     L_BANK
        ldx     save_s
        txs
        ldy     #3
@copy:  inx
        lda     DRVPAGE1,x
        sta     $0100,x
        dey
        bne     @copy
        sta     L_RETURN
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
