; ---------------------------------------------------------------------------
; Phoenix PC/XT BIOS: the disk menu, and floppy drive A: from disk image files
; (F000:8000-9FFF)
;
; The menu comes up at power-on and with Ctrl+Alt+F12 (or Select on the SNES
; pad, * on the ColecoVision keypad).  It lists a folder of the SD card: the
; folders in it and the *.IMG / *.IMA files, which are floppy images if their
; size is a floppy's (160K, 180K, 320K, 360K, 720K, 1.2M, 1.44M, 1.68M,
; 2.88M), else hard disk images.  It starts in the folder PCXT, or in the
; root.  The hard disk can only be chosen at power-on; without a choice it is
; the first one in that folder, and the PC starts after 5 seconds.
;
; Later the menu is an NMI, so it works even when a program has its own
; keyboard handler.  It shows in the text modes; in the graphics modes the
; next floppy image of the folder goes in (one beep; two beeps = drive empty).
; The change takes effect at the next INT 13h call for drive A:, and INT 13h
; AH=16h reports it.  F5 in the menu reads the card again (a card taken out
; to add images and put back).
;
; Copyright (C) 2026, GPLv3 like the rest of the core.
; ---------------------------------------------------------------------------

; An entry: 11 name, 4 first cluster, 4 size, 1 type
E_CLUS          equ     11
E_SIZE          equ     15
E_TYPE          equ     19
T_DIR           equ     0
T_HD            equ     1
T_FD            equ     2
T_PAGE          equ     3
PATHLEN         equ     64

; BIOS RAM F000:A000-BFFF
FSBUF           equ     0fa00h          ; sector buffer, A000-A1FF
fs_list         equ     0a200h          ; the folder's entries, sorted
FS_MAX          equ     160
fd_save         equ     fs_list + FS_MAX*20 ; the screen under the menu, 4000 bytes
nmi_stack       equ     0c000h          ; (480 bytes below)


fd_cur          db      0               ; a disk is in the drive
fd_pend         db      0               ; at the next INT 13h: 1 = put fd_new in, 2 = eject
fd_chg          db      0               ; disk changed since INT 13h AH=16h
fd_stat         db      0               ; last status
fd_base         dd      0               ; first card sector of the image
fd_secs         dw      2880            ; geometry of the disk in the drive
fd_cyls         db      80
fd_heads        db      2
fd_spt          db      18
fd_type         db      4
fd_new          db      20 dup (0)      ; the image in the drive, or about to go in
fd_newbase      dd      0
fd_path         db      PATHLEN dup (0) ; its folder
sd_busy         db      0               ; in an SD transfer (sdx)

nmi_in          db      0
nmi_ax          dw      0
nmi_sp          dw      0
nmi_ss          dw      0

m_boot          db      0               ; the menu at power-on
m_cols          db      80
m_page          dw      0               ; the video page's offset
m_attr          db      0
m_end           dw      0               ; end of the row that is written
m_sel           db      0               ; the entry chosen; M_FIXED and up: files
m_top           db      0               ; the first one shown
m_time          dw      0               ; 15ms until the PC starts, 0 = it doesn't
m_crtc          db      0               ; the CRTC's index and cursor row
m_curs          db      0
m_note          dw      0               ; message
m_crash         db      0               ; the BIOS was started, but not by a reset
tmp_path        db      PATHLEN dup (0)

M_FIXED         equ     2               ; start / go on, eject
ML_ROW          equ     5               ; the list's first screen row
ML_ROWS         equ     19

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

;                        "         1         2         3         "
m_t_c           db      ' C: ', 0
m_t_a           db      ' A: ', 0
m_t_folder      db      ' Folder: ', 0
m_t_root        db      '\', 0
m_t_none        db      '(none)', 0
m_t_empty       db      '(empty)', 0
m_t_mem640      db      ' 640K of memory', 0
m_t_mem448      db      ' 448K of memory (no PAGEFILE.DAT)', 0
m_t_time        db      ' - starts in 5s', 0
m_t_start       db      ' [Start the PC]', 0
m_t_goon        db      ' [Go on]', 0
m_t_eject       db      ' [Eject A:]', 0
m_t_dir         db      'folder', 0
m_t_hd          db      'hard disk ', 0
m_t_fd          db      'floppy ', 0
m_t_help        db      ' Enter = choose  Backspace = up a folder   F5 = read the card again   Esc = end', 0
m_t_help40      db      ' Enter  Bksp=up F5=reread card  Esc=done', 0
msg_nocard      db      ' No SD card', 0
msg_nofat       db      ' The card is not FAT16 or FAT32', 0
msg_nodisk      db      ' Choose a disk image', 0
msg_frag        db      ' Fragmented: copy the file again', 0
msg_hdlater     db      ' C: can only change at power-on', 0
msg_busy        db      ' The SD card is busy: try again', 0
msg_gone        db      ' A disk image is gone', 0
msg_putback     db      ' Put the PC', 27h, 's SD card back', 0
msg_pgsmall     db      ' PAGEFILE.DAT is not 640K', 0
msg_pgfrag      db      ' PAGEFILE.DAT is fragmented', 0
msg_pgerr       db      ' PAGEFILE.DAT can', 27h, 't be written', 0
msg_crash       db      ' The PC restarted without a reset: a program did that, or it crashed', 0
msg_nobota      db      'The floppy in A: is not bootable', 13, 10, 0
msg_nobotc      db      'The hard disk image is not bootable', 13, 10, 0
msg_enter       db      'Press Enter for the disk menu', 13, 10, 0
msg_lost        db      'The SD card can', 27h, 't be read: a part of the memory (PAGEFILE.DAT) is lost.', 13, 10
                db      'Put the card back and press Enter to restart.', 0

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

