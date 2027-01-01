	pseg
LC1
	byte	-128
LC3
	byte	1
LC4
	byte	39
	even
line
	movb r4, r0
	jeq  L2
	movb @LC1, r4
L2
	movb r2, r5
	srl  r5, 8
	clr  r6
	mov  r6, r7
	movb r1, r6
	srl  r6, 8
	li   r1, >28
	mpy  r1, r6
	a    r7, r5
	ai   r5, >7000
	jmp  L3
L5
	movb r4, r6
	socb r1, r6
	movb r6, *r5+
	inc  r3
	movb @LC3, r1
	ab   r1, r2
L3
	cb   r2, @LC4
	jh  L8
	movb *r3, r1
	jne  L5
	jmp  L8
L6
	movb r4, r6
	ori  r6, >2000
	movb r6, *r5+
	movb @LC3, r1
	ab   r1, r2
L8
	cb   r2, @LC4
	jle  L6
	b    *r11
	.size	line, .-line
LC5
	byte	1
LC6
	byte	25
	even
message
	mov  r1, @msg
	clr  r4
	mov  r1, r3
	movb @LC5, r2
	movb @LC6, r1
	b    @line
	.size	message, .-message
LC13
	text '(empty)'
	byte 0
LC15
	text ' (read only)'
	byte 0
LC17
	text 'Cartridge:'
	byte 0
LC19
	text '(none)'
	byte 0
LC7
	byte	3
LC8
	byte	2
LC9
	byte	49
LC10
	byte	32
LC11
	byte	62
LC12
	byte	1
LC14
	byte	13
LC16
	byte	28
LC18
	byte	5
	even
show_info
	ai   r10, >FFF4
	mov  r10, r0
	mov  r11, *r0+
	mov  r9, *r0+
	mov  r12, *r0+
	mov  r13, *r0+
	mov  r14, *r0+
	mov  r15, *r0
	dect r10
	movb @drive, *r10
	li   r13, disk
	li   r15, dsk
	clr  r14
	li   r12, line
L18
	cb   r14, *r10
	jeq  L13
	movb @LC10, r1
	jmp  L14
L13
	movb @LC11, r1
L14
	movb r1, @t.949
	movb @LC9, r1
	ab   r14, r1
	movb r1, @t.949+6
	movb @LC8, r9
	ab   r14, r9
	clr  r4
	li   r3, t.949
	movb @LC12, r2
	movb r9, r1
	bl   *r12
	mov  *r15, r0
	jne  L15
	li   r3, LC13
	jmp  L16
L15
	mov  r13, r3
L16
	clr  r4
	movb @LC14, r2
	movb r9, r1
	bl   *r12
	mov  *r15, r0
	jeq  L17
	movb @>2(r15), r0
	jeq  L17
	clr  r4
	li   r3, LC15
	movb @LC16, r2
	movb r9, r1
	bl   *r12
L17
	movb @LC12, r1
	ab   r1, r14
	ai   r13, >26
	ai   r15, >94
	cb   r14, @LC7
	jne  L18
	clr  r4
	li   r3, LC17
	movb @LC8, r2
	movb @LC18, r1
	bl   @line
	movb @cart, r0
	jne  L19
	li   r3, LC19
	jmp  L20
L19
	li   r3, cart
L20
	clr  r4
	movb @LC14, r2
	movb @LC18, r1
	inct r10
	mov  *r10+, r11
	mov  *r10+, r9
	mov  *r10+, r12
	mov  *r10+, r13
	mov  *r10+, r14
	mov  *r10+, r15
	b    @line
	.size	show_info, .-show_info
LC21
	text '[Remove the cartridge]'
	byte 0
LC22
	text '[Reset]'
	byte 0
LC23
	text '[Start]'
	byte 0
LC24
	text '[Resume]'
	byte 0
LC25
	text '[AMS memory: 1M]'
	byte 0
LC26
	text '[AMS memory: 128K]'
	byte 0
LC27
	text '[AMS memory: 512K]'
	byte 0
LC28
	text '[Overdrive: off]'
	byte 0
LC29
	text '[Overdrive: ON]'
	byte 0
LC33
	byte 0
LC20
	byte	7
LC30
	byte	-5
LC31
	byte	13
LC32
	byte	5
LC35
	byte	60
LC36
	byte	1
LC38
	byte	62
LC40
	byte	2
LC41
	byte	11
LC42
	byte	4
	even
show_row
	ai   r10, >FFD6
	mov  r11, @>28(r10)
	movb r1, r2
	cb   r2, @LC42
	jle  JMP_0
	b    @L24
JMP_0
	movb @LC20, r1
	ab   r2, r1
	cb   r2, @LC36
	jeq  L27
	cb   r2, @LC36
	jl  L26
	cb   r2, @LC40
	jeq  L28
	cb   r2, @LC42
	jne  L48
	jmp  L50
L28
	li   r3, LC21
	b    @L30
L27
	li   r3, LC22
	b    @L30
L26
	movb @started, r0
	jne  L31
	li   r3, LC23
	b    @L30
L31
	li   r3, LC24
	b    @L30
L50
	movb @ams_want, r3
	cb   r3, @LC40
	jne  L32
	li   r3, LC25
	b    @L30
L32
	movb r3, r0
	jne  L33
	li   r3, LC26
	b    @L30
L33
	li   r3, LC27
	b    @L30
L48
	mov  @>781E, r3
	andi r3, >1
	jne  L35
	li   r3, LC28
	b    @L30
L35
	li   r3, LC29
	b    @L30
L24
	movb @LC30, r1
	sb   @top, r1
	ab   r2, r1
	cb   r1, @LC41
	jle  JMP_1
	b    @L47
JMP_1
	movb @LC31, r3
	ab   r3, r1
	movb @LC32, r5
	ab   @n_order, r5
	cb   r2, r5
	jl  L37
	li   r3, LC33
	jmp  L30
L37
	movb r2, r5
	srl  r5, 8
	ai   r5, order
	clr  r3
	mov  r3, r4
	movb @>FFFB(r5), r3
	srl  r3, 8
	li   r5, >32
	mpy  r5, r3
	ai   r4, ent
	cb   @>8(r4), @LC36
	jle  L38
	clr  r3
	jmp  L39
L38
	movb @LC35, *r10
	movb @LC36, r3
L39
	mov  r4, r5
	ai   r5, >B
	jmp  L40
L41
	movb r3, r6
	srl  r6, 8
	a    r10, r6
	movb r7, *r6
	movb @LC36, r6
	ab   r6, r3
	inc  r5
L40
	movb *r5, r7
	jne  L41
	movb @>A(r4), r0
	jeq  L42
	seto r5
	ab   r5, r3
L42
	cb   @>8(r4), @LC36
	jh  L43
	movb r3, r4
	srl  r4, 8
	a    r10, r4
	movb @LC38, *r4
	movb @LC36, r4
	ab   r4, r3
L43
	srl  r3, 8
	a    r10, r3
	clr  r5
	movb r5, *r3
	mov  r10, r3
L30
	cb   r2, @cursor
	jeq  L44
	clr  r4
	jmp  L45
L44
	clr  r4
	movb @LC32, r5
	ab   @n_order, r5
	cb   r2, r5
	jhe  L45
	li   r4, >1
L45
	swpb r4
	movb @LC40, r2
	bl   @line
L47
	ai   r10, >28
	mov  *r10+, r11
	b    *r11
	.size	show_row, .-show_row
LC43
	byte	12
LC44
	byte	5
LC45
	byte	-5
LC47
	byte	1
LC48
	byte	4
LC49
	byte	-16
	even
show_list
	ai   r10, >FFFA
	mov  r10, r0
	mov  r11, *r0+
	mov  r14, *r0+
	mov  r15, *r0
	movb @cursor, r3
	cb   r3, @LC48
	jle  L52
	movb @LC45, r1
	ab   r3, r1
	movb @top, r2
	cb   r1, r2
	jl  L53
	srl  r2, 8
	ai   r2, >B
	srl  r1, 8
	c    r2, r1
	jgt  L52
	jeq  L52
	movb @LC49, r1
	ab   r3, r1
L53
	movb r1, @top
L52
	clr  r14
	li   r15, show_row
L54
	movb r14, r1
	bl   *r15
	movb @LC47, r1
	ab   r1, r14
	cb   r14, @LC44
	jne  L54
	clr  r14
	li   r15, show_row
L55
	movb @LC44, r1
	ab   @top, r1
	ab   r14, r1
	bl   *r15
	movb @LC47, r1
	ab   r1, r14
	cb   r14, @LC43
	jne  L55
	mov  *r10+, r11
	mov  *r10+, r14
	mov  *r10+, r15
	b    *r11
	.size	show_list, .-show_list
LC52
	text '        Classic99 for the Phoenix'
	byte 0
LC53
	text ' TAB=files/menu  ENTER=select  ESC=start'
	byte 0
LC54
	text ' TAB=files/menu  ENTER=select  ESC=back'
	byte 0
LC56
	text ' 1-3=choose drive  0=eject  F5=read card'
	byte 0
LC58
	text ' ALT-F12=this menu  ALT-F11=Overdrive'
	byte 0
LC50
	byte	1
LC51
	byte	29
LC55
	byte	27
LC57
	byte	28
LC59
	byte	30
	even
show_all
	ai   r10, >FFFA
	mov  r10, r0
	mov  r11, *r0+
	mov  r14, *r0+
	mov  r15, *r0
	li   r15, line
	movb @LC50, r4
	li   r3, LC52
	clr  r2
	movb r2, r1
	bl   *r15
	movb @LC50, r14
L60
	clr  r4
	li   r3, LC33
	movb r4, r2
	movb r14, r1
	bl   *r15
	movb @LC50, r1
	ab   r1, r14
	cb   r14, @LC59
	jne  L60
	movb @started, r0
	jne  L61
	li   r3, LC53
	jmp  L62
L61
	li   r3, LC54
L62
	li   r14, line
	clr  r4
	movb r4, r2
	movb @LC55, r1
	bl   *r14
	clr  r4
	li   r3, LC56
	movb r4, r2
	movb @LC57, r1
	bl   *r14
	clr  r4
	li   r3, LC58
	movb r4, r2
	movb @LC51, r1
	bl   *r14
	mov  @msg, r1
	jeq  L63
	bl   @message
L63
	bl   @show_info
	mov  *r10+, r11
	mov  *r10+, r14
	mov  *r10+, r15
	b    @show_list
	.size	show_all, .-show_all
LC60
	byte	-97
LC61
	byte	-32
LC62
	byte	1
LC63
	byte	25
	even
same
	jmp  L67
L72
	inc  r1
	inc  r2
L67
	movb *r1, r3
	jeq  L68
	movb @LC60, r4
	ab   r3, r4
	cb   r4, @LC63
	jle  L69
	movb r3, r5
	jmp  L70
L69
	movb @LC61, r5
	ab   r3, r5
L70
	movb *r2, r4
	movb @LC60, r6
	ab   r4, r6
	cb   r6, @LC63
	jh  L71
	movb @LC61, r6
	ab   r6, r4
L71
	cb   r5, r4
	jeq  L72
L68
	movb @LC60, r1
	ab   r3, r1
	cb   r1, @LC63
	jh  L73
	movb @LC61, r1
	ab   r1, r3
L73
	movb *r2, r2
	movb @LC60, r1
	ab   r2, r1
	cb   r1, @LC63
	jh  L74
	movb @LC61, r6
	ab   r6, r2
L74
	clr  r1
	cb   r3, r2
	jne  L75
	movb @LC62, r1
L75
	b    *r11
	.size	same, .-same
LC65
	byte	-8
LC66
	byte	-2
LC69
	byte	1
LC70
	byte	5
LC71
	byte	30
	even
ams_pick
	ai   r10, >FFDE
	mov  r9, @>20(r10)
	mov  r10, r9
	movb @LC66, r1
L81
	cb   r1, @LC69
	jle  L91
	clr  r2
	movb @LC65, r3
	ab   r1, r3
	cb   r3, @LC70
	jh  L79
