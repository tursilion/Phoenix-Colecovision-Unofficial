; The core's test cartridge.  Assembled with KIND = 0 plain 32K, 1 ASCII 8K,
; 2 ASCII 16K, 3 Konami, 4 Konami SCC, 5 plain 48K from 0, 6 plain 16K.
; For the mappers mkcart.py puts the page number in bytes 1FF0h/1FF1h of
; every 8K page and copies this code into the pages that come up first.
;
; It checks the bank switching, the ROM's write protection, the slots, the
; keyboard matrix, the joystick, the PSG's registers, the VDP, its interrupt,
; the speed of the Z80 and (SCC) the waveform memory.  Results at E000:
; "CARTTEST", then a byte per check (1 = right), then "DONE!".

RAMRES     equ     0E000h
WRTPSG  equ     0093h
RDPSG   equ     0096h
SNSMAT  equ     0141h
GTSTCK  equ     00D5h
GTTRIG  equ     00D8h

IF KIND = 5
        org     4000h
ELSE
        org     4000h
ENDIF
        db      "AB"
        dw      start,0,0,0,0,0,0

start:  di
        ld      sp,0F000h
        ld      hl,RAMRES+8
        ld      de,RAMRES+9
        ld      bc,100h
        ld      (hl),0
        ldir
        ; slot of page 1 into page 2 as well
        in      a,(0A8h)
        ld      b,a
        and     0Ch
        rlca
        rlca
        ld      c,a
        ld      a,b
        and     0CFh
        or      c
        out     (0A8h),a
        ld      ix,RAMRES+8

; 0: banks
        call    banks
        call    result
; 1: the ROM can't be written (a plain address, not a mapper's)
        ld      hl,start
        ld      a,(hl)
        ld      b,a
        cpl
        ld      (5FFFh),a
        ld      a,(hl)
        cp      b
        call    result
; 2: RAM in slot 3, all of page 3 down to C000
        ld      hl,0C000h
        ld      bc,2000h
ram1:   ld      a,l
        xor     h
        ld      (hl),a
        inc     hl
        dec     bc
        ld      a,b
        or      c
        jr      nz,ram1
        ld      hl,0C000h
        ld      bc,2000h
ram2:   ld      a,l
        xor     h
        cp      (hl)
        jr      nz,ram3
        inc     hl
        dec     bc
        ld      a,b
        or      c
        jr      nz,ram2
ram3:   call    result
; 3: PSG registers
        ld      a,2
        out     (0A0h),a
        ld      a,5Ah
        out     (0A1h),a
        in      a,(0A2h)
        cp      5Ah
        call    result
; 4: VRAM
        xor     a
        out     (99h),a
        ld      a,58h           ; write at 1800
        out     (99h),a
        ld      b,0
vr1:    ld      a,b
        xor     0A5h
        out     (98h),a
        djnz    vr1
        xor     a
        out     (99h),a
        ld      a,18h
        out     (99h),a
        ld      b,0
        ex      (sp),hl
        ex      (sp),hl
vr2:    in      a,(98h)
        xor     0A5h
        cp      b
        jr      nz,vr3
        push    af
        pop     af
        djnz    vr2
        xor     a
vr3:    call    result
; 5: PPI bit set / reset (caps lamp) and slot register readback
        ld      a,0Dh
        out     (0ABh),a
        in      a,(0AAh)
        ld      b,a
        ld      a,0Ch
        out     (0ABh),a
        in      a,(0AAh)
        xor     b
        cp      40h
        call    result
; 6: the interrupt and the Z80's speed: a loop of 26+8 T-states (with the
; MSX's M1 waits) between two interrupts: 59.52Hz -> 60137 T, 1768 rounds
        ld      a,(0F3E0h)
        or      20h
        out     (99h),a
        ld      a,81h
        out     (99h),a
        in      a,(99h)
sp1:    in      a,(99h)
        rlca
        jr      nc,sp1
        ld      hl,0
sp2:    inc     hl              ; 6+1
        in      a,(99h)         ; 11+1
        rlca                    ; 4+1
        jr      nc,sp2          ; 12+1 = 37
        ld      (RAMRES+40h),hl
        ld      de,1625-25
        or      a
        sbc     hl,de
        ld      de,50
        or      a
        sbc     hl,de
        sbc     a,a             ; FF: in the window
        inc     a
        call    result
; 7: SCC memory (1 for the others)
        call    scc
        call    result
; then show that we wait for the keyboard and the joystick
        ld      hl,name
        ld      de,RAMRES
        ld      bc,8
        ldir
        ei
; 8: the key A   9: the space bar   10: joystick 1 right, trigger A
k1:     ld      a,2
        call    SNSMAT
        bit     6,a
        jr      nz,k1
        xor     a
        call    result
k2:     ld      a,8
        call    SNSMAT
        bit     0,a
        jr      nz,k2
        xor     a
        call    result
k3:     ld      a,1
        call    GTSTCK
        cp      3
        jr      nz,k3
k4:     ld      a,1
        call    GTTRIG
        inc     a
        jr      nz,k4
        call    result
        ld      hl,done
        ld      de,RAMRES+30h
        ld      bc,5
        ldir
stop:   jr      stop

name:   db      "CARTTEST"
done:   db      "DONE!"

; Z = right
result: ld      a,1
        jr      z,res1
        ld      a,80h
res1:   ld      (ix+0),a
        inc     ix
        ret