; The file CS:DI in the folder fs_path is to go into the drive.  CF=1 if it is
; fragmented.
fd_select proc near
        pusha
        mov     si, di
        call    img_check
        jc      short fd_select_x
        mov     word ptr cs:[fd_newbase], ax
        mov     word ptr cs:[fd_newbase+2], dx
        mov     di, offset fd_new
        call    cp_ent
        mov     si, offset fs_path
        mov     di, offset fd_path
        call    cp_path
        mov     byte ptr cs:[fd_pend], 1
        clc
fd_select_x:
        popa
        ret
fd_select endp

; do what fd_pend says
fd_insert proc near
        pusha
        mov     al, 0
        xchg    al, cs:[fd_pend]
        test    al, al
        jz      short fd_insert_x
        mov     byte ptr cs:[fd_chg], 1
        mov     byte ptr cs:[fd_cur], 0
        cmp     al, 1
        jne     short fd_insert_x
        mov     byte ptr cs:[fd_cur], al
        mov     ax, word ptr cs:[fd_newbase]
        mov     word ptr cs:[fd_base], ax
        mov     ax, word ptr cs:[fd_newbase+2]
        mov     word ptr cs:[fd_base+2], ax
        mov     ax, word ptr cs:[fd_new+E_SIZE]
        mov     dx, word ptr cs:[fd_new+E_SIZE+2]
        call    fd_sectors
        mov     cs:[fd_secs], ax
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
        popa
        ret
fd_insert endp

; ZF=0: a disk is in the drive, or about to be
fd_there proc near
        push    ax
        mov     al, cs:[fd_pend]
        test    al, al
        jz      short fd_there1
        and     al, 1
        pop     ax
        ret
fd_there1:
        cmp     byte ptr cs:[fd_cur], 0
        pop     ax
        ret
fd_there endp

; ============================================================ power-on ====

; Find the disks and the page file, let the user choose, and set up
; the hard disk, drive A: and the memory size.
disks_boot proc near
        pusha
        push    ds
        push    es
        ; forget the last boot's floppy (the BIOS variables survive a reset)
        mov     byte ptr cs:[fd_cur], 0
        mov     byte ptr cs:[fd_pend], 0
        mov     byte ptr cs:[fd_chg], 0
        mov     byte ptr cs:[fd_stat], 0
        mov     byte ptr cs:[m_boot], 1
        push    40h
        pop     ds
        or      byte ptr ds:[10h], 1    ; one floppy drive
        push    0
        pop     ds
        mov     word ptr ds:[1eh*4], offset fd_dpt
        mov     ds:[1eh*4+2], cs
        call    card_boot
        cmp     byte ptr cs:[m_crash], 0
        je      short disks_boot0
        mov     byte ptr cs:[m_crash], 0 ; say so, and wait
        mov     word ptr cs:[m_time], 0
        mov     word ptr cs:[m_note], offset msg_crash
disks_boot0:
        cli
        mov     byte ptr cs:[nmi_in], 1 ; (not the menu in the menu)
        push    40h
        pop     ds
        call    menu
        call    fd_insert
        mov     byte ptr cs:[fd_chg], 0
        mov     byte ptr cs:[m_boot], 0
        ; from now on the menu is an NMI
        push    0
        pop     ds
        mov     word ptr ds:[2*4], offset fd_nmi
        mov     ds:[2*4+2], cs
        mov     byte ptr cs:[nmi_in], 0
        sti
        push    40h
        pop     ds
        call    hd_kilo
        mov     ds:[94h], ax            ; HDSize
        ; say what there is
        mov     si, offset msg_mem1
        call    prcs
        mov     ax, 448
        cmp     byte ptr cs:[pg_on], 0
        je      short disks_boot1
        mov     ax, 640