L91
	li   r2, >1
L79
	swpb r2
	movb r2, *r9+
	movb @LC69, r2
	ab   r2, r1
	cb   r1, @LC71
	jne  L81
	movb @LC65, r3
	clr  r1
L84
	mov  r1, r2
	sla  r2, >1
	ai   r2, >7844
	mov  *r2, r2
	mov  r1, r4
	swpb r4
	cb   r4, @LC69
	jle  L82
	cb   r3, @LC70
	jh  L83
L82
	mov  r2, r4
	andi r4, >2000
	jeq  L83
	srl  r2, >8
	andi r2, >1F
	a    r10, r2
	movb @LC69, *r2
L83
	inc  r1
	movb @LC69, r2
	ab   r2, r3
	ci   r1, >E
	jne  L84
	movb @ams_hand, r1
L87
	movb r1, r2
	srl  r2, 8
	mov  r10, r3
	a    r2, r3
	movb *r3, r0
	jne  L85
	mov  r2, @>7862
	mov  @>7860, r3
	andi r3, >4000
	jeq  L86
	mov  r2, r1
	ori  r1, >100
	mov  r1, @>7862
L85
	mov  r2, r1
	inc  r1
	swpb r1
	andi r1, >1F00
	jmp  L87
L86
	movb r1, @ams_hand
	ai   r10, >20
	mov  *r10+, r9
	b    *r11
	.size	ams_pick, .-ams_pick
LC72
	byte	1
	even
clear_pages
	ai   r10, >FFF8
	mov  r10, r0
	mov  r11, *r0+
	mov  r12, *r0+
	mov  r14, *r0+
	mov  r15, *r0
	movb r1, r14
	movb r2, r15
	li   r12, fill
	jmp  L93
L94
	movb r14, r1
	srl  r1, 8
	mov  r1, @>7808
	movb @LC72, r1
	ab   r1, r14
	clr  r3
	li   r2, >1000
	li   r1, >8000
	bl   *r12
	seto r1
	ab   r1, r15
L93
	movb r15, r0
	jne  L94
	mov  *r10+, r11
	mov  *r10+, r12
	mov  *r10+, r14
	mov  *r10+, r15
	b    *r11
	.size	clear_pages, .-clear_pages
LC74
	byte	2
LC75
	byte	22
LC76
	byte	60
LC78
	byte	1
	even
speech_at
	movb @away.1406, r0
	jne  L97
	movb @LC75, r4
	jmp  L98
L97
	movb @LC76, r4
L98
	cb   r1, r4
	jeq  L103
	clr  r2
	movb r2, @away.1406
	cb   r1, @LC76
	jne  L100
	movb @LC78, @away.1406
L100
	movb r1, r5
	srl  r5, 8
	srl  r4, 8
	clr  r3
L102
	mov  r5, @>7808
	mov  r4, @>780A
	li   r2, >A000
L101
	mov  *r2, @>E000(r2)
	inct r2
	ci   r2, >C000
	jne  L101
	inc  r3
	inc  r5
	inc  r4
	ci   r3, >2
	jne  L102
	cb   r1, @LC76
	jne  L103
	movb @LC74, r2
	movb @LC75, r1
	b    @clear_pages
L103
	b    *r11
	.size	speech_at, .-speech_at
LC79
	byte	5
LC80
	byte	25
LC81
	byte	22
	even
remove_cart
	dect r10
	mov  r11, *r10
	mov  @>7804, r1
	clr  @cart_has
	clr  @>781C
	clr  @>781A
	li   r1, cee+8
	clr  *r1
	clr  @>2(r1)
	li   r1, cgrom+8
	clr  *r1
	clr  @>2(r1)
	li   r1, crom+8
	clr  *r1
	clr  @>2(r1)
	movb @LC79, r2
	movb @LC80, r1
	bl   @clear_pages
	movb @LC81, r1
	bl   @speech_at
	li   r1, >18
	mov  r1, @>7808
	clr  r3
	li   r2, >800
	li   r1, >8000
	bl   @fill
	clr  r1
	movb r1, @cart
	mov  *r10+, r11
	b    *r11
	.size	remove_cart, .-remove_cart
LC85
	byte	16
LC87
	byte	1
LC88
	byte	15
	even
clear_ram
	dect r10
	mov  r11, *r10
	movb @LC85, r2
	clr  r1
	bl   @clear_pages
	clr  r3
	li   r2, >80
	li   r1, >C000
	bl   @fill
	movb @mounted, r0
	jne  L109
	clr  r1
	jmp  L110
L109
	movb @ams_want, r1
L110
	movb r1, @ams_mode
	clr  r2
	movb r2, @ams_hand
	movb r2, @ams_fail
	movb r1, r0
	jne  L111
	clr  r1
	jmp  L112
L111
	cb   r1, @LC87
	jeq  L113
	li   r1, >1
	jmp  L112
L113
	li   r1, >3
L112
	mov  r1, @>7828
	clr  r1
	clr  r2
L115
	movb r2, @ams_page_in(r1)
	clr  r3
	movb r3, @ams_saved(r1)
	mov  r1, r3
	sla  r3, >8
	soc  r1, r3
	mov  r3, @>7860
	cb   r2, @LC88
	jh  L114
	mov  r1, r3
	a    r1, r3
	ai   r3, >7840
	movb r2, r4
	ori  r4, >2000
	srl  r4, 8
	mov  r4, *r3
L114
	movb @LC87, r3
	ab   r3, r2
	inc  r1
	ci   r1, >20
	jne  L115
	mov  *r10+, r11
	b    *r11
	.size	clear_ram, .-clear_ram
LC89
	byte	1
	even
find
	ai   r10, >FFF4
	mov  r10, r0
	mov  r11, *r0+
	mov  r9, *r0+
	mov  r12, *r0+
	mov  r13, *r0+
	mov  r14, *r0+
	mov  r15, *r0
	mov  r3, r9
	mov  r4, r13
	mov  r5, r12
	mov  r6, r15
	bl   @dir_open
	li   r14, dir_next
	jmp  L125
L121
	movb @de+8, r2
	swpb r2 ; andhi extend op1
	andi r2, >10
	jne  L125
	c    @de, r9
	jne  L125
	c    @de+2, r13
	jne  L125
	c    @de+4, r12
	jne  L125
	c    @de+6, r15
	jeq  L120
L125
	bl   *r14
	cb   r1, @LC89
	jeq  L121
	clr  r1
L120
	mov  *r10+, r11
	mov  *r10+, r9
	mov  *r10+, r12
	mov  *r10+, r13
	mov  *r10+, r14
	mov  *r10+, r15
	b    *r11
	.size	find, .-find
	even
gone
	dect r10
	mov  r11, *r10
	mov  r1, r2
	mov  @>8(r1), r5
	mov  @>A(r1), r6
	mov  r5, r1
	soc  r6, r1
	jeq  L128
	mov  @>4(r2), r3
	mov  @>6(r2), r4
	mov  *r2, r1
	mov  @>2(r2), r2
	bl   @find
	clr  r2
	movb r1, r0
	jne  L129
	li   r2, >1
L129
	mov  r2, r1
L128
	swpb r1
	mov  *r10+, r11
	b    *r11
	.size	gone, .-gone
LC94
	text '.DSK'
	byte 0
LC95
	text '.BIN'
	byte 0
LC99
	text '994AROM'
	byte 0
LC100
	text '994AGROM'
	byte 0
LC101
	text 'SPCHROM'
	byte 0
LC115
	text 'Can''t read the card'
	byte 0
LC116
	text 'Too many files: not all are shown'
	byte 0
LC91
	byte	1
LC93
	byte	46
LC96
	byte	-4
LC97
	byte	2
LC98
	byte	3
LC102
	byte	-97
LC103
	byte	-32
LC104
	byte	-51
LC105
	byte	5
LC106
	byte	6
LC107
	byte	7
LC108
	byte	8
LC109
	byte	9
LC110
	byte	10
LC111
	byte	4
LC113
	byte	126
LC114
	byte	37
LC117
	byte	25
	even
LC118
	data	4096
LC119
	byte	20
LC120
	byte	220
	even
read_dir
	ai   r10, >FFF4
	mov  r10, r0
	mov  r11, *r0+
	mov  r9, *r0+
	mov  r12, *r0+
	mov  r13, *r0+
	mov  r14, *r0+
	mov  r15, *r0
	ai   r10, >FFEA
	clr  r1
	movb r1, @n_order
	movb r1, @n_ent
	movb r1, @full
	movb @depth, r2
	jeq  L132
	movb @LC91, @ent+8
	movb r1, @ent+10
	movb @LC93, r4
	movb r4, @ent+12
	movb r4, @ent+11
	clr  r3
	movb r3, @ent+13
	movb r3, @order
	movb @LC91, @n_ent
L132
	srl  r2, >6
	andi r2, >FFFC
	ai   r2, dir_clus
	mov  *r2, r1
	mov  @>2(r2), r2
	bl   @dir_open
	b    @L200
L173
	movb @n_ent, r9
	cb   r9, @LC120
	jeq  L134
	clr  r14
	jmp  L135
L134
	movb r1, @full
L174
	movb @n_ent, @>14(r10)
	li   r3, order
	mov  r3, @>8(r10)
	clr  r9
	movb r9, @>4(r10)
	movb r1, @>15(r10)
	movb r9, *r10
	mov  @>C(r10), r3
	mov  r3, r15
	mov  @>10(r10), r1
	mov  r1, r13
	b    @L136
L137
	movb @LC91, r2
	ab   r2, r14
L135
	movb r14, r3
	srl  r3, 8
	movb @de+9(r3), r0
	jne  L137
	movb @de+8, r2
	swpb r2 ; andhi extend op1
	andi r2, >10
	jeq  L138
	clr  r1
	b    @L139
L138
	cb   r14, @LC111
	jh  JMP_2
	b    @L200
JMP_2
	mov  @de+4, r2
	soc  @de+6, r2
	jne  JMP_3
	b    @L200
JMP_3
	mov  r3, r15
	ai   r15, de+5
	li   r12, same
	li   r2, LC94
	mov  r15, r1
	bl   *r12
	movb r1, r13
	jne  L140
	li   r2, LC95
	mov  r15, r1
	bl   *r12
	movb r1, r0
	jne  JMP_4
	b    @L200
JMP_4
L140
	movb @LC96, r15
	ab   r14, r15
	movb r15, r12
	srl  r12, 8
	clr  r3
	movb r3, @de+9(r12)
	movb r13, r0
	jeq  L141
	movb @LC93, @de+9(r12)
	movb @de+8, r2
	swpb r2 ; andhi extend op1
	andi r2, >1
	jne  L142
	movb @LC97, r1
	b    @L139
L142
	movb @LC98, r1
	b    @L139
L141
	li   r14, same
	li   r2, LC99
	li   r1, de+9
	bl   *r14
	movb r1, r0
	jeq  JMP_5
	b    @L200
JMP_5
	li   r2, LC100
	li   r1, de+9
	bl   *r14
	movb r1, r0
	jeq  JMP_6
	b    @L200
JMP_6
	li   r2, LC101
	li   r1, de+9
	bl   *r14
	movb r1, r0
	jeq  JMP_7
	b    @L200
JMP_7
	cb   r15, @LC91
	jh  JMP_8
	b    @L143
JMP_8
	movb @de+8(r12), r1
	movb @LC102, r2
	ab   r1, r2
	cb   r2, @LC117
	jh  L144
	movb @LC103, r2
	ab   r2, r1
L144
	movb @LC104, r3
	ab   r3, r1
	cb   r1, @LC119
	jh  L143
	srl  r1, 8
	a    r1, r1
	mov  @L151(r1), r0
	b    *r0
	even
L151
		data		L145
		data		L143
		data		L143
		data		L143
		data		L143
		data		L146
		data		L145
		data		L143
		data		L143
		data		L143
		data		L143
		data		L143
		data		L143
		data		L143
		data		L143
		data		L143
		data		L147
		data		L148
		data		L149
		data		L143
		data		L150
