	pseg
LC1
	byte	119
LC3
	byte	-107
LC4
	byte	1
LC5
	byte	-121
LC6
	byte	72
LC7
	byte	64
LC8
	byte	120
LC9
	byte	255
	even
send_cmd
	ai   r10, >FFF8
	mov  r10, r0
	mov  r11, *r0+
	mov  r12, *r0+
	mov  r14, *r0+
	mov  r15, *r0
	movb r1, r14
	mov  r2, r12
	mov  r3, r15
	movb r1, r0
	jgt  L2
	jeq  L2
	clr  r2
	mov  r2, r3
	movb @LC1, r1
	bl   @send_cmd
	cb   r1, @LC4
	jle  JMP_0
	b    @L3
JMP_0
	andi r14, >7F00
L2
	movb @ctrl, r1
	andi r1, >FE00
	movb r1, r2
	srl  r2, 8
	mov  r2, @>7804
	li   r2, >FF
	mov  r2, @>7800
	mov  @>7800, r2
	ori  r1, >100
	movb r1, @ctrl
	srl  r1, 8
	mov  r1, @>7804
	li   r1, >FF
	mov  r1, @>7800
	mov  @>7800, r1
	cb   r14, @LC7
	jeq  L4
	mov  @>780E, r2
	swpb r2
L5
	li   r1, >FF
	mov  r1, @>7800
	mov  @>7800, r1
	swpb r1
	cb   r1, @LC9
	jeq  L4
	mov  @>780E, r1
	swpb r1
	sb   r2, r1
	cb   r1, @LC8
	jle  L5
	seto r1
	b    @L3
L4
	movb r14, r1
	srl  r1, 8
	mov  r1, @>7800
	mov  @>7800, r1
	mov  r12, r1
	srl  r1, >8
	mov  r1, @>7800
	mov  @>7800, r1
	swpb r12
	srl  r12, 8
	mov  r12, @>7800
	mov  @>7800, r1
	mov  r15, r1
	srl  r1, >8
	mov  r1, @>7800
	mov  @>7800, r1
	swpb r15
	srl  r15, 8
	mov  r15, @>7800
	mov  @>7800, r1
	cb   r14, @LC7
	jne  L6
	movb @LC3, r1
	jmp  L7
L6
	cb   r14, @LC6
	jeq  L8
	movb @LC4, r1
	jmp  L7
L8
	movb @LC5, r1
L7
	srl  r1, 8
	mov  r1, @>7800
	mov  @>7800, r1
	clr  r2
L9
	li   r1, >FF
	mov  r1, @>7800
	mov  @>7800, r1
	swpb r1
	movb r1, r0
	jgt  L3
	jeq  L3
	inc  r2
	ci   r2, >A
	jne  L9
L3
	mov  *r10+, r11
	mov  *r10+, r12
	mov  *r10+, r14
	mov  *r10+, r15
	b    *r11
	.size	send_cmd, .-send_cmd
LC11
	byte	2
LC14
	byte	1
LC16
	byte	64
LC17
	byte	72
LC18
	byte	-23
LC19
	byte	122
LC20
	byte	80
LC21
	byte	120
LC22
	byte	170
	even
	def	sd_init
sd_init
	ai   r10, >FFF6
	mov  r10, r0
	mov  r11, *r0+
	mov  r12, *r0+
	mov  r13, *r0+
	mov  r14, *r0+
	mov  r15, *r0
	movb @LC11, @ctrl
	li   r2, >6
	mov  r2, @>7804
	clr  r3
	movb r3, @block_addr
	mov  @>7804, r1
	andi r1, >40
	jne  L15
	movb @LC14, r1
	b    @L16
L15
	clr  r1
L17
	li   r2, >FF
	mov  r2, @>7800
	mov  @>7800, r2
	inc  r1
	ci   r1, >A
	jne  L17
	li   r14, send_cmd
	clr  r2
	mov  r2, r3
	movb @LC16, r1
	bl   *r14
	cb   r1, @LC14
	jeq  L18
	clr  r2
	mov  r2, r3
	movb @LC16, r1
	bl   *r14
	cb   r1, @LC14
	jeq  JMP_1
	b    @L19
