; ---------------------------------------------------------------------------
; Phoenix PC/XT BIOS extensions (F000:C000-DFFF)
;
;  - MCGA video: modes 11h (640x480x2) and 13h (320x200x256), the DAC
;    functions (INT 10h AH=10h), display identification (AH=1Ah, MCGA),
;    font information (AH=11h) and text output in the graphics modes.
;  - The SD card's FAT16/FAT32 file system: folders, and in them *.IMG and
;    *.IMA files.  Files of a floppy disk size are floppy images, the others
;    hard disk images.  A file must not be fragmented.
;  - 640K of memory with the page file PAGEFILE.DAT (rtl/pcxt_pager.v).
;    The CHS geometry comes from the image's own partition boot sector, so
;    images made elsewhere (16 heads, 255 heads) work.
;
; Copyright (C) 2026, GPLv3 like the rest of the core.
; ---------------------------------------------------------------------------

; ============================================================ variables ====
; (the BIOS lives in writable block RAM)
hd_base         dd      0               ; first card sector of the disk
hd_secs         dd      0               ; disk size in sectors
hd_heads        dw      255             ; CHS geometry
hd_spt          dw      63
fs_lba          dd      0               ; sector to read
fs_cur          dd      -1              ; sector in the buffer
fs_part         dd      0               ; volume start
fs_fat          dd      0               ; first FAT sector
fs_root         dd      0               ; FAT16 root folder sector
fs_data         dd      0               ; cluster 2 sector
fs_rootsec      dw      0               ; FAT16 root folder sectors
fs_rootclus     dd      0               ; FAT32 root folder cluster
fs_spc          db      0               ; sectors per cluster
fs_spcsh        db      0               ; log2(sectors per cluster)
fs_fat32        db      0
fs_clus         dd      0               ; scratch cluster
fs_cnt          dd      0               ; scratch count
fs_dir          dd      0               ; the folder listed: cluster, 0 = the root
fs_path         db      PATHLEN dup (0) ; its path, \PCXT\GAMES (empty: the root)
hd_ent          db      20 dup (0)      ; the hard disk's file (0: none)
hd_path         db      PATHLEN dup (0) ; and folder
pg_ent          db      20 dup (0)      ; the page file
pg_base         dd      0
pg_on           db      0
pg_stamp        db      16 dup (0)      ; what its first sector says

; ============================================================ messages ====
msg_mb          db      ' MB', 13, 10, 0
msg_crlf        db      13, 10, 0
msg_mem1        db      'Memory:    ', 0
msg_mem2        db      'K', 13, 10, 0
msg_hd          db      'Hard disk: ', 0
msg_fd          db      'Floppy:    ', 0
msg_none        db      'none', 13, 10, 0
bioscont        db      13, 10, 'Phoenix PC/XT: 80186 (Next186) at 25MHz, MCGA, Adlib', 13, 10
                db      'Ctrl+Alt+Keypad -/+: CPU speed', 13, 10, 13, 10, 0

; SD card address of sector DX:AX: SDHC cards take sector numbers, older
; cards byte addresses
sdaddr proc near
        cmp     byte ptr cs:[sdtype], 1
        jz      short sdaddr1
        mov     dh, dl
        mov     dl, ah
        mov     ah, al
        mov     al, 0
        shl     ax, 1
        rcl     dx, 1
sdaddr1:
        ret
sdaddr endp

; ============================================================== FAT =======

; read sector fs_lba (card sector) into FSBUF:0000, unless it is there
; already.  CF=1 on error.  Keeps all registers.
fs_read proc near
        pusha
        push    es
        mov     ax, word ptr cs:[fs_lba]
        mov     dx, word ptr cs:[fs_lba+2]
        cmp     ax, word ptr cs:[fs_cur]
        jne     short fs_read1
        cmp     dx, word ptr cs:[fs_cur+2]
        je      short fs_read_ok
fs_read1:
        mov     word ptr cs:[fs_cur], -1
        mov     word ptr cs:[fs_cur+2], -1
        push    FSBUF
        pop     es
        xor     bx, bx
        mov     cx, 1
        call    sdread
        cmp     ax, 1
        jb      short fs_read_err
        mov     ax, word ptr cs:[fs_lba]
        mov     dx, word ptr cs:[fs_lba+2]
        mov     word ptr cs:[fs_cur], ax
        mov     word ptr cs:[fs_cur+2], dx
fs_read_ok:
        clc
fs_read_err:
        pop     es
        popa
        ret
fs_read endp

; DX:AX = sector of cluster DX:AX
fs_clus2lba proc near
        sub     ax, 2
        sbb     dx, 0
        mov     cl, cs:[fs_spcsh]
        jcxz    short fs_c2l2           ; (CH = 0 from the caller)
fs_c2l1:
        shl     ax, 1
        rcl     dx, 1
        dec     cl
        jnz     short fs_c2l1
fs_c2l2:
        add     ax, word ptr cs:[fs_data]
        adc     dx, word ptr cs:[fs_data+2]
        ret
fs_clus2lba endp

; DX:AX = next cluster of cluster DX:AX (FAT16 end marks are widened to
; FAT32 ones).  CF=1 on read error.
fs_next proc near
        push    bx
        push    cx
        push    ds
        cmp     byte ptr cs:[fs_fat32], 0
        jne     short fs_next32
        ; FAT16: 256 entries a sector
        mov     bx, ax
        mov     al, ah
        xor     ah, ah                  ; AX = sector within the FAT
        and     bx, 0ffh
        shl     bx, 1
        xor     dx, dx
        call    fs_fatsec
        jc      short fs_next_x
        mov     ax, [bx]
        xor     dx, dx
        cmp     ax, 0fff8h
        jb      short fs_next_ok
        mov     dx, 0fffh               ; end of chain: 0FFFFFF8h
        mov     ax, 0fff8h
        jmp     short fs_next_ok
fs_next32:
        ; FAT32: 128 entries a sector
        mov     bx, ax
        and     bx, 7fh
        shl     bx, 2
        mov     cx, 7
fs_next32a:
        shr     dx, 1
        rcr     ax, 1
        loop    fs_next32a
        call    fs_fatsec
        jc      short fs_next_x
        mov     ax, [bx]
        mov     dx, [bx+2]
        and     dx, 0fffh
fs_next_ok:
        clc
fs_next_x:
        pop     ds
        pop     cx
        pop     bx
        ret
fs_next endp

; read FAT sector DX:AX (relative), DS = FSBUF.  CF=1 on error.
fs_fatsec proc near
        add     ax, word ptr cs:[fs_fat]
        adc     dx, word ptr cs:[fs_fat+2]
        mov     word ptr cs:[fs_lba], ax
        mov     word ptr cs:[fs_lba+2], dx
        push    FSBUF
        pop     ds
        jmp     fs_read
fs_fatsec endp

;---------------------------------------------------------------------
; look at one folder sector in FSBUF:0000: folders and images go into the
; list.  ZF=1 when the end of the folder was found.
fs_scan proc near
        push    FSBUF
        pop     ds
        push    cs
        pop     es
        xor     si, si