L147
	movb r15, r14
	movb @LC105, r1
	jmp  L139
L148
	movb r15, r14
	movb @LC106, r1
	jmp  L139
L150
	movb r15, r14
	movb @LC107, r1
	jmp  L139
L146
	movb r15, r14
	movb @LC108, r1
	jmp  L139
L149
	mov  @de+4, r0
	jne  L143
	c    @de+6, @LC118
	jne  L143
	movb r15, r14
	movb @LC109, r1
	jmp  L139
L145
	movb r15, r14
	movb @LC110, r1
	jmp  L139
L143
	movb r15, r14
	movb @LC111, r1
L139
	movb r9, r4
	srl  r4, 8
	mov  r4, r2
	mov  @>2(r10), r3
	li   r4, >32
	mpy  r4, r2
	mov  r2, *r10
	mov  r3, @>2(r10)
	mov  r3, r7
	ai   r7, ent
	movb r1, @>8(r7)
	movb @de+8, r1
	andi r1, >100
	movb r1, @>9(r7)
	clr  r2
	movb r2, @>A(r7)
	mov  @de, *r7
	mov  @de+2, @>2(r7)
	mov  @de+4, @>4(r7)
	mov  @de+6, @>6(r7)
	cb   r14, @LC114
	jle  L152
	movb @LC113, @de+44
	movb r14, r1
	srl  r1, 8
	movb @de+8(r1), @de+45
	movb @LC114, r14
L152
	li   r3, de+9
	mov  r7, r2
	clr  r1
	jmp  L153
L154
	movb *r3+, @>A(r2)
	movb @LC91, r4
	ab   r4, r1
L153
	inc  r2
	cb   r1, r14
	jne  L154
	srl  r1, 8
	a    r7, r1
	clr  r2
	movb r2, @>B(r1)
	mov  r7, r15
	ai   r15, >B
	movb r9, r14
	movb r2, r8
	mov  r7, r13
	mov  @>4(r10), r3
	mov  r3, r6
	mov  @>6(r10), r4
	mov  r4, r7
	b    @L201
L170
	movb r14, r2
	srl  r2, 8
	movb r8, r1
	srl  r1, 8
	a    r1, r2
	srl  r2, >1
	mov  r2, r12
	swpb r12
	movb @order(r2), r6
	srl  r6, 8
	li   r1, >32
	mpy  r1, r6
	mov  r7, r4
	ai   r4, ent
	movb @>8(r13), r2
	movb @>8(r4), r5
	clr  r3
	cb   r5, @LC91
	jh  L157
	movb @LC91, r3
L157
	clr  r1
	cb   r2, @LC91
	jh  L158
	movb @LC91, r1
L158
	cb   r3, r1
	jeq  L156
	cb   r2, @LC91
	jle  JMP_9
	b    @L168
JMP_9
	jmp  L202
L156
	cb   r2, @LC91
	jeq  L161
	cb   r5, @LC91
	jne  L162
L161
	cb   r2, @LC91
	jne  L168
	jmp  L202
L162
	mov  r4, r5
	ai   r5, >B
	clr  r4
L169
	mov  r15, r1
	a    r4, r1
	movb *r1, r3
	movb @LC102, r1
	ab   r3, r1
	cb   r1, @LC117
	jh  L164
	movb @LC103, r2
	ab   r2, r3
L164
	mov  r5, r1
	a    r4, r1
	movb *r1, r2
	movb @LC102, r1
	ab   r2, r1
	cb   r1, @LC117
	jh  L165
	movb @LC103, r1
	ab   r1, r2
L165
	cb   r3, r2
	jeq  L166
	cb   r3, r2
	jgt  L168
	jeq  L168
	jmp  L202
L166
	inc  r4
	movb r3, r0
	jne  L169
	jmp  L168
L202
	movb r12, r14
	jmp  L201
L168
	movb @LC91, r8
	ab   r12, r8
L201
	cb   r8, r14
	jhe  JMP_10
	b    @L170
JMP_10
	mov  r6, @>4(r10)
	mov  r7, @>6(r10)
	movb r9, r2
	jmp  L171
L172
	movb r2, r1
	srl  r1, 8
	ai   r1, order
	movb @>FFFF(r1), *r1
	seto r4
	ab   r4, r2
L171
	cb   r2, r8
	jh  L172
	movb r8, r1
	srl  r1, 8
	movb r9, @order(r1)
	movb @LC91, r1
	ab   r9, r1
	movb r1, @n_ent
L200
	li   r2, dir_next
	bl   *r2
	cb   r1, @LC91
	jne  JMP_11
	b    @L173
JMP_11
	b    @L174
L193
	mov  @>8(r10), r3
	movb *r3, r3
	movb r3, @>A(r10)
	movb r3, r14
	srl  r14, 8
	li   r4, >32
	mpy  r4, r14
	mov  r15, r1
	ai   r1, ent
	mov  r1, r2
	ai   r2, >B
	mov  r2, @>12(r10)
	cb   @>8(r1), @LC111
	jle  JMP_12
	b    @L175
JMP_12
	b    @L176
L192
	seto r3
	ab   r3, r9
	movb r9, r2
	srl  r2, 8
	movb @order(r2), r12
	srl  r12, 8
	li   r4, >32
	mpy  r4, r12
	mov  r13, r6
	ai   r6, ent
	clr  r3
	jmp  L177
L178
	movb @LC91, r2
	ab   r2, r3
L177
	movb r3, r2
	srl  r2, 8
	a    r1, r2
	movb @>B(r2), r0
	jne  L178
	seto r8
	ab   r3, r8
	cb   @>8(r6), @LC111
	jle  L179
	mov  r6, r2
	ai   r2, >B
	mov  @>12(r10), r7
	mov  r12, @>E(r10)
	mov  r13, @>10(r10)
	mov  r14, r13
	jmp  L180
L184
	movb @>FFFF(r7), r4
	movb @LC102, r2
	ab   r4, r2
	cb   r2, @LC117
	jh  L181
	movb @LC103, r2
	ab   r2, r4
L181
	movb @>FFFF(r15), r3
	movb @LC102, r2
	ab   r3, r2
	cb   r2, @LC117
	jh  L182
	movb @LC103, r2
	ab   r2, r3
L182
	cb   r4, r3
	jne  L203
	mov  r15, r2
L180
	inc  r7
	movb *r7, r5
	jeq  L183
	mov  r2, r15
	inc  r15
	movb *r15, r0
	jne  L184
L183
	mov  r13, r14
	mov  r13, r15
	mov  @>10(r10), r3
	mov  r3, r13
	cb   r5, @>1(r2)
	jne  L179
	jmp  L206
L203
	mov  r13, r14
	mov  r13, r15
	mov  @>10(r10), r3
	mov  r3, r13
L179
	mov  r1, r7
	clr  r5
	jmp  L186
L206
	movb @LC91, @>A(r6)
	jmp  L187
L191
	movb @LC91, r2
	ab   r2, r5
L186
	cb   r5, r8
	jhe  L188
	movb @>B(r7), r4
	movb @LC102, r2
	ab   r4, r2
	cb   r2, @LC117
	jh  L189
	movb @LC103, r3
	ab   r3, r4
L189
	movb @>B(r6), r3
	movb @LC102, r2
	ab   r3, r2
	cb   r2, @LC117
	jh  L190
	movb @LC103, r2
	ab   r2, r3
L190
	inc  r6
	inc  r7
	cb   r4, r3
	jeq  L191
	jmp  L176
L175
	movb *r10, r9
L188
	movb r9, r0
	jeq  JMP_13
	b    @L192
JMP_13
	jmp  L176
L187
	movb @>4(r10), r3
	movb @LC91, r4
	ab   r4, r3
	movb r3, @>4(r10)
	mov  @>8(r10), r1
	inc  r1
	mov  r1, @>8(r10)
L136
	cb   @>4(r10), @>14(r10)
	jeq  JMP_14
	b    @L193
JMP_14
	movb @>15(r10), r1
	movb *r10, @n_order
	cb   r1, @LC97
	jne  L194
	li   r1, LC115
	jmp  L205
L194
	movb @full, r0
	jeq  L196
	li   r1, LC116
L205
	ai   r10, >16
	mov  *r10+, r11
	mov  *r10+, r9
	mov  *r10+, r12
	mov  *r10+, r13
	mov  *r10+, r14
	mov  *r10+, r15
	b    @message
L176
	movb *r10, r2
	srl  r2, 8
	movb @>A(r10), @order(r2)
	movb *r10, r4
	movb @LC91, r1
	ab   r1, r4
	movb r4, *r10
	jmp  L187
L196
	ai   r10, >16
	mov  *r10+, r11
	mov  *r10+, r9
	mov  *r10+, r12
	mov  *r10+, r13
	mov  *r10+, r14
	mov  *r10+, r15
	b    *r11
	.size	read_dir, .-read_dir
LC121
	byte	16
LC122
	byte	1
	even
load_secs
	ai   r10, >FFF4
	mov  r10, r0
	mov  r11, *r0+
	mov  r9, *r0+
	mov  r12, *r0+
	mov  r13, *r0+
	mov  r14, *r0+
	mov  r15, *r0
	mov  r1, r13
	movb r2, r14
	movb r2, r1
	srl  r1, 8
	mov  r1, @>7808
	movb @LC121, r12
	li   r15, >8000
	li   r9, file_next
	jmp  L208
L213
	mov  r15, r1
	bl   *r9
	movb r1, r0
	jeq  L209
	movb @LC122, r1
	jmp  L210
L209
	seto r1
	ab   r1, r12
	jeq  L211
	ai   r15, >200
	jmp  L212
L211
	movb @LC122, r1
	ab   r1, r14
	movb r14, r1
	srl  r1, 8
	mov  r1, @>7808
	movb @LC121, r12
	li   r15, >8000
L212
	dec  r13
L208
	mov  r13, r0
	jne  L213
	clr  r1
L210
	mov  *r10+, r11
	mov  *r10+, r9
	mov  *r10+, r12
	mov  *r10+, r13
	mov  *r10+, r14
	mov  *r10+, r15
	b    *r11
	.size	load_secs, .-load_secs
	even
load
	ai   r10, >FFF8
	mov  r10, r0
	mov  r11, *r0+
	mov  r12, *r0+
	mov  r14, *r0+
	mov  r15, *r0
	mov  r3, r12
	mov  r4, r14
	movb r5, r15
	bl   @file_open
	mov  r14, r6
	ai   r6, >1FF
	li   r1, >1
	c    r6, r14
	jl  L216
	clr  r1
L216
	a    r12, r1
	sla  r1, >7
	mov  r6, r4
	srl  r4, >9
	movb r15, r2
	soc  r4, r1
	mov  *r10+, r11
	mov  *r10+, r12
	mov  *r10+, r14
	mov  *r10+, r15
	b    @load_secs
	.size	load, .-load
LC124
	text '994AROM.BIN'
	byte 0
LC125
	text '994AGROM.BIN'
	byte 0
LC126
	text 'SPCHROM.BIN'
	byte 0
LC127
	byte	22
LC128
	byte	62
LC129
	byte	16
LC130
	byte	17
LC131
	byte	1
	even
LC132
	data	32768
	even
LC133
	data	8192
	even
load_system
	ai   r10, >FFF4
	mov  r10, r0
	mov  r11, *r0+
	mov  r9, *r0+
	mov  r12, *r0+
	mov  r13, *r0+
	mov  r14, *r0+
	mov  r15, *r0
	ai   r10, >FFF6
	bl   @dir_open
	clr  r14
	mov  r14, @>2(r10)
	mov  r14, *r10
	mov  r14, r9
	mov  r14, r13
	mov  r14, r12
	mov  r14, @>4(r10)
	mov  r14, @>6(r10)
	b    @L239
L226
	movb @de+8, r1
	swpb r1 ; andhi extend op1
	andi r1, >10
	jeq  JMP_15
	b    @L239
JMP_15
	li   r2, LC124
	li   r1, de+9
	li   r3, same
	bl   *r3
	movb r1, r0
	jeq  L220
	mov  @de+4, r0
	jne  L220
	c    @de+6, @LC133
	jne  L220
	mov  @de, @>4(r10)
	mov  @de+2, @>6(r10)
