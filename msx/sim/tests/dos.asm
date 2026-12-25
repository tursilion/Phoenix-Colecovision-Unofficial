; In place of MSXDOS.SYS: checks that the boot sector loaded all of it, with
; RAM in all pages, and writes a mark at D800.
        org     0100h
        ld      a,(last)
        cp      0A5h
        jr      nz,$
        ld      (4000h),a       ; RAM in page 1?
        cpl
        ld      (4001h),a
        ld      a,(4000h)
        cp      0A5h
        jr      nz,$
        ld      hl,text
        ld      de,0D800h
        ld      bc,8
        ldir
        ld      de,msg
        ld      c,9
        call    0F37Dh          ; the kernel still works
        jr      $
text:   db      "DOSB","OOTS"
msg:    db      "BOOTED$"
        ds      3000
last:   db      0A5h