fs_scan1:
        mov     al, [si]
        test    al, al
        jnz     short fs_scan1a
        ret                             ; end of folder (ZF=1)
fs_scan1a:
        cmp     al, 0e5h
        je      fs_scan_next
        mov     bl, [si+0bh]
        test    bl, 0eh                 ; hidden, system, volume label (or LFN)
        jnz     fs_scan_next
        mov     bh, T_DIR
        test    bl, 10h
        jz      short fs_scan2
        cmp     al, '.'                 ; "." no, ".." yes
        jne     short fs_scan_add
        cmp     byte ptr [si+1], '.'
        je      short fs_scan_add
        jmp     fs_scan_next
fs_scan2:
        push    si
        mov     di, offset pg_name
        mov     cx, 11
        repe    cmpsb
        pop     si
        mov     bh, T_PAGE
        je      short fs_scan_page
        cmp     word ptr [si+8], 'MI'   ; "IM"
        jne     short fs_scan_next
        cmp     byte ptr [si+10], 'G'   ; IMG or IMA
        je      short fs_scan3
        cmp     byte ptr [si+10], 'A'
        jne     short fs_scan_next
fs_scan3:
        mov     ax, [si+1ch]
        mov     dx, [si+1eh]
        mov     cx, ax
        or      cx, dx
        jz      short fs_scan_next      ; empty
        call    fd_sectors
        mov     bh, T_HD
        jc      short fs_scan_add
        mov     bh, T_FD
fs_scan_add:
        mov     cl, cs:[fs_n]
        cmp     cl, FS_MAX
        jae     short fs_scan_next
        inc     byte ptr cs:[fs_n]
        ; the place for it: after those that sort before it
        mov     al, 20
        mul     cl
        add     ax, fs_list
        mov     di, ax                  ; the end of the list
fs_scan4:
        cmp     di, fs_list
        je      short fs_scan6
        call    fs_before               ; does it go before the one before DI?
        jnc     short fs_scan6
        push    si                      ; move that one up
        push    ds
        push    cs
        pop     ds
        lea     si, [di-20]
        mov     cx, 10
        rep     movsw
        pop     ds
        pop     si
        sub     di, 40
        jmp     short fs_scan4
fs_scan6:
        call    fs_entry
        jmp     short fs_scan_next
fs_scan_page:
        mov     di, offset pg_ent
        call    fs_entry
fs_scan_next:
        add     si, 32
        cmp     si, 512
        jae     short fs_scan_x
        jmp     fs_scan1
fs_scan_x:
        or      si, si                  ; ZF=0
        ret
fs_scan endp

; make the entry ES:DI from the folder's [SI], type BH
fs_entry proc near
        push    si
        mov     cx, 11
        rep     movsb
        pop     si
        mov     ax, [si+1ah]            ; first cluster
        stosw
        mov     ax, [si+14h]
        cmp     byte ptr cs:[fs_fat32], 0
        jne     short fs_entry1
        xor     ax, ax
fs_entry1:
        stosw
        mov     ax, [si+1ch]            ; size
        stosw
        mov     ax, [si+1eh]
        stosw
        mov     al, bh
        stosb
        ret
fs_entry endp

; CF=1 if [SI] (type BH) sorts before the entry at CS:DI-20: folders first,
; then by name
fs_before proc near
        push    si
        push    di
        sub     di, 20
        mov     al, es:[di+E_TYPE]
        cmp     al, 1
        cmc
        sbb     al, al                  ; 0 for a folder, 0FFh for a file
        mov     ah, bh
        cmp     ah, 1
        cmc
        sbb     ah, ah
        cmp     ah, al
        jne     short fs_before_x
        mov     cx, 11
        repe    cmpsb
fs_before_x:
        pop     di
        pop     si
        ret
fs_before endp

pg_name         db      'PAGEFILEDAT'
start_name      db      'PCXT       '

; DX:AX = size in bytes -> AX = sectors, CS:BX = fd_geo entry; CF=1 if it is
; not a floppy's
fd_sectors proc near
        test    ax, 1ffh
        jnz     short fd_sectors_no
        cmp     dx, 40h                 ; 4M
        jae     short fd_sectors_no
        push    cx
        mov     cl, 9
        shr     ax, cl
        mov     cl, 7
        shl     dx, cl
        pop     cx
        or      ax, dx
        jmp     fd_findgeo
fd_sectors_no:
        stc
        ret
fd_sectors endp

; Find the volume.  CF=1 if there is no FAT volume.
fs_mount proc near
        xor     ax, ax
        mov     word ptr cs:[fs_lba], ax
        mov     word ptr cs:[fs_lba+2], ax
        mov     word ptr cs:[fs_part], ax
        mov     word ptr cs:[fs_part+2], ax
        call    fs_read
        jc      short fs_mount_err
        push    FSBUF
        pop     ds
        cmp     word ptr ds:[1feh], 0aa55h
        jne     short fs_mount_err
        call    fs_isvbr
        je      short fs_mount_vbr
        ; partition table: first FAT partition
        mov     si, 1beh
fs_mount1:
        mov     al, [si+4]
        cmp     al, 1
        je      short fs_mount2
        cmp     al, 4
        je      short fs_mount2
        cmp     al, 6
        je      short fs_mount2
        cmp     al, 0bh
        je      short fs_mount2
        cmp     al, 0ch
        je      short fs_mount2
        cmp     al, 0eh
        je      short fs_mount2
        add     si, 16
        cmp     si, 1feh
        jb      short fs_mount1
fs_mount_err:
        stc
        ret
fs_mount2:
        mov     ax, [si+8]
        mov     dx, [si+10]
        mov     word ptr cs:[fs_part], ax
        mov     word ptr cs:[fs_part+2], dx
        mov     word ptr cs:[fs_lba], ax
        mov     word ptr cs:[fs_lba+2], dx
        call    fs_read
        jc      short fs_mount_err
        call    fs_isvbr
        jne     short fs_mount_err
fs_mount_vbr:
        ; BPB
        mov     al, ds:[0dh]
        mov     cs:[fs_spc], al
        xor     cx, cx
fs_mount3:
        shr     al, 1
        jz      short fs_mount4
        inc     cx
        jmp     short fs_mount3
fs_mount4:
        mov     cs:[fs_spcsh], cl
        mov     ax, word ptr cs:[fs_part]
        mov     dx, word ptr cs:[fs_part+2]
        add     ax, ds:[0eh]            ; reserved sectors
        adc     dx, 0
        mov     word ptr cs:[fs_fat], ax
        mov     word ptr cs:[fs_fat+2], dx
        ; FAT size
        mov     bx, ds:[16h]
        xor     di, di
        mov     byte ptr cs:[fs_fat32], 0
        test    bx, bx
        jnz     short fs_mount5
        mov     bx, ds:[24h]
        mov     di, ds:[26h]
        mov     byte ptr cs:[fs_fat32], 1
