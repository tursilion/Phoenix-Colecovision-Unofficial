	pseg
	even
	def	file_open
file_open
	ai   r10, >FFFC
	mov  r14, @>2(r10)
	mov  r11, *r10
	li   r3, file
	mov  r1, @file
	mov  r2, @>2(r3)
	mov  r1, r4
	soc  r2, r4
	ai   r3, >4
	mov  r4, r0
	jeq  L2
	mov  r3, r14
	mov  r2, r4
	dect r4
	li   r5, >1
	c    r4, r2
	jl  L3
	clr  r5
L3
	dec  r1
	movb @cshift, r3
	srl  r3, 8
	a    r5, r1
	mov  r4, r2
	bl   @__ashlsi3
	mov  @data_base, r3
	mov  r2, r4
	a    @data_base+2, r4
	li   r5, >1
	c    r4, r2
	jl  L4
	clr  r5
L4
	a    r3, r1
	a    r1, r5
	mov  r5, @file+4
	mov  r4, @>2(r14)
	movb @csize, r1
	srl  r1, 8
	mov  r1, @file+8
	jmp  L6
L2
	mov  @root, @file+4
	mov  @root+2, @>2(r3)
	mov  @root_secs, @file+8
L6
	mov  *r10+, r11
	mov  *r10+, r14
	b    *r11
	.size	file_open, .-file_open
	even
	def	dir_open
dir_open
	ai   r10, >FFFC
	mov  r14, @>2(r10)
	mov  r11, *r10
	mov  r1, r3
	soc  r2, r3
	jne  L9
	movb @fat32, r0
	jeq  L9
	mov  @root, r1
	mov  @root+2, r2
L9
	li   r3, dir
	mov  r1, @dir
	mov  r2, @>2(r3)
	mov  r1, r4
	soc  r2, r4
	ai   r3, >4
	mov  r4, r0
	jeq  L10
	mov  r3, r14
	mov  r2, r4
	dect r4
	li   r5, >1
	c    r4, r2
	jl  L11
	clr  r5
L11
	dec  r1
	movb @cshift, r3
	srl  r3, 8
	a    r5, r1
	mov  r4, r2
	bl   @__ashlsi3
	mov  @data_base, r3
	mov  r2, r4
	a    @data_base+2, r4
	li   r5, >1
	c    r4, r2
	jl  L12
	clr  r5
L12
	a    r3, r1
	a    r1, r5
	mov  r5, @dir+4
	mov  r4, @>2(r14)
	movb @csize, r1
	srl  r1, 8
	mov  r1, @dir+8
	jmp  L13
L10
	mov  @root, @dir+4
	mov  @root+2, @>2(r3)
	mov  @root_secs, @dir+8
L13
	li   r1, >200
	mov  r1, @dir_ofs
	clr  r1
	movb r1, @lfn_ok
	mov  *r10+, r11
	mov  *r10+, r14
	b    *r11
	.size	dir_open, .-dir_open
	even
next_clus
	ai   r10, >FFF6
	mov  r10, r0
	mov  r11, *r0+
	mov  r12, *r0+
	mov  r13, *r0+
	mov  r14, *r0+
	mov  r15, *r0
	mov  r2, r12
	mov  @fat_base, r14
	mov  @fat_base+2, r15
	movb @fat32, r13
	jne  L16
	li   r3, >8
	jmp  L17
L16
	li   r3, >7
L17
	mov  r12, r2
	bl   @__lshrsi3
	mov  r2, r4
	a    r2, r15
	li   r2, >1
	c    r15, r4
	jl  L18
	clr  r2
L18
	a    r1, r14
	a    r2, r14
	movb r13, r0
	jne  L19
	li   r13, >FF
	jmp  L20
L19
	li   r13, >7F
L20
	c    @fbuf_sec, r14
	jne  L31
	c    @fbuf_sec+2, r15
	jeq  L21
L31
	seto r1
	mov  r1, @fbuf_sec
	mov  r1, @fbuf_sec+2
	li   r3, fbuf
	mov  r14, r1
	mov  r15, r2
	bl   @sd_read
	movb r1, r0
	jne  L23
	mov  r14, @fbuf_sec
	mov  r15, @fbuf_sec+2
