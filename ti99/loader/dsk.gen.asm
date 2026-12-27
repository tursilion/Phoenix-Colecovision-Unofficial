	pseg
	even
file_sector
	mov  r1, r4
	ai   r4, >1C
	ai   r1, >100
	clr  r7
	jmp  L2
L6
	srl  r5, >4
	movb @>2(r4), r6
	srl  r6, 8
	sla  r6, >4
	soc  r6, r5
	c    r2, r5
	jh  L3
	mov  r3, r1
	a    r2, r1
	s    r7, r1
	jmp  L4
L3
	mov  r5, r7
	inc  r7
	ai   r4, >3
L2
	c    r4, r1
	jeq  L5
	movb @>1(r4), r5
	srl  r5, 8
	mov  r5, r3
	andi r3, >F
	sla  r3, >8
	movb *r4, r6
	srl  r6, 8
	soc  r6, r3
	jne  L6
L5
	clr  r1
L4
	b    *r11
	.size	file_sector, .-file_sector
LC1
	byte	1
	even
find_open
	li   r3, dsk
	mov  @D, r1
	s    r3, r1
	mov  r1, r3
	clr  r1
	mov  r1, r2
	mov  r3, r1
	sra  r1, >2
	li   r3, >1BAD
	mpy  r3, r1
	mov  r2, r3
	swpb r3
	movb @LC1, r1
	ab   r1, r3
	li   r1, files
	jmp  L10
L14
	cb   *r1, r3
	jne  L11
	mov  r1, r4
	ai   r4, >3
	clr  r2
L12
	mov  r4, r5
	a    r2, r5
	cb   @name(r2), *r5
	jne  L11
	inc  r2
	ci   r2, >A
	jne  L12
	jmp  L13
L11
	ai   r1, >12
L10
	ci   r1, files+288
	jne  L14
	clr  r1
L13
	b    *r11
	.size	find_open, .-find_open
	even
number
	ai   r10, >FFF6
	mov  r9, @>8(r10)
	mov  r10, r4
	ai   r4, >8
	mov  r10, r9
	jmp  L18
L19
	clr  r3
	movb r3, *r9+
L18
	c    r9, r4
	jne  L19
	ci   r1, >63
	jle  L20
	clr  r3
L21
	ai   r1, >FF9C
	inc  r3
	ci   r1, >63
	jh  L21
	ori  r3, >4100
	swpb r1
	movb r1, @>2(r10)
	jmp  L22
L20
	mov  r1, r0
	jne  L23
	mov  r1, r3
	jmp  L22
L23
	mov  r1, r3
	ori  r3, >4000
L22
	movb r2, r0
	jeq  L24
	neg  r3
L24
	movb r3, *r10
	swpb r3
	movb r3, @>1(r10)
	li   r1, >800
	mov  r1, @>7884
	mov  r10, r9
L25
	movb *r9+, r1
	andi r1, >FF00
	mov  r1, @>7884
	c    r9, r4
	jne  L25
	ai   r10, >8
	mov  *r10+, r9
	b    *r11
	.size	number, .-number
	even
rec_sector
	movb @>D(r1), r8
	jne  L30
	li   r8, >100
	jmp  L31
L30
	srl  r8, 8
L31
	mov  r2, r7
	clr  r6
	div  r8, r6
	mov  r7, r6
	swpb r6
	movb @>11(r1), r1
	srl  r1, 8
	clr  r4
	mov  r4, r5
	movb r6, r4
	srl  r4, 8
	mpy  r1, r4
	mov  r5, r1
	swpb r1
	movb r1, *r3
	mov  r2, r2
	clr  r1
	div  r8, r1
	b    *r11
	.size	rec_sector, .-rec_sector
LC6
	byte	1
LC7
	byte	10
LC8
	byte	32
LC9
	byte	7
LC11
	byte	4
LC12
	byte	6
LC13
	byte	9
LC14
	byte	46
LC15
	byte	2
	even
sub_file
	ai   r10, >FFF8
	mov  r10, r0
	mov  r11, *r0+
	mov  r12, *r0+
	mov  r14, *r0+
	mov  r15, *r0
	movb @>C04C, r12
	seto r4
	ab   r12, r4
	cb   r4, @LC15
	jh  L34
	movb r12, r4
	srl  r4, 8
	clr  r2
	mov  r2, r3
	mov  r4, r2
	dec  r2
	li   r4, >94
	mpy  r4, r2
	mov  r3, r2
	ai   r2, dsk
	mov  r2, @D
	mov  *r2, r0
	jeq  JMP_0
	b    @L35
JMP_0
L34
	clr  r12
L43
	movb @n_files, r4
	li   r2, files
	clr  r1
	b    @L36
L40
	mov  @>7880, r2
	cb   r2, @LC8
	jeq  L37
	cb   r2, @LC14
	jeq  L37
	movb r2, r0
	jne  L38
L37
	movb r1, r2
	jmp  L39
L38
	movb r2, r0
	jlt  L37
	movb r2, *r3+
	movb @LC6, r2
	ab   r2, r1
	cb   r1, @LC7
	jne  L40
	jmp  L37
L41
	movb r2, r3
	srl  r3, 8
	movb @LC8, @name(r3)
	movb @LC6, r3
	ab   r3, r2
L39
	cb   r2, @LC13
	jle  L41
	movb r1, r0
	jeq  L42
	bl   @find_open
	mov  r1, r0
	jeq  L43
L42
	movb @LC9, r4
	jmp  L50
L47
	movb *r2, r3
	ai   r2, >12
	movb r3, r0
	jne  L45
	clr  r14
	mov  r14, r15
	movb r1, r14
	srl  r14, 8
	li   r1, >12
	mpy  r1, r14
	mov  r15, r1
	ai   r1, files
	jne  L46
	jmp  L44
L45
	movb @LC6, r3
	ab   r3, r1
L36
	cb   r1, r4
	jl  L47
	movb @LC11, r4
L50
	movb r4, @err
	jmp  L44
L46
	movb r12, r0
	jne  L44
	movb @LC12, @err
L44
	movb @err, r1
	mov  *r10+, r11
	mov  *r10+, r12
	mov  *r10+, r14
	mov  *r10+, r15
	b    *r11
L35
	mov  r1, r2
	sla  r2, >8
	mov  r2, @>7886
	andi r1, >3F00
	mov  r1, @>7886
	li   r3, name
	clr  r1
	b    @L40
	.size	sub_file, .-sub_file
LC18
	byte	1
LC23
	byte	16
LC24
	byte	15
	even
set_files
	mov  @>C070, r8
	seto r6
	ab   r1, r6
	cb   r6, @LC24
	jle  JMP_1
	b    @L52
JMP_1
	movb r1, r6
	srl  r6, 8
	li   r7, >206
	clr  r4
	mov  r4, r5
	movb @n_files, r4
	srl  r4, 8
	mpy  r7, r4
	mov  r5, r4
	a    r8, r4
	clr  r2
	mov  r2, r3
	mov  r6, r2
	mpy  r7, r2
	s    r3, r4
	mov  r4, r2
	ai   r2, >F800
	ci   r2, >37FF
	jh  L52
	movb r1, r2
	jmp  L53
L54
	movb r2, r5
	srl  r5, 8
	mov  r5, r3
	a    r5, r3
	sla  r5, >4
	a    r5, r3
	clr  r5
	movb r5, @files(r3)
	movb @LC18, r3
	ab   r3, r2
L53
	cb   r2, @LC23
	jne  L54
	movb r1, @n_files
	mov  r4, @>C070
	inc  r4
	mov  r4, r1
	sla  r1, >8
	mov  r1, @>7886
	andi r4, >3F00
	ori  r4, >4000
	mov  r4, @>7886
	li   r5, >AA00
	mov  r5, @>7884
	li   r1, >3F00
	mov  r1, @>7884
	li   r3, >FF00
	mov  r3, @>7884
	li   r5, >1100
	mov  r5, @>7884
	sla  r6, >8
	mov  r6, @>7884
	movb @LC18, r1
	jmp  L55
L52
	clr  r1
L55
	b    *r11
	.size	set_files, .-set_files
	even
	def	dsk_eject
dsk_eject
	movb r1, r4
	srl  r4, 8
	clr  r2
	mov  r2, r3
	mov  r4, r2
	dec  r2
	li   r4, >94
	mpy  r4, r2
	clr  @dsk(r3)
	li   r2, files
L59
	cb   *r2, r1
	jne  L58
	clr  r3
	movb r3, *r2
L58
	ai   r2, >12
	ci   r2, files+288
	jne  L59
	li   r1, c_used
L60
	clr  *r1+
	ci   r1, c_used+14
	jne  L60
	b    *r11
	.size	dsk_eject, .-dsk_eject
LC28
	byte	1
LC30
	byte	2
LC31
	byte	24
LC32
	byte	4
	even
	def	dsk_insert
dsk_insert
	ai   r10, >FFF4
	mov  r10, r0
	mov  r11, *r0+
	mov  r9, *r0+
	mov  r12, *r0+
	mov  r13, *r0+
	mov  r14, *r0+
	mov  r15, *r0
	ai   r10, >FFFC
	movb r1, *r10
	mov  r2, r13
	mov  r3, r15
	mov  r4, r9
	mov  r5, r12
	movb r6, @>1(r10)
	mov  r5, r4
	ai   r4, >FC00
	li   r14, >1
	c    r4, r5
	jl  L66
	clr  r14
L66
	mov  r9, r5
	dec  r5
	a    r14, r5
	ci   r5, >6
	jh  L74
	ci   r5, >6
	jne  L65
	ci   r4, >3F00
	jle  L65
L74
	movb @LC30, r1
	b    @L68
L65
	movb *r10, r1
	srl  r1, 8
	clr  r7
	mov  r7, r8
	mov  r1, r7
	dec  r7
	li   r1, >94
	mpy  r1, r7
	mov  r8, r14
	ai   r14, dsk
	movb *r10, r1
	bl   @dsk_eject
	mov  r14, r4
	ai   r4, >4
	mov  r12, r7
	ai   r7, >1FF
	li   r8, >1
	c    r7, r12
	jl  L69
	clr  r8
L69
	a    r9, r8
	sla  r8, >7
	srl  r7, >9
	movb @LC31, r5
	mov  r8, r3
	soc  r7, r3
	mov  r13, r1
	mov  r15, r2
	bl   @file_frags
	movb r1, @>3(r14)
	jne  L70
	movb @LC28, r1
	jmp  L68
L70
	li   r13, dsk
	movb @LC28, r15
	li   r2, dsk_eject
L72
	cb   r15, *r10
	jeq  L71
	mov  *r13, r0
	jeq  L71
	c    @>6(r13), @>6(r14)
	jne  L71
	c    @>8(r13), @>8(r14)
	jne  L71
	movb r15, r1
	mov  r2, @>2(r10)
	bl   *r2
	mov  @>2(r10), r2
L71
	movb @LC28, r1
	ab   r1, r15
	ai   r13, >94
	cb   r15, @LC32
	jne  L72
	sla  r9, >8
	srl  r12, >8
	soc  r12, r9
	mov  r9, *r14
	movb @>1(r10), @>2(r14)
	clr  r1
L68
	ai   r10, >4
	mov  *r10+, r11
	mov  *r10+, r9
	mov  *r10+, r12
	mov  *r10+, r13
	mov  *r10+, r14
	mov  *r10+, r15
	b    *r11
	.size	dsk_insert, .-dsk_insert
LC34
	byte	2
	even
write_back
	dect r10
	mov  r11, *r10
	srl  r1, 8
	mov  r1, r2
	ai   r2, c_dirty
	movb *r2, r0
	jeq  L78
	clr  r3
	movb r3, *r2
	mov  r1, r3
	sla  r3, >9
	mov  r1, r2
	sla  r2, >2
	ai   r2, c_lba
	ai   r3, >9100
	mov  *r2, r1
	mov  @>2(r2), r2
	bl   @sd_write
	movb r1, r0
	jeq  L78
	movb @LC34, r1
	socb r1, @io
L78
	mov  *r10+, r11
	b    *r11
	.size	write_back, .-write_back
LC35
	byte	1
LC36
	byte	7
	even
sector
	ai   r10, >FFF4
	mov  r10, r0
	mov  r11, *r0+
	mov  r9, *r0+
	mov  r12, *r0+
	mov  r13, *r0+
	mov  r14, *r0+
	mov  r15, *r0
	mov  r1, r13
	mov  @D, r1
	c    r13, *r1
	jl  L80
	movb @LC35, r1
	socb r1, @io
	li   r1, >9F00
