;; Phoenix Vectrex loader: start-up.  The code is at 0000-3FFF, where the reset
;; vector points in boot mode.

	.module	crt0
	.globl	_main
	.globl	s_.bss
	.globl	l_.bss

	.area	.text

start:
	orcc	#0x50			; no interrupts
	clra
	tfr	a,dp
	lds	#0xCBEA			; as the system ROM
	ldx	#s_.bss			; clear the variables
	ldy	#l_.bss
	beq	2$
1$:	clr	,x+
	leay	-1,y
	bne	1$
2$:	jsr	_main
3$:	bra	3$

	.area	.bss
