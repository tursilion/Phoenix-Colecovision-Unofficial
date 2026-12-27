#!/usr/bin/env python3
"""Regenerate bios.asm from the ZX-Uno Next186 BIOS:

   python3 patch_bios.py ../ext/next186lite_graphics_gremlin/SW/BIOS_Next186.ASM bios.asm

It records every change made to the original BIOS; bios.asm is what is built."""
import sys
class Ed:
    def __init__(self, p):
        self.p=p; self.s=open(p,encoding='latin-1').read()
    def rep(self,a,b,n=1):
        c=self.s.count(a)
        assert c==n, (a[:80], c)
        self.s=self.s.replace(a,b)
    def sect(self,start,end,new,incl_end=False):
        a=self.s.index(start); b=self.s.index(end,a)
        if incl_end: b+=len(end)
        self.s=self.s[:a]+new+self.s[b:]
    def save(self):
        open(self.p,'w',encoding='latin-1').write(self.s)
src, dst = sys.argv[1], sys.argv[2]
e = Ed(src); e.p = dst
e.s = e.s.replace('\r\n', '\n')
# JWasm compatibility
e.rep(".186\n", ".186\noption dotname\noption noscoped\noption nokeyword:<pause>\n")
import re
e.s = re.sub(r'\brepz(\s+)(stos|movs)', r'rep\1\2', e.s)
# the memory: 448K, page n in frame n, until pg_start
e.rep("""        push    0
        popf
""", """        push    0
        popf
        call    boot_why
""")
# extension area
e.rep("""; http://www.ctyme.com/intr/int.htm
    
        org 0e000h        
bios:        
""","""; http://www.ctyme.com/intr/int.htm

        org 08000h
        include pcxt_fd.inc

        org 0c000h
        include pcxt_ext.inc

        org 0e000h
bios:
""")
# start: the BIOS runs in place from block RAM
e.sect(";        jmp     start     ; Uncomment", "bios2mb:        \n", "", incl_end=True)
e.rep("        mov     word ptr ds:[10h*4], offset int10        ",
    """        mov     word ptr ds:[10h*4], offset int10x
        mov     word ptr ds:[1fh*4], offset font8x8 + 128*8
        mov     word ptr ds:[43h*4], offset font8x8""")
e.rep("""        mov     word ptr [si+13h], 640   ; memory size in KB""",
    """        mov     word ptr [si+13h], 448   ; memory size in KB""")
e.rep("""        mov     word ptr [si+87h], 0940h ; video adapter options (512Kb video)
        mov     word ptr [si+89h], 0b71h ; VGA video flags: 400 line text mode, default palette loading on (0), blinking on""",
    """        ; 87h/89h stay 0: no EGA/VGA""")
e.sect("""        in      al, 98h        
        cmp     al, 2                    
        jz      bios2mb_2   """, " ; ------------------- Graph mode init", "")
e.sect("""        mov     al, 1
        out     97h, al      ; cpu_speed setted
""", "nokbmsg:\n", """        mov     al, 0
        out     97h, al      ; full speed

; ---------------------   HDD init
        push    cs
        pop     es
        mov     si, offset biosmsg
        call    prts
        mov     si, offset bioscont
        call    prts
        call    disks_boot
        test    byte ptr KbdFlags3, 10h
        jz      nokbmsg
        mov     si, offset msgkb
        push    cs
        pop     es
        call    prts
""")
e.sect("bioscont    db 13, 10, 'ZX-UNO port by DistWave'", "; ---------------------------- INT 07", "\n")
# SD card: sectors through the hardware (rtl/pcxt_sd.v), so that memory pages
# can be read and written in between; byte by byte only to set the card up
e.sect(";---------------------  read/write byte ----------------------", ";---------------------  write command ----------------------", """;---------------------  read/write byte ----------------------
; Phoenix SD port, raw: OUT 300h = send a byte (the CPU waits while it is
; sent), IN 300h = the byte received
sdrb:   mov al,0ffh
sdsb:               ; in AL=byte, DX = 0300h, out AX=result
        out     dx, al
        in      ax, dx
        ret

;---------------------  write block ----------------------
sdwblk proc near              ; in SI=data ptr, DX=0300h, CX=size
        rep     outsb
        ret
sdwblk endp

;---------------------  read block ----------------------
sdrblk proc near              ; in DI=data ptr, DX=0300h, CX=size. Returns CF = 0
sdrblk1:
        call    sdrb
        mov     [di], al
        inc     di
        loop    short sdrblk1
        clc
        ret
sdrblk endp

""")
e.sect(";---------------------  read ----------------------", ";---------------------  init SD ----------------------", """;---------------------  sectors ----------------------
; DX:AX sector, ES:BX buffer, CX=sectors.  Returns AX=sectors done.
; (verify doesn't use the buffer: the hardware checks the CRC)
sdverify:
        mov     byte ptr cs:[sdx_fn], 2
        jmp     short sdx
sdwrite:
        mov     byte ptr cs:[sdx_fn], 1
        jmp     short sdx
sdread:
        mov     byte ptr cs:[sdx_fn], 0
sdx:
        push    es
        cld
        mov     byte ptr cs:[sd_busy], 1 ; (the disk menu checks it)
        mov     word ptr cs:[sdx_lba], ax
        mov     word ptr cs:[sdx_lba+2], dx
        mov     cs:[sdx_tot], cx
        mov     bp, cx              ; left
        mov     di, bx
        xor     bl, bl              ; 2: follows the last one
sdx1:
        test    bp, bp
        jz      sdx_end
        mov     bh, 4               ; tries
        mov     ax, di
        shr     ax, 4
        mov     si, es
        add     ax, si
        mov     es, ax
        and     di, 15
        cmp     byte ptr cs:[sdx_fn], 1
        jne     short sdx2
        xor     ax, ax
        mov     dx, 30ch
        out     dx, ax
        push    ds
        push    es
        pop     ds
        mov     si, di
        mov     dx, 30eh
        mov     cx, 256
        rep     outsw
        mov     di, si
        pop     ds
sdx2:
        mov     ax, word ptr cs:[sdx_lba]
        mov     dx, word ptr cs:[sdx_lba+2]
        call    sdaddr
        push    dx
        mov     dx, 304h
        out     dx, ax
        pop     ax
        mov     dx, 306h
        out     dx, ax
        xor     ax, ax
        cmp     byte ptr cs:[sdx_fn], 1
        jne     short sdx3
        inc     ax                  ; write
sdx3:
        or      al, bl
        cmp     bp, 1
        jne     short sdx4
        or      al, 4               ; the last one
sdx4:
        mov     dx, 308h
        out     dx, ax
sdx5:
        in      ax, dx
        test    al, 1
        jnz     short sdx5
        test    al, 2
        jz      short sdx6
        xor     bl, bl              ; it failed: once more
        dec     bh
        jnz     short sdx2
        jmp     short sdx_end
sdx6:
        cmp     byte ptr cs:[sdx_fn], 0
        jne     short sdx7
        xor     ax, ax
        mov     dx, 30ch
        out     dx, ax
        mov     dx, 30eh
        mov     cx, 256
        rep     insw
sdx7:
        add     word ptr cs:[sdx_lba], 1
        adc     word ptr cs:[sdx_lba+2], 0
        mov     bl, 2
        dec     bp
        jmp     sdx1
sdx_end:
        mov     byte ptr cs:[sd_busy], 0
        mov     ax, cs:[sdx_tot]
        sub     ax, bp
        pop     es
        ret

sdx_fn  db      0                   ; 0 read, 1 write, 2 verify
sdx_tot dw      0
sdx_lba dd      0

""")
e.rep("""        mov     dx, 300h
        mov     cx, 10
sdinit1:                   ; send 80T""", """        mov     dx, 308h
sdinit0:
        in      ax, dx
        test    al, 5       ; a sector or a page on its way?
        jnz     short sdinit0
        mov     dx, 300h
        mov     ax, 8000h    ; deselect, slow clock
        out     dx, ax
        mov     cx, 10
sdinit1:                   ; send 80T""")
e.rep("""sdexit: 
        xor     ax, ax       ; raise CS
        out     dx, ax
        call    sdrb""", """sdexit: 
        mov     ax, 8000h    ; raise CS
        out     dx, ax
        call    sdrb
        mov     ax, 8200h    ; fast clock, end of raw
        cmp     byte ptr cs:[sdtype], 1
        je      short sdexit1
        or      ah, 4        ; byte addresses
sdexit1:
        out     dx, ax""")