fs_mount5:
        mov     cl, ds:[10h]            ; number of FATs
        xor     ch, ch
fs_mount6:
        add     ax, bx
        adc     dx, di
        loop    fs_mount6
        mov     word ptr cs:[fs_root], ax
        mov     word ptr cs:[fs_root+2], dx
        mov     cx, ds:[11h]            ; root entries
        add     cx, 15
        shr     cx, 4
        mov     cs:[fs_rootsec], cx
        add     ax, cx
        adc     dx, 0
        mov     word ptr cs:[fs_data], ax
        mov     word ptr cs:[fs_data+2], dx
        mov     ax, ds:[2ch]
        mov     word ptr cs:[fs_rootclus], ax
        mov     ax, ds:[2eh]
        mov     word ptr cs:[fs_rootclus+2], ax

        clc
        ret
fs_mount endp

; List the folder fs_dir
fs_ls proc near
        push    ds
        push    es
        pusha
        call    fs_ls0
        popa
        pop     es
        pop     ds
        ret
fs_ls endp
fs_ls0 proc near
        mov     byte ptr cs:[fs_n], 0
        mov     ax, word ptr cs:[fs_dir]
        mov     dx, word ptr cs:[fs_dir+2]
        mov     cx, ax
        or      cx, dx
        jnz     short fs_mount32a
        cmp     byte ptr cs:[fs_fat32], 0
        jne     short fs_mount32
        mov     ax, word ptr cs:[fs_root]
        mov     dx, word ptr cs:[fs_root+2]
        mov     cx, cs:[fs_rootsec]
fs_mount7:
        mov     word ptr cs:[fs_lba], ax
        mov     word ptr cs:[fs_lba+2], dx
        call    fs_read
        jc      short fs_mount_ok
        push    ax
        push    cx
        push    dx
        call    fs_scan
        pop     dx
        pop     cx
        pop     ax
        jz      short fs_mount_ok
        add     ax, 1
        adc     dx, 0
        loop    fs_mount7
fs_mount_ok:
        clc
        ret

fs_mount32:
        mov     ax, word ptr cs:[fs_rootclus]
        mov     dx, word ptr cs:[fs_rootclus+2]
fs_mount32a:
        cmp     dx, 0fffh
        jae     short fs_mount_ok       ; end of chain (or bad)
        mov     word ptr cs:[fs_clus], ax
        mov     word ptr cs:[fs_clus+2], dx
        xor     ch, ch
        call    fs_clus2lba
        mov     cl, cs:[fs_spc]
        xor     ch, ch
fs_mount32b:
        mov     word ptr cs:[fs_lba], ax
        mov     word ptr cs:[fs_lba+2], dx
        call    fs_read
        jc      short fs_mount_ok
        push    ax
        push    cx
        push    dx
        call    fs_scan
        pop     dx
        pop     cx
        pop     ax
        jz      short fs_mount_ok
        add     ax, 1
        adc     dx, 0
        loop    fs_mount32b
        mov     ax, word ptr cs:[fs_clus]
        mov     dx, word ptr cs:[fs_clus+2]
        call    fs_next
        jc      short fs_mount_ok
        jmp     short fs_mount32a
fs_ls0 endp

; find the entry whose name is that of CS:SI -> CS:DI, CF=1 if there is none
fs_find proc near
        push    ds
        push    es
        push    cx
        push    dx
        push    cs
        pop     ds
        push    cs
        pop     es
        mov     di, fs_list
        mov     dl, ds:[fs_n]
fs_find1:
        sub     dl, 1
        jc      short fs_find_x
        push    si
        push    di
        mov     cx, 11
        repe    cmpsb
        pop     di
        pop     si
        je      short fs_find_x         ; (CF=0)
        add     di, 20
        jmp     short fs_find1
fs_find_x:
        pop     dx
        pop     cx
        pop     es
        pop     ds
        ret
fs_find endp

; go to the folder of entry CS:DI and list it.  CF=1 if the path would be
; too long.
fs_cd proc near
        pusha
        push    ds
        push    es
        push    cs
        pop     ds
        push    cs
        pop     es
        mov     ax, [di+E_CLUS]
        mov     dx, [di+E_CLUS+2]
        mov     si, di
        ; the end of the path
        mov     di, offset fs_path
        mov     bx, di                  ; its last part
fs_cd1:
        cmp     byte ptr [di], 0
        je      short fs_cd2
        cmp     byte ptr [di], '\'
        jne     short fs_cd1a
        mov     bx, di
fs_cd1a:
        inc     di
        jmp     short fs_cd1
fs_cd2:
        cmp     byte ptr [si], '.'
        jne     short fs_cd3
        mov     byte ptr [bx], 0        ; up
        jmp     short fs_cd6
fs_cd3:
        cmp     di, offset fs_path + PATHLEN - 14
        cmc
        jc      short fs_cd_x
        push    ax
        mov     al, '\'
        stosb
        mov     cx, 11
fs_cd4:
        cmp     cx, 3
        jne     short fs_cd4a
        cmp     byte ptr [si], ' '
        je      short fs_cd5
        mov     al, '.'
        stosb
fs_cd4a:
        lodsb
        cmp     al, ' '
        je      short fs_cd4b
        stosb
fs_cd4b:
        loop    fs_cd4
fs_cd5:
        mov     al, 0
        stosb
        pop     ax
fs_cd6:
        mov     word ptr [fs_dir], ax
        mov     word ptr [fs_dir+2], dx
        call    fs_ls
        clc
fs_cd_x:
        pop     es
        pop     ds
        popa
        ret
fs_cd endp

; list the root
fs_root_ls proc near
        mov     word ptr cs:[fs_dir], 0
        mov     word ptr cs:[fs_dir+2], 0
        mov     byte ptr cs:[fs_path], 0
        jmp     fs_ls
fs_root_ls endp

; list the folder with the path CS:SI.  CF=1 if it isn't there (then the
; list is that of the last one that is).
fs_walk proc near
        pusha
        push    ds
        push    es
        push    cs
        pop     ds
        push    cs
        pop     es
        call    fs_root_ls
fs_walk1:
        lodsb                           ; the backslash, or the end
        test    al, al
        jz      short fs_walk_x         ; (CF=0)
        ; the next part as an 11 character name
        mov     di, offset fs_part8
        mov     al, ' '
        mov     cx, 11
        rep     stosb
        mov     di, offset fs_part8
fs_walk2:
        mov     al, [si]
        test    al, al
        jz      short fs_walk4
        cmp     al, '\'
        je      short fs_walk4
        inc     si
        cmp     al, '.'
        jne     short fs_walk3
        mov     di, offset fs_part8 + 8
        jmp     short fs_walk2
fs_walk3:
        stosb
        jmp     short fs_walk2
fs_walk4:
        push    si
        mov     si, offset fs_part8
        call    fs_find
        pop     si
        jc      short fs_walk_x
        cmp     byte ptr [di+E_TYPE], T_DIR
        stc
        jne     short fs_walk_x
        call    fs_cd
        jnc     short fs_walk1