L81
	clr  r2
	movb r2, *r1+
	ci   r1, >A000
	jne  L81
	b    @L82
L80
	mov  r13, r3
	srl  r3, >1
	mov  r1, r2
	ai   r2, >4
	movb @>3(r1), r1
	jmp  L83
L85
	seto r2
	ab   r2, r1
	mov  r4, r2
L83
	cb   r1, @LC35
	jle  L84
	mov  r2, r4
	ai   r4, >6
	c    r3, *r4
	jhe  L85
L84
	s    *r2, r3
	mov  @>2(r2), r9
	mov  r3, r15
	a    @>4(r2), r15
	li   r1, >1
	c    r15, r3
	jl  L86
	clr  r1
L86
	a    r1, r9
	mov  @c_time, r1
	inc  r1
	mov  r1, @c_time
	jne  L87
	li   r3, c_used
L89
	mov  *r3, r0
	jeq  L88
	li   r4, >1
	mov  r4, *r3
L88
	inct r3
	ci   r3, c_used+14
	jne  L89
	li   r1, >2
	mov  r1, @c_time
L87
	li   r1, c_used
	li   r2, c_lba
	clr  r14
	movb r14, r3
L94
	mov  *r1, r5
	jeq  L90
	c    *r2, r9
	jne  L90
	c    @>2(r2), r15
	jeq  L91
L90
	movb r14, r4
	srl  r4, 8
	a    r4, r4
	c    r5, @c_used(r4)
	jhe  L93
	movb r3, r14
L93
	movb @LC35, r4
	ab   r4, r3
	inct r1
	ai   r2, >4
	cb   r3, @LC36
	jne  L94
	movb r14, r1
	bl   @write_back
	movb r14, r12
	srl  r12, 8
	mov  r12, r1
	a    r12, r1
	clr  @c_used(r1)
	mov  r12, r3
	sla  r3, >9
	ai   r3, >9100
	mov  r9, r1
	mov  r15, r2
	bl   @sd_read
	movb r1, r0
	jeq  L95
	movb @LC35, r1
	socb r1, @io
	li   r1, >9F00
L96
	clr  r2
	movb r2, *r1+
	ci   r1, >A000
	jne  L96
	jmp  L82
L95
	mov  r12, r3
	sla  r3, >2
	ai   r3, c_lba
	mov  r9, *r3
	mov  r15, @>2(r3)
	movb r14, r3
L91
	srl  r3, 8
	mov  r3, r1
	a    r3, r1
	mov  @c_time, @c_used(r1)
	sla  r3, >9
	mov  r3, r2
	ai   r2, >9100
	andi r13, >1
	jeq  L97
	ai   r2, >100
	jmp  L97
L82
	li   r2, >9F00
L97
	mov  r2, r1
	mov  *r10+, r11
	mov  *r10+, r9
	mov  *r10+, r12
	mov  *r10+, r13
	mov  *r10+, r14
	mov  *r10+, r15
	b    *r11
	.size	sector, .-sector
LC45
	byte	1
LC46
	byte	128
	even
lookup
	ai   r10, >FFF6
	mov  r10, r0
	mov  r11, *r0+
	mov  r12, *r0+
	mov  r13, *r0+
	mov  r14, *r0+
	mov  r15, *r0
	clr  r1
	movb r1, @at
	movb r1, r12
	movb r1, r15
	li   r13, sector
L110
	li   r1, >1
	bl   *r13
	movb r15, r2
	srl  r2, 8
	a    r2, r2
	a    r1, r2
	movb @>1(r2), r14
	srl  r14, 8
	movb *r2, r1
	srl  r1, 8
	sla  r1, >8
	soc  r1, r14
	jeq  L104
	mov  r14, r1
	bl   *r13
	clr  r2
L108
	movb @name(r2), r4
	mov  r1, r3
	a    r2, r3
	movb *r3, r3
	cb   r4, r3
	jeq  L105
	cb   r4, r3
	jl  L106
	jmp  L107
L105
	inc  r2
	ci   r2, >A
	jne  L108
	movb r15, @at
	jmp  L109
L112
	movb r15, @at
L116
	movb @LC45, r12
L107
	movb @LC45, r1
	ab   r1, r15
	cb   r15, @LC46
	jne  L110
L104
	movb r12, r0
	jne  L117
	movb r15, @at
L117
	clr  r14
L109
	mov  r14, r1
	mov  *r10+, r11
	mov  *r10+, r12
	mov  *r10+, r13
	mov  *r10+, r14
	mov  *r10+, r15
	b    *r11
L106
	movb r12, r0
	jeq  L112
	jmp  L116
	.size	lookup, .-lookup
LC47
	byte	1
LC48
	byte	4
	even
bit_free
	ai   r10, >FFFC
	mov  r14, @>2(r10)
	mov  r11, *r10
	mov  r1, r14
	clr  r1
	bl   @sector
	mov  r14, r2
	srl  r2, >3
	ai   r2, >38
	a    r1, r2
	andi r14, >7
	li   r3, >1
	mov  r14, r0
	andi r0,15
	jeq  $+4
	sla  r3, 0
	swpb r3
	szcb r3, *r2
	mov  @D, r1
	movb @>2(r1), r0
	jeq  L119
	movb @LC48, r1
	socb r1, @io
	jmp  L121
L119
	ci   r2, >9EFF
	jh  L121
	ai   r2, >6F00
	srl  r2, >9
	movb @LC47, @c_dirty(r2)
L121
	mov  *r10+, r11
	mov  *r10+, r14
	b    *r11
	.size	bit_free, .-bit_free
LC50
	byte	1
LC51
	byte	4
	even
free_data
	ai   r10, >FFF4
	mov  r10, r0
	mov  r11, *r0+
	mov  r9, *r0+
	mov  r12, *r0+
	mov  r13, *r0+
	mov  r14, *r0+
	mov  r15, *r0
	ai   r10, >FFFA
	bl   @sector
	mov  r1, r14
	mov  r1, r12
	ai   r12, >1C
	mov  r1, r3
	ai   r3, >100
	mov  r12, r15
	clr  r13
	li   r4, bit_free
	jmp  L123
L127
	srl  r9, >4
	movb @>2(r15), r1
	srl  r1, 8
	sla  r1, >4
	soc  r1, r9
	jmp  L124
L125
	mov  r2, r5
	inc  r5
	mov  r2, r1
	mov  r3, @>2(r10)
	mov  r4, @>4(r10)
	mov  r5, *r10
	bl   *r4
	inc  r13
	mov  *r10, r5
	mov  r5, r2
	mov  @>4(r10), r4
	mov  @>2(r10), r3
L124
	c    r13, r9
	jle  L125
	ai   r15, >3
L123
	c    r15, r3
	jeq  L132
	movb @>1(r15), r9
	srl  r9, 8
	mov  r9, r2
	andi r2, >F
	sla  r2, >8
	movb *r15, r1
	srl  r1, 8
	soc  r1, r2
	jne  L127
	jmp  L132
L128
	clr  r1
	movb r1, *r12+
L132
	c    r12, r3
	jne  L128
	mov  r14, r1
	ai   r1, >E
	clr  r2
	movb r2, *r1
	movb r2, @>1(r1)
	movb r2, @>10(r14)
	ai   r1, >4
	movb r2, *r1
	movb r2, @>1(r1)
	mov  @D, r1
	movb @>2(r1), r0
	jeq  L129
	movb @LC51, r1
	socb r1, @io
	jmp  L131
L129
	ci   r14, >9EFF
	jh  L131
	ai   r14, >6F00
	srl  r14, >9
	movb @LC50, @c_dirty(r14)
L131
	ai   r10, >6
	mov  *r10+, r11
	mov  *r10+, r9
	mov  *r10+, r12
	mov  *r10+, r13
	mov  *r10+, r14
	mov  *r10+, r15
	b    *r11
	.size	free_data, .-free_data
LC52
	byte	1
LC53
	byte	255
LC54
	byte	4
	even
bit_alloc
	ai   r10, >FFFC
	mov  r14, @>2(r10)
	mov  r11, *r10
	mov  r1, r14
	clr  r1
	bl   @sector
	mov  r1, r4
	ai   r4, >38
	mov  r14, r2
	srl  r2, >3
	ci   r2, >C7
	jle  L134
	clr  r3
	clr  r2
	jmp  L135
L134
	andi r14, >7
	li   r3, >1
	mov  r14, r0
	andi r0,15
	jeq  $+4
	sla  r3, 0
	dec  r3
	swpb r3
L135
	clr  r1
L143
	mov  r4, r7
	a    r2, r7
	movb *r7, r8
	movb r8, r5
	socb r3, r5
	movb r5, r3
	cb   r3, @LC53
	jeq  L136
	clr  r1
	srl  r3, 8
	jmp  L137
L138
	movb @LC52, r5
	ab   r5, r1
L137
	movb r1, r5
	srl  r5, 8
	mov  r3, r6
	mov  r5, r0
	andi r0,15
	jeq  $+4
	sra  r6, 0
	andi r6, >1
	jne  L138
	sla  r2, >3
	a    r5, r2
	mov  @D, r3
	c    r2, *r3
	jhe  L139
	li   r1, >1
	mov  r5, r0
	andi r0,15
	jeq  $+4
	sla  r1, 0
	swpb r1
	socb r8, r1
	movb r1, *r7
	movb @>2(r3), r0
	jeq  L140
	movb @LC54, r1
	socb r1, @io
	jmp  L141
L140
	ci   r4, >9EFF
	jh  L141
	ai   r4, >6F00
	srl  r4, >9
	movb @LC52, @c_dirty(r4)
	jmp  L141
L136
	inc  r2
	ci   r2, >C8
	jne  L142
	clr  r2
L142
	inc  r1
	clr  r3
	ci   r1, >C9
	jeq  JMP_2
	b    @L143
JMP_2
L139
	clr  r2
L141
	mov  r2, r1
	mov  *r10+, r11
	mov  *r10+, r14
	b    *r11
	.size	bit_alloc, .-bit_alloc
LC55
	byte	1
LC56
	byte	4
	even
dir_insert
	ai   r10, >FFFC
	mov  r14, @>2(r10)
	mov  r11, *r10
	mov  r1, r14
	li   r1, >1
	bl   @sector
	mov  r1, r2
	ai   r2, >FC
	movb @>1(r2), r0
	jne  L155
	movb *r2, r2
	srl  r2, 8
	mov  r2, r0
	jeq  L147
L155
	clr  r1
	jmp  L149
L147
	movb @at, r2
	srl  r2, 8
	a    r2, r2
	a    r1, r2
	mov  r1, r3
	ai   r3, >FD
	mov  r2, r4
	inct r4
	jmp  L150
L151
	movb @>FFFE(r3), *r3
	dec  r3
L150
	c    r3, r4
	jhe  L151
	movb r14, *r2
	swpb r14
	movb r14, @>1(r2)
	mov  @D, r2
	movb @>2(r2), r0
	jeq  L152
	movb @LC56, r1
	socb r1, @io
	jmp  L156
L152
	ci   r1, >9EFF
	jle  L153
L156
	movb @LC55, r1
	jmp  L149
L153
	ai   r1, >6F00
	srl  r1, >9
	movb @LC55, r2
	movb r2, @c_dirty(r1)
	movb r2, r1
L149
	mov  *r10+, r11
	mov  *r10+, r14
	b    *r11
	.size	dir_insert, .-dir_insert
LC58
	byte	1
LC59
	byte	4
	even
make
	ai   r10, >FFF6
	mov  r10, r0
	mov  r11, *r0+
	mov  r12, *r0+
	mov  r13, *r0+
	mov  r14, *r0+
	mov  r15, *r0
	movb r1, r13
	movb r2, r12
	bl   @lookup
	mov  r1, r14
	jeq  L158
	bl   @sector
	movb @>C(r1), r1
	swpb r1 ; andhi extend op1
	andi r1, >8
	jeq  L159
	movb @LC58, @err
	clr  r14
	b    @L160
L159
	mov  r14, r1
	bl   @free_data
	b    @L161
L158
	bl   @bit_alloc
	mov  r1, r15
	jne  L162
	movb @LC59, @err
	b    @L160
L162
	bl   @dir_insert
	movb r1, r0
	jne  L163
	mov  r15, r1
	bl   @bit_free
	movb @LC59, @err
	b    @L160
L163
	mov  r15, r1
	bl   @sector
	mov  r1, r4
	li   r2, >100
	jmp  L164
L165
	clr  r3
	movb r3, *r1+
L164
	dec  r2
	ci   r2, >FFFF
	jne  L165
	clr  r3