JMP_1
L18
	clr  r2
	li   r3, >1AA
	movb @LC17, r1
	bl   @send_cmd
	clr  r14
	cb   r1, @LC14
	jne  L21
	movb r1, r14
	li   r3, >FF
	mov  r3, @>7800
	mov  @>7800, r1
	mov  r3, @>7800
	mov  @>7800, r1
	mov  r3, @>7800
	mov  @>7800, r2
	mov  r3, @>7800
	mov  @>7800, r1
	swpb r2
	cb   r2, @LC14
	jeq  JMP_2
	b    @L19
JMP_2
	swpb r1
	cb   r1, @LC22
	jeq  JMP_3
	b    @L19
JMP_3
L21
	mov  @>780E, r13
	swpb r13
	li   r12, send_cmd
	jmp  L22
L25
	mov  @>780E, r1
	swpb r1
	sb   r13, r1
	cb   r1, @LC21
	jh  L19
L22
	movb r14, r0
	jne  L23
	clr  r2
	jmp  L24
L23
	li   r2, >4000
L24
	li   r15, send_cmd
	clr  r3
	movb @LC18, r1
	bl   *r12
	movb r1, r0
	jne  L25
	movb r14, r0
	jeq  L26
	clr  r2
	mov  r2, r3
	movb @LC19, r1
	bl   *r15
	movb r1, r0
	jne  L19
	li   r2, >FF
	mov  r2, @>7800
	mov  @>7800, r2
	li   r3, >FF
	mov  r3, @>7800
	mov  @>7800, r3
	li   r3, >FF
	mov  r3, @>7800
	mov  @>7800, r3
	li   r3, >FF
	mov  r3, @>7800
	mov  @>7800, r3
	swpb r2
	srl  r2, 8
	srl  r2, >6
	swpb r2
	andi r2, >100
	movb r2, @block_addr
	jmp  L27
L26
	clr  r2
	li   r3, >200
	movb @LC20, r1
	bl   *r15
	movb r1, r0
	jne  L19
	movb r14, r1
	jmp  L27
L19
	movb @LC14, r1
L27
	movb @ctrl, r2
	swpb r2 ; andhi extend op1
	andi r2, >FE
	mov  r2, @>7804
	li   r2, >FF
	mov  r2, @>7800
	mov  @>7800, r2
	clr  r3
	movb r3, @ctrl
	clr  @>7804
L16
	mov  *r10+, r11
	mov  *r10+, r12
	mov  *r10+, r13
	mov  *r10+, r14
	mov  *r10+, r15
	b    *r11
	.size	sd_init, .-sd_init
LC24
	byte	120
LC25
	byte	255
	even
	def	sd_ready
sd_ready
	movb @ctrl, r2
	ori  r2, >100
	movb r2, r1
	srl  r1, 8
	mov  r1, @>7804
	li   r1, >FF
	mov  r1, @>7800
	mov  @>7800, r1
	mov  @>780E, r3
	swpb r3
L32
	li   r1, >FF
	mov  r1, @>7800
	mov  @>7800, r1
	swpb r1
	cb   r1, @LC25
	jeq  L31
	mov  @>780E, r1
	swpb r1
	sb   r3, r1
	cb   r1, @LC24
	jle  L32
L31
	movb r2, r1
	andi r1, >FE00
	movb r1, @ctrl
	srl  r1, 8
	mov  r1, @>7804
	li   r1, >FF
	mov  r1, @>7800
	mov  @>7800, r1
	b    *r11
	.size	sd_ready, .-sd_ready
	even
	def	sd_addr
sd_addr
	movb @block_addr, r0
	jne  L36
	mov  r2, r3
	srl  r3, >7
	sla  r1, >9
	soc  r3, r1
	sla  r2, >9
L36
	b    *r11
	.size	sd_addr, .-sd_addr