L21
	mov  r13, r3
	mov  r12, r0
	inv  r0
	szc  r0, r3
	movb @fat32, r0
	jeq  L24
	sla  r3, >2
	ai   r3, fbuf
	mov  r3, r2
	inct r2
	movb @>1(r2), r1
	sra  r1, 8 ; subreg correction
	sla  r1, >8
	movb *r2, r2
	srl  r2, 8
	soc  r2, r1
	movb @>1(r3), r2
	sra  r2, 8 ; subreg correction
	sla  r2, >8
	movb *r3, r3
	srl  r3, 8
	andi r1, >FFF
	soc  r3, r2
	ci   r1, >FFF
	jne  L26
	ci   r2, >FFF6
	jh  L23
	jmp  L28
L24
	a    r3, r3
	ai   r3, fbuf
	movb @>1(r3), r2
	sra  r2, 8 ; subreg correction
	sla  r2, >8
	movb *r3, r1
	srl  r1, 8
	soc  r1, r2
	clr  r1
	ci   r2, >FFF6
	jh  L23
	jmp  L32
L26
	mov  r1, r0
	jne  L28
L32
	ci   r2, >1
	jh  L28
L23
	clr  r1
	mov  r1, r2
L28
	mov  *r10+, r11
	mov  *r10+, r12
	mov  *r10+, r13
	mov  *r10+, r14
	mov  *r10+, r15
	b    *r11
	.size	next_clus, .-next_clus
LC2
	byte	1
	even
	def	file_whole
file_whole
	ai   r10, >FFF4
	mov  r10, r0
	mov  r11, *r0+
	mov  r9, *r0+
	mov  r12, *r0+
	mov  r13, *r0+
	mov  r14, *r0+
	mov  r15, *r0
	ai   r10, >FFFA
	mov  r1, *r10
	mov  r2, r13
	mov  r3, r9
	mov  r5, r14
	mov  r1, r0
	jne  L53
	ci   r2, >1
	jh  JMP_0
	b    @L34
JMP_0
L53
	mov  r13, r2
	dect r2
	li   r6, >1
	c    r2, r13
	jl  L36
	clr  r6
L36
	mov  *r10, r5
	dec  r5
	movb @cshift, r3
	srl  r3, 8
	mov  r6, r1
	a    r5, r1
	mov  r4, @>4(r10)
	bl   @__ashlsi3
	mov  r1, r6
	mov  @data_base, r7
	mov  r2, r3
	a    @data_base+2, r3
	li   r5, >1
	mov  @>4(r10), r4
	c    r3, r2
	jl  L37
	clr  r5
L37
	a    r7, r6
	a    r6, r5
	mov  r5, *r14
	mov  r3, @>2(r14)
	mov  r4, r14
	b    @L38
L45
	mov  *r10, r1
	mov  r13, r2
	li   r3, next_clus
	bl   *r3
	mov  r13, r3
	inc  r3
	li   r5, >1
	c    r3, r13
	jl  L39
	clr  r5
L39
	mov  *r10, r4
	a    r4, r5
	c    r1, r5
	jeq  JMP_1
	b    @L34
JMP_1
	c    r2, r3
	jeq  JMP_2
	b    @L34
JMP_2
	movb @fat32, r0
	jeq  L40
	mov  r13, r12
	mov  r13, r3
	andi r3, >7F
	jne  L40
	movb @csize, r15
	srl  r15, 8
	mov  r15, r3
	srl  r3, >9
	mov  r15, r4
	sla  r4, >7
	mov  r4, @>2(r10)
	c    r9, r3
	jh  L54
	c    r9, r3
	jne  L40
	c    r14, r4
	jle  L40
L54
	li   r8, fbuf
	mov  @fbuf+2, r6
L43
	inc  r12
	mov  r12, r4
	srl  r4, >8
	mov  r12, r5
	sla  r5, >8
	soc  r5, r4
	c    *r8, r4
	jne  L40
	c    @>2(r8), r6
	jne  L40
	ci   r8, fbuf+504
	jeq  L42
	ai   r8, >4
	jmp  L43
L40
	movb @csize, r3
	srl  r3, 8
	mov  r14, r4
	s    r3, r4
	mov  r4, r3
	li   r5, >1
	c    r4, r14
	jh  L44
	clr  r5
L44
	s    r5, r9
	mov  r3, r14
