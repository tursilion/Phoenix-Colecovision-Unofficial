; SPI block transfers for the SD card driver.
;
; void __fastcall__ spi_read_block(unsigned char *dst);   512 bytes in
; void __fastcall__ spi_write_block(const unsigned char *src);   512 out
;
; The loader's CPU is fast enough that a byte may not be done by the next
; instruction, so each byte waits for the busy flag.

        .export     _spi_read_block, _spi_write_block
        .importzp   ptr1

SPI_DATA = $8800
SPI_CTRL = $8801

        .code

_spi_read_block:
        sta     ptr1
        stx     ptr1+1
        ldx     #2              ; two pages of 256 bytes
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
