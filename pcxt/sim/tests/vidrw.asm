; VIDRW.COM - read back mode 13h video memory in every way a blitter does,
; and count the bytes that come back wrong.  A pattern is kept in RAM; each
; test writes it to the screen one way and compares it another way.
; nasm -f bin vidrw.asm -o vidrw.com
        org     100h
        cpu     186
PASSES  equ     4
start:
        mov     ax, cs
        add     ax, 1000h
        mov     [bufseg], ax
        mov     ax, 13h
        int     10h
        mov     byte [pass], 0
pass_lp:
        call    fill_buf
        ; 1: byte writes, byte reads
        call    clear
        push    ds
        mov     ds, [bufseg]
        xor     si, si
        push    0a000h
        pop     es
        xor     di, di
        mov     cx, 64000
        rep     movsb
        pop     ds
        mov     ax, 0a000h
        xor     si, si
        mov     dx, [bufseg]
        xor     di, di
        mov     cx, 64000
        call    cmp_b
        add     [err1], bx
        ; 2: word writes, word reads at odd addresses
        call    clear
        push    ds
        mov     ds, [bufseg]
        xor     si, si
        push    0a000h
        pop     es
        xor     di, di
        mov     cx, 32000
        rep     movsw
        pop     ds
        mov     ax, 0a000h
        mov     si, 1
        mov     dx, [bufseg]
        mov     di, 1
        mov     cx, 31999
        call    cmp_w
        add     [err2], bx
        ; 3: screen to screen, bytes, to an odd place
        push    ds
        push    0a000h
        pop     ds
        push    ds
        pop     es
        xor     si, si
        mov     di, 32001
        mov     cx, 31999
        rep     movsb
        pop     ds
        mov     ax, 0a000h
        mov     si, 32001
        mov     dx, [bufseg]
        xor     di, di
        mov     cx, 31999
        call    cmp_b
        add     [err3], bx
        ; 4: screen to screen, words from an odd place (rows of a sprite)
        call    clear
        push    ds
        mov     ds, [bufseg]
        xor     si, si
        push    0a000h
        pop     es
        xor     di, di
        mov     cx, 32000
        rep     movsw
        push    es
        pop     ds
        mov     si, 1
        mov     di, 32000
        mov     cx, 15999
        rep     movsw
        pop     ds
        mov     ax, 0a000h
        mov     si, 32000
        mov     dx, [bufseg]
        mov     di, 1
        mov     cx, 31998
        call    cmp_b
        add     [err4], bx
        ; 5: read-modify-write (OR / XOR sprites): screen ^= 55h, twice
        call    clear
        push    ds
        mov     ds, [bufseg]
        xor     si, si
        push    0a000h
        pop     es
        xor     di, di
        mov     cx, 32000
        rep     movsw
        pop     ds
        push    ds
        push    0a000h
        pop     ds
        xor     bx, bx
        mov     cx, 64000
x1:     xor     byte [bx], 55h
        inc     bx
        loop    x1
        xor     bx, bx
        mov     cx, 32000
x2:     xor     word [bx+1], 5555h      ; odd words
        add     bx, 2
        loop    x2
        pop     ds
        ; byte 0 is ^55h, the rest are back
        push    0a000h
        pop     es
        xor     byte [es:0], 55h
        mov     ax, 0a000h
        xor     si, si
        mov     dx, [bufseg]
        xor     di, di
        mov     cx, 63999
        call    cmp_b
        add     [err5], bx
        inc     byte [pass]
        cmp     byte [pass], PASSES
        jb      pass_lp

        mov     ax, 3
        int     10h
        mov     dx, msg_title
        mov     ah, 9
        int     21h
        mov     si, err1
        mov     bx, msg_t
        mov     cx, 5
rep_lp:
        mov     dx, bx
        mov     ah, 9
        int     21h
        lodsw
        call    print_dec
        mov     dx, msg_crlf
        mov     ah, 9
        int     21h
        add     bx, 32
        loop    rep_lp
        mov     ax, 4c00h
        int     21h

; buffer = LFSR bytes, a new sequence each pass
fill_buf:
        push    es
        mov     es, [bufseg]
        xor     di, di
        mov     ax, [seed]
        mov     cx, 64000
fb1:    shr     ax, 1
        jnc     fb2
        xor     ax, 0b400h
fb2:    stosb
        loop    fb1
        mov     [seed], ax
        pop     es
        ret

clear:
        push    es
        push    0a000h
        pop     es
        xor     di, di
        xor     ax, ax
        mov     cx, 32000
        rep     stosw
        pop     es
        ret

; compare CX bytes AX:SI with DX:DI, BX = bytes that differ
cmp_b:
        push    ds
        push    es
        mov     ds, ax
        mov     es, dx
        xor     bx, bx
        cld
cb1:    repe    cmpsb
        je      cb2
        inc     bx
        jcxz    cb2
        jmp     cb1
cb2:    pop     es
        pop     ds
        ret

; the same with CX words
cmp_w:
        push    ds
        push    es
        mov     ds, ax
        mov     es, dx
        xor     bx, bx
        cld
cw1:    repe    cmpsw
        je      cw2
        inc     bx
        jcxz    cw2
        jmp     cw1
cw2:    pop     es
        pop     ds
        ret

; AX in decimal
print_dec:
        push    bx
        push    cx
        mov     bx, 10
        xor     cx, cx
pd1:    xor     dx, dx
        div     bx
        push    dx
        inc     cx
        test    ax, ax
        jnz     pd1
pd2:    pop     dx
        add     dl, '0'
        mov     ah, 2
        int     21h
        loop    pd2
        pop     cx
        pop     bx
        ret

seed    dw      0ace1h
bufseg  dw      0
pass    db      0
err1    dw      0
err2    dw      0
err3    dw      0
err4    dw      0
err5    dw      0
msg_title db    'VIDRW: wrong bytes reading back video memory (4 passes)', 13, 10, '$'
%macro tmsg 1
%%s:    db      %1, '$'
        times   32-($-%%s) db 0
%endmacro
msg_t:  tmsg    'byte write, byte read:        '
        tmsg    'word write, odd word read:    '
        tmsg    'screen to screen bytes:       '
        tmsg    'screen to screen odd words:   '
        tmsg    'xor bytes and odd words:      '
msg_crlf db     13, 10, '$'