L220
	li   r2, LC125
	li   r1, de+9
	li   r3, same
	bl   *r3
	movb r1, r0
	jeq  L221
	mov  @de+4, r3
	mov  @de+6, r15
	mov  r3, r0
	jne  L221
	ci   r15, >57FF
	jle  L221
	ci   r15, >6000
	jh  L221
	mov  @de, r13
	mov  @de+2, r12
	jmp  L224
L221
	mov  *r10, r3
	mov  r9, r15
L224
	li   r2, LC126
	li   r1, de+9
	mov  r3, @>8(r10)
	li   r4, same
	bl   *r4
	mov  @>8(r10), r3
	movb r1, r0
	jeq  L225
	mov  @de+4, r0
	jne  L225
	c    @de+6, @LC132
	jne  L225
	mov  @de, r14
	mov  @de+2, @>2(r10)
L225
	mov  r3, *r10
	mov  r15, r9
L239
	li   r2, dir_next
	bl   *r2
	cb   r1, @LC131
	jne  JMP_16
	b    @L226
JMP_16
	mov  @>4(r10), r1
	mov  @>6(r10), r3
	soc  r3, r1
	jeq  L227
	mov  r13, r1
	soc  r12, r1
	jeq  L227
	mov  @>2(r10), r1
	soc  r14, r1
	jeq  L228
	mov  r14, r1
	mov  @>2(r10), r2
	bl   @file_open
	li   r14, load_secs
	movb @LC127, r2
	li   r1, >20
	bl   *r14
	movb r1, r0
	jne  L227
	movb @LC128, r2
	li   r1, >20
	bl   *r14
	movb r1, r0
	jne  L227
L228
	li   r14, load
	movb @LC129, r5
	clr  r3
	li   r4, >2000
	mov  @>4(r10), r1
	mov  @>6(r10), r2
	bl   *r14
	movb r1, r0
	jeq  L229
	clr  r1
	jmp  L230
L229
	movb @LC130, r5
	mov  *r10, r3
	mov  r9, r4
	mov  r13, r1
	mov  r12, r2
	bl   *r14
	clr  r2
	movb r1, r0
	jne  L231
	li   r2, >1
L231
	mov  r2, r1
L230
	swpb r1
	jmp  L232
L227
	clr  r1
L232
	ai   r10, >A
	mov  *r10+, r11
	mov  *r10+, r9
	mov  *r10+, r12
	mov  *r10+, r13
	mov  *r10+, r14
	mov  *r10+, r15
	b    *r11
	.size	load_system, .-load_system
LC134
	text 'AMSPAGE.DAT'
	byte 0
LC135
	byte	1
	even
LC136
	data	7
	even
find_ams
	ai   r10, >FFF6
	mov  r10, r0
	mov  r11, *r0+
	mov  r12, *r0+
	mov  r13, *r0+
	mov  r14, *r0+
	mov  r15, *r0
	mov  r1, r15
	mov  r2, r14
	bl   @dir_open
	li   r13, dir_next
	li   r12, same
	jmp  L249
L244
	movb @de+8, r1
	swpb r1 ; andhi extend op1
	andi r1, >10
	jne  L249
	c    @de+4, @LC136
	jle  L249
	li   r2, LC134
	li   r1, de+9
	bl   *r12
	movb r1, r0
	jeq  L249
	movb @de+8, r1
	swpb r1 ; andhi extend op1
	andi r1, >1
	jne  L245
	mov  @de+4, r3
	mov  r3, r6
	sla  r6, >7
	mov  @de+6, r4
	srl  r4, >9
	li   r5, ams_file+12
	srl  r3, >9
	soc  r6, r4
	mov  @de, r1
	mov  @de+2, r2
	bl   @file_whole
	movb r1, r0
	jeq  L245
	li   r3, ams_file
	mov  r15, @ams_file
	mov  r14, @>2(r3)
	mov  @de, @ams_file+4
	mov  @de+2, @>6(r3)
	mov  @de+4, @ams_file+8
	mov  @de+6, @>A(r3)
	jmp  L245
L249
	bl   *r13
	cb   r1, @LC135
	jne  JMP_17
	b    @L244
JMP_17
L245
	mov  *r10+, r11
	mov  *r10+, r12
	mov  *r10+, r13
	mov  *r10+, r14
	mov  *r10+, r15
	b    *r11
	.size	find_ams, .-find_ams
LC141
	text 'Reading the card...'
	byte 0
LC143
	text 'No SD card'
	byte 0
LC144
	text 'The SD card doesn''t answer'
	byte 0
LC145
	text 'The card isn''t FAT16 or FAT32'
	byte 0
LC146
	text 'TI99'
	byte 0
LC147
	text 'The cartridge''s file isn''t there'
	byte 0
LC148
	text 'The card was out: better [Reset]'
	byte 0
LC149
	text '994AROM.BIN, 994AGROM.BIN not found'
	byte 0
LC138
	byte	1
LC139
	byte	8
LC150
	byte	2
LC151
	byte	4
	even
mount
	ai   r10, >FFF4
	mov  r10, r0
	mov  r11, *r0+
	mov  r9, *r0+
	mov  r12, *r0+
	mov  r13, *r0+
	mov  r14, *r0+
	mov  r15, *r0
	ai   r10, >FFF4
	mov  @>7804, r1
	srl  r1, >5
	mov  r1, r13
	swpb r13
	andi r13, >100
	li   r1, LC141
	bl   @message
	clr  r1
	movb r1, @n_order
	movb r1, @n_ent
	movb r1, @depth
	clr  @dir_clus
	clr  @dir_clus+2
	movb r1, @top
	movb r1, @cursor
	movb r1, @mounted
	movb r13, r0
	jeq  L251
	movb @LC138, r14
	li   r15, dsk_eject
L252
	movb r14, r1
	bl   *r15
	movb @LC138, r2
	ab   r2, r14
	cb   r14, @LC151
	jne  L252
L251
	bl   @fat_mount
	movb r1, r0
	jeq  L253
	cb   r1, @LC138
	jne  L254
	mov  @>7804, r1
	andi r1, >40
	jne  L255
	li   r1, LC143
	jmp  L256
L255
	li   r1, LC144
	jmp  L256
L254
	cb   r1, @LC150
	jeq  L257
	li   r1, LC145
	jmp  L256
L257
	li   r1, LC115
L256
	ai   r10, >C
	mov  *r10+, r11
	mov  *r10+, r9
	mov  *r10+, r12
	mov  *r10+, r13
	mov  *r10+, r14
	mov  *r10+, r15
	b    @message
L253
	movb @LC138, @mounted
	li   r3, dir_open
	movb @sys_ok, r0
	jne  L258
	clr  r1
	mov  r1, r2
	bl   *r3
	li   r12, dir_next
	li   r15, same
	jmp  L290
L261
	movb @de+8, r2
	swpb r2 ; andhi extend op1
	andi r2, >10
	jeq  L290
	li   r2, LC146
	li   r1, de+9
	bl   *r15
	movb r1, r0
	jeq  L290
	mov  @de, @dir_clus+4
	mov  @de+2, @dir_clus+6
	movb r14, @depth
	jmp  L260
L290
	bl   *r12
	movb r1, r14
	cb   r14, @LC138
	jeq  L261
L260
	movb @depth, r0
	jeq  L262
	mov  @dir_clus+4, r1
	mov  @dir_clus+6, r2
	bl   @load_system
	movb r1, @sys_ok
L262
	movb @sys_ok, r0
	jne  L263
	clr  r1
	mov  r1, r2
	bl   @load_system
	movb r1, @sys_ok
	jmp  L263
L258
	clr  r1
	mov  r1, r2
	bl   *r3
	li   r12, dir_next
	li   r15, same
	jmp  L291
L265
	movb @de+8, r2
	swpb r2 ; andhi extend op1
	andi r2, >10
	jeq  L291
	li   r2, LC146
	li   r1, de+9
	bl   *r15
	movb r1, r0
	jeq  L291
	mov  @de, @dir_clus+4
	mov  @de+2, @dir_clus+6
	movb r14, @depth
	jmp  L263
L291
	bl   *r12
	movb r1, r14
	cb   r14, @LC138
	jeq  L265
L263
	movb r13, r0
	jne  L266
	movb @started, r0
	jeq  JMP_18
	b    @L267
JMP_18
L266
	li   r14, seat+12
	movb @LC138, r12
	clr  r15
	li   r9, >26
	movb r12, r7
	movb r13, @>4(r10)
	mov  @>8(r10), r2
	mov  r2, r13
L274
	movb *r14, r0
	jne  JMP_19
	b    @L268
JMP_19
	clr  r8
	movb r8, *r14
	mov  @>FFFC(r14), r5
	mov  @>FFFE(r14), r6
	mov  @>FFF8(r14), r3
	mov  @>FFFA(r14), r4
	mov  @>FFF4(r14), r1
	mov  @>FFF6(r14), r2
	mov  r7, @>A(r10)
	li   r8, find
	bl   *r8
	mov  @>A(r10), r7
	movb r1, r0
	jeq  L268
	mov  r15, r12
	mpy  r9, r12
	mov  r13, r4
	ai   r4, disk
	li   r5, de+9
	clr  r3
	jmp  L269
L272
	movb @LC138, r1
	ab   r1, r3
	inc  r4
	inc  r5
	cb   r3, @LC139
	jeq  L270
L269
	movb *r4, r1
	jeq  L271
	cb   *r5, r1
	jeq  L272
L271
	srl  r3, 8
	mov  r15, r1
	mov  @>2(r10), r2
	mpy  r9, r1
	mov  r1, *r10
	mov  r2, @>2(r10)
	a    r3, r2
	cb   @de+9(r3), @disk(r2)
	jne  L268
L270
	movb @de+8, r6
	andi r6, >100
	mov  @de+4, r4
	mov  @de+6, r5
	mov  @de, r2
	mov  @de+2, r3
	movb r7, r1
	mov  r7, @>A(r10)
	li   r8, dsk_insert
	bl   *r8
	clr  r2
	movb r2, *r14
	mov  @>A(r10), r7
	movb r1, r0
	jne  L268
	movb @LC138, *r14
L268
	inc  r15
	movb @LC138, r1
	ab   r1, r7
	ai   r14, >E
	ci   r15, >3
	jeq  JMP_20
	b    @L274
JMP_20
	movb @>4(r10), r13
L267
	movb @ams_mode, r0
	jne  L275
	li   r2, ams_file+8
	clr  @ams_file+8
	clr  @>2(r2)
	clr  @ams_file+12
	clr  @>6(r2)
	movb @depth, r0
	jeq  L276
	mov  @dir_clus+4, r1
	mov  @dir_clus+6, r2
	bl   @find_ams
L276
	mov  @ams_file+8, r1
	soc  @ams_file+10, r1
	jne  L277
	mov  r1, r2
	bl   @find_ams
	jmp  L277
L275
	li   r1, ams_file
	bl   @gone
	movb r1, r0
	jeq  L277
	clr  @ams_file+12
	clr  @ams_file+14
L277
	li   r1, LC33
	bl   @message
	movb r13, r0
	jne  JMP_21
	b    @L278
JMP_21
	mov  @cart_has, r0
	jeq  L278
	li   r14, gone
	li   r1, crom
	bl   *r14
	movb r1, r0
	jne  L279
	li   r1, cgrom
	bl   *r14
	movb r1, r0
	jne  L279
	li   r1, cee
	bl   *r14
	movb r1, r0
	jeq  L280
L279
	bl   @remove_cart
	clr  r2
	movb r2, @started
	li   r1, LC147
	jmp  L293
L280
	mov  @>7804, r1
	clr  @>781C
	mov  @>780E, r1
	mov  @>780E, r1
	mov  @>780E, r1
	mov  @>780E, r1
	mov  @>780E, r1
	mov  @>780E, r1
	mov  @cart_has, @>781C
	movb @started, r0
	jeq  L278
	mov  @crom+8, r1
	soc  @crom+10, r1
	jne  L281
	mov  @cgrom+8, r1
	soc  @cgrom+10, r1
	jeq  L278