disks_boot1:
        mov     ds:[13h], ax
        call    dispAX
        mov     si, offset msg_mem2
        call    prcs
        mov     si, offset msg_hd
        call    prcs
        call    hd_kilo
        mov     si, offset msg_none
        test    ax, ax
        jz      short disks_boot2
        push    ax
        mov     si, offset hd_path
        mov     bx, offset hd_ent
        call    fs_prpath
        mov     ax, 0e20h
        int     10h
        pop     ax
        shr     ax, 1
        call    dispAX
        mov     si, offset msg_mb
disks_boot2:
        call    prcs
        mov     si, offset msg_fd
        call    prcs
        mov     si, offset msg_none
        cmp     byte ptr cs:[fd_cur], 0
        je      short disks_boot3
        mov     si, offset fd_path
        mov     bx, offset fd_new
        call    fs_prpath
        mov     si, offset msg_crlf
disks_boot3:
        call    prcs
        pop     es
        pop     ds
        popa
        ret
disks_boot endp

; Read the card at power-on: page file, the folder to start in, C:
card_boot proc near
        pusha
        call    pg_off
        mov     word ptr cs:[m_time], 0
        mov     byte ptr cs:[pg_ent], 0
        mov     byte ptr cs:[fd_pend], 0
        call    card_open
        jnc     short card_boot1
        mov     byte ptr cs:[hd_ent], 0
        jmp     card_boot_x
card_boot1:
        ; the root, then PCXT if it is there (either can have the page file)
        call    fs_root_ls
        mov     si, offset start_name
        call    fs_find
        jc      short card_boot2
        cmp     byte ptr cs:[di+E_TYPE], T_DIR
        jne     short card_boot2
        call    fs_cd
card_boot2:
        call    pg_start
        ; C: as before a reset, else the first in the folder
        cmp     byte ptr cs:[hd_ent], 0
        je      short card_boot4
        mov     si, offset fs_path
        mov     di, offset tmp_path
        call    cp_path
        mov     si, offset hd_path
        call    fs_walk
        jc      short card_boot3
        mov     si, offset hd_ent
        call    fs_find
        jc      short card_boot3
        cmp     byte ptr cs:[di+E_TYPE], T_HD
        jne     short card_boot3
        call    hd_select
        jnc     short card_boot5
card_boot3:
        mov     byte ptr cs:[hd_ent], 0
        mov     si, offset tmp_path
        call    fs_walk
card_boot4:
        mov     di, fs_list
        mov     cl, cs:[fs_n]
        xor     ch, ch
        jcxz    short card_boot6
card_boot4a:
        cmp     byte ptr cs:[di+E_TYPE], T_HD
        jne     short card_boot4b
        call    hd_select
        jnc     short card_boot5
        mov     word ptr cs:[m_note], offset msg_frag
card_boot4b:
        add     di, 20
        loop    card_boot4a
card_boot6:
        cmp     word ptr cs:[m_note], 0
        jne     short card_boot_x
        mov     word ptr cs:[m_note], offset msg_nodisk
        jmp     short card_boot_x
card_boot5:
        mov     word ptr cs:[m_time], 333
card_boot_x:
        popa
        ret
card_boot endp

; Set up the card and find its FAT volume.  CF=1 (with a message) if that
; fails; then the list is empty.
card_open proc near
        pusha
        push    ds
        push    es
        mov     byte ptr cs:[fs_n], 0
        mov     byte ptr cs:[fs_path], 0
        mov     byte ptr cs:[m_sel], 0
        mov     byte ptr cs:[m_top], 0
        mov     word ptr cs:[fs_cur], -1
        mov     word ptr cs:[fs_cur+2], -1
        mov     word ptr cs:[m_note], offset msg_nocard
        call    sdinit
        cmp     ax, 1
        jc      short card_open_x
        mov     word ptr cs:[m_note], offset msg_nofat
        call    fs_mount
        jc      short card_open_x
        mov     word ptr cs:[m_note], 0
        clc
card_open_x:
        pop     es
        pop     ds
        popa
        ret
card_open endp

; Read the card again while the PC runs (F5): the folder; the images in
; the drives may have moved.
card_again proc near
        pusha
        mov     si, offset fs_path
        mov     di, offset tmp_path
        call    cp_path
        call    card_open
        jc      card_again_x
        ; C:
        cmp     byte ptr cs:[hd_ent], 0
        je      short card_again2
        mov     si, offset hd_path
        call    fs_walk
        jc      short card_again1
        mov     si, offset hd_ent
        call    fs_find
        jc      short card_again1
        call    same_size
        jne     short card_again1
        call    hd_select
        jnc     short card_again2
