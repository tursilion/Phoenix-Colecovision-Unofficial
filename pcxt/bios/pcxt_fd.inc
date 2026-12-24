; ---------------------------------------------------------------------------
; Phoenix PC/XT BIOS: floppy drive A: from disk image files (F000:8000-BFFF)
;
; *.IMG / *.IMA files in the SD card's root folder whose size is a floppy
; size (160K, 180K, 320K, 360K, 720K, 1.2M, 1.44M, 1.68M, 2.88M) are floppy
; images.  At boot the BIOS lists them; a key inserts one (and the PC boots
; from it), Enter or 5 seconds boot from the hard disk with drive A: empty.
; Ctrl+Alt+F12 (or Select on the SNES pad, * on the ColecoVision keypad)
; changes the disk at any time: the hardware raises an NMI, and the NMI
; handler shows a menu in the text modes, or puts in the next image (one
; beep; two beeps = drive empty) in the graphics modes.  Being an NMI, it
; works even when a program has its own keyboard handler.  The change takes
; effect at the next INT 13h call for drive A:, and INT 13h AH=16h reports
; it.  F5 in the menu reads the card's folder again (a card taken out to
; add images and put back).
;
; Copyright (C) 2026, GPLv3 like the rest of the core.
; ---------------------------------------------------------------------------

FS_MAXIMG       equ     40
fs_img          db      FS_MAXIMG*20 dup (0)  ; 11 name, 4 cluster, 4 size, 1 pad

FD_MAX          equ     35              ; keys 1-9, A-Z
fd_n            db      0               ; floppy images
fd_cur          db      0ffh            ; image in the drive, 0FFh = none
fd_pend         db      0feh            ; image to put in at the next INT 13h
fd_chg          db      0               ; disk changed since INT 13h AH=16h
fd_stat         db      0               ; last status
fd_base         dd      0               ; first card sector of the image
fd_secs         dw      2880            ; geometry of the disk in the drive
fd_cyls         db      80
fd_heads        db      2
fd_spt          db      18
fd_type         db      4
fd_list         db      FD_MAX*18 dup (0)   ; 11 name, 4 card sector, 2 sectors, 1 pad
fd_save         dw      25*80 dup (0)       ; the screen under the menu
fd_quiet        db      0               ; no messages (rescan from the menu)
sd_busy         db      0               ; in an SD transfer (sdread/sdwrite)
fd_oldname      db      11 dup (0)
fd_note         dw      0               ; message for the menu's title row

; diskette parameter table (INT 1Eh)
fd_dpt          db      0dfh, 02h, 25h, 02h, 18, 1bh, 0ffh, 6ch, 0f6h, 0fh, 08h

; sectors, then cylinders, heads, sectors per track, INT 13h drive type
fd_geo          dw      320
                db      40, 1, 8, 1
                dw      360
                db      40, 1, 9, 1
                dw      640
                db      40, 2, 8, 1
                dw      720
                db      40, 2, 9, 1
                dw      1440
                db      80, 2, 9, 3
                dw      2400
                db      80, 2, 15, 2
                dw      2880
                db      80, 2, 18, 4
                dw      3360
                db      80, 2, 21, 4
                dw      5760
                db      80, 2, 36, 6
                dw      0

; scan codes of A-Z (set 1)
fd_letters      db      1eh, 30h, 2eh, 20h, 12h, 21h, 22h, 23h, 17h, 24h, 25h, 26h, 32h
                db      31h, 18h, 19h, 10h, 13h, 1fh, 14h, 16h, 2fh, 11h, 2dh, 15h, 2ch

msg_fd          db      'Floppy disk images (drive A:):', 13, 10, 0
msg_fdkey       db      13, 10, 'Key = insert and boot from it, Enter or wait = hard disk,', 13, 10
                db      'Space = stop the timer: ', 0