; Page number at (hl), 2 bytes: page, page xor FF
; in: hl, a = page; Z = right
page:   cp      (hl)
        ret     nz
        inc     hl
        cpl
        cp      (hl)
        ret

IF KIND = 1
banks:  ld      c,15
b1:     ld      a,c
        ld      (6800h),a       ; 6000-7FFF
        ld      hl,7FF0h
        call    page
        ret     nz
        ld      a,c
        xor     5
        ld      (7000h),a       ; 8000
        ld      hl,9FF0h
        call    page
        ret     nz
        ld      a,c
        xor     10
        ld      (7800h),a       ; A000
        ld      hl,0BFF0h
        call    page
        ret     nz
        dec     c
        jp      p,b1
        xor     a
        ret
ENDIF
IF KIND = 2
banks:  ld      c,7
b1:     ld      a,c
        ld      (7000h),a       ; 8000-BFFF
        add     a,a
        ld      hl,9FF0h
        call    page
        ret     nz
        ld      a,c
        add     a,a
        inc     a
        ld      hl,0BFF0h
        call    page
        ret     nz
        dec     c
        jp      p,b1
        ld      a,1             ; and the first (all 16K pages have the code)
        ld      (6000h),a
        ld      a,2
        ld      hl,5FF0h
        call    page
        ret
ENDIF
IF KIND = 3
banks:  ld      c,15
b1:     ld      a,c
        ld      (6000h),a
        ld      hl,7FF0h
        call    page
        ret     nz
        ld      a,c
        xor     5
        ld      (8000h),a
        ld      hl,9FF0h
        call    page
        ret     nz
        ld      a,c
        xor     10
        ld      (0A000h),a
        ld      hl,0BFF0h
        call    page
        ret     nz
        dec     c
        jp      p,b1
        xor     a
        ld      hl,5FF0h
        jp      page
ENDIF
IF KIND = 4
banks:  ld      c,15
b1:     ld      a,c
        ld      (7000h),a
        ld      hl,7FF0h
        call    page
        ret     nz
        ld      a,c
        xor     5
        ld      (9000h),a
        ld      hl,9FF0h
        call    page
        ret     nz
        ld      a,c
        xor     10
        ld      (0B000h),a
        ld      hl,0BFF0h
        call    page
        ret     nz
        dec     c
        jp      p,b1
        xor     a
        ld      hl,5FF0h
        jp      page
ENDIF
IF KIND = 0
banks:  xor     a
        ld      hl,5FF0h
        call    page
        ret     nz
        ld      a,1
        ld      hl,7FF0h
        call    page
        ret     nz
        ld      a,2
        ld      hl,9FF0h
        call    page
        ret     nz
        ld      a,3
        ld      hl,0BFF0h
        jp      page
ENDIF
IF KIND = 5
banks:  ld      a,2
        ld      hl,5FF0h
        call    page
        ret     nz
        ld      a,3
        ld      hl,7FF0h
        call    page
        ret     nz
        ld      a,4
        ld      hl,9FF0h
        call    page
        ret     nz
        ld      a,5
        ld      hl,0BFF0h
        jp      page
ENDIF
IF KIND = 6
banks:  xor     a
        ld      hl,5FF0h
        call    page
        ret     nz
        ld      a,1
        ld      hl,7FF0h
        call    page
        ret     nz
        xor     a               ; and again at 8000
        ld      hl,9FF0h
        jp      page
ENDIF

IF KIND = 4
; the waveforms of channels 1-4 read back; the page's ROM is back after;
; a 440Hz sawtooth plays on channel 1
scc:    ld      a,3Fh
        ld      (9000h),a
        ld      hl,9800h
sc1:    ld      a,l
        add     a,a
        add     a,a
        add     a,a
        ld      (hl),a
        inc     l
        jp      p,sc1
        ld      hl,9800h
sc2:    ld      a,l
        add     a,a
        add     a,a
        add     a,a
        cp      (hl)
        ret     nz
        inc     l
        jp      p,sc2
        ld      hl,253          ; 3579545 / 32 / 440 - 1
        ld      (9880h),hl
        ld      a,15
        ld      (988Ah),a
        ld      a,1
        ld      (988Fh),a
        ld      a,2
        ld      (9000h),a
        ld      hl,9FF0h
        call    page
        ret     nz
        ld      a,3Fh
        ld      (9000h),a
        xor     a
        ret
ELSE
IF KIND = 1
; the SCC that the core has in slot 2 when that is empty: its waveform
; memory, FF where its ROM would be, and the 440Hz
scc:    in      a,(0A8h)
        push    af
        and     0CFh
        or      20h
        out     (0A8h),a
        call    scc2
        ld      b,a
        pop     af
        out     (0A8h),a
        ld      a,b
        or      a
        ret
scc2:   ld      a,(8000h)
        inc     a
        ret     nz
        ld      a,3Fh
        ld      (9000h),a
        ld      a,(8000h)
        inc     a
        ret     nz
        ld      hl,9800h
s21:    ld      a,l
        add     a,a
        add     a,a
        add     a,a
        ld      (hl),a
        inc     l
        jp      p,s21
        ld      hl,9800h
s22:    ld      a,l
        add     a,a
        add     a,a
        add     a,a
        xor     (hl)
        ret     nz
        inc     l
        jp      p,s22
        ld      hl,253
        ld      (9880h),hl
        ld      a,15
        ld      (988Ah),a
        ld      a,1
        ld      (988Fh),a
        xor     a
        ret
ELSE
scc:    xor     a
        ret
ENDIF
ENDIF
end