card_again1:
        mov     word ptr cs:[m_note], offset msg_gone
card_again2:
        ; A:
        call    fd_there
        jz      short card_again4
        mov     si, offset fd_path
        call    fs_walk
        jc      short card_again3
        mov     si, offset fd_new
        call    fs_find
        jc      short card_again3
        cmp     byte ptr cs:[di+E_TYPE], T_FD
        jne     short card_again3
        call    fd_select
        jnc     short card_again4
card_again3:
        mov     byte ptr cs:[fd_pend], 2
        mov     word ptr cs:[m_note], offset msg_gone
card_again4:
        mov     si, offset tmp_path
        call    fs_walk
card_again_x:
        popa
        ret
card_again endp

; ZF=1 if the entries CS:SI and CS:DI have the same size
same_size proc near
        push    ax
        mov     ax, word ptr cs:[si+E_SIZE]
        cmp     ax, word ptr cs:[di+E_SIZE]
        jne     short same_size_x
        mov     ax, word ptr cs:[si+E_SIZE+2]
        cmp     ax, word ptr cs:[di+E_SIZE+2]
same_size_x:
        pop     ax
        ret
same_size endp

; INT 19h: boot from A: if a disk is in it, else from the hard disk
fd_int19:
        cmp     byte ptr cs:[fd_cur], 0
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
        call    boot_ok
        jnc     short fd_boot3
        mov     si, offset msg_nobota
        call    prcs
        cmp     byte ptr cs:[hd_ent], 0
        jne     short fd_boot_hd
        jmp     short fd_boot_menu
fd_boot3:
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
        cmp     word ptr es:[7dfeh], 0aa55h
        jne     short fd_boot_bad
        call    boot_ok
        jc      short fd_boot_bad
        mov     dx, 80h
        db      0eah
        dw      7c00h, 0
fd_boot_err:
        int     18h
fd_boot_bad:
        mov     si, offset msg_nobotc
        call    prcs
fd_boot_menu:
        mov     si, offset msg_enter
        call    prcs
fd_boot_key:
        mov     ah, 0
        int     16h
        cmp     al, 13
        jne     short fd_boot_key

; restart the PC on purpose, as Ctrl+Alt+Del does (see boot_why)
restart:
        cli
        push    40h
        pop     ds
        mov     word ptr ds:[72h], 1234h
        jmp     coldboot

; Is the sector at 0:7C00 (ES = 0) a program?  CF=1 if clearly not: an empty
; one, one filled with the same word, or a jump to nothing.  The 55AA at the
; end is not asked for, as old games don't have it.
boot_ok proc near
        cld
        mov     di, 7c00h
        mov     ax, es:[di]
        cmp     al, 6
        jb      short boot_ok_x         ; (CF=1)
        mov     cx, 8
        repe    scasw
        je      short boot_ok_no
        mov     bx, 7c02h
        cmp     al, 0ebh
        jne     short boot_ok1
        mov     al, ah                  ; jump short
        cbw
        jmp     short boot_ok2
boot_ok1:
        cmp     al, 0e9h
        clc
        jne     short boot_ok_x
        inc     bx                      ; jump near
        mov     ax, es:[7c01h]
boot_ok2:
        add     bx, ax
        cmp     word ptr es:[bx], 1     ; CF=1 for 0
        ret
boot_ok_no:
        stc
boot_ok_x:
        ret
boot_ok endp