msg_fdnone      db      'none', 13, 10, 0
msg_fdtitle     db      ' Drive A: ', 0
msg_fdhelp      db      ' Key = insert   0 = eject   F5 = read the SD card again   Esc = cancel', 0
msg_fdhelp40    db      ' Key=insert 0=eject F5=reread Esc=cancel', 0
msg_fdbusy      db      ' (SD busy)', 0
msg_fdnocard    db      ' (no SD card)', 0
msg_fdempty     db      '(empty)', 0

; AX = sectors -> CS:BX = fd_geo entry, CF=1 if not a floppy size
fd_findgeo proc near
        mov     bx, offset fd_geo
fd_findgeo1:
        cmp     word ptr cs:[bx], 0
        je      short fd_findgeo_no
        cmp     ax, cs:[bx]
        je      short fd_findgeo_x      ; CF=0
        add     bx, 6
        jmp     short fd_findgeo1
fd_findgeo_no:
        stc
fd_findgeo_x:
        ret
fd_findgeo endp

; Move the floppy images out of fs_img into fd_list (checking that they
; are not fragmented); fs_img keeps the hard disk images (at most 9).
fd_split proc near
        pusha
        push    ds
        push    es
        push    cs
        pop     ds
        push    cs
        pop     es
        mov     byte ptr ds:[fd_n], 0
        xor     bx, bx                  ; BL = entry, BH = hard disk images
fd_split1:
        cmp     bl, ds:[fs_nimg]
        jb      short fd_split1a
        jmp     fd_split_x
fd_split1a:
        mov     al, 20
        mul     bl
        mov     si, ax
        add     si, offset fs_img
        ; size in sectors, if it is a whole number below 4M
        mov     ax, [si+15]
        test    ax, 1ffh
        jnz     short fd_split_hd
        mov     dx, [si+17]
        cmp     dx, 40h
        jae     short fd_split_hd
        mov     cl, 9
        shr     ax, cl
        mov     cl, 7
        shl     dx, cl
        or      ax, dx
        push    bx
        call    fd_findgeo
        pop     bx
        jc      short fd_split_hd
        ; a floppy image
        mov     cx, ax                  ; sectors
        cmp     byte ptr ds:[fd_n], FD_MAX
        jae     short fd_split_next
        call    img_check
        jnc     short fd_split2
        cmp     byte ptr ds:[fd_quiet], 0
        jne     short fd_split_next
        push    si
        call    fs_prname
        mov     si, offset msg_frag
        call    prcs
        pop     si
        jmp     short fd_split_next
fd_split2:
        push    ax
        mov     al, 18
        mul     byte ptr ds:[fd_n]
        mov     di, ax
        add     di, offset fd_list
        pop     ax
        push    si
        push    cx
        mov     cx, 11
        rep     movsb                   ; name
        pop     cx
        pop     si
        stosw                           ; card sector
        mov     ax, dx
        stosw
        mov     ax, cx                  ; sectors
        stosw
        inc     byte ptr ds:[fd_n]
        jmp     short fd_split_next
fd_split_hd:
        cmp     bh, 9
        jae     short fd_split_next
        mov     al, 20
        mul     bh
        mov     di, ax
        add     di, offset fs_img
        mov     cx, 20
        rep     movsb                   ; (to itself or lower)
        inc     bh
fd_split_next:
        inc     bl
        jmp     fd_split1
fd_split_x:
        mov     ds:[fs_nimg], bh
        pop     es
        pop     ds
        popa
        ret
fd_split endp

; put image AL (0FFh = none) in the drive
fd_insert proc near
        push    ax
        push    bx
        push    si
        mov     cs:[fd_cur], al
        mov     byte ptr cs:[fd_chg], 1
        cmp     al, 0ffh
        je      short fd_insert_x
        mov     bl, 18
        mul     bl
        mov     si, ax
        add     si, offset fd_list
        mov     ax, cs:[si+11]
        mov     word ptr cs:[fd_base], ax
        mov     ax, cs:[si+13]
        mov     word ptr cs:[fd_base+2], ax
        mov     ax, cs:[si+15]
        mov     cs:[fd_secs], ax
        call    fd_findgeo
        mov     al, cs:[bx+2]
        mov     cs:[fd_cyls], al
        mov     al, cs:[bx+3]
        mov     cs:[fd_heads], al
        mov     al, cs:[bx+4]
        mov     cs:[fd_spt], al
        mov     cs:[fd_dpt+4], al
        mov     al, cs:[bx+5]
        mov     cs:[fd_type], al