fs_walk_x:
        pop     es
        pop     ds
        popa
        ret
fs_walk endp
fs_part8        db      13 dup (0)
fs_n            db      0               ; entries in the list

; copy PATHLEN bytes, CS:SI to CS:DI
cp_path proc near
        push    cx
        mov     cx, PATHLEN
        jmp     short cp_bytes
cp_path endp
; copy an entry, CS:SI to CS:DI
cp_ent proc near
        push    cx
        mov     cx, 20
cp_bytes:
        push    si
        push    di
        push    ds
        push    es
        push    cs
        pop     ds
        push    cs
        pop     es
        rep     movsb
        pop     es
        pop     ds
        pop     di
        pop     si
        pop     cx
        ret
cp_ent endp

; ZF=1 if FSBUF:0000 is a FAT boot sector (jump, 512 bytes a sector,
; sectors per cluster a power of two)
fs_isvbr proc near
        mov     al, ds:[0]
        cmp     al, 0ebh
        je      short fs_isvbr1
        cmp     al, 0e9h
        jne     short fs_isvbr_x
fs_isvbr1:
        cmp     word ptr ds:[0bh], 512
        jne     short fs_isvbr_x
        mov     al, ds:[0dh]
        test    al, al
        jz      short fs_isvbr_no
        mov     ah, al
        dec     ah
        and     al, ah                  ; ZF=1 if a power of two
fs_isvbr_x:
        ret
fs_isvbr_no:
        inc     al                      ; ZF=0
        ret
fs_isvbr endp

; print the folder CS:SI and the name of entry CS:BX
fs_prpath proc near
        call    prcs
        mov     ax, 0e00h + '\'
        int     10h
        mov     si, bx
        jmp     short fs_prname
fs_prpath endp

; print the 8.3 name at CS:SI (11 bytes)
fs_prname proc near
        push    cx
        push    si
        mov     cx, 8
fs_prname1:
        lods    byte ptr cs:[si]
        cmp     al, ' '
        je      short fs_prname2
        mov     ah, 0eh
        int     10h
fs_prname2:
        loop    fs_prname1
        mov     ax, 0e2eh               ; '.'
        int     10h
        mov     cx, 3
fs_prname3:
        lods    byte ptr cs:[si]
        mov     ah, 0eh
        int     10h
        loop    fs_prname3
        pop     si
        pop     cx
        ret
fs_prname endp

; print a CS string
prcs proc near
        push    es
        push    cs
        pop     es
        call    prts
        pop     es
        ret
prcs endp

; ================================================= the 640K of memory ====

; Paging off: 448K, as after power-on.  What is in memory is lost, except
; for the first 4K.
pg_off proc near
        push    ds
        pusha
        cld
        mov     byte ptr cs:[nmi_in], 0
        mov     byte ptr cs:[sd_busy], 0
        mov     byte ptr cs:[pg_on], 0
        mov     dx, 30ah
        mov     ax, 3                   ; hold
        out     dx, ax
        mov     dx, 308h
pg_off1:
        in      ax, dx
        test    al, 5
        jnz     short pg_off1
        ; only lines of the first 4K in the cache
        push    0
        pop     ds
        xor     si, si
        mov     cx, 16
pg_off2:
        mov     al, [si]
        add     si, 100h
        loop    pg_off2
        mov     dx, 30ah
        mov     ax, 4
        out     dx, ax
        popa
        pop     ds
        ret
pg_off endp

; Paging on, if the page file is there: pg_ent, of 640K, in one piece
pg_start proc near
        pusha
        push    ds
        push    es
        push    cs
        pop     ds
        push    cs
        pop     es
        mov     si, offset pg_ent
        cmp     byte ptr [si], 0
        jz      pg_start_x
        mov     word ptr [m_note], offset msg_pgsmall
        cmp     word ptr [si+E_SIZE+2], 0ah     ; 0A0000h
        jb      pg_start_x
        mov     word ptr [m_note], offset msg_pgfrag
        call    img_check
        jc      pg_start_x
        mov     word ptr [pg_base], ax
        mov     word ptr [pg_base+2], dx
        ; its first 4K are not used for paging (the first page always stays
        ; in memory): mark them, to know the card again
        mov     word ptr [m_note], offset msg_pgerr
        call    pg_first
        jc      pg_start_x
        push    FSBUF
        pop     ds
        mov     si, offset pg_sig
        xor     di, di
        mov     cx, 8
        push    es
        push    ds
        pop     es
pg_start1:
        lods    byte ptr cs:[si]
        scasb
        jne     short pg_start2
        loop    pg_start1
        jmp     short pg_start3
pg_start2:
        mov     si, offset pg_sig       ; a new one: with a random number
        xor     di, di
        mov     cx, 8
        rep     movs byte ptr es:[di], byte ptr cs:[si]
        xor     ax, ax
        out     43h, al
        in      al, 40h
        mov     ah, al
        in      al, 40h
        stosw
        xor     ax, 5aa5h
        stosw
        xor     ax, ax
        stosw
        stosw
pg_start3:
        add     word ptr ds:[12], 1
        adc     word ptr ds:[14], 0
        xor     si, si
        pop     es
        mov     di, offset pg_stamp
        mov     cx, 16
        rep     movsb
        push    FSBUF
        pop     es
        xor     bx, bx
        mov     ax, word ptr cs:[pg_base]
        mov     dx, word ptr cs:[pg_base+2]
        mov     cx, 1
        call    sdwrite
        push    cs
        pop     ds
        cmp     ax, 1
        jne     short pg_start_x
        mov     word ptr [m_note], 0
        mov     ax, word ptr [pg_base]
        mov     dx, word ptr [pg_base+2]
        call    sdaddr
        push    dx
        mov     dx, 304h
        out     dx, ax
        pop     ax
        mov     dx, 306h
        out     dx, ax
        mov     dx, 30ah
        mov     ax, 9
        out     dx, ax
        mov     byte ptr [pg_on], 1
pg_start_x:
        pop     es
        pop     ds
        popa
        ret
pg_start endp

; read the page file's first sector.  CF=1 on error
pg_first proc near
        push    ax
        mov     word ptr cs:[fs_cur], -1
        mov     word ptr cs:[fs_cur+2], -1
        mov     ax, word ptr cs:[pg_base]
        mov     word ptr cs:[fs_lba], ax
        mov     ax, word ptr cs:[pg_base+2]
        mov     word ptr cs:[fs_lba+2], ax
        pop     ax
        jmp     fs_read
pg_first endp

; Is this the card with our page file?  CF=1 if not
pg_check proc near
        push    ds
        push    es
        pusha
        call    pg_first
        jc      short pg_check_x
        push    cs
        pop     ds
        push    FSBUF
        pop     es
        mov     si, offset pg_stamp
        xor     di, di
        mov     cx, 16
        repe    cmpsb
        je      short pg_check_x        ; (CF=0)
        stc
