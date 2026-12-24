; Minimal MBR for the simulation's hard disk images: loads the active
; partition's boot sector with INT 13h AH=02h (CHS from the partition
; entry) and jumps to it.  nasm -f bin mbr.asm -o mbr.bin
        org     0600h
        cpu     8086
start:
        cli
        xor     ax, ax
        mov     ss, ax
        mov     sp, 7c00h
        mov     ds, ax
        mov     es, ax
        sti
        cld
        mov     si, 7c00h
        mov     di, 0600h
        mov     cx, 256
        rep     movsw
        jmp     0:go
go:
        mov     si, 07beh
        mov     cx, 4
find:
        test    byte [si], 80h
        jnz     found
        add     si, 16
        loop    find
        mov     si, msg_none
        jmp     fail
found:
        mov     bp, si
        mov     di, 5
retry:
        mov     ax, 0201h
        mov     bx, 7c00h
        mov     dl, 80h
        mov     dh, [bp+1]
        mov     cx, [bp+2]
        int     13h
        jnc     loaded
        xor     ax, ax
        int     13h
        dec     di
        jnz     retry
        mov     si, msg_err
        jmp     fail
loaded:
        cmp     word [7dfeh], 0aa55h
        mov     si, msg_err
        jne     fail
        mov     si, bp
        mov     dl, 80h
        jmp     0:7c00h
fail:
        lodsb
        test    al, al
        jz      $
        mov     ah, 0eh
        mov     bx, 7
        int     10h
        jmp     fail
msg_none db     'No active partition', 0
msg_err  db     'Boot sector read error', 0
        times   446 - ($ - $$) db 0