fd_insert_x:
        pop     si
        pop     bx
        pop     ax
        ret
fd_insert endp

; forget the last boot's disks (the BIOS variables survive a reset)
fd_reset proc near
        mov     byte ptr cs:[fd_n], 0
        mov     byte ptr cs:[fd_cur], 0ffh
        mov     byte ptr cs:[fd_pend], 0feh
        mov     byte ptr cs:[fd_chg], 0
        mov     byte ptr cs:[fd_stat], 0
        mov     byte ptr cs:[fs_nimg], 0
        mov     word ptr cs:[fs_cur], -1
        mov     word ptr cs:[fs_cur+2], -1
        ret
fd_reset endp

; key label of image AL -> AL ('1'-'9', 'A'-'Z')
fd_label proc near
        cmp     al, 9
        jae     short fd_label1
        add     al, '1'
        ret
fd_label1:
        add     al, 'A' - 9
        ret
fd_label endp

; ASCII key AL -> image AL, CF=1 if none
fd_keyidx proc near
        cmp     al, '1'
        jb      short fd_keyidx_no
        cmp     al, '9'
        ja      short fd_keyidx1
        sub     al, '1'
        jmp     short fd_keyidx_chk
fd_keyidx1:
        and     al, 0dfh                ; upper case
        cmp     al, 'A'
        jb      short fd_keyidx_no
        cmp     al, 'Z'
        ja      short fd_keyidx_no
        sub     al, 'A' - 9
fd_keyidx_chk:
        cmp     al, cs:[fd_n]
        jae     short fd_keyidx_no
        clc
        ret
fd_keyidx_no:
        stc
        ret
fd_keyidx endp

; Boot: list the floppy images and let the user insert one.
fd_bootmenu proc near
        pusha
        push    ds
        push    es
        ; drive A: and the menu even without images: F5 in the menu
        ; finds images added later
        push    40h
        pop     ds
        or      byte ptr ds:[10h], 1    ; one floppy drive
        push    0
        pop     ds
        mov     word ptr ds:[1eh*4], offset fd_dpt
        mov     ds:[1eh*4+2], cs
        mov     word ptr ds:[2*4], offset fd_nmi
        mov     ds:[2*4+2], cs
        cmp     byte ptr cs:[fd_n], 0
        je      fd_bm_x
        mov     si, offset msg_fd
        call    prcs
        xor     bx, bx
fd_bm1:
        mov     al, bl
        call    fd_label
        mov     ah, 0eh
        int     10h
        mov     ax, 0e20h
        int     10h
        mov     al, 18
        mul     bl
        mov     si, ax
        add     si, offset fd_list
        call    fs_prname
        mov     cx, 2                   ; pad to 16 columns
        mov     al, 18
        mul     bl
        mov     si, ax
        add     si, offset fd_list
fd_bm2:
        cmp     byte ptr cs:[si+7], ' ' ; count the spaces of the name
        jne     short fd_bm3
        inc     cx
        dec     si
        cmp     cx, 9
        jb      short fd_bm2
fd_bm3:
        mov     ax, 0e20h
        int     10h
        loop    fd_bm3
        inc     bx
        mov     ax, bx
        mov     cl, 5
        div     cl
        test    ah, ah
        jnz     short fd_bm4
        mov     si, offset msg_crlf
        call    prcs
fd_bm4:
        cmp     bl, cs:[fd_n]
        jb      short fd_bm1
        mov     si, offset msg_fdkey
        call    prcs
        ; forget earlier keys, then wait up to 5 seconds
fd_bmflush:
        mov     ah, 1
        int     16h
        jz      short fd_bmwait
        xor     ah, ah
        int     16h
        jmp     short fd_bmflush
