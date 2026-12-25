; Frame length, CIA clock, SID oscillator and envelope, sprites' collision
        .include "lib.inc"
        START
        sei
        lda #$7F
        sta $DC0D
        sta $DD0D
        ; --- a frame in cycles: 263 x 65 (NTSC) or 312 x 63 (PAL)
        jsr line0
        jsr tstart
        jsr line0
        jsr tstop
        sta $02
        stx $03
        ldx #0
        lda $03
        jsr hex
        lda $02
        jsr hex
        lda $02A6               ; PAL?
        beq @n
        lda $03                 ; 19656 = 4CC8
        cmp #$4C
        CHECK 1
        jmp @t
@n:     lda $03                 ; 17095 = 42C7
        cmp #$42
        CHECK 2
        ; --- the clock: 30 frames are 5 tenths
@t:     lda $02A6
        beq @c0
        lda #$80
@c0:    sta $DC0E
        lda #0
        sta $DC0F
        lda #$12
        sta $DC0B
        lda #$59
        sta $DC0A
        sta $DC09
        lda #$08
        sta $DC08
        ldx #32
        lda $02A6
        beq @w
        ldx #27
@w:     jsr line0
        dex
        bne @w
        lda $DC0B               ; 12:59:59.8 -> 01:00:00.3 (AM/PM changes at 12:00)
        and #$7F
        cmp #$01
        CHECK 3
        lda $DC0A
        CHECK 4
        lda $DC09
        CHECK 5
        lda $DC08
        cmp #$03
        CHECK 6
        ; --- SID voice 3: a sawtooth, 65536 / 256 cycles a step of OSC3
        lda #0
        sta $D412
        sta $D40E
        lda #$08
        sta $D412
        lda #$01                ; 256 a cycle: OSC3 steps every 256 cycles
        sta $D40F
        lda #$20
        sta $D412
        ldy $D41B
        ldx #0
@d:     dex                     ; 1280 cycles + the reads
        bne @d
        lda $D41B
        sty $04
        sec
        sbc $04
        cmp #5
        beq @s
        cmp #6
@s:     CHECK 7
        ; the envelope: attack 2 (16ms), decay 0, sustain 8, release 0
        lda #0
        sta $D412
        lda #$20
        sta $D413
        lda #$80
        sta $D414
        ldx #2
@q:     jsr line0               ; (the release to 0)
        dex
        bne @q
        lda $D41C
        CHECK 8
        jsr tstart
        lda #$21
        sta $D412
@a:     lda $D41C
        cmp #$FF
        bne @a
        jsr tstop
        cpx #$3E                ; 255 x 63 = 16065 = 3EC1
        beq @e
        cpx #$3F
@e:     CHECK 9
        jsr line0
        jsr line0
        lda $D41C
        cmp #$88
        CHECK $10
        lda #$20
        sta $D412
        ldx #3
@r:     jsr line0
        dex
        bne @r
        lda $D41C
        CHECK $11
        ; --- timers: B counts A's underflows
        lda #99
        sta $DD04
        lda #0
        sta $DD05
        lda #$FF
        sta $DD06
        sta $DD07
        lda #$51
        sta $DD0F
        lda #$11
        sta $DD0E
        ldx #0
@z:     dex                     ; 1280 cycles: 12 underflows of 100 cycles
        bne @z
        lda $DD06
        cmp #$FF - 12
        beq @y
        cmp #$FF - 13
@y:     CHECK $12
        ; --- colour RAM, and RAM under the I/O
        lda #$0A
        sta $D900
        lda $D900
        and #15
        cmp #$0A
        CHECK $13
        lda #$34
        sta $01
        lda #$C3
        sta $D900
        lda #$36
        sta $01
        lda $D900
        and #15
        cmp #$0A
        CHECK $14
        lda #$34
        sta $01
        lda $D900
        ldx #$33                ; the character ROM
        stx $01
        ldx $D008               ; 'A'
        ldy #$37
        sty $01
        cmp #$C3
        CHECK $15
        cpx #$18
        CHECK $16
        ; --- two sprites on each other
        ldx #63
        lda #$FF
@m:     sta $0340,x
        dex
        bpl @m
        lda #$0D
        sta $07F8
        sta $07F9
        lda #100
        sta $D000
        sta $D002
        sta $D001
        sta $D003
        lda $D01E
        lda #3
        sta $D015
        jsr line0
        jsr line0
        lda $D01E
        cmp #3
        CHECK $17
        lda #0
        sta $D015
        jmp pass
        LIBRARY