LC26
	byte	8
LC28
	byte	1
LC29
	byte	89
LC34
	byte	120
LC35
	byte	255
	even
	def	sd_write8
sd_write8
	ai   r10, >FFF4
	mov  r10, r0
	mov  r11, *r0+
	mov  r9, *r0+
	mov  r12, *r0+
	mov  r13, *r0+
	mov  r14, *r0+
	mov  r15, *r0
	dect r10
	mov  r1, r14
	mov  r2, r15
	mov  r3, *r10
	movb @block_addr, r0
	jne  L39
	mov  r2, r1
	srl  r1, >7
	sla  r14, >9
	soc  r1, r14
	sla  r15, >9
L39
	clr  r13
	movb @LC28, r12
L46
	mov  r14, r2
	mov  r15, r3
	movb @LC29, r1
	li   r4, send_cmd
	bl   *r4
	movb r1, r0
	jeq  JMP_4
	b    @L40
JMP_4
	li   r1, >FF
	mov  r1, @>7800
	mov  @>7800, r1
	mov  *r10, r9
	movb @LC26, r12
L44
	li   r2, >FC
	mov  r2, @>7800
	mov  @>7800, r1
	mov  r9, r1
	li   r4, spi_write_block
	bl   *r4
	ai   r9, >200
	li   r1, >FF
	mov  r1, @>7800
	mov  @>7800, r1
	li   r2, >FF
	mov  r2, @>7800
	mov  @>7800, r1
	mov  r2, @>7800
	mov  @>7800, r1
	swpb r1
	srl  r1, 8
	andi r1, >1F
	ci   r1, >5
	jne  L41
	mov  r2, @>7800
	mov  @>7800, r1
	mov  r2, @>7800
	mov  @>7800, r1
	mov  @>780E, r2
	swpb r2
L43
	li   r4, >FF
	mov  r4, @>7800
	mov  @>7800, r1
	swpb r1
	cb   r1, @LC35
	jeq  L42
	mov  @>780E, r1
	swpb r1
	sb   r2, r1
	cb   r1, @LC34
	jle  L43
	jmp  L41
L42
	seto r1
	ab   r1, r12
	jne  L44
L41
	li   r2, >FD
	mov  r2, @>7800
	mov  @>7800, r1
	li   r4, >FF
	mov  r4, @>7800
	mov  @>7800, r1
L40
	movb @ctrl, r1
	andi r1, >FE00
	movb r1, @ctrl
	srl  r1, 8
	mov  r1, @>7804
	li   r1, >FF
	mov  r1, @>7800
	mov  @>7800, r1
	movb r12, r0
	jeq  L45
	ci   r13, >2
	jeq  L45
	mov  @>7804, r1
	inc  r13
	andi r1, >20
	jne  JMP_5
	b    @L46
JMP_5
L45
	movb r12, r1
	inct r10
	mov  *r10+, r11
	mov  *r10+, r9
	mov  *r10+, r12
	mov  *r10+, r13
	mov  *r10+, r14
	mov  *r10+, r15
	b    *r11
	.size	sd_write8, .-sd_write8
LC37
	byte	88
LC40
	byte	1
LC41
	byte	120
LC42
	byte	255
	even
	def	sd_write
sd_write
	ai   r10, >FFF4
	mov  r10, r0
	mov  r11, *r0+
	mov  r9, *r0+
	mov  r12, *r0+
	mov  r13, *r0+
	mov  r14, *r0+
	mov  r15, *r0
	dect r10
	mov  r1, r14
	mov  r2, r15
	mov  r3, *r10
	movb @block_addr, r0
	jne  L51
	mov  r2, r1
	srl  r1, >7
	sla  r14, >9
	soc  r1, r14
	sla  r15, >9
L51
	clr  r12
	li   r9, send_cmd
	li   r13, spi_write_block
L58
	mov  r14, r2
	mov  r15, r3
	movb @LC37, r1
	bl   *r9
	movb r1, r0
	jeq  JMP_6
	b    @L52