L51
	mov  r1, *r10
	mov  r2, r13
L38
	movb @csize, r2
	srl  r2, 8
	mov  r9, r0
	jle  JMP_3
	b    @L45
JMP_3
	mov  r9, r0
	jne  L55
	c    r14, r2
	jle  JMP_4
	b    @L45
JMP_4
L55
	movb @LC2, r1
	jmp  L47
L34
	clr  r1
L47
	ai   r10, >6
	mov  *r10+, r11
	mov  *r10+, r9
	mov  *r10+, r12
	mov  *r10+, r13
	mov  *r10+, r14
	mov  *r10+, r15
	b    *r11
L42
	mov  r13, r6
	ai   r6, >7F
	li   r7, >1
	c    r6, r13
	jl  L48
	clr  r7
L48
	mov  *r10, r1
	a    r7, r1
	mov  r6, r2
	mov  r15, r5
	mov  @>2(r10), r4
	s    r4, r5
	li   r6, >1
	c    r5, r15
	jh  L49
	clr  r6
L49
	neg  r3
	s    r6, r3
	a    r14, r5
	li   r6, >1
	c    r5, r14
	jl  L50
	clr  r6
L50
	a    r3, r9
	a    r6, r9
	mov  r5, r14
	jmp  L51
	.size	file_whole, .-file_whole
LC3
	byte	1
	even
	def	file_frags
file_frags
	ai   r10, >FFF4
	mov  r10, r0
	mov  r11, *r0+
	mov  r9, *r0+
	mov  r12, *r0+
	mov  r13, *r0+
	mov  r14, *r0+
	mov  r15, *r0
	ai   r10, >FFF8
	mov  r3, *r10
	movb r5, @>2(r10)
	clr  r15
	mov  r15, r14
	clr  r9
	mov  r15, r8
	mov  r4, r12
	movb r9, r4
	mov  r1, r9
	mov  r2, r13
L68
	mov  r9, r0
	jne  L70
	ci   r13, >1
	jh  JMP_5
	b    @L59
JMP_5
L70
	mov  r13, r6
	dect r6
	li   r5, >1
	c    r6, r13
	jl  L61
	clr  r5
L61
	mov  r9, r7
	dec  r7
	movb @cshift, r3
	srl  r3, 8
	mov  r5, r1
	a    r7, r1
	mov  r6, r2
	mov  r4, @>6(r10)
	mov  r8, @>4(r10)
	li   r5, __ashlsi3
	bl   *r5
	mov  @data_base, r5
	mov  r2, r6
	a    @data_base+2, r6
	li   r7, >1
	mov  @>6(r10), r4
	mov  @>4(r10), r8
	c    r6, r2
	jl  L62
	clr  r7
L62
	a    r1, r5
	a    r7, r5
	movb r4, r0
	jeq  L63
	c    r5, r15
	jne  L63
	c    r6, r14
	jeq  L64
L63
	cb   r4, @>2(r10)
	jeq  L59
	mov  r8, *r12
	mov  r5, @>2(r12)
	mov  r6, @>4(r12)
	ai   r12, >6
	movb @LC3, r1
	ab   r1, r4
L64
	movb @csize, r3
	srl  r3, 8
	mov  *r10, r1
	c    r1, r3
	jle  L71
	mov  r6, r14
	a    r3, r14
	li   r15, >1
	c    r14, r6
	jl  L67
	clr  r15
L67
	a    r5, r15
	mov  *r10, r5
	s    r3, r5
	mov  r5, *r10
	a    r3, r8
	mov  r9, r1
	mov  r13, r2
	mov  r4, @>6(r10)
	mov  r8, @>4(r10)
	li   r3, next_clus
	bl   *r3
	mov  r1, r9
	mov  r2, r13
	mov  @>6(r10), r4
	mov  @>4(r10), r8
	b    @L68
L59
	clr  r9
	jmp  L66
L71
	movb r4, r9
L66
	movb r9, r1
	ai   r10, >8
	mov  *r10+, r11
	mov  *r10+, r9
	mov  *r10+, r12
	mov  *r10+, r13
	mov  *r10+, r14
	mov  *r10+, r15
	b    *r11
	.size	file_frags, .-file_frags
LC4
	byte	2
LC5
	byte	1
	even
