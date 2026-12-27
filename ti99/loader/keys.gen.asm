	pseg
LC0
	byte	1
LC1
	byte	-90
LC3
	byte	-20
LC4
	byte	7
LC5
	byte	8
LC6
	byte	2
LC7
	byte	4
LC8
	byte	3
LC9
	byte	23
LC10
	byte	35
LC11
	byte	240
LC12
	byte	224
	even
	def	key_get
key_get
	movb @e0, r4
	movb @up, r1
	movb @held, r3
	b    @L23
L12
	swpb r2
	cb   r2, @LC12
	jeq  L3
	cb   r2, @LC11
	jne  L4
	movb @LC0, r1
	jmp  L23
L4
	movb r1, r0
	jeq  L5
	cb   r2, r3
	jne  L26
	clr  r3
	movb r3, r1
	jmp  L24
L5
	movb r4, r0
	jeq  L8
	movb @LC1, r1
	ab   r2, r1
	cb   r1, @LC10
	jh  L9
	srl  r1, 8
	movb @CSWTCH.14(r1), r1
	jmp  L25
L8
	movb r2, r0
	jlt  L9
	movb r2, r1
	srl  r1, 8
	movb @plain(r1), r1
L25
	movb r2, r3
	movb r1, r0
	jeq  L24
	jmp  L28
L9
	movb r2, r3
L26
	clr  r1
L24
	movb r1, r4
	jmp  L23
L28
	clr  r3
	movb r3, @e0
	movb r3, @up
	movb r2, @held
	b    @L11
L3
	movb @LC0, r4
L23
	mov  @>7810, r2
	mov  r2, r5
	andi r5, >100
	jeq  JMP_0
	b    @L12
JMP_0
	movb r4, @e0
	movb r1, @up
	movb r3, @held
	mov  @>7812, r1
	swpb r1
	andi r1, >7F00
	mov  @>780E, r2
	movb r1, r0
	jne  L13
	movb r1, @pad_last
	b    @L11
L13
	swpb r2
	cb   r1, @pad_last
	jne  L14
	movb r1, r3
	srl  r3, 8
	andi r3, >70
	jeq  JMP_1
	b    @L15
JMP_1
	movb r2, r3
	sb   @pad_time, r3
	cb   r3, @LC9
	jle  L15
	movb @LC3, r3
	ab   r2, r3
	movb r3, @pad_time
	jmp  L16
L14
	movb r1, @pad_last
	movb r2, @pad_time
L16
	srl  r1, 8
	mov  r1, r2
	andi r2, >10
	jeq  L17
	movb @LC4, r1
	jmp  L11
L17
	mov  r1, r2
	andi r2, >60
	jeq  L18
	movb @LC5, r1
	jmp  L11
L18
	mov  r1, r2
	andi r2, >1
	jeq  L19
	movb @LC0, r1
	jmp  L11
L19
	mov  r1, r2
	andi r2, >2
	jeq  L20
	movb @LC6, r1
	jmp  L11
L20
	andi r1, >4
	jne  L21
	movb @LC7, r1
	jmp  L11
L21
	movb @LC8, r1
	jmp  L11
L15
	clr  r1
L11
	b    *r11
	.size	key_get, .-key_get
	even
	def	key_flush
key_flush
L30
	mov  @>7810, r1
	andi r1, >100
	jne  L30
	clr  r1
	movb r1, @held
	movb r1, @up
	movb r1, @e0
	mov  @>7812, r1
	swpb r1
	andi r1, >7F00
	movb r1, @pad_last
	mov  @>780E, r1
	swpb r1
	movb r1, @pad_time
	b    *r11
	.size	key_flush, .-key_flush
LC14
	byte	179
	even
	def	key_released
key_released
	ai   r10, >FFFA
	mov  r10, r0
	mov  r11, *r0+
	mov  r14, *r0+
	mov  r15, *r0
	mov  @>780E, r15
	swpb r15
	li   r14, key_get
	jmp  L34
L37
	bl   *r14
L34
	movb @held, r0
	jne  L35
	mov  @>7812, r1
	swpb r1
	srl  r1, 8
	andi r1, >7F
	jeq  L38
L35
	mov  @>780E, r1
	swpb r1
	sb   r15, r1
	cb   r1, @LC14
	jle  L37
L38
	mov  *r10+, r11
	mov  *r10+, r14
	mov  *r10+, r15
	b    *r11
	.size	key_released, .-key_released
	.type	plain, @object
	.size	plain, 128
plain
	byte	0
	byte	0
	byte	0
	byte	10
	byte	0
	byte	0
	byte	0
	byte	8
	byte	0
	byte	0
	byte	0
	byte	0
	byte	0
	byte	12
	byte	0
	byte	0
	byte	0
	byte	0
	byte	0
	byte	0
	byte	0
	byte	81
	byte	49
	byte	0
	byte	0
	byte	0
	byte	90
	byte	83
	byte	65
	byte	87
	byte	50
	byte	0
	byte	0
	byte	67
	byte	88
	byte	68
	byte	69
	byte	52
	byte	51
	byte	0
	byte	0
	byte	11
	byte	86
	byte	70
	byte	84
	byte	82
	byte	53
	byte	0
	byte	0
	byte	78
	byte	66
	byte	72
	byte	71
	byte	89
	byte	54
	byte	0
	byte	0
	byte	0
	byte	77
	byte	74
	byte	85
	byte	55
	byte	56
	byte	0
	byte	0
	byte	0
	byte	75
	byte	73
	byte	79
	byte	48
	byte	57
	byte	0
	byte	0
	byte	0
	byte	0
	byte	76
	byte	0
	byte	80
	byte	0
	byte	0
	byte	0
	byte	0
	byte	0
	byte	0
	byte	0
	byte	0
	byte	0
	byte	0
	byte	0
	byte	0
	byte	7
	byte	0
	byte	0
	byte	0
	byte	0
	byte	0
	byte	0
	byte	0
	byte	0
	byte	0
	byte	0
	byte	0
	byte	9
	byte	0
	byte	0
	byte	49
	byte	0
	byte	52
	byte	55
	byte	0
	byte	0
	byte	0
	byte	48
	byte	0
	byte	50
	byte	53
	byte	54
	byte	56
	byte	8
	byte	0
	byte	0
	byte	0
	byte	51
	byte	0
	byte	0
	byte	57
	byte	0
	byte	0
	cseg
e0
	bss 1
up
	bss 1
held
	bss 1
pad_last
	bss 1
pad_time
	bss 1
	pseg
	.type	CSWTCH.14, @object
	.size	CSWTCH.14, 36
CSWTCH.14
	byte	7
	byte	0
	byte	0
	byte	0
	byte	0
	byte	0
	byte	0
	byte	0
	byte	0
	byte	0
	byte	0
	byte	0
	byte	0
	byte	0
	byte	0
	byte	6
	byte	0
	byte	3
	byte	5
	byte	0
	byte	0
	byte	0
	byte	0
	byte	0
	byte	2
	byte	0
	byte	4
	byte	1
	byte	0
	byte	0
	byte	0
	byte	0
	byte	4
	byte	0
	byte	0
	byte	3
