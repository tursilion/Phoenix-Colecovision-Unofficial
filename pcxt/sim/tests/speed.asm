; SPEED.COM - loop rate at each CPU speed level of the Phoenix PC/XT
; (port 97h: 0 = full speed ... 3 = slowest).  Counts a small loop for
; 9 timer ticks (half a second) at each level, then goes back to full speed.
; nasm -f bin speed.asm -o speed.com
        org     100h
        cpu     186
start:
        mov     dx, msg_title
        mov     ah, 9
        int     21h
        xor     bx, bx                  ; level
lvl:
        mov     al, bl
        out     97h, al
        push    0
        pop     es
        mov     ax, [es:046ch]
w0:     cmp     ax, [es:046ch]          ; start on a tick
        je      w0
        mov     ax, [es:046ch]
        add     ax, 9
        mov     [stop], ax
        xor     si, si                  ; count, low
        xor     di, di                  ; high
cnt:
        add     si, 1
        adc     di, 0
        mov     cx, 4
l1:     loop    l1
        mov     ax, [es:046ch]
        cmp     ax, [stop]
        jne     cnt
        ; print "level n: count"
        mov     dx, msg_lvl
        mov     ah, 9
        int     21h
        mov     dl, bl
        add     dl, '0'
        mov     ah, 2
        int     21h
        mov     dx, msg_colon
        mov     ah, 9
        int     21h
        mov     ax, si
        mov     dx, di
        call    pdec32
        mov     dx, msg_crlf
        mov     ah, 9
        int     21h
        inc     bx
        cmp     bx, 4
        jb      lvl
        xor     al, al
        out     97h, al
        ret

; print DX:AX in decimal
pdec32:
        mov     cx, 0
pd1:    ; DX:AX / 10
        push    ax
        mov     ax, dx
        xor     dx, dx
        mov     bp, 10
        div     bp
        mov     [hi], ax
        pop     ax
        div     bp
        push    dx                      ; digit
        inc     cx
        mov     dx, [hi]
        mov     bp, ax
        or      bp, dx
        jnz     pd1
pd2:    pop     dx
        add     dl, '0'
        mov     ah, 2
        int     21h
        loop    pd2
        ret

stop      dw 0
hi        dw 0
msg_title db 'Loop counts in half a second at each CPU speed (Ctrl+Alt+Keypad -/+ levels)', 13, 10, '$'
msg_lvl   db 'level $'
msg_colon db ': $'
msg_crlf  db 13, 10, '$'