fd_bmwait:
        push    40h
        pop     ds
        mov     dx, ds:[6ch]
fd_bm5:
        mov     ah, 1
        int     16h
        jnz     short fd_bm6
        mov     ax, ds:[6ch]
        sub     ax, dx
        cmp     ax, 91
        jb      short fd_bm5
        jmp     short fd_bm_none
fd_bm6:
        xor     ah, ah
        int     16h
        cmp     al, ' '                 ; Space: no timeout
        jne     short fd_bm7
        xor     ah, ah
        int     16h
        cmp     al, ' '
        je      short fd_bm6
fd_bm7:
        call    fd_keyidx
        jc      short fd_bm_none
        call    fd_insert
        mov     si, ax
        and     si, 0ffh
        mov     al, 18
        mul     byte ptr cs:[fd_cur]
        mov     si, ax
        add     si, offset fd_list
        call    fs_prname
        mov     si, offset msg_crlf
        call    prcs
        jmp     short fd_bm_x
fd_bm_none:
        mov     si, offset msg_fdnone
        call    prcs
fd_bm_x:
        pop     es
        pop     ds
        popa
        ret
fd_bootmenu endp

; INT 19h: boot from A: if a disk is in it, else from the hard disk
fd_int19:
        cmp     byte ptr cs:[fd_cur], 0ffh
        je      short fd_boot_hd
        mov     di, 3
fd_boot1:
        mov     ax, 0201h
        mov     cx, 1
        xor     dx, dx
        push    0
        pop     es
        mov     bx, 7c00h
        int     13h
        jnc     short fd_boot2
        xor     ax, ax
        int     13h
        dec     di
        jnz     short fd_boot1
        jmp     short fd_boot_hd
fd_boot2:
        xor     dx, dx                  ; DL = drive 0
        db      0eah
        dw      7c00h, 0
fd_boot_hd:
        mov     ax, 201h
        mov     cx, 1
        mov     dx, 80h
        push    0
        pop     es
        mov     bx, 7c00h
        int     13h
        jc      short fd_boot_err
        db      0eah
        dw      7c00h, 0
fd_boot_err:
        int     18h