chain_read
	ai   r10, >FFFA
	mov  r10, r0
	mov  r11, *r0+
	mov  r14, *r0+
	mov  r15, *r0
	mov  r1, r14
	mov  r2, r15
	mov  @>8(r1), r0
	jne  L73
	mov  *r1, r1
	mov  @>2(r14), r2
	mov  r1, r3
	soc  r2, r3
	jne  JMP_6
	b    @L74
JMP_6
	bl   @next_clus
	mov  r2, r4
	mov  r1, *r14
	mov  r2, @>2(r14)
	mov  r1, r2
	soc  r4, r2
	jne  JMP_7
	b    @L74
JMP_7
	mov  r4, r2
	dect r2
	li   r5, >1
	c    r2, r4
	jl  L75
	clr  r5
L75
	dec  r1
	movb @cshift, r3
	srl  r3, 8
	a    r5, r1
	bl   @__ashlsi3
	mov  @data_base, r3
	mov  r2, r4
	a    @data_base+2, r4
	li   r5, >1
	c    r4, r2
	jl  L76
	clr  r5
L76
	a    r3, r1
	a    r1, r5
	mov  r5, @>4(r14)
	mov  r4, @>6(r14)
	movb @csize, r1
	srl  r1, 8
	mov  r1, @>8(r14)
L73
	mov  r15, r3
	mov  @>4(r14), r1
	mov  @>6(r14), r2
	bl   @sd_read
	movb r1, r0
	jeq  L77
	movb @LC4, r1
	jmp  L78
L77
	mov  @>4(r14), r3
	mov  @>6(r14), r4
	mov  r4, r1
	inc  r1
	li   r2, >1
	c    r1, r4
	jl  L79
	clr  r2
L79
	a    r3, r2
	mov  r2, @>4(r14)
	mov  r1, @>6(r14)
	dec  @>8(r14)
	clr  r1
	jmp  L78
L74
	movb @LC5, r1
L78
	mov  *r10+, r11
	mov  *r10+, r14
	mov  *r10+, r15
	b    *r11
	.size	chain_read, .-chain_read
	even
	def	file_next
file_next
	mov  r1, r2
	li   r1, file
	b    @chain_read
	.size	file_next, .-file_next
LC6
	byte	11
LC9
	byte	2
LC11
	byte	1
LC13
	byte	63
LC14
	byte	46
LC15
	byte	-65
LC16
	byte	32
LC17
	byte	-32
LC18
	byte	94
LC19
	byte	7
LC20
	byte	25
LC21
	byte	8
LC22
	byte	19
LC23
	byte	229
	even
LC24
	data	512
	even
	def	dir_next
dir_next
	ai   r10, >FFF6
	mov  r10, r0
	mov  r11, *r0+
	mov  r12, *r0+
	mov  r13, *r0+
	mov  r14, *r0+
	mov  r15, *r0
	li   r13, chain_read
	li   r12, fill
L127
	c    @dir_ofs, @LC24
	jne  L84
	li   r2, buf
	li   r1, dir
	bl   *r13
	movb r1, r0
	jeq  L85
	cb   r1, @LC11
	jne  JMP_8
	b    @L86
JMP_8
	movb @LC9, r1
	b    @L87
L85
	clr  @dir_ofs
L84
	mov  @dir_ofs, r1
	mov  r1, r14
	ai   r14, buf
	ai   r1, >20
	mov  r1, @dir_ofs
	movb *r14, r1
	jne  JMP_9
	b    @L86
JMP_9
	cb   r1, @LC23
	jne  JMP_10
	b    @L98
JMP_10
	mov  r14, r5
	ai   r5, >B
	movb *r5, r2
	srl  r2, 8
	mov  r2, r3
	andi r3, >3F
	ci   r3, >F
	jeq  JMP_11
	b    @L90
JMP_11
	movb r1, r15
	andi r15, >1F00
	srl  r1, 8
	andi r1, >40
	jeq  L91
	clr  r3
	li   r2, >80
	li   r1, lfn
	bl   *r12
	movb @>D(r14), @lfn_sum
	movb r15, @lfn_next
	movb @LC11, @lfn_ok