JMP_6
	li   r1, >FF
	mov  r1, @>7800
	mov  @>7800, r1
	li   r2, >FE
	mov  r2, @>7800
	mov  @>7800, r1
	mov  *r10, r1
	bl   *r13
	li   r1, >FF
	mov  r1, @>7800
	mov  @>7800, r1
	li   r2, >FF
	mov  r2, @>7800
	mov  @>7800, r1
	mov  r2, @>7800
	mov  @>7800, r2
	swpb r2
	srl  r2, 8
	andi r2, >1F
	ci   r2, >5
	jne  L52
	li   r1, >FF
	mov  r1, @>7800
	mov  @>7800, r1
	li   r2, >FF
	mov  r2, @>7800
	mov  @>7800, r1
	mov  @>780E, r1
	swpb r1
L55
	li   r2, >FF
	mov  r2, @>7800
	mov  @>7800, r2
	swpb r2
	cb   r2, @LC42
	jne  L53
	clr  r1
	jmp  L54
L53
	mov  @>780E, r2
	swpb r2
	sb   r1, r2
	cb   r2, @LC41
	jle  L55
L52
	movb @LC40, r1
L54
	movb @ctrl, r2
	andi r2, >FE00
	movb r2, @ctrl
	srl  r2, 8
	mov  r2, @>7804
	li   r2, >FF
	mov  r2, @>7800
	mov  @>7800, r2
	movb r1, r0
	jeq  L56
	ci   r12, >2
	jeq  L57
	mov  @>7804, r2
	inc  r12
	andi r2, >20
	jne  JMP_7
	b    @L58
JMP_7
L57
	movb @LC40, r1
L56
	inct r10
	mov  *r10+, r11
	mov  *r10+, r9
	mov  *r10+, r12
	mov  *r10+, r13
	mov  *r10+, r14
	mov  *r10+, r15
	b    *r11
	.size	sd_write, .-sd_write
LC44
	byte	8
LC47
	byte	1
LC48
	byte	82
LC53
	byte	120
LC54
	byte	255
LC55
	byte	254
	even
	def	sd_read8
sd_read8
	ai   r10, >FFF4
	mov  r10, r0
	mov  r11, *r0+
	mov  r9, *r0+
	mov  r12, *r0+
	mov  r13, *r0+
	mov  r14, *r0+
	mov  r15, *r0
	dect r10
	mov  r1, r14
	mov  r2, r15
	mov  r3, *r10
	movb @block_addr, r0
	jne  L63
	mov  r2, r1
	srl  r1, >7
	sla  r14, >9
	soc  r1, r14
	sla  r15, >9
L63
	clr  r13
	movb @LC47, r12
L75
	mov  r14, r2
	mov  r15, r3
	movb @LC48, r1
	li   r4, send_cmd
	bl   *r4
	movb r1, r0
	jeq  JMP_8
	b    @L64
JMP_8
	mov  *r10, r9
	movb @LC44, r12
	jmp  L65
L69
	mov  r9, r1
	li   r2, spi_read_block
	bl   *r2
	li   r4, >FF
	mov  r4, @>7800
	mov  @>7800, r1
	mov  r4, @>7800
	mov  @>7800, r1
	seto r1
	ab   r1, r12
	jeq  L66
	ai   r9, >200
L65
	mov  @>780E, r2
	swpb r2
L68
	li   r4, >FF
	mov  r4, @>7800
	mov  @>7800, r1
	swpb r1
	cb   r1, @LC54
	jne  L67
	mov  @>780E, r1
	swpb r1
	sb   r2, r1
	cb   r1, @LC53
	jle  L68
	jmp  L66
L67
	cb   r1, @LC55
	jeq  L69
L66
	li   r1, >4C
	mov  r1, @>7800
	mov  @>7800, r1
	clr  @>7800
	mov  @>7800, r1
	clr  @>7800
	mov  @>7800, r1
	clr  @>7800
	mov  @>7800, r1
	clr  @>7800
	mov  @>7800, r1
	li   r2, >1
	mov  r2, @>7800
	mov  @>7800, r1
	li   r4, >FF
	mov  r4, @>7800
	mov  @>7800, r1
	clr  r1