L166
	mov  r4, r1
	a    r3, r1
	movb @name(r3), *r1
	inc  r3
	ci   r3, >A
	jne  L166
	mov  @D, r1
	movb @>2(r1), r0
	jeq  L167
	movb @LC59, r1
	socb r1, @io
	jmp  L168
L167
	ci   r4, >9EFF
	jh  L168
	ai   r4, >6F00
	srl  r4, >9
	movb @LC58, @c_dirty(r4)
	jmp  L168
L161
	mov  r14, r1
	bl   @sector
	movb r13, @>C(r1)
	movb r12, @>11(r1)
	mov  r1, r2
	ai   r2, >D
	clr  r3
	movb r3, *r2
	movb r12, r0
	jeq  L169
	srl  r12, 8
	movb r13, r0
	jgt  L170
	jeq  L170
	inc  r12
	li   r3, >0
	li   r4, >FF
	jmp  L175
L170
	li   r3, >0
	li   r4, >100
L175
	div  r12, r3
	swpb r3
	movb r3, *r2
L169
	mov  @D, r2
	movb @>2(r2), r0
	jeq  L172
	movb @LC59, r1
	socb r1, @io
	jmp  L160
L172
	ci   r1, >9EFF
	jh  L160
	ai   r1, >6F00
	srl  r1, >9
	movb @LC58, @c_dirty(r1)
L160
	mov  r14, r1
	mov  *r10+, r11
	mov  *r10+, r12
	mov  *r10+, r13
	mov  *r10+, r14
	mov  *r10+, r15
	b    *r11
L168
	mov  r15, r14
	jmp  L161
	.size	make, .-make
LC61
	byte	4
LC62
	byte	1
	even
grow
	ai   r10, >FFF4
	mov  r10, r0
	mov  r11, *r0+
	mov  r9, *r0+
	mov  r12, *r0+
	mov  r13, *r0+
	mov  r14, *r0+
	mov  r15, *r0
	dect r10
	bl   @sector
	mov  r1, r12
	mov  r1, r14
	ai   r14, >1C
	mov  r1, r4
	ai   r4, >100
	clr  r15
	mov  r15, r13
	mov  r15, r9
	jmp  L177
L180
	srl  r1, >4
	movb @>2(r14), r3
	srl  r3, 8
	sla  r3, >4
	soc  r3, r1
	mov  r2, r15
	a    r1, r15
	s    r13, r15
	mov  r1, r13
	inc  r13
	mov  r14, r9
	ai   r14, >3
L177
	c    r14, r4
	jeq  L179
	movb @>1(r14), r1
	srl  r1, 8
	mov  r1, r2
	andi r2, >F
	sla  r2, >8
	movb *r14, r3
	srl  r3, 8
	soc  r3, r2
	jne  L180
L179
	mov  r15, r0
	jne  L181
	li   r1, >22
	jmp  L182
L181
	mov  r15, r1
	inc  r1
L182
	mov  r4, *r10
	bl   @bit_alloc
	mov  *r10, r4
	mov  r1, r0
	jeq  L183
	mov  r15, r0
	jeq  L184
	inc  r15
	c    r1, r15
	jeq  L185
L184
	c    r14, r4
	jne  L186
	bl   @bit_free
	jmp  L183
L186
	mov  r1, r2
	swpb r2
	movb r2, *r14
	movb r1, @>1(r14)
	mov  r14, r9
	jmp  L185
L183
	movb @LC61, @err
	clr  r1
	jmp  L187
L190
	movb @LC61, r2
	socb r2, @io
	jmp  L188
L195
	ci   r12, >9EFF
	jh  L188
	ai   r12, >6F00
	srl  r12, >9
	movb @LC62, @c_dirty(r12)
L188
	clr  r1
	movb @io, r0
	jne  L187
	movb @LC62, r1
L187
	inct r10
	mov  *r10+, r11
	mov  *r10+, r9
	mov  *r10+, r12
	mov  *r10+, r13
	mov  *r10+, r14
	mov  *r10+, r15
	b    *r11
L185
	mov  r9, r1
	inc  r1
	movb *r1, r3
	andi r3, >F00
	mov  r13, r2
	sla  r2, >4
	swpb r2
	socb r2, r3
	movb r3, *r1
	mov  r13, r1
	srl  r1, >4
	swpb r1
	movb r1, @>2(r9)
	inc  r13
	mov  r12, r1
	ai   r1, >E
	movb r13, *r1
	swpb r13
	movb r13, @>1(r1)
	mov  @D, r1
	movb @>2(r1), r0
	jne  L190
	jmp  L195
	.size	grow, .-grow
LC64
	byte	1
LC65
	byte	4
	even
dir_remove
	dect r10
	mov  r11, *r10
	li   r1, >1
	bl   @sector
	movb @at, r2
	srl  r2, 8
	a    r2, r2
	a    r1, r2
	mov  r1, r3
	ai   r3, >FE
	jmp  L197
L198
	movb @>2(r2), *r2
	inc  r2
L197
	c    r2, r3
	jne  L198
	clr  r3
	movb r3, *r2
	movb r3, @>1(r2)
	mov  @D, r2
	movb @>2(r2), r0
	jeq  L199
	movb @LC65, r1
	socb r1, @io
	jmp  L201
L199
	ci   r1, >9EFF
	jh  L201
	ai   r1, >6F00
	srl  r1, >9
	movb @LC64, @c_dirty(r1)
L201
	mov  *r10+, r11
	b    *r11
	.size	dir_remove, .-dir_remove
LC66
	byte	4
LC67
	byte	1
LC68
	byte	7
	even
sub_direct
	ai   r10, >FFF4
	mov  r10, r0
	mov  r11, *r0+
	mov  r9, *r0+
	mov  r12, *r0+
	mov  r13, *r0+
	mov  r14, *r0+
	mov  r15, *r0
	ai   r10, >FFFA
	movb r1, *r10
	movb @>C04D, r15
	movb @>C050, r13
	mov  @>C04E, r1
	bl   @sub_file
	movb r1, r0
	jeq  JMP_3
	b    @L228
JMP_3
	movb *r10, r2
	jne  JMP_4
	b    @L204
JMP_4
	movb r15, r0
	jeq  JMP_5
	b    @L204
JMP_5
	movb r15, r2
	bl   @make
	mov  r1, r12
	jne  JMP_6
	b    @L228
JMP_6
	movb r13, r15
	srl  r15, 8
	mov  r15, r1
	ai   r1, >C002
	mov  *r1, r14
	li   r13, grow
	jmp  L205
L206
	mov  r12, r1
	bl   *r13
	movb r1, r0
	jne  JMP_7
	b    @L228
JMP_7
	dec  r14
L205
	mov  r14, r0
	jne  L206
	mov  r12, r1
	bl   @sector
	mov  r15, r2
	ai   r2, >C004
	movb *r2, @>C(r1)
	mov  r15, r2
	ai   r2, >C005
	movb *r2, @>D(r1)
	ai   r15, >C006
	mov  r1, r2
	ai   r2, >10
L207
	movb *r15+, *r2+
	inc  r14
	ci   r14, >4
	jne  L207
	mov  @D, r2
	movb @>2(r2), r0
	jeq  L208
	movb @LC66, r3
	socb r3, @io
	b    @L228
L208
	ci   r1, >9EFF
	jle  JMP_8
	b    @L228
JMP_8
	ai   r1, >6F00
	srl  r1, >9
	movb @LC67, @c_dirty(r1)
	b    @L228
L204
	bl   @lookup
	mov  r1, r9
	jne  L209
	movb @LC68, @err
	b    @L228
L209
	bl   @sector
	mov  r1, r2
	ai   r1, >E
	movb @>1(r1), r14
	srl  r14, 8
	movb *r1, r1
	srl  r1, 8
	sla  r1, >8
	soc  r1, r14
	movb r13, r3
	srl  r3, 8
	movb r15, r0
	jne  L210
	mov  r3, r1
	ai   r1, >C002
	mov  r14, *r1
	inct r1
	movb @>C(r2), *r1
	inc  r1
	movb @>D(r2), *r1
	ai   r2, >10
	ai   r3, >C006
	clr  r1
L211
	movb *r2+, *r3+
	inc  r1
	ci   r1, >4
	jne  L211
	b    @L228
L210
	mov  r3, r1
	ai   r1, >C000
	mov  *r1, r13
	ai   r3, >C002
	mov  *r3, r12
	movb *r10, r2
	jne  L212
	jmp  L213
L214
	mov  r9, r1
	mov  r2, @>2(r10)
	mov  r3, @>4(r10)
	bl   *r3
	mov  @>2(r10), r2
	mov  @>4(r10), r3
	movb r1, r0
	jne  JMP_9
	b    @L228
JMP_9
	inc  r14
	jmp  L231
L212
	movb r15, r2
	srl  r2, 8
	a    r12, r2
	li   r3, grow
L231
	c    r14, r2
	jl  L214
L213
	c    r12, r14
	jl  L215
	clr  r14
	jmp  L216
L215
	s    r12, r14
L216
	movb r15, r1
	srl  r1, 8
	c    r1, r14
	jle  L217
	mov  r14, r15
	swpb r15
L217
	clr  r14
	b    @L218
L227
	mov  r9, r1
	li   r3, sector
	bl   *r3
	mov  r12, r2
	li   r4, file_sector
	bl   *r4
	li   r2, sector
	bl   *r2
	mov  r1, r2
	mov  r13, r3
	sla  r3, >8
	mov  r13, r1
	andi r1, >3F00
	movb *r10, r4
	jeq  L219
	mov  r3, @>7886
	mov  r1, @>7886
	mov  r2, r4
	li   r1, >100
	jmp  L220
L221
	mov  @>7880, r3
	movb r3, *r4+
L220
	dec  r1
	ci   r1, >FFFF
	jne  L221
	mov  @D, r1
	movb @>2(r1), r0
	jeq  L222
	movb @LC66, r1
	socb r1, @io
	jmp  L223
L222
	ci   r2, >9EFF
	jh  L223
	ai   r2, >6F00
	srl  r2, >9
	movb @LC67, @c_dirty(r2)
	jmp  L223
L219
	mov  r3, @>7886
	ori  r1, >4000
	mov  r1, @>7886
	li   r1, >100
	jmp  L224
L225
	movb *r2+, r3
	andi r3, >FF00
	mov  r3, @>7884
L224
	dec  r1
	ci   r1, >FFFF
	jne  L225
L223
	ai   r13, >100
	movb @LC67, r4
	ab   r4, r14
	inc  r12
L218
	cb   r14, r15
	jhe  L226
	movb @io, r0
	jne  JMP_10
	b    @L227
JMP_10
L226
	srl  r15, 8
	mov  r15, @>C04C
L228
	ai   r10, >6
	mov  *r10+, r11
	mov  *r10+, r9
	mov  *r10+, r12
	mov  *r10+, r13
	mov  *r10+, r14
	mov  *r10+, r15
	b    *r11
	.size	sub_direct, .-sub_direct
LC69
	byte	7
LC70
	byte	1
	even
flush
	ai   r10, >FFFA
	mov  r10, r0
	mov  r11, *r0+
	mov  r14, *r0+
	mov  r15, *r0
	movb @io, r0
	jne  L233
	clr  r14
	li   r15, write_back
L234
	movb r14, r1
	bl   *r15
	movb @LC70, r1
	ab   r1, r14
	cb   r14, @LC69
	jne  L234
L233
	movb @io, r0
	jeq  L237
	li   r1, c_used
	li   r2, c_dirty
L236
	clr  *r1+
	clr  r3
	movb r3, *r2+
	ci   r1, c_used+14
	jne  L236
L237
	mov  *r10+, r11
	mov  *r10+, r14
	mov  *r10+, r15
	b    *r11
	.size	flush, .-flush
LC74
	byte	1
LC75
	byte	10
LC77
	byte	2
LC78
	byte	3
LC81
	byte	6
LC82
	byte	32
LC83
	byte	7
LC85
	byte	18
LC86
	byte	4
LC87
	byte	5
LC88
	byte	-5
LC89
	byte	80
LC90
	byte	-128
LC91
	byte	52
LC92
	byte	51
LC93
	byte	35
LC94
	byte	9
LC95
	byte	-48
LC96
	byte	8
LC97
	byte	255
LC98
	byte	46
LC99
	byte	11
LC100
	byte	38
LC101
	byte	-2
LC102
	byte	-49
	even
	def	dsk_call