L91
	movb @lfn_ok, r0
	jeq  L92
	movb r15, r0
	jeq  L92
	cb   r15, @lfn_next
	jne  L92
	cb   @>D(r14), @lfn_sum
	jne  L92
	cb   r15, @LC22
	jle  L93
L92
	clr  r6
	movb r6, @lfn_ok
	b    @L127
L93
	seto r7
	ab   r15, r7
	movb r7, @lfn_next
	movb r15, r2
	srl  r2, 8
	dec  r2
	mov  r2, r1
	a    r2, r1
	a    r2, r1
	sla  r1, >2
	a    r2, r1
	mov  r1, r5
	ai   r5, lfn
	clr  r2
L97
	movb @at.1149(r2), r4
	srl  r4, 8
	a    r14, r4
	movb @>1(r4), r3
	sra  r3, 8 ; subreg correction
	sla  r3, >8
	movb *r4, r4
	srl  r4, 8
	soc  r4, r3
	jne  JMP_12
	b    @L127
JMP_12
	mov  r2, r4
	a    r1, r4
	ci   r4, >FE
	jh  L94
	mov  r3, r4
	ai   r4, >FFE0
	ci   r4, >5E
	jle  L95
	movb @LC13, r3
	jmp  L96
L95
	swpb r3
L96
	movb r3, *r5
L94
	inc  r2
	inc  r5
	ci   r2, >D
	jne  L97
	b    @L127
L90
	cb   r1, @LC14
	jeq  L98
	andi r2, >A
	jeq  L99
L98
	clr  r1
	movb r1, @lfn_ok
	b    @L127
L99
	movb @lfn_ok, r0
	jeq  L100
	movb @lfn_next, r0
	jeq  L101
L100
	mov  r14, r4
	clr  r1
	movb r1, r3
	jmp  L102
L101
	clr  r1
L103
	movb r1, r3
	srl  r3, 8
	srl  r3, >1
	swpb r3
	srl  r1, >1
	andi r1, >FF80
	swpb r1
	socb r3, r1
	mov  r14, r3
	a    r2, r3
	ab   *r3, r1
	inc  r2
	ci   r2, >B
	jne  L103
	cb   r1, @lfn_sum
	jeq  L104
	jmp  L100
L107
	inc  r1
	ci   r1, >FF
	jne  L105
L108
	li   r4, de+9
	clr  r3
	mov  r3, r2
	mov  r1, r6
	ai   r6, >FFEF
	jmp  L106
L104
	clr  r1
L105
	movb @lfn(r1), r0
	jne  L107
	jmp  L108
L110
	ci   r1, >7F
	jle  L109
	ci   r2, >6E
	jne  L109
	mov  r6, r2
L109
	movb @lfn(r2), *r4+
	inc  r3
	inc  r2
L106
	c    r2, r1
	jl  L110
	clr  r2
	movb r2, @de+9(r3)
	jmp  L111
L102
	movb *r4, r2
	cb   r3, @LC21
	jne  L112
	cb   @>8(r14), @LC16
	jeq  L112
	movb r1, r6
	srl  r6, 8
	movb @LC14, @de+9(r6)
	movb @LC11, r6
	ab   r6, r1
L112
	cb   r2, @LC16
	jeq  L113
	movb @LC15, r6
	ab   r2, r6
	cb   r6, @LC20
	jh  L114
	movb @>C(r14), r7
	cb   r3, @LC19
	jle  L115
	li   r6, >10
	jmp  L116
L115
	li   r6, >8
L116
	srl  r7, 8
	mov  r7, r0
	inv  r0
	szc  r0, r6
	jeq  L114
	movb @LC16, r7
	ab   r7, r2
L114
	movb @LC17, r6
	ab   r2, r6
	cb   r6, @LC18
	jle  L118
	movb @LC13, r2
L118
	movb r1, r6
	srl  r6, 8
	movb r2, @de+9(r6)
	movb @LC11, r2
	ab   r2, r1
L113
	movb @LC11, r6
	ab   r6, r3
	inc  r4
	cb   r3, @LC6
	jne  L102
	srl  r1, 8
	clr  r7
	movb r7, @de+9(r1)