pg_check_x:
        popa
        pop     es
        pop     ds
        ret
pg_check endp

pg_sig          db      'XTPAGES', 26

; ======================================================== the hard disk ====

; The file CS:DI in the folder fs_path is the hard disk.  CF=1 if it is
; fragmented.
hd_select proc near
        pusha
        push    ds
        push    es
        mov     si, di
        call    img_check
        jnc     short hd_select1
        jmp     hd_select_x
hd_select1:
        mov     word ptr cs:[hd_base], ax
        mov     word ptr cs:[hd_base+2], dx
        mov     di, offset hd_ent
        call    cp_ent
        mov     ax, word ptr cs:[di+E_SIZE]
        mov     dx, word ptr cs:[di+E_SIZE+2]
        mov     cx, 9
hd_image4:
        shr     dx, 1
        rcr     ax, 1
        loop    hd_image4
        mov     word ptr cs:[hd_secs], ax
        mov     word ptr cs:[hd_secs+2], dx
        mov     si, offset fs_path
        mov     di, offset hd_path
        call    cp_path
        mov     word ptr cs:[hd_heads], 255
        mov     word ptr cs:[hd_spt], 63
        ; geometry from the disk's first partition boot sector
        mov     ax, word ptr cs:[hd_base]
        mov     dx, word ptr cs:[hd_base+2]
        mov     word ptr cs:[fs_lba], ax
        mov     word ptr cs:[fs_lba+2], dx
        call    fs_read
        jc      short hd_size
        push    FSBUF
        pop     ds
        cmp     word ptr ds:[1feh], 0aa55h
        jne     short hd_size
        call    fs_isvbr
        je      short hd_geom2
        mov     ax, ds:[1beh+8]         ; first partition
        mov     dx, ds:[1beh+10]
        add     ax, word ptr cs:[hd_base]
        adc     dx, word ptr cs:[hd_base+2]
        mov     word ptr cs:[fs_lba], ax
        mov     word ptr cs:[fs_lba+2], dx
        call    fs_read
        jc      short hd_size
        call    fs_isvbr
        jne     short hd_size
hd_geom2:
        mov     ax, ds:[1ah]            ; heads
        mov     cx, ds:[18h]            ; sectors per track
        test    ax, ax
        jz      short hd_size
        cmp     ax, 255
        ja      short hd_size
        test    cx, cx
        jz      short hd_size
        cmp     cx, 63
        ja      short hd_size
        mov     cs:[hd_heads], ax
        mov     cs:[hd_spt], cx
hd_size:
        clc
hd_select_x:
        pop     es
        pop     ds
        popa
        ret
hd_select endp

; AX = the hard disk's size in kilosectors, at least 1; 0 if there is none
hd_kilo proc near
        push    cx
        push    dx
        xor     ax, ax
        cmp     byte ptr cs:[hd_ent], 0
        je      short hd_kilo_x
        mov     ax, word ptr cs:[hd_secs]
        mov     dx, word ptr cs:[hd_secs+2]
        mov     cx, 10
hd_kilo1:
        shr     dx, 1
        rcr     ax, 1
        loop    hd_kilo1
        test    ax, ax
        jnz     short hd_kilo_x
        inc     ax
hd_kilo_x:
        pop     dx
        pop     cx
        ret
hd_kilo endp