dsk_call
	ai   r10, >FFF4
	mov  r10, r0
	mov  r11, *r0+
	mov  r9, *r0+
	mov  r12, *r0+
	mov  r13, *r0+
	mov  r14, *r0+
	mov  r15, *r0
	ai   r10, >FFDA
	mov  @>C13C, r1
	ai   r1, >BFF0
	li   r3, >6
	mov  r1, r2
	clr  r1
	div  r3, r1
	mov  r1, r15
	swpb r15
	li   r1, >18
	mov  r1, @>7808
	clr  r2
	movb r2, @err
	movb r2, @io
	mov  @>7804, r2
	andi r2, >20
	jeq  L241
	li   r14, dsk_eject
	movb @LC74, r1
	bl   *r14
	movb @LC77, r1
	bl   *r14
	movb @LC78, r1
	bl   *r14
L241
	cb   r15, @LC99
	jle  JMP_11
	b    @L242
JMP_11
	movb r15, r2
	srl  r2, 8
	a    r2, r2
	mov  @L249(r2), r0
	b    *r0
	even
L249
		data		L243
		data		L244
		data		L244
		data		L244
		data		L244
		data		L245
		data		L246
		data		L247
		data		L247
		data		L247
		data		L247
		data		L248
L243
	li   r1, files
L250
	clr  r3
	movb r3, *r1
	ai   r1, >12
	ci   r1, files+288
	jne  L250
	movb r3, @n_files
	mov  @>C070, r1
	ai   r1, >FDEA
	mov  r1, @>C070
	movb @LC78, r1
	bl   @set_files
	mov  @>C13E, r1
	andi r1, >DFFF
	b    @L251
L244
	mov  @>C056, r8
	movb @>C055, r1
	mov  r8, r4
	ai   r4, >FFF6
	movb r1, r2
	srl  r2, 8
	s    r2, r4
	mov  r4, @pab
	mov  r4, r2
	sla  r2, >8
	mov  r2, @>7886
	mov  r4, r2
	andi r2, >3F00
	mov  r2, @>7886
	mov  @>7880, r2
	srl  r2, >8
	mov  r2, r9
	swpb r9
	mov  r4, r6
	inc  r6
	mov  r6, r7
	sla  r7, >8
	mov  r7, @>7886
	andi r6, >3F00
	mov  r6, @>7886
	mov  @>7880, r5
	mov  r7, @>7886
	ori  r6, >4000
	mov  r6, @>7886
	andi r5, >1F00
	andi r5, >FF00
	mov  r5, @>7884
	ai   r4, >9
	mov  r4, r5
	sla  r5, >8
	mov  r5, @>7886
	andi r4, >3F00
	mov  r4, @>7886
	mov  @>7880, r4
	srl  r4, >8
	mov  r4, r13
	swpb r13
	sb   r1, r13
	cb   r9, @LC96
	jne  L252
	cb   r13, @LC74
	jeq  L252
	movb @LC81, r4
	b    @L541
L252
	seto r12
	ab   r15, r12
	jeq  JMP_12
	b    @L254
JMP_12
	cb   r13, @LC74
	jh  JMP_13
	b    @L255
JMP_13
	mov  r8, r1
	sla  r1, >8
	mov  r1, @>7886
	mov  r8, r1
	andi r1, >3F00
	mov  r1, @>7886
	mov  @>7880, r1
	cb   r1, @LC98
	jeq  JMP_14
	b    @L255
JMP_14
	movb r13, r1
	srl  r1, 8
	ci   r1, >B
	jlt  L256
	jeq  L256
	movb @LC75, r3
	jmp  L257
L256
	seto r3
	ab   r13, r3
L257
	mov  r8, r4
	inc  r4
	mov  r4, r1
	sla  r1, >8
	mov  r1, @>7886
	mov  r4, r1
	andi r1, >3F00
	mov  r1, @>7886
	li   r2, name
	clr  r15
	jmp  L258
L262
	mov  @>7880, r1
	cb   r1, @LC82
	jeq  L259
	cb   r1, @LC98
	jne  L260
L259
	movb r15, r3
	jmp  L261
L260
	movb r1, r0
	jeq  L259
	movb r1, r0
	jlt  L259
	movb r1, *r2+
	movb @LC74, r5
	ab   r5, r15
L258
	cb   r15, r3
	jl  L262
	jmp  L259
L263
	movb r3, r1
	srl  r1, 8
	movb @LC82, @name(r1)
	movb @LC74, r7
	ab   r7, r3
L261
	cb   r3, @LC94
	jle  L263
	movb r15, r0
	jne  L264
L255
	movb @LC83, r1
	b    @L544
L264
	li   r14, dsk
	movb @LC74, r12
	li   r5, sector
	movb r9, r1
	movb r15, r9
	mov  r4, r15
	movb r1, r4
L269
	seto r1
	ab   r12, r1
	cb   r1, @LC77
	jh  L265
	mov  r14, @D
	mov  *r14, r0
	jeq  JMP_15
	b    @L266
JMP_15
	jmp  L265
L267
	mov  r1, r2
	a    r3, r2
	cb   @name(r3), *r2
	jne  L265
	inc  r3
	ci   r3, >A
	jne  L267
	jmp  L536
L265
	movb @LC74, r2
	ab   r2, r12
	ai   r14, >94
	cb   r12, @LC86
	jne  L269
L536
	movb r4, r1
	mov  r15, r4
	movb r9, r15
	movb r1, r9
	clr  r3
	movb r3, @io
	cb   r12, @LC78
	jle  JMP_16
	b    @L548
JMP_16
	movb r15, r8
	srl  r8, 8
	a    r4, r8
	movb r15, r4
	inv  r4
	ab   r4, r13
	jmp  L271
L254
	movb @LC101, r5
	ab   r15, r5
	cb   r5, @LC77
	jh  L272
	movb r12, r5
	srl  r5, 8
	clr  r6
	dec  r5
	li   r4, >94
	mov  r5, r1
	mov  r6, r2
	mpy  r4, r1
	mov  r1, @>2(r10)
	mov  r2, @>4(r10)
	mov  r2, r5
	ai   r5, dsk
	mov  r5, @D
	mov  *r5, r0
	jne  L271
L272
	clr  r12
L271
	movb r13, r0
	jne  JMP_17
	b    @L450
JMP_17
	mov  r8, r4
	sla  r4, >8
	mov  r4, @>7886
	mov  r8, r4
	andi r4, >3F00
	mov  r4, @>7886
	mov  @>7880, r4
	cb   r4, @LC98
	jeq  JMP_18
	b    @L450
JMP_18
	cb   r13, @LC74
	jeq  JMP_19
	b    @L275
JMP_19
	mov  @pab, r1
	inc  r1
	mov  r1, r2
	sla  r2, >8
	mov  r2, @>7886
	andi r1, >3F00
	mov  r1, @>7886
	mov  @>7880, r15
	li   r2, name
	jmp  L276
L277
	clr  r3
	movb r3, *r2+
L276
	ci   r2, name+10
	jne  L277
	bl   @find_open
	mov  r1, r14
	cb   r9, @LC74
	jne  JMP_20
	b    @L280
JMP_20
	cb   r9, @LC74
	jl  L279
	cb   r9, @LC77
	jeq  JMP_21
	b    @L521
JMP_21
	b    @L555
L279
	mov  @pab, r2
	ai   r2, >4
	mov  r2, r3
	sla  r3, >8
	mov  r3, @>7886
	andi r2, >3F00
	mov  r2, @>7886
	mov  @>7880, r4
	mov  r15, r1
	srl  r1, >8
	andi r1, >1E
	ci   r1, >C
	jne  L282
	mov  r4, r1
	movb r4, r0
	jeq  L283
	cb   r1, @LC100
	jeq  L283
L282
	movb @LC77, r4
	b    @L541
L283
	mov  r3, @>7886
	ori  r2, >4000
	mov  r2, @>7886
	li   r5, >2600
	mov  r5, @>7884
	mov  r14, r0
	jeq  JMP_22
	b    @L549
JMP_22
	movb @n_files, r4
	li   r2, files
	clr  r1
	jmp  L285
L288
	movb *r2, r3
	ai   r2, >12
	movb r3, r0
	jne  L286
	clr  r7
	srl  r1, 8
	mov  r1, @>6(r10)
	li   r1, >12
	mov  @>6(r10), r2
	mov  r7, r3
	mpy  r1, r2
	mov  r2, @>6(r10)
	mov  r3, @>8(r10)
	mov  r3, r14
	ai   r14, files
	jne  L287
	b    @L253
L286
	movb @LC74, r3
	ab   r3, r1
L285
	cb   r1, r4
	jl  L288
	b    @L547
L287
	li   r1, dsk
	mov  @D, r5
	s    r1, r5
	mov  r5, r1
	clr  r6
	sra  r1, >2
	mov  r1, @>A(r10)
	li   r1, >1BAD
	mov  @>A(r10), r2
	mov  r6, r3
	mpy  r1, r2
	mov  r2, @>A(r10)
	mov  r3, @>C(r10)
	mov  r3, r1
	swpb r1
	movb @LC74, r3
	ab   r1, r3
	movb r3, *r14
	mov  r14, r1
	ai   r1, >3
	mov  r14, r2
	ai   r2, >D
	jmp  L289
L290
	clr  r4
	movb r4, *r1+
L289
	c    r1, r2
	jne  L290
	b    @L291
L280
	mov  r1, r0
	jne  JMP_23
	b    @L549
JMP_23
	clr  r5
	movb r5, *r1
	b    @L291
L555
	mov  r1, r0
	jne  L293
	movb @LC83, r7
	b    @L546
L293
	mov  @D, r1
	mov  *r1, r0
	jne  L294
	movb @LC81, @err
	b    @L291
L294
	mov  @pab, r2
	ai   r2, >6
	mov  r2, r3
	sla  r3, >8
	mov  r3, @>7886
	andi r2, >3F00
	mov  r2, @>7886
	mov  @>7880, r1
	mov  @>7880, r12
	srl  r12, >8
	andi r1, >FF00
	soc  r1, r12
	ci   r12, >7F
	jle  L295
	movb @LC87, @err
	b    @L291
L295
	mov  r12, r1
	inc  r1
	mov  r3, @>7886
	ori  r2, >4000
	mov  r2, @>7886
	mov  r1, @>7884
	sla  r1, >8
	mov  r1, @>7884
	li   r13, sector
	mov  r12, r0
	jne  L296
	mov  r12, r1
	bl   *r13
	ai   r1, >A
	movb *r1, r9
	movb @>1(r1), r15
	mov  r12, r1
	bl   *r13
	mov  r1, r3
	ai   r3, >38
	ai   r1, >100
L299
	movb *r3+, r13
	inv  r13
	jmp  L297
L298
	srl  r13, 8
	mov  r13, r2
	andi r2, >1
	a    r2, r12
	srl  r13, >1
	swpb r13
L297
	movb r13, r0
	jne  L298
	c    r3, r1
	jne  L299
	srl  r15, 8
	movb r9, r1
	andi r1, >FF00
	soc  r1, r15
	dect r15
	clr  r1
	bl   @sector
	movb r13, r2
	movb r13, r3
	b    @L300
L296
	li   r1, >1
	bl   *r13
	dec  r12
	a    r12, r12
	a    r1, r12
	movb @>1(r12), r1
	srl  r1, 8
	movb *r12, r2
	srl  r2, 8
	sla  r2, >8
	soc  r2, r1
	jne  L301
	mov  r1, r12
	mov  r1, r15
	clr  r2
	movb r2, r3
	movb r2, r4
	b    @L302
L301
	bl   *r13
	mov  r1, r2
	ai   r2, >E
	movb @>1(r2), r15
	srl  r15, 8
	movb *r2, r2
	srl  r2, 8
	sla  r2, >8
	soc  r2, r15
	inc  r15
	movb @>11(r1), r12
	srl  r12, 8
	movb @>C(r1), r4
	movb r4, r2
	andi r2, >800
	srl  r4, 8
	mov  r4, r3
	andi r3, >1
	jeq  L303
	movb @LC87, r3
	jmp  L304
L303
	mov  r4, r3
	andi r3, >2
	jne  L305
	movb @LC74, r3
	jmp  L304
L305
	movb @LC78, r3
L304
	andi r4, >81
	ci   r4, >80
	jne  L300
	movb @LC74, r4
	ab   r4, r3
L300
	mov  r1, r0
	jne  L306
	clr  r4
	jmp  L302
L306
	mov  r1, r5
	clr  r4
	jmp  L307
L308
	movb @LC74, r6
	ab   r6, r4
	inc  r5
	cb   r4, @LC75
	jeq  L302
L307
	cb   *r5, @LC82
	jne  L308