; First of all at every start of the BIOS: was it a reset, or a restart on
; purpose?  A reset (power-on, button, Ctrl+Alt+Backspace, or the keyboard
; controller's) leaves all interrupts masked; Ctrl+Alt+Del and restart set
; the warm boot flag.  Else a program jumped here, or ran into it.
boot_why proc near
        mov     byte ptr cs:[m_crash], 0
        in      al, 21h
        mov     ah, al
        in      al, 0a1h
        and     al, ah
        inc     al
        jz      short boot_why_x
        push    40h
        pop     ds
        cmp     word ptr ds:[72h], 1234h
        je      short boot_why_x
        inc     byte ptr cs:[m_crash]
boot_why_x:
        jmp     pg_off
boot_why endp

; INT 13h for DL < 80h (entered with the caller's flags on the stack)
fd_int13:
        sti
        cld
        cmp     dl, 0
        je      short fdi_a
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
        call    fd_insert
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
        cmp     byte ptr cs:[fd_cur], 0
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

; NMI: the disk menu.  With a stack of its own: the program's may be in a page
; of memory that isn't there, and the card may be out.
fd_nmi:
        cmp     byte ptr cs:[nmi_in], 0
        je      short fd_nmi0
        iret
fd_nmi0:
        mov     byte ptr cs:[nmi_in], 1
        cli
        cld
        mov     cs:[nmi_ax], ax
        mov     cs:[nmi_ss], ss
        mov     cs:[nmi_sp], sp
        mov     ax, cs
        mov     ss, ax
        mov     sp, nmi_stack
        pusha
        push    ds
        push    es
        ; the pager off the card
        mov     dx, 30ah
        mov     al, cs:[pg_on]
        mov     ah, 0
        or      al, 2
        out     dx, ax
        mov     dx, 308h
fd_nmi1:
        in      ax, dx
        test    al, 4
        jnz     short fd_nmi1
        test    al, 8
        jnz     fd_nmi_lost
        push    40h
        pop     ds
        mov     al, ds:[49h]
        cmp     al, 3
        jbe     short fd_nmi_menu
        cmp     al, 7
        je      short fd_nmi_menu
        call    fd_next                 ; graphics mode
        jmp     short fd_nmi_keys
fd_nmi_menu:
        call    menu
fd_nmi_keys:
        ; the menu took the Ctrl and Alt releases: they are up now
        and     byte ptr ds:[17h], not 0ch
        and     byte ptr ds:[18h], not 03h
        and     byte ptr ds:[96h], not 0ch
        mov     dx, 30ah
        mov     al, cs:[pg_on]
        mov     ah, 0
        out     dx, ax
        pop     es
        pop     ds
        popa
        mov     ss, cs:[nmi_ss]
        mov     sp, cs:[nmi_sp]
        mov     ax, cs:[nmi_ax]
        mov     byte ptr cs:[nmi_in], 0
        iret

        ; a page couldn't be read or saved
fd_nmi_lost:
        push    0
        pop     ds
        mov     word ptr ds:[10h*4], offset int10x
        mov     ds:[10h*4+2], cs
        mov     ax, 3
        int     10h
        mov     si, offset msg_lost
        call    prcs
fd_nmi_l1:
        call    m_key
        cmp     al, 1ch
        jne     short fd_nmi_l1
        jmp     restart

; put in the next floppy image of the folder, after the last none
fd_next proc near
        cmp     byte ptr cs:[sd_busy], 0
        jne     short fd_next_x
        mov     di, fs_list
        mov     cl, cs:[fs_n]
        xor     ch, ch
        call    fd_there
        jz      short fd_next2
        mov     si, offset fd_new
        call    fs_find
        jc      short fd_next2          ; (another folder: its first)
        ; go on after that one
        mov     ax, di
        sub     ax, fs_list
        mov     dl, 20
        div     dl
        sub     cl, al
        dec     cl
        add     di, 20
        jmp     short fd_next3
fd_next2:
        mov     di, fs_list
fd_next3:
        jcxz    short fd_next5
fd_next4:
        cmp     byte ptr cs:[di+E_TYPE], T_FD
        jne     short fd_next4a
        call    fd_select
        jnc     short fd_beep
fd_next4a:
        add     di, 20
        loop    fd_next4
fd_next5:
        mov     byte ptr cs:[fd_pend], 2
        call    fd_beep
        jmp     short fd_beep
fd_next_x:
        ret
fd_next endp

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

; ================================================================ menu ====

; character AL at ES:DI, not past the end of the row
m_ch proc near
        cmp     di, cs:[m_end]
        jae     short m_ch_x
        mov     ah, cs:[m_attr]
        stosw
m_ch_x:
        ret
m_ch endp

; the string CS:SI
m_puts proc near
        lods    byte ptr cs:[si]
        test    al, al
        jz      short m_ch_x
        call    m_ch
        jmp     short m_puts
m_puts endp

; the 8.3 name at CS:SI
m_name proc near
        push    cx
        push    si
        mov     cx, 11
m_name1:
        cmp     cx, 3
        jne     short m_name2
        cmp     byte ptr cs:[si], ' '
        je      short m_name4
        cmp     byte ptr cs:[si-8], '.' ; ".."
        je      short m_name4
        mov     al, '.'
        call    m_ch
m_name2:
        lods    byte ptr cs:[si]
        cmp     al, ' '
        je      short m_name3
        call    m_ch
m_name3:
        loop    m_name1
m_name4:
        pop     si
        pop     cx
        ret
m_name endp

; the folder CS:SI and the name of entry CS:BX
m_full proc near
        call    m_puts
        mov     al, '\'
        call    m_ch
        mov     si, bx
        jmp     short m_name
m_full endp

; AX in decimal
m_num proc near
        push    dx
        xor     dx, dx
        div     word ptr cs:[ten]
        test    ax, ax
        jz      short m_num1
        call    m_num
m_num1:
        mov     al, dl
        add     al, '0'
        call    m_ch
        pop     dx
        ret
m_num endp

; start screen row AL: fill it with spaces, ES:DI = its first character
m_row proc near
        push    cx
        mul     byte ptr cs:[m_cols]
        shl     ax, 1
        add     ax, cs:[m_page]
        mov     di, ax
        push    di
        mov     cl, cs:[m_cols]
        xor     ch, ch
        mov     al, ' '
        mov     ah, cs:[m_attr]
        rep     stosw
        mov     cs:[m_end], di
        pop     di
        pop     cx
        ret
m_row endp

; draw it all.  ES = 0B800h
m_draw proc near
        pusha
        mov     byte ptr cs:[m_attr], 1fh
        ; the drives
        mov     al, 0
        call    m_row
        mov     si, offset m_t_c
        call    m_puts
        cmp     byte ptr cs:[hd_ent], 0
        je      short m_draw1
        mov     si, offset hd_path
        mov     bx, offset hd_ent
        call    m_full
        jmp     short m_draw2
m_draw1:
        mov     si, offset m_t_none
        call    m_puts
m_draw2:
        mov     al, 1
        call    m_row
        mov     si, offset m_t_a
        call    m_puts
        call    fd_there
        jz      short m_draw3
        mov     si, offset fd_path
        mov     bx, offset fd_new
        call    m_full
        jmp     short m_draw4
m_draw3:
        mov     si, offset m_t_empty
        call    m_puts
m_draw4:
        ; the memory
        mov     al, 2
        call    m_row
        mov     si, offset m_t_mem448
        cmp     byte ptr cs:[pg_on], 0
        je      short m_draw5
        mov     si, offset m_t_mem640
m_draw5:
        call    m_puts
        cmp     word ptr cs:[m_time], 0
        je      short m_draw6
        mov     si, offset m_t_time
        call    m_puts
m_draw6:
        ; the message
        mov     byte ptr cs:[m_attr], 1eh
        mov     al, 3
        call    m_row
        mov     si, cs:[m_note]
        test    si, si
        jz      short m_draw7
        call    m_puts
m_draw7:
        mov     byte ptr cs:[m_attr], 1fh
        ; the folder
        mov     al, 4
        call    m_row
        mov     si, offset m_t_folder
        call    m_puts
        mov     si, offset fs_path
        cmp     byte ptr cs:[si], 0
        jne     short m_draw8
        mov     si, offset m_t_root
m_draw8:
        call    m_puts
        ; the list
        xor     cx, cx
m_draw9:
        mov     dl, cs:[m_top]
        add     dl, cl                  ; entry
        mov     byte ptr cs:[m_attr], 1fh
        cmp     dl, cs:[m_sel]
        jne     short m_draw10
        mov     byte ptr cs:[m_attr], 70h
m_draw10:
        mov     al, cl
        add     al, ML_ROW
        call    m_row
        call    m_entry
        inc     cx
        cmp     cl, ML_ROWS
        jb      short m_draw9
        mov     byte ptr cs:[m_attr], 1fh
        mov     al, 24
        call    m_row
        mov     si, offset m_t_help
        cmp     byte ptr cs:[m_cols], 80
        jae     short m_draw11
        mov     si, offset m_t_help40
m_draw11:
        call    m_puts
        popa
        ret
m_draw endp

; write entry DL at ES:DI
m_entry proc near
        push    cx
        mov     si, offset m_t_eject
        cmp     dl, 1
        je      short m_entry1
        ja      short m_entry2
        mov     si, offset m_t_start
        cmp     byte ptr cs:[m_boot], 0
        jne     short m_entry1
        mov     si, offset m_t_goon
m_entry1:
        call    m_puts
        pop     cx
        ret
m_entry2:
        call    m_file
        jc      short m_entry_x
        mov     al, ' '
        call    m_ch
        push    di
        call    m_name
        pop     di
        add     di, 14*2
        mov     bl, cs:[si+E_TYPE]
        mov     ax, word ptr cs:[si+E_SIZE]
        mov     dx, word ptr cs:[si+E_SIZE+2]
        mov     si, offset m_t_dir
        cmp     bl, T_DIR
        je      short m_entry1
        ; the size, K or M
        mov     cl, 10
        shr     ax, cl
        mov     cx, dx
        shl     cx, 6
        or      ax, cx                  ; K, if it is below 64M
        mov     si, offset m_t_fd
        mov     bh, 'K'
        cmp     bl, T_FD
        je      short m_entry3
        mov     si, offset m_t_hd
        cmp     dx, 100h                ; 16M
        jb      short m_entry3
        mov     ax, dx
        shr     ax, 4
        mov     bh, 'M'
m_entry3:
        push    ax
        call    m_puts
        pop     ax
        call    m_num
        mov     al, bh
        call    m_ch
m_entry_x:
        pop     cx
        ret
m_entry endp

; entry DL -> CS:SI, CF=1 if there is none
m_file proc near
        push    ax
        mov     al, dl
        sub     al, M_FIXED
        cmp     al, cs:[fs_n]
        cmc
        jc      short m_file_x
        mov     ah, 20
        mul     ah
        add     ax, fs_list
        mov     si, ax
        clc
m_file_x:
        pop     ax
        ret
m_file endp

; wait for a key: AL = scan code; 0 when m_time is up
m_key proc near
        push    cx
        push    dx
m_key0:
        mov     dx, 1000                ; 15ms
m_key1:
        in      al, 64h
        test    al, 1
        jz      short m_key2
        in      al, 60h
        test    al, 80h
        jz      short m_key_x           ; (not a release, E0, E1)
m_key2:
        mov     cx, 1
        call    fd_wait15
        dec     dx
        jnz     short m_key1
        cmp     word ptr cs:[m_time], 0
        je      short m_key0
        dec     word ptr cs:[m_time]
        jnz     short m_key0
        mov     al, 0
m_key_x:
        pop     dx
        pop     cx
        ret
m_key endp

; The menu.  DS = 40h, interrupts off (keys are read from the controller
; directly), a text mode.
menu proc near
        pusha
        push    es
        mov     al, ds:[4ah]            ; columns (40 or 80)
        mov     cs:[m_cols], al
        mov     ax, ds:[4eh]
        mov     cs:[m_page], ax
        ; save the screen
        call    m_size
        push    ds
        mov     si, cs:[m_page]
        push    0b800h
        pop     ds
        push    cs
        pop     es
        mov     di, fd_save
        rep     movsw
        pop     ds
        push    0b800h
        pop     es
        ; the cursor off the screen
        mov     dx, 3d4h
        in      al, dx
        mov     cs:[m_crtc], al
        mov     al, 0eh
        out     dx, al
        inc     dx
        in      al, dx
        mov     cs:[m_curs], al
        mov     al, 3fh
        out     dx, al
        cmp     byte ptr cs:[m_boot], 0
        jne     short menu1
        mov     word ptr cs:[m_note], 0
        mov     byte ptr cs:[m_sel], 0
        mov     byte ptr cs:[m_top], 0
menu1:
        call    m_draw
        call    m_key
        mov     word ptr cs:[m_time], 0
        mov     word ptr cs:[m_note], 0
        mov     bl, cs:[m_sel]
        mov     bh, cs:[fs_n]
        add     bh, M_FIXED - 1         ; the last entry
        cmp     al, 0
        je      menu_done
        cmp     al, 1                   ; Esc
        je      menu_done
        cmp     al, 48h                 ; up
        je      short menu_up
        cmp     al, 50h                 ; down
        je      short menu_down
        cmp     al, 49h                 ; page up
        je      short menu_pgup
        cmp     al, 4bh                 ; left
        je      short menu_pgup
        cmp     al, 51h                 ; page down
        je      short menu_pgdn
        cmp     al, 4dh                 ; right
        je      short menu_pgdn
        cmp     al, 47h                 ; Home
        je      short menu_home
        cmp     al, 4fh                 ; End
        je      short menu_end
        cmp     al, 1ch                 ; Enter
        je      menu_enter
        cmp     al, 39h                 ; Space
        je      menu_enter
        cmp     al, 0eh                 ; Backspace
        je      menu_back
        cmp     al, 53h                 ; Del
        je      menu_eject
        cmp     al, 3fh                 ; F5
        je      menu_f5
        jmp     menu1
menu_up:
        sub     bl, 1
        jnc     short menu_sel
menu_end:
        mov     bl, bh
        jmp     short menu_sel
menu_down:
        inc     bl
        cmp     bl, bh
        jbe     short menu_sel
menu_home:
        mov     bl, 0
        jmp     short menu_sel
menu_pgup:
        sub     bl, ML_ROWS - 1
        jnc     short menu_sel
        jmp     short menu_home
menu_pgdn:
        add     bl, ML_ROWS - 1
        cmp     bl, bh
        jbe     short menu_sel
        mov     bl, bh
menu_sel:
        mov     cs:[m_sel], bl
        ; keep it on the screen
        mov     al, cs:[m_top]
        cmp     bl, al
        jae     short menu_sel1
        mov     al, bl
menu_sel1:
        mov     ah, bl
        sub     ah, al
        cmp     ah, ML_ROWS
        jb      short menu_sel2
        mov     al, bl
        sub     al, ML_ROWS - 1
menu_sel2:
        mov     cs:[m_top], al
        jmp     menu1

menu_busy:
        mov     word ptr cs:[m_note], offset msg_busy
        jmp     menu1

menu_back:
        cmp     byte ptr cs:[sd_busy], 0
        jne     short menu_busy
        cmp     byte ptr cs:[fs_n], 0
        je      short menu_back_x
        mov     di, fs_list
        cmp     byte ptr cs:[di], '.'
        je      short menu_cd
menu_back_x:
        jmp     menu1
menu_cd:
        call    fs_cd
        mov     bl, 0
        cmp     byte ptr cs:[fs_n], 0
        je      short menu_sel
        mov     bl, M_FIXED
        jmp     short menu_sel

menu_eject:
        mov     byte ptr cs:[fd_pend], 2
        jmp     menu1

menu_f5:
        cmp     byte ptr cs:[sd_busy], 0
        jne     short menu_busy
        cmp     byte ptr cs:[m_boot], 0
        je      short menu_f5a
        call    card_boot
        mov     word ptr cs:[m_time], 0
        jmp     menu1
menu_f5a:
        call    card_again
        jmp     menu1

menu_enter:
        cmp     bl, 1
        jb      short menu_done
        je      short menu_eject
        cmp     byte ptr cs:[sd_busy], 0
        jne     short menu_busy
        mov     dl, bl
        call    m_file
        jc      short menu_back_x
        mov     di, si
        cmp     byte ptr cs:[di+E_TYPE], T_FD
        jb      short menu_enter1
        call    fd_select
        jc      short menu_frag
        cmp     byte ptr cs:[m_boot], 0
        je      short menu_done
menu_first:
        mov     bl, 0
        jmp     menu_sel
menu_frag:
        mov     word ptr cs:[m_note], offset msg_frag
        jmp     menu1
menu_enter1:
        cmp     byte ptr cs:[di+E_TYPE], T_DIR
        je      short menu_cd
        cmp     byte ptr cs:[m_boot], 0
        jne     short menu_enter2
        mov     word ptr cs:[m_note], offset msg_hdlater
        jmp     menu1
menu_enter2:
        call    hd_select
        jc      short menu_frag
        jmp     short menu_first

menu_done:
        ; not without a disk, or without the card that has the memory
        cmp     byte ptr cs:[m_boot], 0
        je      short menu_done1
        cmp     byte ptr cs:[hd_ent], 0
        jne     short menu_done1
        call    fd_there
        jnz     short menu_done1
        mov     word ptr cs:[m_note], offset msg_nodisk
        jmp     menu1
menu_done1:
        cmp     byte ptr cs:[pg_on], 0
        je      short menu_leave
        cmp     byte ptr cs:[sd_busy], 0
        jne     short menu_leave
        call    pg_check
        jnc     short menu_leave
        push    word ptr cs:[m_note]    ; taken out and put back?
        call    sdinit
        pop     word ptr cs:[m_note]
        call    pg_check
        jnc     short menu_leave
        mov     word ptr cs:[m_note], offset msg_putback
        jmp     menu1
menu_leave:
        ; wait for a key release, so that the code left in the keyboard
        ; controller for the pending keyboard interrupt is a release
        mov     cx, 40000               ; up to 0.6s
menu_rel:
        in      al, 64h
        test    al, 1
        jz      short menu_rel1
        in      al, 60h
        test    al, 80h
        jnz     short menu_rel2
menu_rel1:
        push    cx
        mov     cx, 1
        call    fd_wait15
        pop     cx
        loop    menu_rel
menu_rel2:
        mov     dx, 3d5h
        mov     al, cs:[m_curs]
        out     dx, al
        dec     dx
        mov     al, cs:[m_crtc]
        out     dx, al
        ; the screen as it was
        call    m_size
        push    ds
        push    cs
        pop     ds
        mov     si, fd_save
        mov     di, ds:[m_page]
        rep     movsw
        pop     ds
        pop     es
        popa
        ret
menu endp

; CX = the screen's words
m_size proc near
        mov     al, 25
        mul     byte ptr cs:[m_cols]
        mov     cx, ax
        ret
m_size endp

; the RAM from FSBUF on is used for tables (see pcxt_ext.inc)
if ($ - fd_cur) gt 2000h          ; fd_cur is at F000:8000
        .err <floppy code reaches FSBUF>
endif
if fd_save + 4000 + 400 gt nmi_stack
        .err <no room for the NMI stack>
endif