L281
	li   r1, LC148
L293
	bl   @message
L278
	movb @sys_ok, r0
	jne  L282
	li   r1, LC149
	bl   @message
L282
	ai   r10, >C
	mov  *r10+, r11
	mov  *r10+, r9
	mov  *r10+, r12
	mov  *r10+, r13
	mov  *r10+, r14
	mov  *r10+, r15
	b    @read_dir
	.size	mount, .-mount
LC152
	text 'In pieces on the card: copy it again'
	byte 0
LC153
	byte	1
	even
paged
	ai   r10, >FFF8
	mov  r10, r0
	mov  r11, *r0+
	mov  r12, *r0+
	mov  r14, *r0+
	mov  r15, *r0
	mov  r1, r15
	mov  r2, r14
	mov  r1, r5
	ai   r5, >C
	mov  @>4(r2), r3
	mov  @>6(r2), r4
	mov  r4, r1
	ai   r1, >1FF
	li   r2, >1
	c    r1, r4
	jl  L295
	clr  r2
L295
	a    r2, r3
	mov  r3, r2
	sla  r2, >7
	mov  r1, r4
	srl  r4, >9
	srl  r3, >9
	soc  r2, r4
	mov  *r14, r1
	mov  @>2(r14), r2
	bl   @file_whole
	movb r1, r12
	jne  L296
	bl   @remove_cart
	li   r1, LC152
	bl   @message
	movb r12, r1
	jmp  L297
L296
	movb @depth, r1
	srl  r1, 8
	sla  r1, >2
	ai   r1, dir_clus
	mov  *r1, *r15
	mov  @>2(r1), @>2(r15)
	mov  *r14, @>4(r15)
	mov  @>2(r14), @>6(r15)
	mov  @>4(r14), @>8(r15)
	mov  @>6(r14), @>A(r15)
	movb @LC153, r1
L297
	mov  *r10+, r11
	mov  *r10+, r12
	mov  *r10+, r14
	mov  *r10+, r15
	b    *r11
	.size	paged, .-paged
	even
ams_clean
	ai   r10, >FFF8
	mov  r10, r0
	mov  r11, *r0+
	mov  r12, *r0+
	mov  r14, *r0+
	mov  r15, *r0
	movb r1, r14
	srl  r14, 8
	movb @ams_page_in(r14), r15
	mov  r14, @>7862
	mov  @>7860, r1
	jlt  L300
	li   r1, >1
	jmp  L301
L300
	mov  r14, r1
	srl  r1, >1
	mov  r1, @>7808
	mov  r14, r1
	andi r1, >1
	jne  L302
	li   r3, >8000
	jmp  L303
L302
	li   r3, >9000
L303
	movb r15, r12
	srl  r12, 8
	mov  r12, r4
	sla  r4, >3
	mov  @ams_file+12, r5
	mov  r4, r2
	a    @ams_file+14, r2
	li   r1, >1
	c    r2, r4
	jl  L304
	clr  r1
L304
	a    r5, r1
	bl   @sd_write8
	movb r1, r0
	jeq  L305
	clr  r1
	jmp  L301
L305
	movb r15, r2
	srl  r2, 8
	srl  r2, >3
	movb r15, r3
	srl  r3, 8
	andi r3, >7
	li   r1, >1
	mov  r1, r4
	mov  r3, r0
	andi r0,15
	jeq  $+4
	sla  r4, 0
	mov  r4, r3
	swpb r3
	socb @ams_saved(r2), r3
	movb r3, @ams_saved(r2)
	sla  r14, >8
	soc  r12, r14
	mov  r14, @>7860
L301
	mov  *r10+, r11
	mov  *r10+, r12
	mov  *r10+, r14
	mov  *r10+, r15
	b    *r11
	.size	ams_clean, .-ams_clean
LC154
	byte	1
LC155
	byte	32
LC157
	byte	-8
LC158
	byte	5
	even
ams_pages
	ai   r10, >FFF4
	mov  r10, r0
	mov  r11, *r0+
	mov  r9, *r0+
	mov  r12, *r0+
	mov  r13, *r0+
	mov  r14, *r0+
	mov  r15, *r0
	mov  @ams_file+12, r1
	soc  @ams_file+14, r1
	jne  JMP_22
	b    @L308
JMP_22
	mov  @>7804, r12
	andi r12, >20
	jeq  JMP_23
	b    @L308
JMP_23
	movb @LC157, r9
L323
	mov  r12, r13
	sla  r13, >1
	ai   r13, >7844
	mov  *r13, r14
	mov  r12, r1
	swpb r1
	cb   r1, @LC154
	jle  L309
	cb   r9, @LC158
	jle  JMP_24
	b    @L310
JMP_24
L309
	mov  r14, r1
	andi r1, >2000
	jeq  JMP_25
	b    @L310
JMP_25
	swpb r14
	cb   @ams_mode, @LC154
	jne  L311
	andi r14, >7F00
L311
	li   r1, ams_page_in
	clr  r15
	jmp  L312
L314
	movb @LC154, r2
	ab   r2, r15
	inc  r1
	cb   r15, @LC155
	jeq  L313
L312
	cb   *r1, r14
	jne  L314
	b    @L315
L313
	li   r4, ams_pick
	bl   *r4
	movb r1, r15
	li   r2, ams_clean
	bl   *r2
	mov  r1, r0
	jne  JMP_26
	b    @L308
JMP_26
	movb r14, r1
	srl  r1, 8
	srl  r1, >3
	movb @ams_saved(r1), r1
	srl  r1, 8
	movb r14, r2
	srl  r2, 8
	andi r2, >7
	mov  r2, r0
	andi r0,15
	jeq  $+4
	sra  r1, 0
	andi r1, >1
	movb r15, r2
	srl  r2, 8
	mov  r1, r0
	jne  L316
	mov  r2, r1
	srl  r1, >1
	mov  r1, @>7808
	andi r2, >1
	jne  L317
	li   r1, >8000
	jmp  L318
L317
	li   r1, >9000
L318
	clr  r3
	li   r2, >800
	bl   @fill
	jmp  L319
L316
	mov  r2, r1
	srl  r1, >1
	mov  r1, @>7808
	andi r2, >1
	jne  L320
	li   r3, >8000
	jmp  L321
L320
	li   r3, >9000
L321
	movb r14, r4
	srl  r4, >5
	andi r4, >FFF8
	mov  @ams_file+12, r5
	mov  r4, r2
	a    @ams_file+14, r2
	li   r1, >1
	c    r2, r4
	jl  L322
	clr  r1
L322
	a    r5, r1
	li   r4, sd_read8
	bl   *r4
	movb r1, r0
	jne  L308
L319
	movb r15, r1
	srl  r1, 8
	movb r14, @ams_page_in(r1)
	mov  r1, r2
	sla  r2, >8
	srl  r14, 8
	soc  r14, r2
	mov  r2, @>7860
	inc  r1
	swpb r1
	andi r1, >1F00
	movb r1, @ams_hand
L315
	ori  r15, >2000
	srl  r15, 8
	mov  r15, *r13
L310
	inc  r12
	movb @LC154, r1
	ab   r1, r9
	ci   r12, >E
	jeq  JMP_27
	b    @L323
JMP_27
	bl   @ams_pick
	bl   @ams_clean
	mov  @cart_has, r1
	andi r1, >6
	jeq  L328
	bl   @sd_ready
L328
	li   r1, >1
	jmp  L325
L308
	clr  r1
L325
	mov  *r10+, r11
	mov  *r10+, r9
	mov  *r10+, r12
	mov  *r10+, r13
	mov  *r10+, r14
	mov  *r10+, r15
	b    *r11
	.size	ams_pages, .-ams_pages
LC173
	text 'The cartridge wasn''t read: [Reset]'
	byte 0
LC174
	text 'AMS memory: the card isn''t there'
	byte 0
LC182
	text 'Read-only: write protected'
	byte 0
LC183
	text 'Not a disk: up to 400K'
	byte 0
LC184
	text 'In too many pieces: copy it again'
	byte 0
LC188
	text 'Inverted ROMs (3, 9) are not supported'
	byte 0
LC189
	text 'GROM over 128K'
	byte 0
LC190
	text 'ROM over 512M'
	byte 0
LC191
	text 'Too big for ROMs C and D'
	byte 0
LC192
	text 'Loading...'
	byte 0
LC198
	text 'Not a cartridge ROM'
	byte 0
LC201
	text 'Loaded: [Reset] starts it'
	byte 0
LC202
	text 'Can''t read the file'
	byte 0
LC203
	text 'Loaded: ESC starts it'
	byte 0
LC204
	text 'Removed: now [Reset] or ESC'
	byte 0
LC205
	text 'No AMSPAGE.DAT (1M, in one piece)'
	byte 0
LC206
	text 'Changes at the next start or [Reset]'
	byte 0
LC207
	text 'The AMS memory is lost: [Reset]'
	byte 0
LC208
	text 'AMS memory: put the card back'
	byte 0
LC161
	byte	1
LC162
	byte	37
LC163
	byte	3
LC164
	byte	8
LC166
	byte	2
LC170
	byte	22
LC171
	byte	62
LC175
	byte	4
LC176
	byte	5
LC177
	byte	-12
LC178
	byte	12
LC179
	byte	-49
LC181
	byte	-2
LC185
	byte	-5
LC186
	byte	-97
LC187
	byte	-32
LC193
	byte	25
LC194
	byte	60
LC195
	byte	24
LC197
	byte	30
LC200
	byte	31
LC210
	byte	17
LC211
	byte	-18
LC212
	byte	18
LC213
	byte	-19
	even
LC220
	data	15
LC221
	byte	170
LC222
	byte	9
	even
LC223
	data	512
LC224
	byte	255
	even
LC225
	data	8192
LC226
	byte	10
LC227
	byte	6
LC228
	byte	7
LC229
	byte	51
LC230
	byte	48
LC231
	byte	19
	even
LC232
	data	14650
	even
LC233
	data	21577
LC234
	byte	210
LC235
	byte	49
LC236
	byte	14
LC237
	byte	-16
	even
	def	menu
menu
	ai   r10, >FFF4
	mov  r10, r0
	mov  r11, *r0+
	mov  r9, *r0+
	mov  r12, *r0+
	mov  r13, *r0+
	mov  r14, *r0+
	mov  r15, *r0
	ai   r10, >FFDE
	mov  @>7814, r1
	swpb r1
	movb r1, *r10
	movb r1, r14
	srl  r14, 8
	mov  r14, r3
	andi r3, >10
	jne  JMP_28
	b    @L330
JMP_28
	li   r1, >17
	mov  r1, @>780A
	movb @>BD01, r13
	movb r13, r3
	inv  r3
	cb   r3, @>BD02
	jeq  JMP_29
	b    @L331
JMP_29
	cb   r13, @LC235
	jeq  L332
	cb   r13, @LC234
	jeq  JMP_30
	b    @L331
JMP_30
L332
	cb   @>BD00, @LC200
	jle  JMP_31
	b    @L331
JMP_31
	movb @>BD04, r3
	cb   r3, @LC236
	jle  JMP_32
	b    @L331
JMP_32
	srl  r3, 8
	mov  r3, r4
	srl  r4, >3
	sla  r3, >D
	c    @cgrom+8, r4
	jh  L516
	c    @cgrom+8, r4
	jeq  JMP_33
	b    @L331
JMP_33
	c    @cgrom+10, r3
	jh  JMP_34
	b    @L331
JMP_34
L516
	mov  @cgrom+12, r6
	mov  @cgrom+14, r5
	mov  r6, r3
	soc  r5, r3
	jne  L334
	movb @LC166, r4
	b    @L335
L334
	movb @>BD00, r4
	srl  r4, 8
	srl  r4, >1
	movb @>BD04, r3
	srl  r3, 8
	sla  r3, >4
	a    r3, r4
	mov  r4, r15
	a    r5, r15
	li   r3, >1
	c    r15, r4
	jl  L336
	clr  r3