for n in ('sdverify','sdwrite','sdread'):
    e.rep("        mov     bp, %s\n" % n, "        mov     bp, hd%s\n" % n[2:], 2)
# geometry: in pcxt_ext.inc
e.sect("HCStoLBA:       ; CX = {cyl[7:0], cyl[9:8], sect[5:0]}, DH = head. Returns DX:AX LBA", ";    unsigned int s = cs & 0x3f;",
 "HCStoLBA:       ; CX = {cyl[7:0], cyl[9:8], sect[5:0]}, DH = head. Returns DX:AX LBA\n        jmp     hcs_lba\n")
e.sect("""        mov     bl, 0   ; ???
        mov     ax, HDSize""", "DiskExtVerify:", "        jmp     dgp_ext\n\n")
# mode set: bit 7 of AL = keep the screen (EGA/VGA/MCGA; QBASIC and EDIT use 83h)
e.rep("""int_10_fn00:
	mov	bl,byte ptr [bp]+int_10_al	; BL = video mode
""", """int_10_fn00:
	mov	bl,byte ptr [bp]+int_10_al	; BL = video mode
	and	bl,7fh
""")
e.rep("""	call	vid_check_mode		; Set flags according to mode
	jc	.clear_screen		; jump if graphics mode
	jnz	.text_fill_1		; jump if CGA mode
	mov	cx,0800h 		; video memory size for MDA

.text_fill_1:	
    mov	ax,720h	

.clear_screen:
	rep	stosw			; clear screen with fill word
""", """	call	vid_check_mode		; Set flags according to mode
	jc	.clear_screen		; jump if graphics mode
	jnz	.text_fill_1		; jump if CGA mode
	mov	cx,0800h 		; video memory size for MDA

.text_fill_1:	
    mov	ax,720h	

.clear_screen:
	test	byte ptr [bp]+int_10_al,80h
	jnz	.no_clear
	rep	stosw			; clear screen with fill word
.no_clear:
""")
e.rep("        jb      short MovExtProxy ; 87", "        jb      short exit15 ; 87: no extended memory")
e.rep("\ngfx_font:\n", "\n        org     0fa6eh          ; where the IBM BIOS has it\ngfx_font:\n")
# floppy drive A: (pcxt_fd.inc)
e.rep("""int13   proc near
        push    ds""", """int13   proc near
        cmp     dl, 80h
        jae     short int13hd
        jmp     fd_int13
int13hd:
        push    ds""")
e.rep("""noE1:   
        cmp     al, 53h     ; is DEL?""", """noE1:   
        cmp     al, 58h     ; F12: Ctrl+Alt+F12 changes the floppy
        jne     short noF12
        call    fd_hotkey
        jnc     short noF12
        jmp     SetFlags
noF12:
        cmp     al, 53h     ; is DEL?""")
e.sect("""int19 proc near
""", "int19 endp", """int19 proc near
        jmp     fd_int19
""")
e.save()
