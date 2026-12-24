; Phoenix ADAM net CPU startup.
;
; reset: power-on (and the reset button); runs main(), which never returns.
; The core gives this CPU no interrupts.

        .export     __STARTUP__ : absolute = 1
        .import     zerobss, copydata, _main
        .import     __CSTACK_START__, __CSTACK_SIZE__

        .include    "zeropage.inc"

        .segment    "STARTUP"

reset:  sei
        cld
        ldx     #$FF
        txs
        lda     #<(__CSTACK_START__ + __CSTACK_SIZE__)
        sta     sp
        lda     #>(__CSTACK_START__ + __CSTACK_SIZE__)
        sta     sp+1
        jsr     zerobss
        jsr     copydata
        jsr     _main
@hang:  jmp     @hang

irq:    rti

        .segment    "VECTORS"
        .word       irq, reset, irq