L336
	mov  r3, r12
	a    r6, r12
	li   r3, >BE00
	mov  r12, r1
	mov  r15, r2
	bl   @sd_read
	movb r1, r0
	jeq  JMP_35
	b    @L331
JMP_35
	movb @>BD00, r3
	swpb r3 ; andhi extend op1
	andi r3, >1
	jne  L337
	li   r7, >BE00
	jmp  L338
L337
	li   r7, >BF00
L338
	clr  r5
L341
	mov  r5, r1
	swpb r1
	srl  r1, 8
	mov  r7, r2
	a    r1, r2
	cb   r13, @LC235
	jne  L339
	seto r1
	jmp  L340
L339
	movb @>BC00(r1), r1
	movb *r2, r0
	inv  r0
	szcb r0, r1
L340
	movb r1, *r2
	inc  r5
	ci   r5, >100
	jne  L341
	li   r3, >BE00
	mov  r12, r1
	mov  r15, r2
	bl   @sd_write
	movb r1, r0
	jne  L342
	movb r1, r4
	jmp  L343
L342
	movb @LC163, r4
L343
	mov  @>7804, r3
	clr  @>781C
	mov  @>780E, r3
	mov  @>780E, r3
	mov  @>780E, r3
	mov  @>780E, r3
	mov  @>780E, r3
	mov  @>780E, r3
	mov  @cart_has, @>781C
	jmp  L335
L331
	movb @LC163, r4
L335
	movb r4, @>BD03
	cb   r13, @LC234
	jne  L330
	seto r3
	li   r2, >80
	li   r1, >BC00
	bl   @fill
L330
	mov  r14, r3
	andi r3, >8
	jeq  L344
	mov  @cee+8, r3
	soc  @cee+10, r3
	jeq  L344
	mov  @cee+12, r3
	soc  @cee+14, r3
	jeq  L344
	mov  @>7804, r3
	andi r3, >20
	jne  L344
	li   r2, >18
	mov  r2, @>7808
	movb @LC164, r12
	li   r13, >8000
	clr  r15
	li   r9, sd_write
L346
	movb r15, r4
	srl  r4, 8
	mov  @cee+12, r5
	mov  r4, r2
	a    @cee+14, r2
	li   r1, >1
	c    r2, r4
	jl  L345
	clr  r1
L345
	mov  r13, r3
	a    r5, r1
	bl   *r9
	ai   r13, >200
	movb @LC161, r5
	ab   r5, r15
	seto r6
	ab   r6, r12
	jne  L346
L344
	mov  r14, r3
	andi r3, >1
	jeq  L347
	bl   @dsk_call
L347
	mov  r14, r2
	andi r2, >20
	jeq  L348
	bl   @ams_pages
	mov  r1, r0
	jne  L348
	movb @LC161, @ams_fail
	movb *r10, r1
	ori  r1, >200
	jmp  L349
L348
	movb *r10, r1
L349
	srl  r1, 8
	andi r1, >6
	jne  JMP_36
	b    @L351
JMP_36
	movb *r10, r14
	andi r14, >400
	clr  @>7814
	movb r14, r0
	jeq  L352
	clr  r1
	movb r1, @started
	bl   @clear_ram
	li   r15, clear_pages
	movb @LC166, r2
	movb @LC170, r1
	bl   *r15
	movb @LC166, r2
	movb @LC171, r1
	bl   *r15
	bl   @remove_cart
	bl   @dsk_init
	c    @magic, @LC233
	jne  L517
	c    @magic+2, @LC232
	jeq  L352
L517
	li   r2, >5449
	mov  r2, @magic
	li   r5, >393A
	mov  r5, @magic+2
	clr  r6
	movb r6, @seat+12
	movb r6, @seat+26
	movb r6, @seat+40
	movb r6, @ams_want
L352
	clr  r8
	movb r8, @new_cart
	li   r1, LC33
	mov  r1, @msg
	bl   @show_all
	li   r2, >1
	mov  r2, @>780C
	bl   @key_flush
	movb r14, r0
	jne  L354
	movb @mounted, r0
	jeq  L354
	mov  @>7804, r1
	andi r1, >20
	jeq  L355
L354
	bl   @mount
	bl   @show_all
L355
	mov  @>7804, r1
	andi r1, >10
	jeq  L356
	mov  @>7804, r1
	clr  @>781C
	mov  @>780E, r1
	mov  @>780E, r1
	mov  @>780E, r1
	mov  @>780E, r1
	mov  @>780E, r1
	mov  @>780E, r1
	mov  @cart_has, @>781C
	li   r1, LC173
	bl   @message
L356
	movb @ams_fail, r0
	jeq  L538
	li   r1, LC174
	bl   @message
L538
	movb @mounted, r0
	jeq  L358
	mov  @>7804, r1
	andi r1, >20
	jeq  L358
	clr  r5
	movb r5, @mounted
	movb @LC161, r14
L359
	movb r14, r1
	li   r6, dsk_eject
	bl   *r6
	movb @LC161, r8
	ab   r8, r14
	cb   r14, @LC175
	jne  L359
	clr  r1
	movb r1, @n_order
	movb r1, @n_ent
	movb r1, @top
	movb r1, @cursor
	li   r1, LC143
	bl   @message
	bl   @show_info
	bl   @show_list
L358
	movb @mounted, r0
	jne  L360
	mov  @>7804, r1
	andi r1, >60
	ci   r1, >60
	jne  L360
	mov  @>780E, r1
	mov  r1, r2
	swpb r2
L361
	mov  @>780E, r1
	swpb r1
	sb   r2, r1
	cb   r1, @LC231
	jle  L361
	bl   @mount
	bl   @show_all
L360
	bl   @key_get
	movb r1, r4
	jeq  L538
	movb @cursor, *r10
	cb   r4, @LC164
	jne  JMP_37
	b    @L477
JMP_37
	cb   r4, @LC164
	jh  L376
	cb   r4, @LC175
	jne  JMP_38
	b    @L366
JMP_38
	cb   r4, @LC175
	jh  L377
	cb   r4, @LC166
	jne  JMP_39
	b    @L364
JMP_39
	cb   r4, @LC166
	jle  JMP_40
	b    @L365
JMP_40
	cb   r4, @LC161
	jeq  JMP_41
	b    @L362
JMP_41
	jmp  L565
L377
	cb   r4, @LC227
	jne  JMP_42
	b    @L368
JMP_42
	cb   r4, @LC227
	jle  JMP_43
	b    @L369
JMP_43
	b    @L539
L376
	cb   r4, @LC178
	jne  JMP_44
	b    @L373
JMP_44
	cb   r4, @LC178
	jh  L378
	cb   r4, @LC226
	jne  JMP_45
	b    @L372
JMP_45
	cb   r4, @LC226
	jle  JMP_46
	b    @L369
JMP_46
	b    @L566
L378
	cb   r4, @LC230
	jne  JMP_47
	b    @L374
JMP_47
	cb   r4, @LC230
	jhe  JMP_48
	b    @L362
JMP_48
	cb   r4, @LC229
	jle  JMP_49
	b    @L362
JMP_49
	b    @L567
L565
	movb *r10, r5
	jeq  L379
	seto r6
	ab   r6, r5
	jmp  L553
L379
	movb @LC175, r8
	ab   @n_order, r8
	b    @L555
L364
	movb *r10, r3
	srl  r3, 8
	inc  r3
	movb @LC176, r2
	ab   @n_order, r2
	srl  r2, 8
	c    r3, r2
	jgt  L381
	jeq  L381
	movb *r10, r1
	movb @LC161, r2
	ab   r2, r1
	movb r1, @cursor
	b    @L551
L381
	clr  r5
L553
	movb r5, @cursor
	b    @L551
L365
	cb   *r10, @LC178
	jle  L539
	movb *r10, r2
	movb @LC177, r6
	ab   r6, r2
	jmp  L554
L366
	movb @LC176, r4
	ab   @n_order, r4
	movb *r10, r3
	srl  r3, 8
	ai   r3, >C
	movb r4, r2
	srl  r2, 8
	c    r3, r2
	jgt  L384
	jeq  L384
	movb *r10, r2
	movb @LC178, r8
	ab   r8, r2
	jmp  L554
L384
	movb r4, r2
	seto r1
	ab   r1, r2
	jmp  L554
L539
	clr  r2
L554
	movb r2, @cursor
	b    @L551
L368
	movb @LC175, r5
	ab   @n_order, r5
	jmp  L553
L373
	cb   *r10, @LC175
	jle  L386
	movb *r10, @back
	clr  r8
	b    @L555
L386
	movb @n_order, r5
	jne  JMP_50
	b    @L551
JMP_50
	movb @LC176, r3
	ab   @top, r3
	movb r3, @cursor
	movb @back, r4
	cb   r4, r3
	jh  JMP_51
	b    @L551
JMP_51
	srl  r3, 8
	ai   r3, >B
	movb r4, r2
	srl  r2, 8
	c    r3, r2
	jgt  JMP_52
	jeq  JMP_52
	b    @L551
JMP_52
	movb @LC176, r2
	ab   r5, r2
	cb   r4, r2
	jl  JMP_53
	b    @L551
JMP_53
	movb r4, @cursor
	b    @L551
L372
	bl   @mount
	jmp  L547
L566
	movb @mounted, r0
	jne  JMP_54
	b    @L538
JMP_54
	movb @depth, r1
	jne  JMP_55
	b    @L538
JMP_55
	seto r2
	ab   r1, r2
	movb r2, @depth
	bl   @read_dir
	movb @LC176, @cursor
	clr  r6
	movb r6, @top
L547
	bl   @show_all
	b    @L538
L567
	movb @LC179, r8
	ab   r1, r8
	movb r8, @drive
	jmp  L546
L374
	movb @drive, r1
	movb r1, r2
	srl  r2, 8
	mov  r2, @>6(r10)
	li   r2, >94
	mov  @>6(r10), r5
	mov  @>8(r10), r6
	mpy  r2, r5
	mov  r5, @>6(r10)
	mov  r6, @>8(r10)
	mov  @dsk(r6), r0
	jeq  L389
	movb @LC161, r6
	ab   r6, r1
	li   r8, dsk_eject
	bl   *r8
L389
	movb @drive, r1
	srl  r1, 8
	mov  r1, r2
	a    r1, r2
	sla  r1, >4
	s    r2, r1
	clr  r2
	movb r2, @seat+12(r1)
	li   r1, LC33
	bl   @message
L546
	bl   @show_info
	b    @L538
L369
	cb   *r10, @LC175
	jh  JMP_56
	b    @L390
JMP_56
	movb *r10, r2
	srl  r2, 8
	ai   r2, order
	movb @>FFFB(r2), r2
	srl  r2, 8
	mov  r2, r5
	mov  @>C(r10), r6
	li   r8, >32
	mpy  r8, r5
	mov  r5, @>A(r10)
	mov  r6, @>C(r10)
	mov  r6, r14
	ai   r14, ent
	movb @>8(r14), r2
	cb   r2, @LC161
	jh  L391
	cb   r2, @LC161
	jne  L392
	seto r1
	ab   r1, @depth
	jmp  L393
L392
	movb @depth, r3
	movb r3, r2
	srl  r2, 8
	ci   r2, >6
	jgt  L393
	movb @LC161, r2
	ab   r3, r2
	movb r2, @depth
	srl  r2, >6
	andi r2, >FFFC
	ai   r2, dir_clus
	mov  *r14, *r2
	mov  @>2(r14), @>2(r2)
L393
	li   r1, LC33
	bl   @message
	bl   @read_dir
	movb @n_order, r0
	jne  L394
	clr  r2
	jmp  L395
L394
	movb @LC176, r2
L395
	movb r2, @cursor
	clr  r2
	movb r2, @top
	bl   @show_all
	b    @L551
L391
	movb @LC181, r5
	ab   r5, r2
	cb   r2, @LC161
	jle  JMP_57
	b    @L396