L111
	clr  r1
	movb r1, @lfn_ok
	movb *r5, @de+8
	mov  r14, r1
	ai   r1, >1C
	mov  r14, r2
	ai   r2, >1E
	movb @>1(r2), r4
	sra  r4, 8 ; subreg correction
	sla  r4, >8
	movb *r2, r3
	srl  r3, 8
	movb @>1(r1), r2
	sra  r2, 8 ; subreg correction
	sla  r2, >8
	movb *r1, r1
	srl  r1, 8
	soc  r3, r4
	mov  r4, @de+4
	soc  r1, r2
	mov  r2, @de+6
	mov  r14, r2
	ai   r2, >1A
	movb @>1(r2), r1
	sra  r1, 8 ; subreg correction
	sla  r1, >8
	movb *r2, r2
	srl  r2, 8
	soc  r2, r1
	li   r3, de
	clr  @de
	mov  r1, @>2(r3)
	movb @fat32, r0
	jeq  L128
	ai   r14, >14
	movb @>1(r14), r2
	sra  r2, 8 ; subreg correction
	sla  r2, >8
	movb *r14, r4
	srl  r4, 8
	soc  r4, r2
	andi r2, >FFF
	mov  r2, @de
	mov  r1, @>2(r3)
L128
	movb @LC11, r1
	jmp  L87
L86
	clr  r1
L87
	mov  *r10+, r11
	mov  *r10+, r12
	mov  *r10+, r13
	mov  *r10+, r14
	mov  *r10+, r15
	b    *r11
	.size	dir_next, .-dir_next
LC25
	byte	1
LC26
	byte	2
LC27
	byte	3
LC28
	byte	170
LC29
	byte	85
	even
	def	fat_mount
fat_mount
	ai   r10, >FFF4
	mov  r10, r0
	mov  r11, *r0+
	mov  r9, *r0+
	mov  r12, *r0+
	mov  r13, *r0+
	mov  r14, *r0+
	mov  r15, *r0
	dect r10
	seto r1
	mov  r1, @fbuf_sec
	mov  r1, @fbuf_sec+2
	bl   @sd_init
	movb r1, r0
	jeq  L130
	movb @LC25, r1
	b    @L131
L130
	li   r3, buf
	clr  r1
	mov  r1, r2
	bl   @sd_read
	movb r1, r0
	jeq  JMP_13
	b    @L132
JMP_13
	cb   @buf+510, @LC29
	jeq  JMP_14
	b    @L133
JMP_14
	cb   @buf+511, @LC28
	jeq  JMP_15
	b    @L133
JMP_15
	movb @buf+12, r1
	sra  r1, 8 ; subreg correction
	sla  r1, >8
	movb @buf+11, r2
	srl  r2, 8
	soc  r2, r1
	ci   r1, >200
	jne  L151
	movb @buf+13, r0
	jne  L135
	clr  r1
	jmp  L136
L135
	clr  r1
	movb @buf+16, r0
	jeq  L136
	li   r1, >1
L136
	swpb r1
	movb r1, r0
	jeq  L151
	clr  r9
	mov  r9, r4
	jmp  L138
L151
	movb @buf+457, r9
	sra  r9, 8 ; subreg correction
	sla  r9, >8
	movb @buf+456, r2
	srl  r2, 8
	movb @buf+455, r4
	sra  r4, 8 ; subreg correction
	sla  r4, >8
	movb @buf+454, r1
	srl  r1, 8
	soc  r2, r9
	soc  r1, r4
	li   r3, buf
	mov  r9, r1
	mov  r4, r2
	mov  r4, *r10
	bl   @sd_read
	mov  *r10, r4
	movb r1, r0
	jeq  JMP_16
	b    @L132
JMP_16
	cb   @buf+510, @LC29
	jeq  JMP_17
	b    @L133
JMP_17
	cb   @buf+511, @LC28
	jeq  JMP_18
	b    @L133
JMP_18
	movb @buf+12, r1
	sra  r1, 8 ; subreg correction
	sla  r1, >8
	movb @buf+11, r2
	srl  r2, 8
	soc  r2, r1
	ci   r1, >200
	jeq  JMP_19
	b    @L133
JMP_19
	movb @buf+13, r0
	jne  L139
	clr  r1
	jmp  L140
L139
	clr  r1
	movb @buf+16, r0
	jeq  L140
	li   r1, >1
L140
	swpb r1
	movb r1, r0
	jne  JMP_20
	b    @L133