L302
	mov  @pab, r5
	inct r5
	mov  r5, r6
	sla  r6, >8
	mov  r6, @>7886
	andi r5, >3F00
	mov  r5, @>7886
	mov  @>7880, r6
	mov  @>7880, r5
	srl  r5, >8
	andi r6, >FF00
	soc  r6, r5
	mov  r5, r6
	sla  r6, >8
	mov  r6, @>7886
	andi r5, >3F00
	ori  r5, >4000
	mov  r5, @>7886
	movb r4, r5
	andi r5, >FF00
	mov  r5, @>7884
	clr  r6
	jmp  L309
L310
	movb *r1+, r5
	andi r5, >FF00
	mov  r5, @>7884
	movb @LC74, r7
	ab   r7, r6
L309
	cb   r6, r4
	jl  L310
	li   r13, number
	movb r3, r1
	srl  r1, 8
	bl   *r13
	clr  r2
	mov  r15, r1
	bl   *r13
	clr  r2
	mov  r12, r1
	bl   *r13
	mov  @pab, r1
	ai   r1, >5
	mov  r1, r2
	sla  r2, >8
	mov  r2, @>7886
	andi r1, >3F00
	ori  r1, >4000
	mov  r1, @>7886
	li   r1, >2600
	mov  r1, @>7884
	b    @L291
L521
	movb @LC78, r2
	b    @L543
L557
	movb @io, r0
	jne  JMP_24
	b    @L253
JMP_24
L509
	clr  r3
	movb r3, *r14
	b    @L253
L275
	mov  @pab, r4
	mov  r4, r5
	inc  r5
	mov  r5, r6
	sla  r6, >8
	mov  r6, @>7886
	andi r5, >3F00
	mov  r5, @>7886
	mov  @>7880, r6
	movb r9, r0
	jne  L311
	srl  r6, >8
	mov  r6, r5
	andi r5, >10
	jeq  L312
	ai   r4, >4
	mov  r4, r5
	sla  r5, >8
	mov  r5, @>7886
	andi r4, >3F00
	mov  r4, @>7886
	mov  @>7880, r3
	cb   r3, @LC97
	jne  L311
	jmp  L522
L312
	mov  r6, r4
	andi r4, >6
	ci   r4, >6
	jne  L311
L522
	movb @LC77, @err
L311
	movb @err, r0
	jeq  JMP_25
	b    @L253
JMP_25
	cb   r13, @LC99
	jle  JMP_26
	b    @L367
JMP_26
	seto r5
	ab   r13, r5
	mov  r8, r3
	inc  r3
	mov  r3, r4
	sla  r4, >8
	mov  r4, @>7886
	andi r3, >3F00
	mov  r3, @>7886
	li   r6, name
	mov  r6, @>6(r10)
	mov  r6, r2
	clr  r3
	jmp  L317
L321
	mov  @>7880, r1
	cb   r1, @LC82
	jeq  L318
	cb   r1, @LC98
	jne  L319
L318
	movb r3, r5
	jmp  L320
L319
	movb r1, r0
	jeq  L318
	movb r1, r0
	jlt  L318
	movb r1, *r2+
	movb @LC74, r7
	ab   r7, r3
L317
	cb   r3, r5
	jl  L321
	jmp  L318
L322
	movb r5, r1
	srl  r1, 8
	movb @LC82, @name(r1)
	movb @LC74, r4
	ab   r4, r5
L320
	cb   r5, @LC94
	jle  L322
	srl  r3, 8
	movb r13, r2
	srl  r2, 8
	dec  r2
	c    r3, r2
	jeq  JMP_27
	b    @L367
JMP_27
	movb r12, r0
	jne  JMP_28
	b    @L324
JMP_28
	bl   @find_open
	mov  r1, r14
	jne  L325
	movb r9, r0
	jne  L326
L328
	movb @n_files, r4
	li   r2, files
	clr  r1
	jmp  L327
L326
	movb @LC88, r1
	ab   r9, r1
	cb   r1, @LC86
	jle  L328
	jmp  L329
L331
	movb *r2, r3
	ai   r2, >12
	movb r3, r0
	jne  L330
	clr  r6
	srl  r1, 8
	mov  r1, @>E(r10)
	li   r1, >12
	mov  @>E(r10), r2
	mov  r6, r3
	mpy  r1, r2
	mov  r2, @>E(r10)
	mov  r3, @>10(r10)
	mov  r3, r1
	ai   r1, files
	jne  L329
	b    @L253
L330
	movb @LC74, r3
	ab   r3, r1
L327
	cb   r1, r4
	jl  L331
L547
	movb @LC86, r4
	b    @L541
L325
	movb r9, r0
	jne  JMP_29
	b    @L367
JMP_29
L329
	cb   r9, @LC94
	jle  JMP_30
	b    @L332
JMP_30
	movb r9, r1
	srl  r1, 8
	a    r1, r1
	mov  @L339(r1), r0
	b    *r0
	even
L339
		data		L333
		data		L334
		data		L334
		data		L334
		data		L334
		data		L335
		data		L336
		data		L337
		data		L332
		data		L338
L333
	mov  @pab, r1
	mov  r1, r2
	inc  r2
	mov  r2, r3
	sla  r3, >8
	mov  r3, @>7886
	andi r2, >3F00
	mov  r2, @>7886
	mov  @>7880, r9
	ai   r1, >4
	mov  r1, r2
	sla  r2, >8
	mov  r2, @>7886
	andi r1, >3F00
	mov  r1, @>7886
	mov  @>7880, r12
	movb r9, r15
	andi r15, >600
	movb @n_files, r4
	li   r2, files
	clr  r1
	jmp  L340
L343
	movb *r2, r3
	ai   r2, >12
	movb r3, r0
	jne  L341
	clr  r6
	srl  r1, 8
	mov  r1, @>12(r10)
	li   r1, >12
	mov  @>12(r10), r2
	mov  r6, r3
	mpy  r1, r2
	mov  r2, @>12(r10)
	mov  r3, @>14(r10)
	mov  r3, r14
	ai   r14, files
	jmp  L342
L341
	movb @LC74, r3
	ab   r3, r1
L340
	cb   r1, r4
	jl  L343
	movb @LC86, @err
	clr  r14
L342
	movb r9, r2
	srl  r2, 8
	mov  r2, r1
	andi r1, >8
	jeq  L345
	li   r1, >2
L345
	andi r2, >10
	jeq  L347
	li   r2, >80
L347
	soc  r2, r1
	swpb r1
	movb r1, @>2(r10)
	bl   @lookup
	mov  r1, r13
	seto @>10(r14)
	clr  r5
	movb r5, @>2(r14)
	cb   r15, @LC77
	jeq  L348
	mov  r1, r0
	jeq  JMP_31
	b    @L349
JMP_31
	cb   r15, @LC86
	jne  JMP_32
	b    @L350
JMP_32
L348
	movb r12, r0
	jne  L351
	movb @LC89, r12
L351
	mov  @pab, r1
	ai   r1, >6
	mov  r1, r2
	sla  r2, >8
	mov  r2, @>7886
	andi r1, >3F00
	mov  r1, @>7886
	mov  @>7880, r1
	mov  @>7880, r15
	srl  r15, >8
	andi r1, >FF00
	soc  r1, r15
	jgt  L352
	jeq  L352
	movb @LC77, r6
	b    @L542
L352
	movb r12, r2
	movb @>2(r10), r1
	bl   @make
	mov  r1, r13
	jne  JMP_33
	b    @L253
JMP_33
	mov  @pab, r2
	mov  r2, r3
	ai   r3, >4
	mov  r3, r4
	sla  r4, >8
	mov  r4, @>7886
	andi r3, >3F00
	ori  r3, >4000
	mov  r3, @>7886
	andi r12, >FF00
	mov  r12, @>7884
	ai   r2, >6
	mov  r2, r3
	sla  r3, >8
	mov  r3, @>7886
	andi r2, >3F00
	ori  r2, >4000
	mov  r2, @>7886
	clr  @>7884
	clr  @>7884
	mov  r15, r0
	jne  JMP_34
	b    @L353
JMP_34
	bl   @sector
	movb @>D(r1), r4
	srl  r4, 8
	mov  r4, r0
	jne  L354
	movb @>2(r10), r7
	jlt  L355
	li   r4, >100
	jmp  L354
L355
	li   r4, >1
L354
	dec  r15
	a    r4, r15
	mov  r15, r3
	clr  r2
	div  r4, r2
	mov  r2, r15
	li   r12, grow
	jmp  L356
L357
	mov  r13, r1
	bl   *r12
	movb r1, r0
	jne  JMP_35
	b    @L253
JMP_35
	dec  r15
L356
	mov  r15, r0
	jne  L357
	b    @L353
L350
	movb @LC77, r1
L544
	movb r1, @err
	b    @L253
L349
	bl   @sector
	mov  r1, r3
	movb @>C(r1), r1
	srl  r1, 8
	mov  r1, r2
	andi r2, >8
	jeq  L358
	cb   r15, @LC86
	jeq  L358
	movb @LC74, r2
	b    @L543
L358
	andi r1, >83
	movb @>2(r10), r2
	srl  r2, 8
	c    r1, r2
	jne  L359
	movb r12, r0
	jeq  L360
	cb   r12, @>11(r3)
	jeq  L360
L359
	movb @LC77, @err
	b    @L253
L360
	mov  @pab, r1
	ai   r1, >4
	mov  r1, r2
	sla  r2, >8
	mov  r2, @>7886
	andi r1, >3F00
	ori  r1, >4000
	mov  r1, @>7886
	movb @>11(r3), r1
	sra  r1, 8 ; subreg correction
	sla  r1, >8
	mov  r1, @>7884
	cb   r15, @LC81
	jne  L353
	movb @>13(r3), r1
	sra  r1, 8 ; subreg correction
	sla  r1, >8
	movb @>12(r3), r2
	srl  r2, 8
	soc  r2, r1
	jeq  L353
	dec  r1
	mov  r1, @>10(r14)
	movb @>10(r3), @>2(r14)
L353
	mov  r13, @>E(r14)
	movb r9, @>1(r14)
	mov  r14, r1
	mov  @>6(r10), r2
L361
	movb *r2+, @>3(r1)
	inc  r1
	ci   r2, name+10
	jne  L361
	li   r1, dsk
	mov  @D, r4
	s    r1, r4
	mov  r4, r1
	clr  r5
	sra  r1, >2
	mov  r1, @>16(r10)
	li   r1, >1BAD
	mov  @>16(r10), r6
	mov  r5, r7
	mpy  r1, r6
	mov  r6, @>16(r10)
	mov  r7, @>18(r10)
	mov  r7, r1
	swpb r1
	movb @LC74, r7
	ab   r1, r7
	movb r7, *r14
	b    @L253
L335
	bl   @lookup
	mov  r1, @>2(r10)
	mov  @pab, r2
	inct r2
	mov  r2, r3
	sla  r3, >8
	mov  r3, @>7886
	andi r2, >3F00
	mov  r2, @>7886
	mov  @>7880, r12
	mov  @>7880, r15
	mov  r1, r0
	jne  L362
L548
	movb @LC83, r4
	b    @L541
L362
	bl   @sector
	mov  r1, r2
	ai   r2, >E
	movb @>1(r2), r3
	srl  r3, 8
	movb *r2, r2
	srl  r2, 8
	sla  r2, >8
	soc  r2, r3
	movb @>10(r1), r4
	jne  L363
	clr  r2
	jmp  L364
L363
	movb r4, r2
	srl  r2, 8
	neg  r2
	ai   r2, >100
L364
	mov  r3, r14
	sla  r14, >8
	s    r2, r14
	mov  @pab, r2
	ai   r2, >6
	mov  r2, r5
	sla  r5, >8
	mov  r5, @>7886
	andi r2, >3F00
	mov  r2, @>7886
	mov  @>7880, r5
	mov  @>7880, r2
	srl  r2, >8
	andi r5, >FF00
	soc  r5, r2
	movb r4, r0
	jne  L365
	mov  r2, r4
	swpb r4
	movb r4, r0
	jeq  L365
	ori  r2, >FF
	mov  r14, r4
	dec  r4
	jmp  L366
L365
	mov  r14, r4
L366
	movb @>C(r1), r1
	swpb r1 ; andhi extend op1
	andi r1, >1
	jeq  L367
	mov  r3, r0
	jeq  L367
	ci   r3, >40
	jh  L367
	c    r4, r2
	jh  L367
	srl  r15, >8
	mov  r12, r1
	andi r1, >FF00
	soc  r1, r15
	clr  r12
	li   r9, sector
	jmp  L368
L367
	movb @LC83, r5
	b    @L545
L372
	mov  r14, r13
	ci   r14, >100
	jle  L369
	li   r13, >100
