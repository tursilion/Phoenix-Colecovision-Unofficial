; Phoenix MSX loader start-up (the overlay's ROM; see ../rtl/msx_phoenix.v).
;
; 0000: reset.  Power-on (or the reset button): clear the RAM, main().  Any
;       other reset of the MSX: warm().  Both return to start the MSX at 0.
; 0066: the MSX called (an OUT to port 2F), or the menu was asked for:
;       service(), with the MSX's registers saved at REGS (msx.h).

        .module crt0
        .globl  _main, _warm, _service

WHY     = 0x0A
RET_LO  = 0x0B
RET_HI  = 0x0C
LEAVE   = 0x0D
SAVE_SP = 0xFFF8
REG_TOP = 0xFFF8

        .area   _HEADER (ABS)
        .org    0x0000
        di
        ld      sp, #0xFFE0
        jp      init

        .org    0x0066
        ld      (SAVE_SP), sp
        ld      sp, #REG_TOP
        push    af
        push    bc
        push    de
        push    hl
        push    ix
        push    iy
        ex      af, af'
        exx
        push    af
        push    bc
        push    de
        push    hl
        call    _service
        pop     hl
        pop     de
        pop     bc
        pop     af
        exx
        ex      af, af'
        pop     iy
        pop     ix
        pop     hl
        pop     de
        pop     bc
        pop     af
        ld      sp, (SAVE_SP)
        out     (LEAVE), a
        retn                    ; to the MSX

init:
        in      a, (WHY)
        and     a, #0x04
        jr      z, 1$
        ld      hl, #0xC000     ; clear the RAM (the C globals start at 0)
        ld      de, #0xC001
        ld      bc, #0x3F00
        ld      (hl), #0
        ldir
        call    gsinit
        out     (WHY), a
        call    _main
        jr      2$
1$:     out     (WHY), a
        call    _warm
2$:     xor     a, a
        out     (RET_LO), a
        out     (RET_HI), a
        ld      sp, #0xF000     ; (what a reset leaves doesn't matter)
        out     (LEAVE), a
        retn

        .area   _HOME
        .area   _CODE
        .area   _INITIALIZER
        .area   _GSINIT
gsinit::
        ld      bc, #l__INITIALIZER
        ld      a, b
        or      a, c
        jr      z, 3$
        ld      de, #s__INITIALIZED
        ld      hl, #s__INITIALIZER
        ldir
3$:
        .area   _GSFINAL
        ret

        .area   _DATA
        .area   _INITIALIZED
        .area   _BSEG
        .area   _BSS
        .area   _HEAP