JMP_57
	li   r1, LC33
	bl   @message
	clr  r12
	cb   @>8(r14), @LC163
	jne  L397
	movb @LC161, r12
L397
	mov  @>4(r14), @>2(r10)
	mov  @>6(r14), r8
	mov  r8, @>4(r10)
	mov  *r14, r9
	mov  @>2(r14), r13
	movb @drive, r15
	movb r12, r6
	mov  @>2(r10), r4
	mov  r8, r5
	mov  r9, r2
	mov  r13, r3
	movb @LC161, r1
	ab   r15, r1
	bl   @dsk_insert
	movb r15, r2
	srl  r2, 8
	mov  r2, r5
	li   r7, >26
	mov  @>10(r10), r6
	mpy  r7, r5
	mov  r5, @>E(r10)
	mov  r6, @>10(r10)
	mov  r6, r15
	ai   r15, disk
	clr  r8
	jmp  L398
L400
	movb r3, *r15+
	movb @LC161, r6
	ab   r6, r8
	inc  r14
	cb   r8, @LC162
	jeq  L399
L398
	movb @>B(r14), r3
	jne  L400
L399
	srl  r8, 8
	mov  r2, r5
	li   r7, >26
	mov  @>14(r10), r6
	mpy  r7, r5
	mov  r5, @>12(r10)
	mov  r6, @>14(r10)
	mov  r6, r7
	a    r8, r7
	clr  r6
	movb r6, @disk(r7)
	mov  r2, r7
	a    r2, r7
	sla  r2, >4
	s    r7, r2
	ai   r2, seat
	movb @depth, r7
	srl  r7, 8
	sla  r7, >2
	ai   r7, dir_clus
	mov  *r7, *r2
	mov  @>2(r7), @>2(r2)
	mov  r2, r7
	ai   r7, >4
	mov  r9, *r7
	mov  r13, @>2(r7)
	ai   r2, >8
	mov  @>2(r10), *r2
	mov  @>4(r10), @>2(r2)
	movb r6, r2
	mov  @dsk, r0
	jeq  L401
	movb @LC161, r2
L401
	movb r2, @seat+12
	clr  r2
	mov  @dsk+148, r0
	jeq  L402
	movb @LC161, r2
L402
	movb r2, @seat+26
	clr  r2
	mov  @dsk+296, r0
	jeq  L403
	movb @LC161, r2
L403
	movb r2, @seat+40
	movb r1, r0
	jne  L404
	movb r12, r0
	jne  L405
	li   r2, LC33
	b    @L476
L405
	li   r2, LC182
	b    @L476
L404
	cb   r1, @LC161
	jeq  L407
	li   r2, LC183
	b    @L476
L407
	li   r2, LC184
	b    @L476
L396
	movb *r10, r2
	movb @LC185, r6
	ab   r6, r2
	srl  r2, 8
	movb @order(r2), r2
	srl  r2, 8
	mov  r2, r1
	mov  @>18(r10), r2
	li   r5, >32
	mpy  r5, r1
	mov  r1, @>16(r10)
	mov  r2, @>18(r10)
	mov  r2, r6
	ai   r6, ent
	mov  r6, @>4(r10)
	movb @n_ent, @>2(r10)
	ai   r6, >B
	mov  r6, @>1E(r10)
	li   r14, ent
	mov  r14, r9
	ai   r9, >8
	clr  r1
	clr  r13
	mov  r13, r15
	mov  r13, r12
	mov  r13, r2
	b    @L408
L424
	mov  r14, r8
	mov  @>4(r10), r5
	c    r14, r5
	jeq  L409
	cb   @>8(r5), @LC175
	jh  JMP_58
	b    @L548
JMP_58
	cb   *r9, @LC175
	jh  JMP_59
	b    @L548
JMP_59
	mov  r14, r3
	ai   r3, >B
	mov  @>1E(r10), r7
	mov  r14, @>20(r10)
	jmp  L411
L415
	movb @>FFFF(r7), r5
	movb @LC186, r3
	ab   r5, r3
	cb   r3, @LC193
	jh  L412
	movb @LC187, r8
	ab   r8, r5
L412
	movb @>FFFF(r6), r4
	movb @LC186, r3
	ab   r4, r3
	cb   r3, @LC193
	jh  L413
	movb @LC187, r8
	ab   r8, r4
L413
	cb   r5, r4
	jeq  JMP_60
	b    @L548
JMP_60
	mov  r6, r3
L411
	inc  r7
	movb *r7, r4
	jeq  L414
	mov  r3, r6
	inc  r6
	movb *r6, r0
	jne  L415
L414
	mov  @>20(r10), r8
	cb   r4, @>1(r3)
	jne  L548
L409
	movb *r9, r3
	cb   r3, @LC228
	jeq  L418
	cb   r3, @LC228
	jh  L421
	cb   r3, @LC227
	jne  L416
	jmp  L568
L421
	cb   r3, @LC222
	jeq  L419
	cb   r3, @LC226
	jne  L416
	jmp  L569
L568
	mov  r14, r12
	jmp  L548
L419
	mov  r14, r13
	jmp  L548
L569
	li   r1, LC188
	b    @L549
L416
	mov  r2, r0
	jeq  L423
	cb   r3, @LC164
	jne  L548
L423
	mov  r14, r2
L548
	mov  r15, r8
L418
	movb @LC161, r5
	ab   r5, r1
	ai   r14, >32
	ai   r9, >32
	mov  r8, r15
L408
	cb   r1, @>2(r10)
	jhe  JMP_61
	b    @L424
JMP_61
	mov  r2, r9
	mov  r15, r0
	jne  L425
	mov  r13, r0
	jeq  L425
	mov  r2, r0
	jeq  L427
L425
	mov  r13, r9
	mov  r2, r13
L427
	mov  r13, r0
	jeq  L429
	mov  r12, r3
	mov  r13, r12
	mov  r3, r13
L429
	mov  r15, r0
	jeq  L430
	mov  @>4(r15), r3
	mov  @>6(r15), r4
	mov  r3, r0
	jne  L431
	ci   r4, >A000
	jh  L431
	mov  r9, r0
	jne  L431
	li   r6, >10
	mov  r6, @>2(r10)
	jmp  L434
L431
	li   r8, >4
	mov  r8, @>2(r10)
	ci   r3, >2
	jh  L519
	ci   r3, >2
	jne  L434
	mov  r4, r0
	jeq  L434
L519
	li   r1, LC189
	b    @L549
L430
	mov  r15, @>2(r10)
L434
	mov  r12, r0
	jeq  L436
	c    @>4(r12), @LC225
	jh  L520
	c    @>4(r12), @LC225
	jne  L436
	mov  @>6(r12), r0
	jeq  L436
L520
	li   r1, LC190
	b    @L549
L436
	mov  r13, r0
	jeq  L438
	mov  @>4(r12), r0
	jne  L439
	c    @>6(r12), @LC225
	jh  L439
	mov  @>4(r13), r0
	jne  L439
	c    @>6(r13), @LC225
	jle  L438
L439
	li   r1, LC191
	b    @L549
L438
	li   r1, LC192
	bl   @message
	bl   @remove_cart
	mov  @>2(r10), r14
	andi r14, >10
	jeq  L442
	movb @LC193, r5
	mov  @>4(r15), r3
	mov  @>6(r15), r4
	mov  *r15, r1
	mov  @>2(r15), r2
	bl   @load
	movb r1, r0
	jeq  JMP_62
	b    @L443
JMP_62
	b    @L444
L442
	mov  r15, r0
	jne  JMP_63
	b    @L444
JMP_63
	mov  r15, r2
	li   r1, cgrom
	bl   @paged
	movb r1, r0
	jne  JMP_64
	b    @L422
JMP_64
	mov  @cgrom+12, r1
	mov  @cgrom+14, r2
	bl   @sd_addr
	mov  r1, r4
	mov  r4, @>7824
	mov  r2, @>7826
	movb @>9(r15), r0
	jeq  L445
	mov  r14, @cgrom+12
	mov  r14, @cgrom+14
L445
	movb @LC194, r1
	bl   @speech_at
	li   r2, >17
	mov  r2, @>7808
	seto r3
	li   r2, >80
	li   r1, >9C00
	bl   @fill
	mov  r9, r0
	jeq  L444
	mov  r9, r2
	li   r1, cee
	bl   @paged
	movb r1, r0
	jne  JMP_65
	b    @L422
JMP_65
	movb @>9(r9), r0
	jeq  L446
	clr  @cee+12
	clr  @cee+14
L446
	movb @LC195, r5
	clr  r3
	li   r4, >1000
	mov  *r9, r1
	mov  @>2(r9), r2
	bl   @load
	movb r1, r0
	jeq  JMP_66
	b    @L443
JMP_66
	li   r3, >8000
L447
	cb   *r3, @LC224
	jne  L444
	inc  r3
	ci   r3, >9000
	jne  L447
	b    @L570
L444
	mov  r12, r0
	jne  JMP_67
	b    @L449
JMP_67
	mov  @>2(r10), r5
	ori  r5, >1
	mov  r5, @>2(r10)
	mov  @>4(r12), r4
	mov  @>6(r12), r6
	mov  r13, r0
	jeq  L450
	li   r4, >1
	jmp  L451
L450
	mov  r6, r3
	dec  r3
	li   r5, >1
	c    r3, r6
	jl  L452
	mov  r13, r5
L452
	dec  r4
	a    r5, r4
	sla  r4, >3
	srl  r3, >D
	soc  r3, r4
L451
	mov  r4, r3
	srl  r3, >1
	soc  r4, r3
	mov  r3, r4
	srl  r4, >2
	soc  r3, r4
	mov  r4, r3
	srl  r3, >4
	soc  r4, r3
	mov  r3, r9
	srl  r9, >8
	soc  r3, r9
	mov  @>2(r10), r3
	andi r3, >4
	jne  L453
	li   r3, >1F
	jmp  L454
L453
	li   r3, >F
L454
	c    r9, r3
	jh  JMP_68
	b    @L455
JMP_68
	mov  r12, r2
	li   r1, crom
	bl   @paged
	movb r1, r0
	jne  JMP_69
	b    @L422
JMP_69
	mov  @crom+12, r1
	mov  @crom+14, r2
	bl   @sd_addr
	mov  r1, r3
	mov  r3, @>7820
	mov  r2, @>7822
	li   r6, >1E
	mov  r6, @>780A
	li   r3, >A000
	mov  @crom+12, r1
	mov  @crom+14, r2
	bl   @sd_read
	movb r1, r0
	jeq  JMP_70
	b    @L443
JMP_70
	mov  @>2(r10), r8
	ori  r8, >2
	mov  r8, @>2(r10)
	c    @>4(r12), @LC223
	jh  L522
	c    @>4(r12), @LC223
	jeq  JMP_71
	b    @L456
JMP_71
	mov  @>6(r12), r0
	jne  JMP_72
	b    @L456
JMP_72
L522
	mov  @>2(r10), r1
	andi r1, >FFE3
	ori  r1, >8
	mov  r1, @>2(r10)
	movb @LC170, r1
	bl   @speech_at
	li   r2, >1E
	mov  r2, @>780A
	ci   r9, >3FFE
	jh  JMP_73
	b    @L456
JMP_73
	mov  @>4(r12), r4
	mov  @>6(r12), r3
	mov  r9, r7
	inc  r7
	li   r6, >1
	c    r7, r9
	jl  L458
	clr  r6
L458
	mov  r7, r5
	srl  r5, >3
	sla  r6, >D
	soc  r5, r6
	mov  r7, r5
	sla  r5, >D
	c    r4, r6
	jeq  JMP_74
	b    @L456
JMP_74
	c    r3, r5
	jeq  JMP_75
	b    @L456
JMP_75
	mov  @crom+12, r8
	mov  @crom+14, r5
	mov  r5, r7
	dec  r7
	li   r6, >1
	c    r7, r5
	jl  L459
	clr  r6