L71
	li   r2, >FF
	mov  r2, @>7800
	mov  @>7800, r2
	swpb r2
	movb r2, r0
	jgt  L70
	jeq  L70
	inc  r1
	ci   r1, >A
	jne  L71
L70
	mov  @>780E, r2
	swpb r2
L73
	li   r4, >FF
	mov  r4, @>7800
	mov  @>7800, r1
	swpb r1
	cb   r1, @LC54
	jeq  L64
	mov  @>780E, r1
	swpb r1
	sb   r2, r1
	cb   r1, @LC53
	jle  L73
L64
	movb @ctrl, r1
	andi r1, >FE00
	movb r1, @ctrl
	srl  r1, 8
	mov  r1, @>7804
	li   r1, >FF
	mov  r1, @>7800
	mov  @>7800, r1
	movb r12, r0
	jeq  L74
	ci   r13, >2
	jeq  L74
	mov  @>7804, r1
	inc  r13
	andi r1, >20
	jne  JMP_9
	b    @L75
JMP_9
L74
	movb r12, r1
	inct r10
	mov  *r10+, r11
	mov  *r10+, r9
	mov  *r10+, r12
	mov  *r10+, r13
	mov  *r10+, r14
	mov  *r10+, r15
	b    *r11
	.size	sd_read8, .-sd_read8
LC57
	byte	81
LC59
	byte	1
LC60
	byte	254
LC61
	byte	120
LC62
	byte	255
	even
	def	sd_read
sd_read
	ai   r10, >FFF4
	mov  r10, r0
	mov  r11, *r0+
	mov  r9, *r0+
	mov  r12, *r0+
	mov  r13, *r0+
	mov  r14, *r0+
	mov  r15, *r0
	dect r10
	mov  r1, r14
	mov  r2, r15
	mov  r3, *r10
	movb @block_addr, r0
	jne  L81
	mov  r2, r1
	srl  r1, >7
	sla  r14, >9
	soc  r1, r14
	sla  r15, >9
L81
	clr  r12
	li   r9, send_cmd
	li   r13, spi_read_block
L88
	mov  r14, r2
	mov  r15, r3
	movb @LC57, r1
	bl   *r9
	movb r1, r0
	jne  L82
	mov  @>780E, r1
	swpb r1
L84
	li   r2, >FF
	mov  r2, @>7800
	mov  @>7800, r2
	swpb r2
	cb   r2, @LC62
	jne  L83
	mov  @>780E, r2
	swpb r2
	sb   r1, r2
	cb   r2, @LC61
	jle  L84
	jmp  L82
L83
	cb   r2, @LC60
	jne  L82
	mov  *r10, r1
	bl   *r13
	li   r1, >FF
	mov  r1, @>7800
	mov  @>7800, r1
	li   r2, >FF
	mov  r2, @>7800
	mov  @>7800, r1
	clr  r1
	jmp  L85
L82
	movb @LC59, r1
L85
	movb @ctrl, r2
	andi r2, >FE00
	movb r2, @ctrl
	srl  r2, 8
	mov  r2, @>7804
	li   r2, >FF
	mov  r2, @>7800
	mov  @>7800, r2
	movb r1, r0
	jeq  L86
	ci   r12, >2
	jeq  L87
	mov  @>7804, r2
	inc  r12
	andi r2, >20
	jne  JMP_10
	b    @L88
JMP_10
L87
	movb @LC59, r1
L86
	inct r10
	mov  *r10+, r11
	mov  *r10+, r9
	mov  *r10+, r12
	mov  *r10+, r13
	mov  *r10+, r14
	mov  *r10+, r15
	b    *r11
	.size	sd_read, .-sd_read
	cseg
ctrl
	bss 1
block_addr
	bss 1
	ref	spi_read_block
	ref	spi_write_block
