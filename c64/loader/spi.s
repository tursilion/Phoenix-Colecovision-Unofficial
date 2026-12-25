; SPI for the SD card driver.  The waits are here, in assembly: cc65 can get
; 16-bit countdowns wrong (tools/cc65_check.py).
;
; void __fastcall__ spi_read_block(unsigned char *dst);         512 bytes in
; void __fastcall__ spi_write_block(const unsigned char *src);  512 out
; unsigned char spi_token(void);   the first byte that isn't $FF; $FF after
;                                  about half a second without one
; unsigned char spi_ready(void);   waits until the card isn't busy: 1, or 0
;                                  after about a second

        .export     _spi_read_block, _spi_write_block, _spi_token, _spi_ready
        .importzp   ptr1, tmp1

SPI_DATA = $8800
SPI_CTRL = $8801

        .code

_spi_read_block:
        sta     ptr1
        stx     ptr1+1
        ldx     #2
        ldy     #0
@loop:  lda     #$FF
        sta     SPI_DATA
@wait:  bit     SPI_CTRL
        bmi     @wait
        lda     SPI_DATA
        sta     (ptr1),y
        iny
        bne     @loop
        inc     ptr1+1
        dex
        bne     @loop
        rts

_spi_write_block:
        sta     ptr1
        stx     ptr1+1
        ldx     #2
        ldy     #0
@loop:  lda     (ptr1),y
        sta     SPI_DATA
@wait:  bit     SPI_CTRL
        bmi     @wait
        iny
        bne     @loop
        inc     ptr1+1
        dex
        bne     @loop
        rts

_spi_token:
        lda     #2
        sta     tmp1
        ldx     #0
        ldy     #0
@loop:  lda     #$FF
        sta     SPI_DATA
@wait:  bit     SPI_CTRL
        bmi     @wait
        lda     SPI_DATA
        cmp     #$FF
        bne     @done
        dex
        bne     @loop
        dey
        bne     @loop
        dec     tmp1
        bne     @loop
@done:  ldx     #0
        rts

_spi_ready:
        lda     #5
        sta     tmp1
        ldx     #0
        ldy     #0
@loop:  lda     #$FF
        sta     SPI_DATA
@wait:  bit     SPI_CTRL
        bmi     @wait
        lda     SPI_DATA
        cmp     #$FF
        beq     @ok
        dex
        bne     @loop
        dey
        bne     @loop
        dec     tmp1
        bne     @loop
        lda     #0
        tax
        rts
@ok:    lda     #1
        ldx     #0
        rts
