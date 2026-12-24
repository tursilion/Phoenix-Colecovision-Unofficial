; Test disk for the Phoenix Apple IIe simulation.
;
; Booted by the Disk II ROM (which loads physical sectors 0-4 to $0800 and
; jumps to $0801 with X = $60).  It:
;   - prints a message (the ROM's COUT),
;   - checks that the Mockingboard's timer counts and plays a tone on it,
;   - writes physical sector 5 of track 0 (a precomputed 6-and-2 stream,
;     wdata.inc, see mkdisk.py), turns the motor off and waits, so the core
;     writes the track back to the card,
;   - shows lores colour bars, then hires colour bars,
;   - returns to text and counts on the top line forever (for testing the
;     disk menu, which must not disturb it).
;
; ca65 -o boot.o boot.s && ld65 -C boot.cfg -o boot.bin boot.o

COUT   = $FDED
HOME   = $FC58
WAIT   = $FCA8

        .segment "ZEROPAGE"
ptr:    .res    2

        .segment "CODE"
        .byte   5               ; sectors for the boot ROM to load

start:  stx     slot
        jsr     HOME
        ldx     #0
        jsr     print           ; "BOOT OK"

        ; Mockingboard: timer 1 of the first VIA counts?
        lda     #$FF
        sta     $C404
        sta     $C405
        lda     $C404
        sta     t0
        nop
        nop
        lda     $C404
        cmp     t0
        beq     nomb
        ldx     #msg_mb - msgs
        jsr     print
        jsr     tone
        jmp     wr
nomb:   ldx     #msg_nomb - msgs
        jsr     print

        ; Write physical sector 5 of track 0
wr:     ldx     slot
        lda     $C08E,x         ; read mode
        lda     $C08C,x
findad: jsr     rdaddr
        cmp     #5
        bne     findad
        lda     $C08D,x
        lda     $C08E,x         ; write protect?
        bmi     prot
        lda     #$FF
        sta     $C08F,x         ; write mode, first sync byte
        ora     $C08C,x
        ldy     #5
@s:     lda     #$FF
        jsr     wnib
        dey
        bne     @s
        lda     #$D5
        jsr     wnib
        lda     #$AA
        jsr     wnib
        lda     #$AD
        jsr     wnib
        ldy     #0
@d1:    lda     wdata,y
        jsr     wnib
        iny
        bne     @d1
@d2:    lda     wdata+256,y
        jsr     wnib
        iny
        cpy     #343-256
        bne     @d2
        lda     #$DE
        jsr     wnib
        lda     #$AA
        jsr     wnib
        lda     #$EB
        jsr     wnib
        lda     #$FF
        jsr     wnib
        lda     $C08E,x         ; back to read mode
        lda     $C08C,x
        lda     $C088,x         ; motor off
        ldx     #msg_wr - msgs
        jsr     print
        jmp     waitw
prot:   ldx     #msg_prot - msgs
        jsr     print

waitw:  ldy     #12             ; about 2 seconds
@w:     lda     #255
        jsr     WAIT
        dey
        bne     @w
        ldx     #msg_done - msgs
        jsr     print

        ; Lores colour bars: column c has colour c*2/5 (0-15)
        ldx     #0
@lc:    txa
        asl     a               ; c*2
        ldy     #0
@div:   cmp     #5
        bcc     @dd
        sbc     #5
        iny
        bne     @div
@dd:    tya
        sta     t1
        asl     a
        asl     a
        asl     a
        asl     a
        ora     t1
        sta     colt,x
        inx
        cpx     #40
        bne     @lc
        lda     #$04
        ldy     #$08
        jsr     fill
        sta     $C056           ; lores
        sta     $C052           ; full screen
        sta     $C050           ; graphics
        ldy     #4
@w2:    lda     #255
        jsr     WAIT
        dey
        bne     @w2

        ; Hires bars: violet, green, blue, orange (10 columns each)
        ldy     #0
@hb:    tya
        and     #1
        sta     t0              ; column parity
        tya
        ldx     #0
@hd:    cmp     #10
        bcc     @hx
        sbc     #10
        inx
        bne     @hd
@hx:    txa
        asl     a
        ora     t0
        tax
        lda     hpat,x
        sta     colt,y
        iny
        cpy     #40
        bne     @hb
        lda     #$20
        ldy     #$40
        jsr     fill
        sta     $C057           ; hires
        ldy     #4
@w3:    lda     #255
        jsr     WAIT
        dey
        bne     @w3

        ; Double hires, medium blue (IIe Technical Reference: aux/main
        ; bytes $33 $66 $4C $19 repeating)
        ldy     #0
@db:    tya
        and     #1
        tax
        lda     dmain,x
        sta     colt,y
        iny
        cpy     #40
        bne     @db
        lda     #$20
        ldy     #$40
        jsr     fill
        ldy     #0
@da:    tya
        and     #1
        tax
        lda     daux,x
        sta     colt,y
        iny
        cpy     #40
        bne     @da
        sta     $C005           ; write aux
        lda     #$20
        ldy     #$40
        jsr     fill
        sta     $C004           ; write main
        sta     $C00D           ; 80 columns
        sta     $C05E           ; double hires
        ldy     #4
@w4:    lda     #255
        jsr     WAIT
        dey
        bne     @w4
        sta     $C05F
        sta     $C00C

        sta     $C051           ; text
        ldx     #msg_cnt - msgs
        jsr     print
count:  inc     $0427
        bne     count
        inc     $0426
        jmp     count

; Fill pages A to Y-1 (text/lores or hires layout: three 40-byte rows
; per 128 bytes) with the 40 bytes at colt in every row
fill:   sta     ptr+1
        sty     t1
        lda     #0
        sta     ptr
@lp:    ldy     #0
@lb:    lda     colt,y
        sta     (ptr),y
        tya
        clc
        adc     #40
        tay
        lda     colt-40,y
        sta     (ptr),y
        tya
        clc
        adc     #40
        tay
        lda     colt-80,y
        sta     (ptr),y
        tya
        sec
        sbc     #79
        tay
        cpy     #40
        bne     @lb
        lda     ptr
        clc
        adc     #128
        sta     ptr
        bcc     @lp
        inc     ptr+1
        lda     ptr+1
        cmp     t1
        bne     @lp
        rts

; Print message at msgs+x (0-terminated), then a carriage return
print:  lda     msgs,x
        beq     @e
        ora     #$80
        jsr     COUT
        inx
        bne     print
@e:     lda     #$8D
        jmp     COUT

; Read an address field; A = its sector.  X = slot.
rdaddr:
@r1:    lda     $C08C,x
        bpl     @r1
@r1b:   cmp     #$D5
        bne     @r1
@r2:    lda     $C08C,x
        bpl     @r2
        cmp     #$AA
        bne     @r1b
@r3:    lda     $C08C,x
        bpl     @r3
        cmp     #$96
        bne     @r1b
        ldy     #0
@rn:    lda     $C08C,x
        bpl     @rn
        sta     abuf,y
        iny
        cpy     #6
        bne     @rn
        lda     abuf+4
        sec
        rol     a
        and     abuf+5
        rts

wnib:   sta     $C08D,x
        ora     $C08C,x
        rts

; A tone on the first AY: channel A, period $100, volume 15
tone:   lda     #$FF
        sta     $C403           ; DDRA
        lda     #$07
        sta     $C402           ; DDRB
        lda     #$00
        sta     $C400           ; reset
        lda     #$04
        sta     $C400
        ldx     #0
@t:     lda     ayregs,x
        sta     $C401           ; register number
        lda     #$07
        sta     $C400           ; latch address
        lda     #$04
        sta     $C400
        lda     ayregs+1,x
        sta     $C401
        lda     #$06
        sta     $C400           ; write
        lda     #$04
        sta     $C400
        inx
        inx
        cpx     #8
        bne     @t
        rts

ayregs: .byte   0, $00, 1, $01, 7, $3E, 8, $0F

dmain:  .byte   $66, $19
daux:   .byte   $33, $4C

hpat:   .byte   $55, $2A        ; violet (even, odd column)
        .byte   $2A, $55        ; green
        .byte   $D5, $AA        ; blue
        .byte   $AA, $D5        ; orange

msgs:
        .byte   "BOOT OK", 0
msg_mb: .byte   "MOCKINGBOARD OK", 0
msg_nomb:
        .byte   "NO MOCKINGBOARD", 0
msg_wr: .byte   "SECTOR WRITTEN", 0
msg_prot:
        .byte   "WRITE PROTECTED", 0
msg_done:
        .byte   "WAITED", 0
msg_cnt:
        .byte   "COUNTING", 0

wdata:
        .include "wdata.inc"

        .segment "BSS"
slot:   .res    1
t0:     .res    1
t1:     .res    1
abuf:   .res    6
colt:   .res    40