L459
	dec  r8
	a    r6, r8
	mov  r4, r2
	sla  r2, >7
	srl  r3, >9
	soc  r3, r2
	srl  r4, >9
	a    r7, r2
	li   r5, >1
	c    r2, r7
	jl  L460
	clr  r5
L460
	a    r8, r4
	li   r3, >A200
	mov  r5, r1
	a    r4, r1
	bl   @sd_read
	movb r1, r0
	jeq  JMP_76
	b    @L443
JMP_76
	li   r5, >18
	mov  r5, @>7808
	li   r3, >A300
L461
	movb *r3, @>DD00(r3)
	inc  r3
	ci   r3, >A400
	jne  L461
	jmp  L456
L455
	mov  r9, r2
	inc  r2
	swpb r2
	movb @LC197, r1
	bl   @clear_pages
	movb @LC197, r5
	mov  @>4(r12), r3
	mov  @>6(r12), r4
	mov  *r12, r1
	mov  @>2(r12), r2
	bl   @load
	movb r1, r0
	jeq  JMP_77
	b    @L443
JMP_77
	li   r6, >1E
	mov  r6, @>780A
L456
	movb @>8(r12), r2
	cb   r2, @LC175
	jeq  L462
	cb   r2, @LC222
	jne  L463
L462
	cb   @>A000, @LC221
	jeq  L463
	bl   @remove_cart
	li   r1, LC198
	b    @L549
L463
	mov  r13, r0
	jeq  L464
	li   r8, >1E
	mov  r8, @>7808
	li   r1, >1F
	mov  r1, @>780A
	mov  @>4(r13), r3
	mov  @>6(r13), r4
	mov  r3, r0
	jne  L465
	ci   r4, >1000
	jh  L465
	li   r2, >8000
L467
	mov  *r2, @>2000(r2)
	inct r2
	ci   r2, >9000
	jne  L467
	mov  *r13, r1
	mov  @>2(r13), r2
	bl   @file_open
	clr  r14
	li   r15, file_next
	jmp  L468
L469
	mov  r14, r1
	ai   r1, >B000
	bl   *r15
	movb r1, r0
	jeq  JMP_78
	b    @L443
JMP_78
	ai   r14, >200
L468
	c    r14, @>6(r13)
	jl  L469
	jmp  L464
L465
	movb @LC200, r5
	mov  *r13, r1
	mov  @>2(r13), r2
	bl   @load
	movb r1, r0
	jne  L443
L464
	mov  r9, @>781A
L449
	clr  r1
	li   r2, >1
	bl   @sd_addr
	mov  r1, r0
	jne  L524
	ci   r2, >1
	jeq  L470
L524
	mov  @>2(r10), r2
	ori  r2, >20
	mov  r2, @>2(r10)
L470
	mov  @>2(r10), r5
	mov  r5, @cart_has
	mov  r5, @>781C
	clr  r4
	jmp  L472
L473
	movb r1, @cart(r2)
	movb @LC161, r6
	ab   r6, r4
L472
	movb r4, r2
	srl  r2, 8
	mov  @>4(r10), r1
	a    r2, r1
	movb @>B(r1), r1
	jne  L473
	mov  @>4(r10), r8
	movb @>A(r8), r0
	jeq  L474
	seto r1
	ab   r1, r4
L474
	movb r4, r2
	srl  r2, 8
	clr  r5
	movb r5, @cart(r2)
	li   r1, LC33
	bl   @message
	movb @LC161, @new_cart
	movb @started, r0
	jeq  L475
	li   r2, LC201
	jmp  L476
L443
	bl   @remove_cart
	li   r1, LC202
	jmp  L549
L475
	li   r2, LC203
L476
	mov  r2, r1
L549
	bl   @message
L422
	bl   @show_info
	b    @L551
L390
	cb   *r10, @LC166
	jeq  L478
	cb   *r10, @LC166
	jh  L481
	cb   *r10, @LC161
	jne  L477
	b    @L388
L481
	cb   *r10, @LC163
	jne  JMP_79
	b    @L479
JMP_79
	cb   *r10, @LC175
	jeq  L480
L477
	movb @started, r0
	jeq  JMP_80
	b    @L387
JMP_80
	b    @L388
L478
	bl   @remove_cart
	bl   @show_info
	li   r1, LC204
	b    @L556
L480
	mov  @ams_file+8, r2
	soc  @ams_file+10, r2
	jne  L482
	li   r1, LC205
	b    @L556
L482
	movb @LC161, r2
	ab   @ams_want, r2
	movb r2, @ams_want
	c    @ams_file+8, @LC220
	jh  L483
	li   r3, >1
	jmp  L485
L483
	li   r3, >2
L485
	srl  r2, 8
	c    r2, r3
	jlt  L486
	jeq  L486
	clr  r8
	movb r8, @ams_want
L486
	movb @LC175, r1
	bl   @show_row
	cb   @ams_want, @ams_mode
	jeq  L487
	li   r2, LC206
	b    @L503
L487
	li   r2, LC33
	b    @L503
L479
	mov  @>781E, r2
	inv  r2
	andi r2, >1
	mov  r2, @>781E
	movb *r10, r1
	bl   @show_row
	b    @L551
L362
	movb @n_order, r7
	jne  JMP_81
	b    @L551
JMP_81
	cb   *r10, @LC175
	jh  L489
	seto r5
	ab   r7, r5
L491
	clr  r6
	movb r4, r8
	mov  @>1A(r10), r1
	mov  r1, r3
	mov  @>1C(r10), r2
	mov  r2, r4
	jmp  L490
L489
	movb *r10, r5
	movb @LC185, r6
	ab   r6, r5
	jmp  L491
L495
	movb @LC161, r1
	ab   r1, r5
	cb   r5, r7
	jne  L492
	clr  r5
L492
	movb r5, r1
	srl  r1, 8
	movb @order(r1), r3
	srl  r3, 8
	li   r2, >32
	mpy  r2, r3
	movb @ent+11(r4), r2
	movb @LC186, r1
	ab   r2, r1
	cb   r1, @LC193
	jh  L493
	movb @LC187, r1
	ab   r1, r2
L493
	cb   r2, r8
	jne  L494
	mov  r3, @>1A(r10)
	mov  r4, @>1C(r10)
	movb @LC176, r8
	ab   r5, r8
L555
	movb r8, @cursor
	b    @L551
L494
	movb @LC161, r1
	ab   r1, r6
L490
	cb   r6, r7
	jl  L495
	mov  r3, @>1A(r10)
	mov  r4, @>1C(r10)
	b    @L551
L571
	li   r1, LC149
	jmp  L556
L543
	cb   r13, @LC166
	jne  L496
	movb @ams_want, r0
	jne  JMP_82
	b    @L497
JMP_82
	mov  @ams_file+12, r2
	soc  @ams_file+14, r2
	jeq  JMP_83
	b    @L497
JMP_83
	clr  r6
	movb r6, @ams_want
	b    @L497
L572
	c    @ams_file+8, @LC220
	jh  L498
	movb @LC161, @ams_want
	jmp  L498
L496
	movb @ams_fail, r0
	jeq  L550
	bl   @ams_pages
	mov  r1, r0
	jeq  L501
	clr  r1
	movb r1, @ams_fail
L550
	movb @LC161, r13
	jmp  L498
L501
	mov  @ams_file+12, r2
	soc  @ams_file+14, r2
	jne  L502
	li   r2, LC207
	jmp  L503
L502
	li   r2, LC208
L503
	mov  r2, r1
L556
	bl   @message
L551
	clr  r13
L498
	movb @cursor, r15
	cb   r15, *r10
	jeq  L504
	cb   r15, @LC175
	jle  L505
	movb @LC185, r2
	ab   r15, r2
	movb @top, r3
	cb   r2, r3
	jl  L506
	srl  r3, 8
	ai   r3, >B
	srl  r2, 8
	c    r3, r2
	jgt  L505
	jeq  L505
	movb @LC237, r2
	ab   r15, r2
L506
	movb r2, @top
	bl   @show_list
	jmp  L504
L505
	li   r14, show_row
	movb *r10, r1
	bl   *r14
	movb r15, r1
	bl   *r14
L504
	movb r13, r0
	jne  JMP_84
	b    @L538
JMP_84
	cb   r13, @LC166
	jne  L507
	movb @new_cart, r0
	jne  L508
	cb   @ams_want, @ams_mode
	jne  L508
	movb @ams_fail, r0
	jeq  L509
L508
	bl   @clear_ram
	jmp  L509
L510
	mov  *r2+, r1
	mov  r1, @>7884
	sla  r1, >8
	mov  r1, @>7884
	ci   r2, pal0+32
	jne  L510
L507
	bl   @key_released
	clr  @>780C
	movb @LC161, @started
	movb r13, r1
	srl  r1, 8
	dec  r1
L351
	ai   r10, >22
	mov  *r10+, r11
	mov  *r10+, r9
	mov  *r10+, r12
	mov  *r10+, r13
	mov  *r10+, r14
	mov  *r10+, r15
	b    *r11
L570
	clr  r5
	movb r5, @>8000
	movb @LC210, @>8005
	movb @LC211, @>800D
	movb @LC212, @>8006
	movb @LC213, @>800E
	b    @L444
L387
	movb @LC161, r13
	jmp  L511
L388
	movb @LC166, r13
L511
	movb @sys_ok, r0
	jeq  JMP_85
	b    @L543
JMP_85
	b    @L571
L497
	cb   @ams_want, @LC166
	jeq  JMP_86
	b    @L498
JMP_86
	b    @L572
L509
	mov  @>7882, r2
	li   r5, >1C00
	mov  r5, @>7886
	li   r6, >B900
	mov  r6, @>7886
	mov  r5, @>7886
	mov  r6, @>7886
	clr  @>7886
	li   r8, >B200
	mov  r8, @>7886
	clr  @>7886
	li   r1, >B800
	mov  r1, @>7886
	li   r2, >C000
	mov  r2, @>7886
	li   r5, >AF00
	mov  r5, @>7886
	li   r2, pal0
	b    @L510
	.size	menu, .-menu
	cseg
away.1406
	bss 1
	dseg
	.type	t.949, @object
	.size	t.949, 9
t.949
	text ' Disk 1:'
	byte 0
	pseg
	even
	.type	pal0, @object
	.size	pal0, 32
pal0
	data	0
	data	0
	data	707
	data	1494
	data	1359
	data	1903
	data	3412
	data	1263
	data	3924
	data	3958
	data	3523
	data	3798
	data	690
	data	3164
	data	3276
	data	4095
	cseg

	even
ent
	bss 11000
order
	bss 220
n_ent
	bss 1
n_order
	bss 1
full
	bss 1

	even
dir_clus
	bss 32
depth
	bss 1
mounted
	bss 1
sys_ok
	bss 1
started
	bss 1
new_cart
	bss 1
cursor
	bss 1
top
	bss 1
back
	bss 1
cart
	bss 38

	even
crom
	bss 16

	even
cgrom
	bss 16

	even
cee
	bss 16

	even
cart_has
	bss 2
	.section	.noinit,"aw",@progbits
	even
	.type	magic, @object
	.size	magic, 4
magic
	bss 4
	.type	disk, @object
	.size	disk, 114
disk
	bss 114
	even
	.type	seat, @object
	.size	seat, 42
seat
	bss 42
	.type	ams_want, @object
	.size	ams_want, 1
ams_want
	bss 1
	cseg
drive
	bss 1

	even
msg
	bss 2

	even
ams_file
	bss 16
ams_mode
	bss 1
ams_fail
	bss 1
ams_hand
	bss 1
ams_page_in
	bss 32
ams_saved
	bss 32
	ref	key_released
	ref	sd_addr
	ref	file_next
	ref	file_open
	ref	sd_read
	ref	fill
	ref	dsk
	ref	dsk_insert
	ref	dsk_eject
	ref	key_get
	ref	key_flush
	ref	dsk_init
	ref	dsk_call
	ref	sd_write
	ref	sd_ready
	ref	sd_read8
	ref	sd_write8
	ref	file_whole
	ref	de
	ref	dir_next
	ref	dir_open
	ref	fat_mount
