; ADLIB.COM - Adlib check for the Phoenix PC/XT.
;  1. the usual Adlib detection (OPL2 timer 1 status), like games do
;  2. plays "Ode to Joy" with a bass line on two FM channels until a key
;     is pressed
; nasm -f bin adlib.asm -o adlib.com
        org     100h
        cpu     186
start:
        mov     dx, msg_title
        call    puts
        ; detection
        mov     ax, 0460h               ; reset both timers
        call    opl
        mov     ax, 0480h               ; reset the IRQ
        call    opl
        mov     dx, 388h
        in      al, dx
        mov     bl, al                  ; status 1
        mov     ax, 02ffh               ; timer 1 = 0FFh
        call    opl
        mov     ax, 0421h               ; start timer 1
        call    opl
        mov     cx, 200                 ; wait over 80us
det1:   in      al, dx
        loop    det1
        in      al, dx
        mov     bh, al                  ; status 2
        mov     ax, 0460h
        call    opl
        mov     ax, 0480h
        call    opl
        and     bx, 0e0e0h
        cmp     bx, 0c000h
        mov     dx, msg_found
        je      det2
        mov     dx, msg_none
det2:   call    puts
        mov     dx, msg_play
        call    puts

        ; clear all registers
        mov     ah, 1
clr:    xor     al, al
        call    opl
        inc     ah
        cmp     ah, 0f6h
        jb      clr
        mov     ax, 0120h               ; waveform select on
        call    opl
        ; channel 0: melody (operators 0 and 3)
        mov     si, inst_lead
        mov     bl, 0
        call    setinst
        mov     ax, 0c00ah              ; feedback 5, FM
        call    opl
        ; channel 1: bass (operators 1 and 4)
        mov     si, inst_bass
        mov     bl, 1
        call    setinst
        mov     ax, 0c106h
        call    opl

play:
        mov     si, song
note:
        lodsw                           ; melody F-number + block (0 = end)
        test    ax, ax
        jz      play
        mov     di, ax
        lodsw                           ; bass
        mov     bp, ax
        lodsb                           ; length in ticks
        mov     cl, al
        ; keys off, set, keys on
        mov     ax, 0b000h
        call    opl
        mov     ax, 0b100h
        call    opl
        mov     ax, di
        mov     ah, 0a0h
        call    opl
        mov     ax, di
        mov     al, ah
        or      al, 20h
        mov     ah, 0b0h
        call    opl
        mov     ax, bp
        mov     ah, 0a1h
        call    opl
        mov     ax, bp
        mov     al, ah
        or      al, 20h
        mov     ah, 0b1h
        call    opl
        ; wait CL ticks or a key
        push    ds
        push    0
        pop     ds
        mov     dx, [046ch]
wt:     mov     ah, 1
        int     16h
        jnz     stop
        mov     ax, [046ch]
        sub     ax, dx
        cmp     al, cl
        jb      wt
        pop     ds
        jmp     note
stop:
        pop     ds
        xor     ah, ah
        int     16h
        mov     ax, 0b000h
        call    opl
        mov     ax, 0b100h
        call    opl
        mov     dx, msg_bye
        call    puts
        ret

; instrument at SI (modulator 20/40/60/80/E0, carrier 20/40/60/80/E0) on
; channel BL (operator offsets BL and BL+3)
setinst:
        mov     di, opregs
        mov     cx, 5
si1:    mov     ah, [di]
        add     ah, bl
        lodsb
        call    opl
        inc     di
        loop    si1
        mov     di, opregs
        mov     cx, 5
si2:    mov     ah, [di]
        add     ah, bl
        add     ah, 3
        lodsb
        call    opl
        inc     di
        loop    si2
        ret

; AH = register, AL = value (with the delays an Adlib needs)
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

puts:
        mov     ah, 9
        int     21h
        ret

opregs    db 20h, 40h, 60h, 80h, 0e0h
;               20   40   60   80   E0     20   40   60   80   E0
inst_lead db 01h, 1ah, 0f2h, 53h, 00h,  01h, 00h, 0f3h, 74h, 00h
inst_bass db 01h, 12h, 0f5h, 0a7h, 00h, 01h, 00h, 0f5h, 0a7h, 00h

; F-numbers with the block in bits 10-12 (block 4 = melody, block 2 = bass)
C4 equ 159h + (4 << 10)
D4 equ 183h + (4 << 10)
E4 equ 1b2h + (4 << 10)
F4 equ 1cch + (4 << 10)
G4 equ 205h + (4 << 10)
C2 equ 159h + (2 << 10)
G2 equ 205h + (2 << 10)
F2 equ 1cch + (2 << 10)

%macro N 3
        dw      %1, %2
        db      %3
%endmacro
song:
        N E4, C2, 5
        N E4, C2, 5
        N F4, C2, 5
        N G4, C2, 5
        N G4, G2, 5
        N F4, G2, 5
        N E4, G2, 5
        N D4, G2, 5
        N C4, F2, 5
        N C4, F2, 5
        N D4, F2, 5
        N E4, F2, 5
        N E4, C2, 8
        N D4, G2, 3
        N D4, G2, 9
        N E4, C2, 5
        N E4, C2, 5
        N F4, C2, 5
        N G4, C2, 5
        N G4, G2, 5
        N F4, G2, 5
        N E4, G2, 5
        N D4, G2, 5
        N C4, F2, 5
        N C4, F2, 5
        N D4, F2, 5
        N E4, F2, 5
        N D4, G2, 8
        N C4, C2, 3
        N C4, C2, 12
        dw      0

msg_title db 'Adlib test for the Phoenix PC/XT', 13, 10, '$'
msg_found db 'Adlib detected', 13, 10, '$'
msg_none  db 'No Adlib found!', 13, 10, '$'
msg_play  db 'Playing - press a key to stop', 13, 10, '$'
msg_bye   db 'Done', 13, 10, '$'