JMP_20
L138
	movb @buf+13, r1
	movb r1, @csize
	clr  r2
	jmp  L142
L143
	srl  r1, 8
	srl  r1, >1
	swpb r1
	movb r3, r2
L142
	movb @LC25, r3
	ab   r2, r3
	cb   r1, @LC25
	jh  L143
	movb r2, @cshift
	movb @buf+18, r1
	sra  r1, 8 ; subreg correction
	sla  r1, >8
	movb @buf+17, r2
	srl  r2, 8
	soc  r2, r1
	clr  r5
	mov  r1, r0
	jne  L144
	movb @LC25, r5
L144
	movb r5, @fat32
	movb @buf+15, r3
	sra  r3, 8 ; subreg correction
	sla  r3, >8
	movb @buf+14, r2
	srl  r2, 8
	soc  r2, r3
	a    r4, r3
	li   r2, >1
	c    r3, r4
	jl  L145
	clr  r2
L145
	a    r2, r9
	mov  r9, @fat_base
	mov  r3, @fat_base+2
	movb @buf+23, r2
	sra  r2, 8 ; subreg correction
	sla  r2, >8
	movb @buf+22, r4
	srl  r4, 8
	soc  r4, r2
	clr  r4
	mov  r2, r0
	jne  L146
	movb @buf+39, r4
	sra  r4, 8 ; subreg correction
	sla  r4, >8
	movb @buf+38, r7
	srl  r7, 8
	movb @buf+37, r2
	sra  r2, 8 ; subreg correction
	sla  r2, >8
	movb @buf+36, r6
	srl  r6, 8
	soc  r7, r4
	soc  r6, r2
L146
	movb @buf+16, r6
	srl  r6, 8
	clr  r12
	mov  r12, r13
	mov  r4, r12
	mpy  r6, r12
	clr  r14
	mov  r14, r15
	mov  r2, r14
	mpy  r6, r14
	mov  r14, r2
	a    r13, r2
	a    r15, r3
	li   r4, >1
	c    r3, r15
	jl  L147
	clr  r4
L147
	a    r2, r9
	a    r4, r9
	mov  r9, @data_base
	mov  r3, @data_base+2
	movb r5, r0
	jeq  L148
	movb @buf+47, r4
	sra  r4, 8 ; subreg correction
	sla  r4, >8
	movb @buf+46, r3
	srl  r3, 8
	movb @buf+45, r2
	sra  r2, 8 ; subreg correction
	sla  r2, >8
	movb @buf+44, r1
	srl  r1, 8
	soc  r3, r4
	mov  r4, @root
	soc  r1, r2
	mov  r2, @root+2
	clr  @root_secs
	jmp  L152
L148
	mov  r9, @root
	mov  r3, @root+2
	ai   r1, >F
	srl  r1, >4
	mov  r1, @root_secs
	a    r1, r3
	li   r2, >1
	c    r3, r1
	jl  L149
	clr  r2
L149
	a    r9, r2
	mov  r2, @data_base
	mov  r3, @data_base+2
L152
	clr  r1
	jmp  L131
L132
	movb @LC26, r1
	jmp  L131
L133
	movb @LC27, r1
L131
	inct r10
	mov  *r10+, r11
	mov  *r10+, r9
	mov  *r10+, r12
	mov  *r10+, r13
	mov  *r10+, r14
	mov  *r10+, r15
	b    *r11
	.size	fat_mount, .-fat_mount
	.type	at.1149, @object
	.size	at.1149, 13
at.1149
	byte	1
	byte	3
	byte	5
	byte	7
	byte	9
	byte	14
	byte	16
	byte	18
	byte	20
	byte	22
	byte	24
	byte	28
	byte	30
	cseg
fat32
	bss 1
csize
	bss 1
cshift
	bss 1

	even
fat_base
	bss 4

	even
data_base
	bss 4

	even
root
	bss 4

	even
root_secs
	bss 2
buf
	bss 512
fbuf
	bss 512

	even
fbuf_sec
	bss 4

	even
file
	bss 10

	even
dir
	bss 10

	even
dir_ofs
	bss 2
lfn
	bss 256
lfn_sum
	bss 1
lfn_next
	bss 1
lfn_ok
	bss 1

	even
	def de
de
	bss 138
	ref	sd_read
	ref	sd_init
	ref	fill
