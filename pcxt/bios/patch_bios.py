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
        call    sdinit
        call    hd_mount
        mov     HDSize, ax
        call    fd_bootmenu
        test    byte ptr KbdFlags3, 10h
        jz      nokbmsg
        mov     si, offset msgkb
        push    cs
        pop     es
        call    prts
""")
e.sect("bioscont    db 13, 10, 'ZX-UNO port by DistWave'", "; ---------------------------- INT 07", "\n")
# SD low level
e.sect(";---------------------  read/write byte ----------------------", ";---------------------  verify block ----------------------", """;---------------------  read/write byte ----------------------
; Phoenix SD port: OUT 300h = send a byte (the CPU waits while it is sent),
; IN 300h = the byte received; IN 301h = the byte received, then send 0FFh.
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
        push    es
        push    ds
        pop     es
        mov     al, 0ffh
        out     dx, al        ; first byte
        dec     cx
        inc     dx            ; 301h: take a byte, send the next 0FFh
        rep     insb
        dec     dx
        insb                  ; the last byte
        pop     es
        clc
        ret
sdrblk endp

""")
e.rep("""sdverify:
        push    sdvblk
        jmp     short sdread1
sdread:   ; DX:AX sector, ES:BX buffer, CX=sectors. returns AX=read sectors
        cmp     byte ptr cs:[sdtype], 1
        jz      short sdhc1
        push    cx
        mov     cx, 200h
        mul     cx ; DX: AX * 512 for compatibility with SD standard (without HC)        
        pop     cx
sdhc1:       
        push    sdrblk   ; push proc address (read or verify) on stack
sdread1:        """, """sdverify:
        push    sdvblk
        jmp     short sdread0
sdread:   ; DX:AX sector, ES:BX buffer, CX=sectors. returns AX=read sectors
        push    sdrblk   ; push proc address (read or verify) on stack
sdread0:
        call    sdaddr
sdread1:        """)
e.rep("""sdwrite:   ; DX:AX sector, ES:BX buffer, CX=sectors, returns AX=wrote sectors
        cmp     byte ptr cs:[sdtype], 1
        jz      short sdhc2
        push    cx
        mov     cx, 200h
        mul     cx ; DX: AX * 512 for compatibility with SD standard (without HC)        
        pop     cx
sdhc2: """, """sdwrite:   ; DX:AX sector, ES:BX buffer, CX=sectors, returns AX=wrote sectors
        call    sdaddr
""")
e.rep("""        mov     dx, 300h
        mov     cx, 10
sdinit1:                   ; send 80T""", """        mov     dx, 300h
        mov     ax, 8000h    ; deselect, slow clock
        out     dx, ax
        mov     cx, 10
sdinit1:                   ; send 80T""")
e.rep("""sdexit: 
        xor     ax, ax       ; raise CS
        out     dx, ax""", """sdexit: 
        mov     ax, 8200h    ; raise CS, fast clock
        out     dx, ax""")
# sdread/sdwrite end at sdr1: the transfer is over (sdaddr sets sd_busy)
e.rep("""sdr1:       
        xor     ax, ax""", """sdr1:       
        mov     byte ptr cs:[sd_busy], 0
        xor     ax, ax""")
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