L369
	mov  @>2(r10), r1
	bl   *r9
	mov  r12, r2
	li   r6, file_sector
	bl   *r6
	bl   *r9
	mov  r15, r2
	sla  r2, >8
	mov  r2, @>7886
	mov  r15, r3
	andi r3, >3F00
	ori  r3, >4000
	mov  r3, @>7886
	mov  r13, r3
	jmp  L370
L371
	movb *r1+, r4
	andi r4, >FF00
	mov  r4, @>7884
	dec  r3
L370
	mov  r3, r0
	jne  L371
	ai   r15, >100
	s    r13, r14
	inc  r12
L368
	mov  r14, r0
	jne  JMP_36
	b    @L253
JMP_36
	movb @io, r0
	jeq  L372
	b    @L253
L336
	mov  @pab, r1
	mov  r1, r2
	ai   r2, >6
	mov  r2, r3
	sla  r3, >8
	mov  r3, @>7886
	andi r2, >3F00
	mov  r2, @>7886
	mov  @>7880, r9
	mov  @>7880, r14
	inct r1
	mov  r1, r2
	sla  r2, >8
	mov  r2, @>7886
	andi r1, >3F00
	mov  r1, @>7886
	mov  @>7880, r13
	mov  @>7880, r15
	clr  r2
	movb r2, r1
	bl   @make
	mov  r1, r12
	jne  JMP_37
	b    @L253
JMP_37
	srl  r14, >8
	mov  r9, r1
	andi r1, >FF00
	soc  r1, r14
	srl  r15, >8
	mov  r13, r1
	andi r1, >FF00
	soc  r1, r15
	clr  r13
	jmp  L373
L380
	mov  r12, r1
	li   r7, grow
	bl   *r7
	movb r1, r0
	jne  JMP_38
	b    @L253
JMP_38
	mov  r14, r9
	ci   r14, >100
	jle  L374
	li   r9, >100
L374
	mov  r12, r1
	li   r2, sector
	bl   *r2
	mov  r13, r2
	li   r3, file_sector
	bl   *r3
	li   r4, sector
	bl   *r4
	mov  r15, r2
	sla  r2, >8
	mov  r2, @>7886
	mov  r15, r2
	andi r2, >3F00
	mov  r2, @>7886
	mov  r9, r3
	mov  r1, r2
	jmp  L375
L376
	mov  @>7880, r4
	movb r4, *r2+
	dec  r3
L375
	mov  r3, r0
	jne  L376
	mov  @D, r2
	movb @>2(r2), r0
	jeq  L377
	movb @LC86, r5
	socb r5, @io
	jmp  L378
L377
	ci   r1, >9EFF
	jh  L378
	mov  r1, r3
	ai   r3, >6F00
	srl  r3, >9
	movb @LC74, @c_dirty(r3)
L378
	ai   r15, >100
	s    r9, r14
	inc  r13
L373
	mov  r14, r0
	jeq  L379
	movb @io, r0
	jne  JMP_39
	b    @L380
JMP_39
L379
	mov  r12, r1
	bl   @sector
	movb @LC74, @>C(r1)
	mov  @pab, r2
	ai   r2, >6
	mov  r2, r3
	sla  r3, >8
	mov  r3, @>7886
	andi r2, >3F00
	mov  r2, @>7886
	mov  @>7880, r3
	mov  @>7880, r2
	srl  r2, >8
	andi r3, >FF00
	soc  r3, r2
	swpb r2
	movb r2, @>10(r1)
	mov  @D, r2
	movb @>2(r2), r0
	jeq  L381
	movb @LC86, r1
	socb r1, @io
	b    @L253
L381
	ci   r1, >9EFF
	jle  JMP_40
	b    @L253
JMP_40
	ai   r1, >6F00
	srl  r1, >9
	movb @LC74, @c_dirty(r1)
	b    @L253
L337
	bl   @find_open
	mov  r1, r15
	bl   @lookup
	mov  r1, r14
	mov  r15, r0
	jeq  L382
	clr  r3
	movb r3, *r15
L382
	mov  r14, r0
	jne  JMP_41
	b    @L253
JMP_41
	mov  r14, r1
	bl   @sector
	movb @>C(r1), r1
	swpb r1 ; andhi extend op1
	andi r1, >8
	jeq  L383
	movb @LC74, r4
L541
	movb r4, @err
	b    @L253
L383
	mov  r14, r1
	bl   @free_data
	bl   @dir_remove
	mov  r14, r1
	bl   @bit_free
	b    @L253
L338
	bl   @find_open
	mov  r1, r12
	bl   @lookup
	mov  r1, r0
	jne  L384
	movb @LC90, r14
	b    @L385
L384
	bl   @sector
	mov  r1, r15
	movb @>C(r1), r4
	movb r4, r1
	srl  r1, 8
	mov  r1, r3
	andi r3, >8
	jeq  L387
	li   r3, >40
L387
	mov  r1, r14
	andi r14, >2
	jeq  L389
	li   r14, >10
L389
	andi r1, >1
	jeq  L391
	li   r1, >8
L391
	movb r4, r2
	sra  r2, 8
	srl  r2, >F
	sla  r2, >2
	movb r4, r0
	jne  L394
	movb @LC86, r14
	jmp  L395
L394
	soc  r3, r14
	soc  r1, r14
	soc  r2, r14
	swpb r14
L395
	mov  r12, r0
	jne  JMP_42
	b    @L385
JMP_42
	movb @>13(r15), r3
	sra  r3, 8 ; subreg correction
	sla  r3, >8
	movb @>12(r15), r1
	srl  r1, 8
	soc  r1, r3
	movb r4, r0
	jgt  L396
	jeq  L396
	mov  @>10(r12), r2
	ci   r2, >FFFF
	jne  L397
	clr  r1
	mov  r3, r0
	jne  L398
	movb @LC74, r1
L398
	socb r1, r14
	b    @L385
L397
	mov  r2, r1
	inc  r1
	c    r1, r3
	jhe  JMP_43
	b    @L385
JMP_43
	mov  r15, r1
	bl   @file_sector
	bl   @sector
	clr  r3
	movb @>2(r12), r2
	srl  r2, 8
	a    r1, r2
	cb   *r2, @LC97
	jne  L399
	movb @LC74, r3
L399
	socb r14, r3
	movb r3, r14
	b    @L385
L396
	mov  @pab, r1
	ai   r1, >6
	mov  r1, r2
	sla  r2, >8
	mov  r2, @>7886
	andi r1, >3F00
	mov  r1, @>7886
	mov  @>7880, r1
	mov  @>7880, r2
	srl  r2, >8
	andi r1, >FF00
	soc  r1, r2
	c    r2, r3
	jl  L385
	mov  r10, r3
	mov  r15, r1
	bl   @rec_sector
	mov  r1, r13
	inc  r13
	ai   r15, >E
	movb @>1(r15), r12
	srl  r12, 8
	movb *r15, r2
	srl  r2, 8
	sla  r2, >8
	soc  r2, r12
	c    r13, r12
	jle  L400
	clr  r1
	bl   @sector
	mov  r1, r3
	ai   r3, >38
	ai   r1, >100
	clr  r2
L403
	movb *r3+, r4
	inv  r4
	jmp  L401
L402
	srl  r4, 8
	mov  r4, r5
	andi r5, >1
	a    r5, r2
	srl  r4, >1
	swpb r4
L401
	movb r4, r0
	jne  L402
	c    r3, r1
	jne  L403
	s    r12, r13
	c    r2, r13
	jhe  L400
	movb @LC77, r1
	jmp  L404
L400
	movb @LC74, r1
L404
	socb r14, r1
	movb r1, r14
L385
	mov  @pab, r1
	ai   r1, >8
	mov  r1, r2
	sla  r2, >8
	mov  r2, @>7886
	andi r1, >3F00
	ori  r1, >4000
	mov  r1, @>7886
	andi r14, >FF00
	mov  r14, @>7884
	b    @L253
L332
	movb @LC78, r5
L545
	movb r5, @err
	b    @L253
L334
	mov  r14, r0
	jne  L405
L549
	movb @LC83, r6
	b    @L542
L405
	li   r13, sector
	mov  @>E(r14), r1
	bl   *r13
	movb @>C(r1), r1
	inv  r1
	srl  r1, 8
	srl  r1, >7
	swpb r1
	cb   r9, @LC77
	jeq  L409
	cb   r9, @LC78
	jne  JMP_44
	b    @L410
JMP_44
	cb   r9, @LC74
	jeq  JMP_45
	b    @L523
JMP_45
	clr  r7
	movb r7, *r14
	b    @L411
L409
	movb @>1(r14), r2
	swpb r2 ; andhi extend op1
	andi r2, >2
	jeq  L412
	movb @LC78, @err
	b    @L411
L412
	movb r1, r0
	jne  JMP_46
	b    @L413
JMP_46
	mov  @>E(r14), r1
	bl   *r13
	mov  r1, r15
	movb @>11(r1), r12
	mov  @pab, r4
	ai   r4, >6
	mov  r4, r5
	sla  r5, >8
	mov  r5, @>7886
	andi r4, >3F00
	mov  r4, @>7886
	mov  @>7880, r3
	mov  @>7880, r2
	srl  r2, >8
	andi r3, >FF00
	soc  r3, r2
	jgt  JMP_47
	jeq  JMP_47
	b    @L537
JMP_47
	movb @>13(r1), r3
	sra  r3, 8 ; subreg correction
	sla  r3, >8
	movb @>12(r1), r6
	srl  r6, 8
	soc  r6, r3
	c    r2, r3
	jl  L415
	movb @LC87, @err
	b    @L411
L415
	mov  r2, r3
	inc  r3
	mov  r5, @>7886
	ori  r4, >4000
	mov  r4, @>7886
	mov  r3, @>7884
	sla  r3, >8
	mov  r3, @>7884
	mov  r10, r3
	bl   @rec_sector
	mov  r1, r2
	mov  r15, r1
	bl   @file_sector
	mov  r1, r0
	jne  L416
	movb @LC83, r3
	b    @L538
L416
	movb r12, r15
	srl  r15, 8
	bl   *r13
	movb *r10, r3
	srl  r3, 8
	a    r1, r3
	mov  @pab, r1
	mov  r1, r2
	inct r2
	mov  r2, r4
	sla  r4, >8
	mov  r4, @>7886
	andi r2, >3F00
	mov  r2, @>7886
	mov  @>7880, r4
	mov  @>7880, r2
	srl  r2, >8
	andi r4, >FF00
	soc  r4, r2
	mov  r2, r4
	sla  r4, >8
	mov  r4, @>7886
	andi r2, >3F00
	ori  r2, >4000
	mov  r2, @>7886
	mov  r15, r2
	jmp  L417
L418
	movb *r3+, r4
	andi r4, >FF00
	mov  r4, @>7884
	dec  r2
L417
	mov  r2, r0
	jne  L418
	ai   r1, >5
	mov  r1, r2
	sla  r2, >8
	mov  r2, @>7886
	andi r1, >3F00
	ori  r1, >4000
	mov  r1, @>7886
	sla  r15, >8
	mov  r15, @>7884
	b    @L411
L413
	li   r15, file_sector
L524
	mov  @>E(r14), r1
	bl   *r13
	movb @>12(r1), r12
	movb @>13(r1), r9
	mov  @>10(r14), r2
	ci   r2, >FFFF
	jeq  L419
	bl   *r15
	mov  r1, r0
	jne  L420
	movb @LC83, r4
	b    @L539
L420
	bl   *r13
	movb @>2(r14), r3
	movb r3, r4
	srl  r4, 8
	mov  r1, r2
	a    r4, r2
	movb *r2, r2
	cb   r2, @LC97
	jne  L421
	movb r3, r0
	jeq  L421
L419
	mov  @>10(r14), r2
	inc  r2
	movb r9, r1
	andi r1, >FF00
	movb r12, r3
	srl  r3, 8
	soc  r3, r1
	c    r2, r1
	jhe  L422
	movb @io, r0
	jeq  L423
L422
	movb @LC87, @err
	b    @L411
L423
	mov  r2, @>10(r14)
	clr  r6
	movb r6, @>2(r14)
	jmp  L524
L421
	movb r2, r5
	srl  r5, 8
	a    r4, r5
	ci   r5, >FF
	jle  L424
	movb r3, r2
	inv  r2
