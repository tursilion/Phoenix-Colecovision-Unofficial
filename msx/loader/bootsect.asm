; The boot sector of disks formatted by the core (gen_boot.py makes
; boot_code.c from it).  The disk ROM loads it at C000 and calls C01E
; twice: with carry clear (nothing to do), and with carry set, when the disk
; system is ready and all pages are RAM, with HL = where the address of a
; pointer to the error handler goes and DE = a routine that puts the disk ROM
; back in page 1.  If MSXDOS.SYS is there, it is loaded at 0100 and started;
; without it, back to the disk ROM, and so to Disk BASIC.

BDOS    equ     0F37Dh

        org     0C000h
        db      0EBh, 0FEh, 90h
        db      "PHOENIX "
        dw      512             ; bytes per sector
        db      2               ; sectors per cluster
        dw      1               ; reserved sectors
        db      2               ; FATs
        dw      112             ; directory entries
        dw      1440            ; sectors (disk.c changes these for 360K)
        db      0F9h
        dw      3
        dw      9               ; sectors per track
        dw      2               ; sides
        dw      0               ; hidden sectors

        ret     nc              ; C01E
        jr      go
        ds      1Eh             ; PCs keep things here (25h: the dirty flag)

go:
        ld      (setrom+1),de
        ld      (hl),low errptr
        inc     hl
        ld      (hl),high errptr
        ld      sp,0F51Fh
        ld      de,fcb
        ld      c,0Fh           ; open
        call    BDOS
        inc     a
        jp      z,basic
        ld      de,0100h
        ld      c,1Ah           ; where to load
        call    BDOS
        ld      hl,1
        ld      (fcb+0Eh),hl    ; records of one byte
        ld      hl,3F00h
        ld      de,fcb
        ld      c,27h           ; random block read
        call    BDOS
        jp      0100h

errptr: dw      basic           ; (a disk error, too)
basic:
setrom: call    0               ; (address filled in)
        jp      4022h           ; Disk BASIC

fcb:    db      0, "MSXDOS  SYS"
        ds      25
end
