;; Phoenix Vectrex loader: the system ROM's routines for C, and block copies.
;; gcc6809: first pointer argument in X, U and Y are kept.

	.module	vec
	.globl	_vec_init, _vec_frame, _vec_print, _spi_read_block, _fill_ff
	.globl	_vt_s, _vt_y, _vt_x, _vt_bright

Init_OS		.equ	0xF18B
Wait_Recal	.equ	0xF192
Read_Btns	.equ	0xF1BA
Joy_Digital	.equ	0xF1F8
Intensity_a	.equ	0xF2AB
Reset0Ref	.equ	0xF354
Print_Str_d	.equ	0xF37A

	.area	.text

_vec_init:
	pshs	d,x,y,u,dp
	jsr	Init_OS
	clr	0xC821			; only player 1's stick
	clr	0xC822
	puls	d,x,y,u,dp,pc

_vec_frame:
	pshs	d,x,y,u,dp
	jsr	Wait_Recal		; DP = D0 from here
	jsr	Read_Btns
	jsr	Joy_Digital
	jsr	Reset0Ref
	puls	d,x,y,u,dp,pc

_vec_print:
	pshs	d,x,y,u,dp
	lda	#0xD0
	tfr	a,dp
	lda	_vt_bright
	jsr	Intensity_a
	ldu	_vt_s
	lda	_vt_y
	ldb	_vt_x
	jsr	Print_Str_d
	puls	d,x,y,u,dp,pc

;; Read the 512 data bytes of a block to X.  A read of C00F returns the last
;; byte and starts the next transfer (54 clocks, 1.5 cycles; the loop is
;; slower), so the first read only starts byte 0 and the last one starts CRC
;; byte 0.
_spi_read_block:
	lda	0xC00F
	ldb	#128
1$:	lda	0xC00F
	sta	,x+
	lda	0xC00F
	sta	,x+
	lda	0xC00F
	sta	,x+
	lda	0xC00F
	sta	,x+
	decb
	bne	1$
	rts

;; void fill_ff(BYTE *dst, UINT count): count on the stack, not 0
_fill_ff:
	pshs	y
	ldy	4,s
	lda	#0xFF
1$:	sta	,x+
	leay	-1,y
	bne	1$
	puls	y,pc

	.area	.bss
_vt_s:	.blkb	2
_vt_y:	.blkb	1
_vt_x:	.blkb	1
_vt_bright:	.blkb	1
