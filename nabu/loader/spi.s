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

; void __fastcall__ fdc_put512(const unsigned char *src);  into the floppy
; void __fastcall__ fdc_get512(unsigned char *dst);        buffer, and out

        .export     _fdc_put512, _fdc_get512

FDC_BUF = $881E

_fdc_put512:
        sta     ptr1
        stx     ptr1+1
        ldx     #2
        ldy     #0
@loop:  lda     (ptr1),y
        sta     FDC_BUF
        iny
        bne     @loop
        inc     ptr1+1
        dex
        bne     @loop
        rts

_fdc_get512:
        sta     ptr1
        stx     ptr1+1
        ldx     #2
        ldy     #0
@loop:  lda     FDC_BUF
        sta     (ptr1),y
        iny
        bne     @loop
        inc     ptr1+1
        dex
        bne     @loop
        rts

; unsigned char spi_token(void);  clocks bytes in until one isn't FF
; unsigned char spi_ready(void);  clocks bytes in until one is FF
; Both return the last byte, after 2 seconds at most (4 x 65536 bytes).

        .export     _spi_token, _spi_ready
        .importzp   tmp1

_spi_token:
        lda     #4
        sta     tmp1
        ldx     #0
        ldy     #0
@loop:  jsr     spi_ff
        cmp     #$FF
        bne     done
        iny
        bne     @loop
        inx
        bne     @loop
        dec     tmp1
        bne     @loop
done:   ldx     #0
        rts

_spi_ready:
        lda     #4
        sta     tmp1
        ldx     #0
        ldy     #0
@loop:  jsr     spi_ff
        cmp     #$FF
        beq     done
        iny
        bne     @loop
        inx
        bne     @loop
        dec     tmp1
        bne     @loop
        bra     done

spi_ff: lda     #$FF
        sta     SPI_DATA
@wait:  bit     SPI_CTRL
        bmi     @wait
        lda     SPI_DATA
        rts
