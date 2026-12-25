; Joysticks in both ports, the second button (space), and a key after the menu was open
        .include "lib.inc"
        START
@a:     lda $DC00               ; port 2: up
        and #$1F
        cmp #$1E
        bne @a
        inc $D020
@b:     lda $DC01               ; port 1: fire and left
        and #$1F
        cmp #$0B
        bne @b
        inc $D020
        lda #0
        sta $C6
@c:     jsr $FFE4               ; the second button: a space
        cmp #' '
        bne @c
        inc $D020
@d:     jsr $FFE4
        cmp #'X'
        bne @d
        jmp pass
        LIBRARY
