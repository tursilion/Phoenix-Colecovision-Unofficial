; The NABU program that boots the disk in drive 1 ("Boot disk 1" in the
; menu): the adapter sends it as image 1, so the 4K ROM can start a disk.
; It does what the 8K ROM's floppy boot does: track 0, sector 1 (1K) goes
; to C000 and is started.  It tries until there is a disk that can be read.
; The bytes are in fdc.c:  pasmo fdboot.asm fdboot.bin; xxd -i fdboot.bin

        org     140Dh
        nop                     ; the ROM starts programs at 140D or 140F
        nop
        nop
        di
        ld      a,14            ; no interrupts from the AY's mask either
        out     (41h),a
        xor     a
        out     (40h),a
again:  ld      a,2             ; drive 1, double density
        out     (0CFh),a
        ld      a,0D0h          ; force interrupt
        out     (0C0h),a
        ld      b,0
wait:   djnz    wait
        ld      a,9             ; restore
        out     (0C0h),a
busy:   in      a,(0C0h)
        rra
        jr      c,busy
        ld      a,1
        out     (0C2h),a
        ld      hl,0C000h
        ld      c,0C3h
        ld      a,88h           ; read sector
        out     (0C0h),a
read:   in      a,(0C0h)
        rra
        jr      nc,done
        rra
        jr      nc,read
        ini
        jr      read
done:   in      a,(0C0h)
        and     0FCh
        jr      nz,again
        out     (0CFh),a
        jp      0C000h