L424
	movb r2, r6
	srl  r6, 8
	inc  r4
	a    r1, r4
	mov  @pab, r1
	inct r1
	mov  r1, r5
	sla  r5, >8
	mov  r5, @>7886
	andi r1, >3F00
	mov  r1, @>7886
	mov  @>7880, r5
	mov  @>7880, r1
	srl  r1, >8
	andi r5, >FF00
	soc  r5, r1
	mov  r1, r5
	sla  r5, >8
	mov  r5, @>7886
	andi r1, >3F00
	ori  r1, >4000
	mov  r1, @>7886
	mov  r6, r1
	jmp  L425
L426
	movb *r4+, r5
	andi r5, >FF00
	mov  r5, @>7884
	dec  r1
L425
	mov  r1, r0
	jne  L426
	movb @LC74, r7
	ab   r7, r3
	ab   r2, r3
	movb r3, @>2(r14)
	mov  @pab, r1
	ai   r1, >5
	mov  r1, r2
	sla  r2, >8
	mov  r2, @>7886
	andi r1, >3F00
	ori  r1, >4000
	mov  r1, @>7886
	sla  r6, >8
	mov  r6, @>7884
	b    @L411
L410
	movb @>1(r14), r2
	swpb r2 ; andhi extend op1
	andi r2, >6
	ci   r2, >4
	jne  L427
L537
	movb r9, @err
	b    @L411
L427
	movb r1, r0
	jne  JMP_48
	b    @L428
JMP_48
	mov  @>E(r14), r1
	bl   *r13
	mov  r1, r15
	movb @>11(r1), @>2(r10)
	mov  @pab, r3
	ai   r3, >6
	mov  r3, r2
	sla  r2, >8
	mov  r2, @>7886
	andi r3, >3F00
	mov  r3, @>7886
	mov  @>7880, r3
	mov  @>7880, r12
	srl  r12, >8
	andi r3, >FF00
	soc  r3, r12
	jgt  L429
	jeq  L429
	movb @LC77, r3
L538
	movb r3, @err
	b    @L411
L429
	mov  r10, r3
	mov  r12, r2
	bl   @rec_sector
	mov  r1, r9
	mov  r15, r1
	jmp  L430
L431
	mov  @>E(r14), r1
	li   r4, grow
	bl   *r4
	movb r1, r0
	jne  JMP_49
	b    @L411
JMP_49
	mov  @>E(r14), r1
	bl   *r13
L430
	mov  r1, r3
	ai   r3, >E
	movb @>1(r3), r2
	srl  r2, 8
	movb *r3, r3
	srl  r3, 8
	sla  r3, >8
	soc  r3, r2
	c    r2, r9
	jle  L431
	mov  r1, r15
	mov  r12, r4
	inc  r4
	mov  @pab, r3
	ai   r3, >6
	mov  r3, r1
	sla  r1, >8
	mov  r1, @>7886
	andi r3, >3F00
	ori  r3, >4000
	mov  r3, @>7886
	mov  r4, @>7884
	mov  r4, r1
	sla  r1, >8
	mov  r1, @>7884
	mov  r15, r5
	ai   r5, >12
	mov  r15, r1
	ai   r1, >13
	movb *r1, r3
	srl  r3, 8
	sla  r3, >8
	movb *r5, r2
	srl  r2, 8
	soc  r2, r3
	c    r12, r3
	jl  L432
	mov  r4, r6
	swpb r6
	movb r6, *r5
	movb r4, *r1
	mov  @D, r1
	movb @>2(r1), r0
	jeq  L433
	movb @LC86, r7
	socb r7, @io
	jmp  L432
L433
	ci   r15, >9EFF
	jh  L432
	mov  r15, r3
	ai   r3, >6F00
	srl  r3, >9
	movb @LC74, @c_dirty(r3)
L432
	mov  r9, r2
	mov  r15, r1
	bl   @file_sector
	bl   @sector
	mov  @pab, r3
	inct r3
	mov  r3, r2
	sla  r2, >8
	mov  r2, @>7886
	andi r3, >3F00
	mov  r3, @>7886
	mov  @>7880, r3
	mov  @>7880, r2
	srl  r2, >8
	andi r3, >FF00
	soc  r3, r2
	movb *r10, r3
	srl  r3, 8
	a    r1, r3
	mov  r2, r4
	sla  r4, >8
	mov  r4, @>7886
	andi r2, >3F00
	mov  r2, @>7886
	movb @>2(r10), r2
	srl  r2, 8
	jmp  L434
L435
	mov  @>7880, r4
	movb r4, *r3+
	dec  r2
L434
	mov  r2, r0
	jne  L435
	mov  @D, r2
	movb @>2(r2), r0
	jeq  L436
	movb @LC86, r2
	socb r2, @io
	b    @L411
L436
	ci   r1, >9EFF
	jle  JMP_50
	b    @L411
JMP_50
	ai   r1, >6F00
	srl  r1, >9
	movb @LC74, @c_dirty(r1)
	b    @L411
L428
	mov  @pab, r1
	ai   r1, >5
	mov  r1, r2
	sla  r2, >8
	mov  r2, @>7886
	andi r1, >3F00
	mov  r1, @>7886
	mov  @>7880, r15
	mov  @>10(r14), r2
	ci   r2, >FFFF
	jeq  L437
	movb @>2(r14), r1
	srl  r1, 8
	inc  r1
	movb r15, r3
	srl  r3, 8
	a    r3, r1
	ci   r1, >FF
	jle  L438
L437
	cb   r15, @LC97
	jne  L439
	movb @LC77, r4
L539
	movb r4, @err
	b    @L411
L439
	inc  r2
	mov  r2, @>10(r14)
	clr  r5
	movb r5, @>2(r14)
	li   r12, sector
	mov  @>E(r14), r1
	bl   *r12
	ai   r1, >E
	movb @>1(r1), r2
	srl  r2, 8
	movb *r1, r1
	srl  r1, 8
	sla  r1, >8
	soc  r1, r2
	c    r2, @>10(r14)
	jh  L438
	mov  @>E(r14), r1
	bl   @grow
	movb r1, r0
	jne  L438
	mov  @>10(r14), r2
	dec  r2
	mov  r2, @>10(r14)
	ci   r2, >FFFF
	jeq  L441
	mov  @>E(r14), r1
	bl   *r12
	movb @>10(r1), r1
L441
	movb r1, @>2(r14)
	b    @L411
L438
	mov  @>E(r14), r1
	bl   @sector
	mov  r1, r12
	mov  @>10(r14), r2
	bl   @file_sector
	mov  r1, r0
	jne  L442
	movb @LC83, r6
	b    @L540
L442
	movb @>2(r14), r2
	srl  r2, 8
	inc  r2
	movb r15, r3
	srl  r3, 8
	a    r3, r2
	swpb r2
	movb r2, @>10(r12)
	mov  @>10(r14), r2
	inc  r2
	swpb r2
	movb r2, @>12(r12)
	mov  @>10(r14), r2
	inc  r2
	movb r2, @>13(r12)
	mov  @D, r2
	movb @>2(r2), r0
	jeq  L443
	movb @LC86, r7
	socb r7, @io
	jmp  L444
L443
	ci   r12, >9EFF
	jh  L444
	ai   r12, >6F00
	srl  r12, >9
	movb @LC74, @c_dirty(r12)
L444
	bl   @sector
	movb @>2(r14), r2
	srl  r2, 8
	a    r1, r2
	movb r15, *r2
	mov  @pab, r2
	inct r2
	mov  r2, r3
	sla  r3, >8
	mov  r3, @>7886
	andi r2, >3F00
	mov  r2, @>7886
	mov  @>7880, r3
	mov  @>7880, r2
	srl  r2, >8
	andi r3, >FF00
	soc  r3, r2
	movb @>2(r14), r3
	srl  r3, 8
	inc  r3
	a    r1, r3
	mov  r2, r4
	sla  r4, >8
	mov  r4, @>7886
	andi r2, >3F00
	mov  r2, @>7886
	movb r15, r2
	srl  r2, 8
	jmp  L445
L446
	mov  @>7880, r4
	movb r4, *r3+
	dec  r2
L445
	mov  r2, r0
	jne  L446
	movb @LC74, r2
	ab   @>2(r14), r2
	ab   r15, r2
	movb r2, @>2(r14)
	srl  r2, 8
	a    r1, r2
	seto r3
	movb r3, *r2
	mov  @D, r2
	movb @>2(r2), r0
	jeq  L447
	movb @LC86, r4
	socb r4, @io
	jmp  L411
L447
	ci   r1, >9EFF
	jh  L411
	ai   r1, >6F00
	srl  r1, >9
	movb @LC74, @c_dirty(r1)
	jmp  L411
L523
	movb @>1(r14), r1
	swpb r1 ; andhi extend op1
	andi r1, >2
	jeq  L448
	movb @LC78, r6
L540
	movb r6, @err
	jmp  L411
L448
	mov  @pab, r1
	inc  r1
	mov  r1, r2
	sla  r2, >8
	mov  r2, @>7886
	andi r1, >3F00
	mov  r1, @>7886
	mov  @>7880, r1
	srl  r1, >8
	andi r1, >1
	jne  L411
	seto @>10(r14)
	clr  r7
	movb r7, @>2(r14)
	mov  @pab, r2
	ai   r2, >6
	mov  r2, r3
	sla  r3, >8
	mov  r3, @>7886
	andi r2, >3F00
	ori  r2, >4000
	mov  r2, @>7886
	mov  r1, @>7884
	mov  r1, @>7884
L411
	movb @err, r0
	jne  L449
	movb @io, r0
	jeq  L253
L449
	clr  r1
	movb r1, *r14
	jmp  L253
L324
	seto r2
	ab   r9, r2
	cb   r2, @LC78
	jle  L450
	movb @n_files, r4
	li   r2, files
	movb r12, r1
	jmp  L451
L450
	movb @LC83, r2
L543
	movb r2, @err
	jmp  L253
L454
	movb *r2, r3
	ai   r2, >12
	movb r3, r0
	jne  L452
	clr  r3
	srl  r1, 8
	mov  r1, @>1A(r10)
	li   r1, >12
	mov  @>1A(r10), r4
	mov  r3, r5
	mpy  r1, r4
	mov  r4, @>1A(r10)
	mov  r5, @>1C(r10)
	mov  r5, r1
	ai   r1, files
	jne  L453
	jmp  L253
L452
	movb @LC74, r5
	ab   r5, r1
L451
	cb   r1, r4
	jl  L454
	movb @LC86, r6
L542
	movb r6, @err
	jmp  L253
L453
	movb @LC81, r7
L546
	movb r7, @err
L253
	bl   @flush
	movb @io, r1
	jeq  L455
	srl  r1, 8
	andi r1, >4
	jne  L456
	movb @LC81, r1
	jmp  L457
L456
	movb @LC74, r1
L457
	movb r1, @err
L455
	movb @err, r2
	jne  JMP_51
	b    @L458
JMP_51
	mov  @pab, r3
	inc  r3
	mov  r3, r4
	sla  r4, >8
	mov  r4, @>7886
	andi r3, >3F00
	mov  r3, @>7886
	mov  @>7880, r1
	mov  r4, @>7886
	ori  r3, >4000
	mov  r3, @>7886
	andi r1, >1F00
	srl  r2, >3
	andi r2, >FFE0
	swpb r2
	socb r2, r1
	andi r1, >FF00
	mov  r1, @>7884
	b    @L458
L245
	mov  @>C050, r1
	mov  @>C04E, r14
	mov  r1, @>C04A
	movb @>C04C, r2
	seto r3
	ab   r2, r3
	cb   r3, @LC77
	jle  JMP_52
	b    @L475
JMP_52
	srl  r2, 8
	clr  r12
	mov  r12, r13
	mov  r2, r12
	dec  r12
	li   r2, >94
	mpy  r2, r12
	mov  r13, r2
	ai   r2, dsk
	mov  r2, @D
	mov  *r2, r2
	jeq  JMP_53
	b    @L460
JMP_53
	b    @L475
L506
	movb @>C04D, r1
	jeq  JMP_54
	b    @L462
JMP_54
	b    @L550
L556
	bl   @sector
	movb @io, r0
	jeq  JMP_55
	b    @L462
JMP_55
	movb @>C04D, r3
	mov  r14, r2
	sla  r2, >8
	andi r14, >3F00
	movb r3, r0
	jeq  L464
	mov  r2, @>7886
	ori  r14, >4000
	mov  r14, @>7886
	li   r2, >100
	jmp  L465
L466
	movb *r1+, r3
	andi r3, >FF00
	mov  r3, @>7884
L465
	dec  r2
	ci   r2, >FFFF
	jne  L466
	jmp  L467
L464
	mov  r2, @>7886
	mov  r14, @>7886
	mov  r1, r4
	li   r2, >100
	jmp  L468
L469
	mov  @>7880, r3
	movb r3, *r4+