; INT 13h for DL < 80h (entered with the caller's flags on the stack)
fd_int13:
        sti
        cld
        cmp     dl, 0
        jne     short fdi_nodrv
        cmp     byte ptr cs:[fd_n], 0
        jne     short fdi_a
fdi_nodrv:
        cmp     ah, 15h
        jne     short fdi_nodrv1
        xor     ah, ah                  ; no drive
        clc
        retf    2
fdi_nodrv1:
        mov     ah, 80h                 ; timeout
        stc
        retf    2
fdi_a:
        ; a disk change asked for by Ctrl+Alt+F12
        cmp     byte ptr cs:[fd_pend], 0feh
        je      short fdi_a1
        push    ax
        mov     al, 0feh
        xchg    al, cs:[fd_pend]
        call    fd_insert
        pop     ax
fdi_a1:
        cmp     ah, 0
        je      short fdi_ok
        cmp     ah, 1
        je      short fdi_status
        cmp     ah, 2
        jb      short fdi_bad
        cmp     ah, 4
        jbe     short fdi_rw
        cmp     ah, 5
        je      short fdi_ok            ; format: pretend
        cmp     ah, 8
        je      fdi_parm
        cmp     ah, 15h
        je      short fdi_type
        cmp     ah, 16h
        je      short fdi_changed
        cmp     ah, 17h
        je      short fdi_ok
        cmp     ah, 18h
        je      fdi_media
fdi_bad:
        mov     ah, 1
        jmp     short fdi_ret
fdi_ok:
        xor     ah, ah
        jmp     short fdi_ret
fdi_status:
        mov     ah, cs:[fd_stat]
        jmp     short fdi_ret
fdi_type:
        mov     ah, 2                   ; floppy with change line
        clc
        retf    2
fdi_changed:
        xor     ah, ah
        xchg    ah, cs:[fd_chg]
        test    ah, ah
        jz      short fdi_ret
        mov     ah, 6                   ; changed
fdi_ret:
        mov     cs:[fd_stat], ah
        push    ds
        push    40h
        pop     ds
        mov     ds:[41h], ah
        pop     ds
        test    ah, ah
        jz      short fdi_ret1
        stc
        retf    2
fdi_ret1:
        clc
        retf    2

; AH = 2 read, 3 write, 4 verify; AL sectors, CH/CL cylinder and sector,
; DH head, ES:BX buffer
fdi_rw:
        push    bx
        push    cx
        push    dx
        push    si
        push    di
        push    bp
        push    ds
        mov     bp, ax                  ; function, count
        mov     ah, 80h                 ; no disk
        cmp     byte ptr cs:[fd_cur], 0ffh
        je      short fdi_rw_e
        mov     ah, 1
        test    al, al
        jz      short fdi_rw_e
        mov     ah, 4                   ; sector not found
        mov     al, cl
        and     al, 3fh
        jz      short fdi_rw_e
        cmp     al, cs:[fd_spt]
        ja      short fdi_rw_e
        cmp     dh, cs:[fd_heads]
        jae     short fdi_rw_e
        jmp     short fdi_rw0
fdi_rw_e:
        jmp     fdi_rw_err
fdi_rw0:
        mov     di, dx                  ; DH = head
        mov     si, cx
        xor     ax, ax
        mov     al, cl
        and     al, 0c0h
        shl     ax, 2
        mov     al, ch                  ; cylinder
        xor     cx, cx
        mov     cl, cs:[fd_cyls]
        cmp     ax, cx
        jb      short fdi_rw1
        mov     ah, 4
        jmp     short fdi_rw_err
fdi_rw1:
        mov     cl, cs:[fd_heads]
        mul     cx
        mov     cx, di
        mov     cl, ch
        xor     ch, ch
        add     ax, cx                  ; cylinder * heads + head
        mov     cl, cs:[fd_spt]
        mul     cx
        mov     cx, si
        and     cx, 3fh
        dec     cx
        add     ax, cx                  ; sector number
        mov     cx, bp
        xor     ch, ch                  ; count
        mov     dx, ax
        add     dx, cx
        cmp     dx, cs:[fd_secs]
        jbe     short fdi_rw2
        mov     ah, 4
        jmp     short fdi_rw_err
fdi_rw2:
        xor     dx, dx
        add     ax, word ptr cs:[fd_base]
        adc     dx, word ptr cs:[fd_base+2]
        mov     si, offset sdread
        mov     di, bp
        shr     di, 8
        cmp     di, 3
        jb      short fdi_rw3
        mov     si, offset sdwrite
        je      short fdi_rw3
        mov     si, offset sdverify
fdi_rw3:
        push    cx
        call    si                      ; ES:BX buffer; AX = sectors done
        pop     cx
        cmp     ax, cx
        mov     ah, 0
        je      short fdi_rw_x
        mov     ah, 20h                 ; controller failure
        jmp     short fdi_rw_x
fdi_rw_err:
        xor     al, al
fdi_rw_x:
        pop     ds
        pop     bp
        pop     di
        pop     si
        pop     dx
        pop     cx
        pop     bx
        jmp     fdi_ret

fdi_parm:
        mov     bl, cs:[fd_type]
        mov     ch, cs:[fd_cyls]
        dec     ch
        mov     cl, cs:[fd_spt]
        mov     dh, cs:[fd_heads]
        dec     dh
        mov     dl, 1
        push    cs
        pop     es
        mov     di, offset fd_dpt
        xor     ax, ax
        jmp     fdi_ret
fdi_media:
        push    cs
        pop     es
        mov     di, offset fd_dpt
        xor     ah, ah
        jmp     fdi_ret

; ------------------------------------------------------- Ctrl+Alt+F12 ----
; Called from INT 09h with AL = scan code F12 (make), DS = 40h, DX/CX = the
; keyboard flags.  CF=1 for Ctrl+Alt+F12: the key is dropped (the hardware
; raises an NMI for it, see fd_nmi).
fd_hotkey proc near
        mov     ah, dl
        and     ah, 0ch                 ; Ctrl and Alt
        cmp     ah, 0ch
        jne     short fd_hot_no
        stc
        ret
fd_hot_no:
        clc
        ret
fd_hotkey endp

; NMI: change the floppy
fd_nmi:
        pusha
        push    ds
        push    es
        push    40h
        pop     ds
        mov     al, ds:[49h]
        cmp     al, 3
        jbe     short fd_nmi_menu
        cmp     al, 7
        je      short fd_nmi_menu
        ; graphics mode: the next image, then none
        mov     al, cs:[fd_pend]
        cmp     al, 0feh
        jne     short fd_nmi1
        mov     al, cs:[fd_cur]
fd_nmi1:
        inc     al
        cmp     al, cs:[fd_n]
        jb      short fd_nmi2
        mov     al, 0ffh
fd_nmi2:
        mov     cs:[fd_pend], al
        call    fd_beep
        cmp     al, 0ffh
        jne     short fd_nmi_keys
        call    fd_beep
        jmp     short fd_nmi_keys
fd_nmi_menu:
        call    fd_menu
        cmp     al, 0fdh                ; F5
        jne     short fd_nmi_m1
        call    fd_rescan
        jmp     short fd_nmi_menu
fd_nmi_m1:
        cmp     al, 0feh
        je      short fd_nmi_keys
        mov     cs:[fd_pend], al
fd_nmi_keys:
        ; the menu took the Ctrl and Alt releases: they are up now
        and     byte ptr ds:[17h], not 0ch
        and     byte ptr ds:[18h], not 03h
        and     byte ptr ds:[96h], not 0ch
fd_nmi_x:
        pop     es
        pop     ds
        popa
        iret

; beep for about 0.1s (interrupts may be off: timed with the refresh bit
; of port 61h, which toggles every 15us)
fd_beep proc near
        push    ax
        push    cx
        mov     al, 0b6h
        out     43h, al
        mov     ax, 1356                ; 880Hz
        out     42h, al
        mov     al, ah
        out     42h, al
        in      al, 61h
        push    ax
        or      al, 3
        out     61h, al
        mov     cx, 6600
        call    fd_wait15
        pop     ax
        out     61h, al
        mov     cx, 3000                ; a gap
        call    fd_wait15
        pop     cx
        pop     ax
        ret
fd_beep endp

; wait CX * 15us
fd_wait15 proc near
        push    ax
        in      al, 61h
        mov     ah, al
fd_wait15a:
        in      al, 61h
        xor     ah, al
        test    ah, 10h
        mov     ah, al
        jz      short fd_wait15a
        loop    fd_wait15a
        pop     ax
        ret
fd_wait15 endp

; write CS:SI at ES:DI (attribute 1Fh)
fdm_puts proc near
        mov     ah, 1fh
fdm_puts1:
        lods    byte ptr cs:[si]
        test    al, al
        jz      short fdm_puts2
        stosw
        jmp     short fdm_puts1
fdm_puts2:
        ret
fdm_puts endp

; write the 8.3 name at CS:SI to ES:DI
fdm_name proc near
        push    cx
        push    si
        mov     ah, 1fh
        mov     cx, 8
fdm_name1:
        lods    byte ptr cs:[si]
        cmp     al, ' '
        je      short fdm_name2
        stosw
fdm_name2:
        loop    fdm_name1
        mov     al, '.'
        stosw
        mov     cx, 3
fdm_name3:
        lods    byte ptr cs:[si]
        stosw
        loop    fdm_name3
        pop     si
        pop     cx
        ret
fdm_name endp

; Text mode menu.  DS = 40h, interrupts on, keyboard IRQ in service (keys
; are read from the controller directly).  Out: AL = image, 0FFh = eject,
; 0FEh = cancel.
; read the SD card's folder again (F5 in the menu): the floppy list is
; made anew; the image in the drive stays in if a file of its name is still
; there (put in again, as it may have moved), else the drive is emptied.
; The hard disk is left alone.  Not while an SD transfer was interrupted.
fd_rescan proc near
        pusha
        push    ds
        push    es
        push    cs
        pop     ds
        push    cs
        pop     es
        mov     word ptr ds:[fd_note], offset msg_fdbusy
        cmp     byte ptr ds:[sd_busy], 0
        jne     fd_rs_x
        ; the name of the image in the drive
        mov     byte ptr ds:[fd_oldname], 0
        mov     al, ds:[fd_pend]
        cmp     al, 0feh
        jne     short fd_rs0
        mov     al, ds:[fd_cur]
fd_rs0:
        cmp     al, 0ffh
        je      short fd_rs1
        mov     ah, 18
        mul     ah
        mov     si, ax
        add     si, offset fd_list
        mov     di, offset fd_oldname
        mov     cx, 11
        rep     movsb
fd_rs1:
        mov     byte ptr ds:[fd_n], 0
        mov     word ptr ds:[fd_note], offset msg_fdnocard
        call    sdinit
        test    ax, ax
        jz      short fd_rs_gone
        mov     word ptr ds:[fs_cur], -1
        mov     word ptr ds:[fs_cur+2], -1
        mov     byte ptr ds:[fd_quiet], 1
        call    fs_mount
        jc      short fd_rs_gone
        call    fd_split
        mov     word ptr ds:[fd_note], 0
        cmp     byte ptr ds:[fd_oldname], 0
        je      short fd_rs_x
        xor     bx, bx
fd_rs2:
        cmp     bl, ds:[fd_n]
        jae     short fd_rs_gone
        mov     al, 18
        mul     bl
        mov     di, ax
        add     di, offset fd_list
        mov     si, offset fd_oldname
        mov     cx, 11
        repe    cmpsb
        je      short fd_rs3
        inc     bx
        jmp     short fd_rs2
fd_rs3:
        mov     ds:[fd_cur], bl
        mov     ds:[fd_pend], bl
        jmp     short fd_rs_x
fd_rs_gone:
        cmp     byte ptr ds:[fd_oldname], 0
        je      short fd_rs_x
        mov     byte ptr ds:[fd_cur], 0ffh
        mov     byte ptr ds:[fd_pend], 0ffh
fd_rs_x:
        mov     byte ptr ds:[fd_quiet], 0
        pop     es
        pop     ds
        popa
        ret
fd_rescan endp

fd_menu proc near
        push    cx
        push    dx
        push    ds
        mov     bl, ds:[4ah]            ; columns (40 or 80)
        mov     bh, 0
        mov     bp, ds:[4eh]            ; page offset
        push    0b800h
        pop     es
        ; rows: title, ceil(n / per row), help
        mov     al, bl
        mov     ah, 0
        mov     cl, 16
        div     cl
        mov     dl, al                  ; images a row
        mov     al, cs:[fd_n]
        add     al, dl
        dec     al
        mov     ah, 0
        div     dl
        add     al, 2
        cmp     al, 25
        jbe     short fdm1
        mov     al, 25
fdm1:
        mov     dh, al                  ; rows
        ; save them
        mul     bl
        mov     cx, ax                  ; words
        push    cx
        push    es
        pop     ds
        mov     si, bp
        push    cs
        pop     es
        mov     di, offset fd_save
        rep     movsw
        push    ds
        pop     es
        pop     cx
        ; clear them
        mov     di, bp
        mov     ax, 1f20h
        push    cx
        rep     stosw
        pop     cx
        ; title and the image in the drive
        mov     di, bp
        mov     si, offset msg_fdtitle
        call    fdm_puts
        mov     al, cs:[fd_pend]
        cmp     al, 0feh
        jne     short fdm2
        mov     al, cs:[fd_cur]
fdm2:
        mov     si, offset msg_fdempty
        cmp     al, 0ffh
        je      short fdm3
        push    dx
        mov     ah, 18
        mul     ah
        pop     dx
        mov     si, ax
        add     si, offset fd_list
        call    fdm_name
        jmp     short fdm4
fdm3:
        call    fdm_puts
fdm4:
        mov     si, cs:[fd_note]
        test    si, si
        jz      short fdm4a
        call    fdm_puts
        mov     word ptr cs:[fd_note], 0
fdm4a:
        ; the images
        xor     cx, cx                  ; image
fdm5:
        cmp     cl, cs:[fd_n]
        jae     short fdm7
        mov     ax, cx
        div     dl                      ; AL = row - 1, AH = column
        inc     al
        cmp     al, dh
        jae     short fdm7              ; no room
        push    ax
        mul     bl
        mov     di, ax
        pop     ax
        mov     al, ah
        mov     ah, 16
        mul     ah
        add     di, ax
        shl     di, 1
        add     di, bp
        mov     al, cl
        call    fd_label
        mov     ah, 1fh
        stosw
        mov     al, ' '
        stosw
        push    dx
        mov     al, 18
        mul     cl
        pop     dx
        mov     si, ax
        add     si, offset fd_list
        call    fdm_name
        inc     cx
        jmp     short fdm5
fdm7:
        ; help on the last row
        mov     al, dh
        dec     al
        mul     bl
        shl     ax, 1
        add     ax, bp
        mov     di, ax
        mov     si, offset msg_fdhelp
        cmp     bl, 80
        jae     short fdm7a
        mov     si, offset msg_fdhelp40
fdm7a:
        call    fdm_puts
        ; wait for a key
fdm8:
        in      al, 64h
        test    al, 1
        jz      short fdm8
        in      al, 60h
        test    al, 80h
        jnz     short fdm8              ; key release, E0/E1 prefixes
        cmp     al, 1                   ; Esc
        mov     ah, 0feh
        je      short fdm_done
        cmp     al, 3fh                 ; F5: read the card again
        mov     ah, 0fdh
        je      short fdm_done
        cmp     al, 0bh                 ; 0
        mov     ah, 0ffh
        je      short fdm_done
        cmp     al, 2
        jb      short fdm8
        cmp     al, 0ah
        ja      short fdm9
        sub     al, 2                   ; 1-9
        jmp     short fdm10
fdm9:
        push    cx
        push    di
        mov     di, offset fd_letters
        mov     cx, 26
fdm9a:
        cmp     al, cs:[di]
        je      short fdm9b
        inc     di
        loop    fdm9a
        pop     di
        pop     cx
        jmp     short fdm8
fdm9b:
        mov     ax, di
        sub     ax, offset fd_letters - 9
        pop     di
        pop     cx
fdm10:
        cmp     al, cs:[fd_n]
        jae     short fdm8
        mov     ah, al
fdm_done:
        ; wait for a key release, so that the code left in the keyboard
        ; controller for the pending keyboard interrupt is a release
        push    ax
        mov     cx, 40000               ; up to 0.6s
fdm_rel:
        in      al, 64h
        test    al, 1
        jz      short fdm_rel1
        in      al, 60h
        test    al, 80h
        jnz     short fdm_rel2
fdm_rel1:
        push    cx
        mov     cx, 1
        call    fd_wait15
        pop     cx
        loop    fdm_rel
fdm_rel2:
        pop     ax
        ; restore the screen
        push    ax
        mov     al, dh
        mul     bl
        mov     cx, ax
        mov     di, bp
        push    cs
        pop     ds
        mov     si, offset fd_save
        rep     movsw
        pop     ax
        mov     al, ah
        pop     ds
        pop     dx
        pop     cx
        ret
fd_menu endp

; FSBUF (the FAT code's sector buffer) is BIOS RAM at F000:A000, which is
; free of DOS also when the menu reads the card
if ($ - fs_img) gt 2000h          ; fs_img is at F000:8000
        .err <floppy code reaches FSBUF>
endif
