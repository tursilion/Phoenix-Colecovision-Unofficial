; TEST13.COM - MCGA and Adlib check for the Phoenix PC/XT simulation.
;  1. prints the INT 10h AX=1A00h display code (MCGA colour = 0C)
;  2. mode 13h: 256 vertical colour bars (colour = x * 4 / 5), a white
;     frame, DAC entry 1 set to orange through INT 10h AX=1010h, a box
;     drawn with INT 10h AH=0Ch, text with AH=0Eh
;  3. an Adlib note (F-number 198h, block 4: 309.5Hz) for about a second
;  4. back to mode 3, prints "done"
; nasm -f bin test13.asm -o test13.com
        org     100h
        cpu     186
start:
        mov     ax, 1a00h
        int     10h
        push    bx
        mov     dx, msg_dcc
        mov     ah, 9
        int     21h
        pop     ax
        call    hexbyte
        mov     dx, msg_crlf
        mov     ah, 9
        int     21h

        mov     ax, 0013h
        int     10h
        ; colour bars
        push    0a000h
        pop     es
        xor     di, di
        xor     dx, dx                  ; y
row:
        xor     cx, cx                  ; x
col:
        mov     ax, cx
        shl     ax, 2
        mov     bl, 5
        div     bl                      ; al = x * 4 / 5
        stosb
        inc     cx
        cmp     cx, 320
        jb      col
        inc     dx
        cmp     dx, 200
        jb      row
        ; white frame: top and bottom lines with colour 15
        xor     di, di
        mov     cx, 320
        mov     al, 15
        rep     stosb
        mov     di, 199*320
        mov     cx, 320
        rep     stosb
        ; DAC 1 = orange via INT 10h
        mov     ax, 1010h
        mov     bx, 1
        mov     dh, 63
        mov     ch, 32
        mov     cl, 0
        int     10h
        ; box of colour 1 with AH=0Ch at 100..139, 60..99
        mov     dx, 60
boxy:
        mov     cx, 100
boxx:
        mov     ax, 0c01h
        xor     bx, bx
        int     10h
        inc     cx
        cmp     cx, 140
        jb      boxx
        inc     dx
        cmp     dx, 100
        jb      boxy
        ; text
        mov     ah, 2
        xor     bh, bh
        mov     dx, 0c0ah               ; row 12, column 10
        int     10h
        mov     si, msg_13
txt:
        lodsb
        test    al, al
        jz      txtdone
        mov     ah, 0eh
        mov     bl, 14
        int     10h
        jmp     txt
txtdone:
        ; Adlib: channel 0, 309.5Hz
        mov     ax, 2001h               ; reg 20: multiple 1
        call    opl
        mov     ax, 4010h               ; reg 40: level
        call    opl
        mov     ax, 60f0h               ; attack 15, decay 0
        call    opl
        mov     ax, 8077h               ; sustain 7, release 7
        call    opl
        mov     ax, 2301h               ; carrier
        call    opl
        mov     ax, 4300h
        call    opl
        mov     ax, 63f0h
        call    opl
        mov     ax, 8377h
        call    opl
        mov     ax, 0a098h              ; F-number low
        call    opl
        mov     ax, 0b031h              ; key on, block 4, F-number high
        call    opl
        ; wait 18 ticks (about a second)
        push    0
        pop     ds
        mov     ax, [046ch]
        add     ax, 18
tickwait:
        cmp     ax, [046ch]
        jne     tickwait
        push    cs
        pop     ds
        mov     ax, 0b011h              ; key off
        call    opl
        mov     ax, 0003h
        int     10h
        mov     dx, msg_done
        mov     ah, 9
        int     21h
        ret

; AH = register, AL = value
opl:
        push    ax
        push    cx
        push    dx
        mov     dx, 388h
        xchg    al, ah
        out     dx, al
        mov     cx, 6
d1:     in      al, dx
        loop    d1
        inc     dx
        mov     al, ah
        out     dx, al
        dec     dx
        mov     cx, 35
d2:     in      al, dx
        loop    d2
        pop     dx
        pop     cx
        pop     ax
        ret

hexbyte:
        push    ax
        shr     al, 4
        call    hexdig
        pop     ax
        and     al, 15
hexdig:
        add     al, '0'
        cmp     al, '9'
        jbe     hd1
        add     al, 7
hd1:
        mov     dl, al
        mov     ah, 2
        int     21h
        ret

msg_dcc  db 'Display code: $'
msg_crlf db 13, 10, '$'
msg_done db 'TEST13 done', 13, 10, '$'
msg_13   db 'MCGA mode 13h', 0