L468
	dec  r2
	ci   r2, >FFFF
	jne  L469
	mov  @D, r2
	movb @>2(r2), r0
	jeq  L470
	movb @LC86, r1
	socb r1, @io
	jmp  L471
L470
	ci   r1, >9EFF
	jh  L471
	ai   r1, >6F00
	srl  r1, >9
	movb @LC74, @c_dirty(r1)
L471
	bl   @flush
L467
	movb @io, r1
	movb r1, r2
	srl  r2, 8
	andi r2, >4
	jeq  JMP_56
	b    @L551
JMP_56
	movb r1, r0
	jne  JMP_57
	b    @L477
JMP_57
	b    @L550
L462
	movb @LC93, r1
	b    @L477
L246
	movb @>C04D, r3
	movb @>C051, r5
	movb @>C050, r1
	cb   r1, @LC77
	jeq  L473
	movb @LC94, r12
	jmp  L474
L473
	movb @LC85, r12
L474
	movb @>C04C, r1
	andi r1, >F00
	seto r2
	ab   r1, r2
	cb   r2, @LC77
	jh  L475
	srl  r1, 8
	clr  r4
	dec  r1
	mov  r1, @>1E(r10)
	li   r1, >94
	mov  @>1E(r10), r6
	mov  r4, r7
	mpy  r1, r6
	mov  r6, @>1E(r10)
	mov  r7, @>20(r10)
	mov  r7, r1
	ai   r1, dsk
	mov  r1, @D
	mov  *r1, r2
	jeq  JMP_58
	b    @L476
JMP_58
L475
	movb @LC81, r1
	b    @L477
L508
	movb r12, r4
	srl  r4, 8
	srl  r3, 8
	clr  r6
	mov  r6, r7
	mov  r4, r6
	mpy  r3, r6
	mov  r7, r15
	cb   r5, @LC77
	jne  L478
	a    r7, r15
L478
	c    r15, r2
	jle  L479
	mov  r2, r15
L479
	li   r2, dsk
	s    r2, r1
	clr  r8
	mov  r8, r9
	mov  r1, r8
	sra  r8, >2
	li   r1, >1BAD
	mpy  r1, r8
	mov  r9, r2
	swpb r2
	movb @LC74, r7
	ab   r7, r2
	li   r1, files
L481
	cb   *r1, r2
	jne  L480
	clr  r3
	movb r3, *r1
L480
	ai   r1, >12
	ci   r1, files+288
	jne  L481
	li   r1, c_used
L482
	clr  *r1+
	ci   r1, c_used+14
	jne  L482
	li   r3, >E5E5
	li   r2, >100
	li   r1, >9100
	bl   @fill
	mov  r15, r13
	inc  r13
	srl  r13, >1
	clr  r14
	li   r9, sd_write
	jmp  L483
L489
	mov  @D, r1
	mov  r1, r2
	ai   r2, >4
	movb @>3(r1), r1
	jmp  L484
L486
	seto r4
	ab   r4, r1
	mov  r3, r2
L484
	cb   r1, @LC74
	jle  L485
	mov  r2, r3
	ai   r3, >6
	c    r14, *r3
	jhe  L486
L485
	mov  r14, r3
	s    *r2, r3
	mov  @>2(r2), r4
	mov  @>4(r2), r2
	a    r3, r2
	li   r1, >1
	c    r2, r3
	jl  L487
	clr  r1
L487
	li   r3, >9100
	a    r4, r1
	bl   *r9
	movb r1, r0
	jeq  L488
L550
	movb @LC92, r1
	jmp  L477
L488
	inc  r14
L483
	c    r14, r13
	jl  L489
	mov  r15, @>C04A
	movb r12, @>C04D
	clr  r1
L477
	movb r1, @>C050
	bl   @flush
	b    @L458
L247
	cb   r15, @LC83
	jne  L490
	mov  @>C04E, r1
	bl   @sub_file
	movb r1, r0
	jeq  JMP_59
	b    @L491
JMP_59
	bl   @lookup
	mov  r1, r0
	jne  L492
	movb r15, @err
	b    @L491
L492
	bl   @sector
	mov  r1, r4
	ai   r4, >C
	movb @>C04D, r3
	movb *r4, r2
	srl  r2, 8
	andi r2, >FFF7
	srl  r3, 8
	andi r3, >8
	soc  r3, r2
	swpb r2
	movb r2, *r4
	mov  @D, r2
	movb @>2(r2), r0
	jeq  L493
	movb @LC86, r5
	socb r5, @io
	b    @L491
L493
	ci   r1, >9EFF
	jle  JMP_60
	b    @L491
JMP_60
	ai   r1, >6F00
	srl  r1, >9
	movb @LC74, @c_dirty(r1)
	b    @L491
L490
	cb   r15, @LC96
	jeq  JMP_61
	b    @L494
JMP_61
	mov  @>C04E, r1
	li   r12, sub_file
	bl   *r12
	movb r1, r0
	jeq  JMP_62
	b    @L491
JMP_62
	li   r14, lookup
	bl   *r14
	mov  r1, r15
	mov  @>C050, r1
	bl   *r12
	movb r1, r0
	jeq  JMP_63
	b    @L491
JMP_63
	bl   *r14
	mov  r1, r14
	jeq  L495
	mov  r15, r0
	jeq  L496
	c    r15, r1
	jeq  L496
L495
	movb @LC83, @err
	jmp  L491
L496
	li   r12, sector
	mov  r14, r1
	bl   *r12
	movb @>C(r1), r15
	swpb r15 ; andhi extend op1
	andi r15, >8
	jeq  L497
	movb @LC74, @err
	jmp  L491
L497
	bl   @dir_remove
	mov  @>C04E, r1
	bl   @sub_file
	bl   @lookup
	mov  r14, r1
	bl   @dir_insert
	mov  r14, r1
	bl   *r12
	mov  r15, r2
L498
	mov  r1, r3
	a    r2, r3
	movb @name(r2), *r3
	inc  r2
	ci   r2, >A
	jne  L498
	mov  @D, r2
	movb @>2(r2), r0
	jeq  L499
	movb @LC86, r2
	socb r2, @io
	jmp  L491
L499
	ci   r1, >9EFF
	jh  L491
	ai   r1, >6F00
	srl  r1, >9
	movb @LC74, @c_dirty(r1)
	jmp  L491
L494
	clr  r1
	cb   r15, @LC75
	jne  L500
	movb @LC74, r1
L500
	bl   @sub_direct
L491
	bl   @flush
	movb @io, r1
	jeq  L501
	srl  r1, 8
	andi r1, >4
	jne  L502
	movb @LC81, r1
	jmp  L503
L502
	movb @LC74, r1
L503
	movb r1, @err
L501
	movb @err, r1
	sra  r1, 8 ; subreg correction
	sla  r1, >D
	jmp  L505
L248
	movb @>C04C, r1
	bl   @set_files
	movb r1, r0
	jne  L504
	seto r1
	jmp  L505
L504
	clr  r1
L505
	mov  r1, @>C050
	b    @L458
L242
	mov  @>C02C, r14
	mov  r14, r1
	ai   r1, >7
	mov  r1, r2
	sla  r2, >8
	mov  r2, @>7886
	andi r1, >3F00
	mov  r1, @>7886
	mov  @>7880, r2
	mov  @>7880, r1
	srl  r1, >8
	andi r2, >FF00
	soc  r2, r1
	ci   r1, >C801
	jeq  JMP_64
	b    @L458
JMP_64
	mov  r14, r1
	ai   r1, >9
	mov  r1, r2
	sla  r2, >8
	mov  r2, @>7886
	andi r1, >3F00
	mov  r1, @>7886
	mov  @>7880, r1
	srl  r1, >8
	mov  r1, r2
	swpb r2
	movb @LC95, r1
	ab   r2, r1
	movb @LC102, r4
	ab   r4, r2
	cb   r2, @LC96
	jh  L458
	bl   @set_files
	movb r1, r0
	jeq  L458
	ai   r14, >C
	mov  r14, @>C02C
	clr  r5
	movb r5, @>C042
	jmp  L458
L251
	mov  r1, @>C13E
	ai   r10, >26
	mov  *r10+, r11
	mov  *r10+, r9
	mov  *r10+, r12
	mov  *r10+, r13
	mov  *r10+, r14
	mov  *r10+, r15
	b    *r11
L266
	clr  r1
	mov  r4, @>24(r10)
	mov  r5, @>22(r10)
	bl   *r5
	clr  r3
	mov  @>24(r10), r4
	mov  @>22(r10), r5
	b    @L267
L460
	c    r1, r2
	jl  JMP_65
	b    @L506
JMP_65
	b    @L556
L476
	movb @>2(r1), r0
	jne  JMP_66
	b    @L508
JMP_66
L551
	movb @LC91, r1
	b    @L477
L458
	mov  @>C13E, r1
	ori  r1, >2000
	jmp  L251
L291
	movb @err, r0
	jeq  JMP_67
	b    @L509
JMP_67
	b    @L557
	.size	dsk_call, .-dsk_call
LC103
	byte	1
LC110
	byte	3
LC121
	byte	255
LC122
	byte	5
	even
	def	dsk_init
dsk_init
	ai   r10, >FFFA
	mov  r10, r0
	mov  r11, *r0+
	mov  r14, *r0+
	mov  r15, *r0
	clr  @dsk
	clr  @dsk+148
	clr  @dsk+296
	li   r1, files
L559
	clr  r2
	movb r2, *r1
	ai   r1, >12
	ci   r1, files+288
	jne  L559
	movb @LC110, @n_files
	li   r1, c_dirty
	li   r2, c_used
L560
	clr  r4
	movb r4, *r1+
	clr  *r2+
	ci   r1, c_dirty+7
	jne  L560
	li   r5, >18
	mov  r5, @>7808
	clr  r3
	li   r2, >80
	li   r1, >9000
	bl   @fill
	li   r15, >AA02
	mov  r15, @>9000
	li   r2, >1024
	li   r1, >9010
L561
	li   r3, >1D01
	mov  r3, *r1
	li   r4, >1000
	mov  r4, @>2(r1)
	mov  r2, @>4(r1)
	ai   r1, >6
	ai   r2, >FFFD
	ci   r1, >905E
	jne  L561
	li   r5, >1601
	mov  r5, *r1
	li   r15, >5CB
	mov  r15, @>9060
	li   r1, >45B
	mov  r1, @>9062
	li   r2, >4064
	mov  r2, @>9004
	clr  @>9064
	li   r3, >4010
	mov  r3, @>9066
	li   r3, >4016
	movb @LC103, r6
	li   r5, >9008
	li   r2, >9068
	li   r1, names.2731
L566
	cb   r6, @LC122
	jne  L562
	li   r5, >900A
L562
	mov  r2, r4
	ai   r4, >B000
	mov  r4, *r5
	mov  r2, r4
	clr  *r4+
	mov  r3, *r4+
	movb *r1, r7
	movb r7, r5
	mov  r4, r14
	mov  r1, r8
	jmp  L563
L564
	movb *r8+, *r14+
	seto r15
	ab   r15, r5
L563
	cb   r5, @LC121
	jne  L564
	movb @LC103, r5
	ab   r7, r5
	srl  r5, 8
	a    r5, r4
	a    r5, r1
	movb @LC103, r5
	ab   r5, r6
	ai   r3, >6
	ci   r3, >405E
	jeq  L567
	inc  r4
	mov  r2, r5
	mov  r4, r2
	andi r2, >FFFE
	jmp  L566
L567
	mov  *r10+, r11
	mov  *r10+, r14
	mov  *r10+, r15
	b    *r11
	.size	dsk_init, .-dsk_init
	.type	names.2731, @object
	.size	names.2731, 40
names.2731
	byte 3
	text 'DSK'
	byte 4
	text 'DSK1'
	byte 4
	text 'DSK2'
	byte 4
	text 'DSK3'
	byte 1
	byte 16
	byte 1
	byte 17
	byte 1
	byte 18
	byte 1
	byte 19
	byte 1
	byte 20
	byte 1
	byte 21
	byte 1
	byte 22
	byte 5
	text 'FILES'
	byte 0
	cseg

	even
files
	bss 288
n_files
	bss 1

	even
c_lba
	bss 28

	even
c_used
	bss 14
c_dirty
	bss 7

	even
c_time
	bss 2

	even
D
	bss 2
io
	bss 1
err
	bss 1

	even
pab
	bss 2
name
	bss 10
at
	bss 1

	even
	def dsk
dsk
	bss 444
	ref	fill
	ref	sd_write
	ref	sd_read
	ref	file_frags