; Check that the file CS:SI (an entry) is not fragmented.
; Out: CF=1 if it is (or the FAT can't be read), else DX:AX = its first
; card sector.
img_check proc near
        push    bx
        push    cx
        push    si
        push    di
        mov     di, si
        ; clusters to check: size >> (9 + spcsh), rounded up
        mov     cl, 9
        add     cl, cs:[fs_spcsh]
        xor     ch, ch
        mov     bx, 0ffffh
        cmp     cl, 16
        jae     short img_ck0
        mov     bx, 1
        shl     bx, cl
        dec     bx
img_ck0:
        and     bx, word ptr cs:[si+15] ; part of a cluster left over?
        mov     ax, word ptr cs:[si+15]
        mov     dx, word ptr cs:[si+17]
img_ck1:
        shr     dx, 1
        rcr     ax, 1
        loop    img_ck1
        test    bx, bx
        jz      short img_ck1a
        add     ax, 1
        adc     dx, 0
img_ck1a:
        mov     word ptr cs:[fs_cnt], ax
        mov     word ptr cs:[fs_cnt+2], dx
        ; walk the chain: it must be cluster, cluster+1, ...
        mov     ax, word ptr cs:[si+11]
        mov     dx, word ptr cs:[si+13]
img_ck2:
        sub     word ptr cs:[fs_cnt], 1
        sbb     word ptr cs:[fs_cnt+2], 0
        jc      short img_ck3         ; all checked
        mov     bx, word ptr cs:[fs_cnt]
        or      bx, word ptr cs:[fs_cnt+2]
        jz      short img_ck3         ; the last one
        mov     word ptr cs:[fs_clus], ax
        mov     word ptr cs:[fs_clus+2], dx
        call    fs_next
        jc      short img_check_x
        mov     bx, word ptr cs:[fs_clus]
        mov     cx, word ptr cs:[fs_clus+2]
        add     bx, 1
        adc     cx, 0
        cmp     ax, bx
        jne     short img_check_frag
        cmp     dx, cx
        jne     short img_check_frag
        jmp     short img_ck2
img_check_frag:
        stc
img_check_x:
        pop     di
        pop     si
        pop     cx
        pop     bx
        ret
img_ck3:
        ; base = the first cluster's sector
        mov     ax, word ptr cs:[di+11]
        mov     dx, word ptr cs:[di+13]
        xor     ch, ch
        call    fs_clus2lba
        clc
        jmp     short img_check_x
img_check endp

; INT 13h sector translation: DX:AX = disk sector, CX = sectors.  Jumps to
; the routine whose address is on the stack with DX:AX = card sector, or
; returns AX = 0 (nothing read) if the range is outside the disk.
hdread:
        push    offset sdread
        jmp     short hdxlat
hdwrite:
        push    offset sdwrite
        jmp     short hdxlat
hdverify:
        push    offset sdverify
hdxlat:
        mov     si, ax
        mov     di, dx
        add     si, cx
        adc     di, 0
        cmp     di, word ptr cs:[hd_secs+2]
        ja      short hdxlat_err
        jb      short hdxlat_ok
        cmp     si, word ptr cs:[hd_secs]
        ja      short hdxlat_err
hdxlat_ok:
        add     ax, word ptr cs:[hd_base]
        adc     dx, word ptr cs:[hd_base+2]
        ret                             ; to the routine
hdxlat_err:
        pop     si
        xor     ax, ax
        ret

; INT 13h geometry with the disk's own heads and sectors per track
hcs_lba:        ; CX = {cyl[7:0], cyl[9:8], sect[5:0]}, DH = head. Returns DX:AX LBA
        push    bx
        push    cx
        mov     bl, dh                  ; head
        mov     al, ch
        mov     ah, cl
        shr     ah, 6                   ; AX = cylinder
        mul     word ptr cs:[hd_heads]
        add     al, bl
        adc     ah, 0
        adc     dx, 0                   ; DX:AX = cylinder * heads + head
        mov     bx, dx
        mul     word ptr cs:[hd_spt]
        push    ax
        push    dx
        mov     ax, bx
        mul     word ptr cs:[hd_spt]
        pop     dx
        add     dx, ax
        pop     ax                      ; DX:AX = (c * heads + h) * spt
        pop     cx
        and     cx, 3fh
        dec     cx
        add     ax, cx
        adc     dx, 0
        pop     bx
        ret       

; INT 13h AH=08h for the hard disk
dgp_ext:
        mov     bl, 0
        mov     ax, word ptr cs:[hd_heads]
        mul     word ptr cs:[hd_spt]
        mov     cx, ax              ; sectors a cylinder
        mov     ax, word ptr cs:[hd_secs]
        mov     dx, word ptr cs:[hd_secs+2]
        cmp     dx, cx
        jae     short dgpbig
        div     cx                  ; cylinders
        test    ax, ax
        jnz     short dgp1
        inc     ax
dgp1:
        dec     ax                  ; last cylinder
        cmp     ax, 3feh
        jbe     short dgpok
dgpbig:
        mov     ax, 3feh
dgpok:        
        xchg    al, ah
        shl     al, 6
        or      al, byte ptr cs:[hd_spt]
        mov     cx, ax
        mov     dh, byte ptr cs:[hd_heads]
        dec     dh
        mov     dl, 1
        xor     ax, ax
        ret        

; ============================================================ video =======

; load the default palette into the DAC
dac_default proc near
        push    ax
        push    cx
        push    dx
        push    si
        mov     dx, 3c8h
        xor     al, al
        out     dx, al
        inc     dx
        mov     si, offset dac_table
        mov     cx, 768
dac_default1:
        lods    byte ptr cs:[si]
        out     dx, al
        loop    dac_default1
        pop     si
        pop     dx
        pop     cx
        pop     ax
        ret
dac_default endp

; INT 10h: MCGA functions, everything else goes to the CGA BIOS
int10x proc near
        cmp     ah, 0
        je      short v_setmode
        cmp     ah, 10h
        je      v_dac
        cmp     ah, 11h
        je      v_font
        cmp     ah, 1ah
        je      v_dcc
        cmp     ah, 12h
        je      short v_iret            ; no EGA
        cmp     ah, 1bh
        je      short v_iret
        push    ds
        push    40h
        pop     ds
        cmp     byte ptr ds:[49h], 11h
        je      short v_gfx
        cmp     byte ptr ds:[49h], 13h
        je      short v_gfx
        cmp     ah, 6
        jb      short v_cga
        cmp     ah, 7
        jbe     short v_scroll
v_cga:
        pop     ds
        jmp     int10
v_scroll:
        ; AH=6/7: keep the window on the screen (programs clear 80x25 in
        ; 40 column modes); the CGA code assumes it is
        push    bx
        mov     bl, ds:[4ah]            ; columns
        dec     bx
        cmp     dl, bl
        jbe     short v_scr1
        mov     dl, bl
v_scr1:
        cmp     dh, 24
        jbe     short v_scr2
        mov     dh, 24
v_scr2:
        pop     bx
        pop     ds
        cmp     cl, dl
        ja      short v_iret
        cmp     ch, dh
        ja      short v_iret
        push    ax
        mov     ah, dh
        sub     ah, ch                  ; rows - 1
        cmp     al, ah
        pop     ax
        jbe     short v_scr3
        xor     al, al                  ; more than the window: clear it
v_scr3:
        jmp     int10
v_gfx:
        pop     ds
        jmp     v_mcga
v_iret:
        iret

v_setmode:
        push    ax
        and     al, 7fh
        cmp     al, 11h
        je      short v_set_mcga
        cmp     al, 13h
        je      short v_set_mcga
        cmp     al, 6
        jbe     short v_set_cga
        pop     ax                      ; not a mode the MCGA has
        iret
v_set_cga:
        push    dx
        mov     dx, 3d4h
        mov     ax, 0010h               ; MCGA mode control off
        out     dx, ax
        pop     dx
        call    dac_default
        pop     ax
        jmp     int10

v_set_mcga:
        pop     ax
        push    ax
        push    bx
        push    cx
        push    dx
        push    di
        push    ds
        push    es
        mov     bl, al                  ; with the no-clear bit
        and     al, 7fh
        push    40h
        pop     ds
        mov     ds:[49h], al            ; mode
        mov     cx, 40
        mov     dx, 0118h               ; mode control 1, 24 rows - 1
        cmp     al, 13h
        je      short v_set1
        mov     cx, 80
        mov     dx, 023bh               ; mode control 2, 59 rows - 1
v_set1:
        mov     ds:[4ah], cx            ; columns
        mov     ds:[84h], dl            ; rows - 1
        mov     word ptr ds:[85h], 8    ; character height
        xor     ax, ax
        mov     ds:[4ch], ax            ; page size
        mov     ds:[4eh], ax            ; page offset
        mov     di, 50h                 ; cursor positions
        push    ds
        pop     es
        mov     cx, 8
        rep     stosw
        mov     ds:[62h], al            ; page 0
        push    dx
        mov     dx, 3d4h
        mov     ax, 200ah               ; no cursor
        out     dx, ax
        pop     ax
        mov     al, 10h                 ; mode control (AH)
        out     dx, ax
        call    dac_default
        test    bl, 80h
        jnz     short v_set2
        push    0a000h
        pop     es
        xor     di, di
        xor     ax, ax
        mov     cx, 8000h
        rep     stosw
v_set2:
        pop     es
        pop     ds
        pop     di
        pop     dx
        pop     cx
        pop     bx
        pop     ax
        iret

; AH=10h: DAC
v_dac:
        push    dx
        push    ax
        cmp     al, 10h
        je      short v_dac_set
        cmp     al, 12h
        je      short v_dac_setblk
        cmp     al, 15h
        je      short v_dac_get
        cmp     al, 17h
        je      short v_dac_getblk
        cmp     al, 1bh
        je      v_dac_grey
        cmp     al, 3
        je      short v_dac_blink
v_dac_x:
        pop     ax
        pop     dx
        iret
v_dac_blink:
        ; AX=1003h: BL=0 bright backgrounds, BL=1 blinking
        push    ds
        push    40h
        pop     ds
        mov     al, ds:[65h]
        and     al, 0dfh
        test    bl, bl
        jz      short v_dac_blink1
        or      al, 20h
v_dac_blink1:
        mov     ds:[65h], al
        mov     dx, 3d8h
        out     dx, al
        pop     ds
        jmp     short v_dac_x
v_dac_set:
        mov     al, bl
        push    dx                      ; DH = red
        mov     dx, 3c8h
        out     dx, al
        inc     dx
        pop     ax
        mov     al, ah
        out     dx, al
        mov     al, ch
        out     dx, al
        mov     al, cl
        out     dx, al
        jmp     short v_dac_x
v_dac_setblk:
        push    cx
        push    si
        push    ds
        mov     al, bl
        mov     si, sp
        mov     si, ss:[si+8]           ; saved DX = table offset
        push    es
        pop     ds
        mov     dx, 3c8h
        out     dx, al
        inc     dx
        mov     ax, cx
        add     cx, cx
        add     cx, ax
        jcxz    short v_dac_setblk2
v_dac_setblk1:
        lodsb
        out     dx, al
        loop    v_dac_setblk1
v_dac_setblk2:
        pop     ds
        pop     si
        pop     cx
        jmp     short v_dac_x
v_dac_get:
        mov     al, bl
        mov     dx, 3c7h
        out     dx, al
        add     dx, 2
        in      al, dx
        push    bp
        mov     bp, sp
        mov     [bp+5], al              ; saved DH = red
        pop     bp
        in      al, dx
        mov     ch, al
        in      al, dx
        mov     cl, al
        jmp     short v_dac_x
v_dac_getblk:
        push    cx
        push    di
        mov     al, bl
        mov     di, sp
        mov     di, ss:[di+6]           ; saved DX = table offset
        mov     dx, 3c7h
        out     dx, al
        add     dx, 2
        mov     ax, cx
        add     cx, cx
        add     cx, ax
        jcxz    short v_dac_getblk2
v_dac_getblk1:
        in      al, dx
        stosb
        loop    v_dac_getblk1
v_dac_getblk2:
        pop     di
        pop     cx
        jmp     v_dac_x
v_dac_grey:
        ; grey = 0.30 R + 0.59 G + 0.11 B, for CX registers from BX
        push    bx
        push    cx
        push    si
        jcxz    short v_dac_grey2
v_dac_grey1:
        push    cx
        mov     al, bl
        mov     dx, 3c7h
        out     dx, al
        add     dx, 2
        in      al, dx
        mov     ah, 77                  ; 0.30 * 256
        mul     ah
        mov     si, ax
        in      al, dx
        mov     ah, 151                 ; 0.59 * 256
        mul     ah
        add     si, ax
        in      al, dx
        mov     ah, 28                  ; 0.11 * 256
        mul     ah
        add     ax, si
        add     ax, 128
        mov     al, bl
        mov     dx, 3c8h
        out     dx, al
        inc     dx
        mov     al, ah
        out     dx, al
        out     dx, al
        out     dx, al
        inc     bx
        pop     cx
        loop    v_dac_grey1
v_dac_grey2:
        pop     si
        pop     cx
        pop     bx
        jmp     v_dac_x

; AH=11h: fonts
v_font:
        cmp     al, 30h
        je      short v_font_info
        cmp     al, 20h
        je      short v_font_1f
        cmp     al, 21h
        je      short v_font_43
        iret
v_font_1f:
        push    ds
        push    0
        pop     ds
        mov     ds:[1fh*4], bp
        mov     ds:[1fh*4+2], es
        pop     ds
        iret
v_font_43:
        push    ds
        push    0
        pop     ds
        mov     ds:[43h*4], bp
        mov     ds:[43h*4+2], es
        pop     ds
        iret
v_font_info:
        push    ds
        push    40h
        pop     ds
        mov     dl, ds:[84h]            ; rows - 1
        mov     cx, 8
        pop     ds
        push    cs
        pop     es
        mov     bp, offset font8x8
        cmp     bh, 4
        jne     short v_font_info1
        add     bp, 128*8               ; upper half
v_font_info1:
        cmp     bh, 1
        ja      short v_font_info2
        push    ds
        push    0
        pop     ds
        mov     bp, 1fh*4
        cmp     bh, 0
        je      short v_font_info3
        mov     bp, 43h*4
v_font_info3:
        les     bp, ds:[bp]
        pop     ds
v_font_info2:
        iret

; AH=1Ah: display combination: MCGA with a colour display
v_dcc:
        cmp     al, 1
        ja      short v_dcc_x
        jb      short v_dcc_get
        mov     al, 1ah
        iret
v_dcc_get:
        mov     al, 1ah
        mov     bx, 000ch
v_dcc_x:
        iret

; text and pixels in modes 11h and 13h
v_mcga:
        push    ax
        push    bx
        push    cx
        push    dx
        push    si
        push    di
        push    bp
        push    ds
        push    es
        push    40h
        pop     ds
        push    0a000h
        pop     es
        cmp     ah, 2
        je      short vm_setcur
        cmp     ah, 3
        je      short vm_getcur
        cmp     ah, 6
        je      vm_scrollup
        cmp     ah, 7
        je      vm_scrolldn
        cmp     ah, 8
        je      short vm_readch
        cmp     ah, 9
        je      vm_writech
        cmp     ah, 0ah
        je      vm_writech
        cmp     ah, 0ch
        je      vm_putpix
        cmp     ah, 0dh
        je      vm_getpix
        cmp     ah, 0eh
        je      vm_tty
        cmp     ah, 0fh
        je      short vm_getmode
vm_x:
        pop     es
        pop     ds
        pop     bp
        pop     di
        pop     si
        pop     dx
        pop     cx
        pop     bx
        pop     ax
        iret

vm_setcur:
        mov     ds:[50h], dx            ; page 0 only
        jmp     short vm_x
vm_getcur:
        mov     bp, sp
        mov     ax, ds:[50h]
        mov     [bp+10], ax             ; DX
        mov     ax, ds:[60h]
        mov     [bp+12], ax             ; CX
        jmp     short vm_x
vm_readch:
        mov     bp, sp
        mov     word ptr [bp+16], 0     ; AX
        jmp     short vm_x
vm_getmode:
        mov     bp, sp
        mov     al, ds:[49h]
        mov     ah, ds:[4ah]
        mov     [bp+16], ax             ; AX
        mov     byte ptr [bp+15], 0     ; BH = page 0
        jmp     short vm_x

; char row size in bytes: 2560 (13h) or 640 (11h)
vm_rowbytes proc near
        mov     ax, 2560
        cmp     byte ptr ds:[49h], 13h
        je      short vm_rowbytes1
        mov     ax, 640
vm_rowbytes1:
        ret
vm_rowbytes endp

; scroll up AL rows (0 = clear) from row CH to row DH with colour BH
; (whole rows: the columns in CL/DL are ignored)
vm_scrollup:
        call    vm_scroll_setup
        push    ds
        push    es
        pop     ds
        cld
        mov     bx, cx                  ; row bytes
        mov     ax, bp
        xor     ah, ah
        mul     bx
        mov     dx, ax                  ; bytes scrolled out
        mov     ax, si
        mul     bx
        mov     cx, ax                  ; bytes that move
        mov     si, di
        add     si, dx
        shr     cx, 1
        rep     movsw
        mov     cx, dx
        shr     cx, 1
        mov     ax, bp
        mov     al, ah
        rep     stosw
        pop     ds
        jmp     vm_x

vm_scrolldn:
        call    vm_scroll_setup
        push    ds
        push    es
        pop     ds
        mov     bx, cx
        mov     ax, bp
        xor     ah, ah
        mul     bx
        mov     dx, ax                  ; bytes scrolled out
        mov     ax, si
        mul     bx
        mov     cx, ax                  ; bytes that move
        add     di, dx
        add     di, cx
        sub     di, 2                   ; last word of the window
        mov     si, di
        sub     si, dx
        std
        shr     cx, 1
        rep     movsw
        mov     cx, dx
        shr     cx, 1
        mov     ax, bp
        mov     al, ah
        rep     stosw
        cld
        pop     ds
        jmp     vm_x

; In: AL = rows, CH = top row, DH = bottom row, BH = colour.
; Out: BP = {colour, rows to scroll}, SI = rows that move, DI = window
; start offset, CX = bytes a row.
vm_scroll_setup proc near
        mov     cl, dh
        sub     cl, ch
        inc     cl                      ; window rows
        cmp     al, 0
        je      short vm_ss1
        cmp     al, cl
        jbe     short vm_ss2
vm_ss1:
        mov     al, cl                  ; clear all of it
vm_ss2:
        mov     ah, bh
        mov     bp, ax
        sub     cl, al                  ; rows that move
        xor     ax, ax
        mov     al, cl
        mov     si, ax
        mov     al, ch                  ; top row
        mov     bx, ax
        call    vm_rowbytes
        mov     cx, ax
        mul     bx
        mov     di, ax
        ret
vm_scroll_setup endp

; draw character AL in colour BL at column DL, row DH
vm_drawch proc near
        push    ax
        push    bx
        push    cx
        push    dx
        push    si
        push    di
        mov     si, ax
        and     si, 0ffh
        shl     si, 3
        add     si, offset font8x8
        mov     al, dh
        xor     ah, ah
        mov     cx, ax
        call    vm_rowbytes
        push    dx
        mul     cx
        pop     dx
        mov     di, ax
        xor     dh, dh
        cmp     byte ptr ds:[49h], 13h
        jne     short vm_drawch11
        shl     dx, 3
        add     di, dx
        mov     ch, 8
vm_drawch1:
        lods    byte ptr cs:[si]
        mov     ah, al
        mov     cl, 8
vm_drawch2:
        xor     al, al
        shl     ah, 1
        jnc     short vm_drawch3
        mov     al, bl
vm_drawch3:
        stosb
        dec     cl
        jnz     short vm_drawch2
        add     di, 320-8
        dec     ch
        jnz     short vm_drawch1
        jmp     short vm_drawch_x
vm_drawch11:
        add     di, dx
        mov     cx, 8
vm_drawch12:
        lods    byte ptr cs:[si]
        test    bl, 80h
        jz      short vm_drawch13
        xor     al, es:[di]
vm_drawch13:
        mov     es:[di], al
        add     di, 80
        loop    vm_drawch12
vm_drawch_x:
        pop     di
        pop     si
        pop     dx
        pop     cx
        pop     bx
        pop     ax
        ret
vm_drawch endp

vm_writech:
        mov     dx, ds:[50h]
        cmp     ah, 9
        je      short vm_writech1
        mov     bl, 15
vm_writech1:
        jcxz    short vm_writech_x
vm_writech2:
        call    vm_drawch
        inc     dl
        cmp     dl, ds:[4ah]
        jae     short vm_writech_x
        loop    vm_writech2
vm_writech_x:
        jmp     vm_x

vm_putpix:
        call    vm_pixaddr
        jc      short vm_putpix_x
        cmp     byte ptr ds:[49h], 13h
        jne     short vm_putpix11
        mov     es:[di], al
        jmp     short vm_putpix_x
vm_putpix11:
        mov     ah, es:[di]
        test    al, 80h
        jnz     short vm_putpix_xor
        not     bl
        and     ah, bl                  ; clear the bit
        not     bl
        test    al, 1
        jz      short vm_putpix12
        or      ah, bl
vm_putpix12:
        mov     es:[di], ah
        jmp     short vm_putpix_x
vm_putpix_xor:
        test    al, 1
        jz      short vm_putpix_x
        xor     es:[di], bl
vm_putpix_x:
        jmp     vm_x

vm_getpix:
        call    vm_pixaddr
        mov     al, 0
        jc      short vm_getpix_x
        mov     al, es:[di]
        cmp     byte ptr ds:[49h], 13h
        je      short vm_getpix_x
        and     al, bl
        jz      short vm_getpix_x
        mov     al, 1
vm_getpix_x:
        mov     bp, sp
        mov     [bp+16], al
        jmp     vm_x

; CX = x, DX = y -> ES:DI byte, BL = bit mask (11h).  CF=1 outside.
vm_pixaddr proc near
        push    ax
        push    cx
        cmp     byte ptr ds:[49h], 13h
        jne     short vm_pixaddr11
        cmp     cx, 320
        jae     short vm_pixaddr_out
        cmp     dx, 200
        jae     short vm_pixaddr_out
        mov     ax, 320
        mul     dx
        add     ax, cx
        mov     di, ax
        jmp     short vm_pixaddr_ok
vm_pixaddr11:
        cmp     cx, 640
        jae     short vm_pixaddr_out
        cmp     dx, 480
        jae     short vm_pixaddr_out
        mov     ax, 80
        mul     dx
        mov     di, cx
        shr     di, 3
        add     di, ax
        and     cl, 7
        mov     bl, 80h
        shr     bl, cl
vm_pixaddr_ok:
        clc
        pop     cx
        pop     ax
        ret
vm_pixaddr_out:
        stc
        pop     cx
        pop     ax
        ret
vm_pixaddr endp

; teletype: AL = char, BL = colour
vm_tty:
        mov     dx, ds:[50h]
        cmp     al, 13
        je      short vm_tty_cr
        cmp     al, 10
        je      short vm_tty_lf
        cmp     al, 8
        je      short vm_tty_bs
        cmp     al, 7
        je      short vm_tty_x
        call    vm_drawch
        inc     dl
        cmp     dl, ds:[4ah]
        jb      short vm_tty_x
        mov     dl, 0
vm_tty_lf:
        inc     dh
        cmp     dh, ds:[84h]
        jbe     short vm_tty_x
        dec     dh
        ; scroll the whole screen up a row
        push    dx
        mov     ax, 0601h
        xor     bh, bh
        xor     cx, cx
        mov     dh, ds:[84h]
        mov     dl, ds:[4ah]
        dec     dl
        int     10h
        pop     dx
        jmp     short vm_tty_x
vm_tty_cr:
        mov     dl, 0
        jmp     short vm_tty_x
vm_tty_bs:
        test    dl, dl
        jz      short vm_tty_x
        dec     dl
vm_tty_x:
        mov     ds:[50h], dx
        jmp     vm_x

int10x endp

; ============================================================= tables =====
        include dac_default.inc
        include font8x8.inc
