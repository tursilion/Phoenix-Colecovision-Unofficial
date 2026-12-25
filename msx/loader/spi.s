; SPI block transfers and waits for the SD card driver (SDCC, sdcccall 1).
;
; void spi_read_block(BYTE *dst);         512 bytes in (dst in HL)
; void spi_write_block(const BYTE *src);  512 bytes out
; BYTE spi_token(void);   clocks bytes in until one isn't FF, returns it
; BYTE spi_ready(void);   clocks bytes in until one is FF
; The waits end after about 2 seconds (with the last byte).
;
; Reading port 01 gives the received byte and starts the next FF.  A
; transfer takes 18 clocks of 25MHz; an INI or OUTI at least 32.

        .module spi
        .globl  _spi_read_block, _spi_write_block, _spi_token, _spi_ready

SPI     = 0x00
SPINEXT = 0x01
CTRL    = 0x02

        .area   _CODE

_spi_read_block:
        ld      a, #0xFF
        out     (SPI), a        ; the first byte
1$:     in      a, (CTRL)
        rlca
        jr      c, 1$
        ld      bc, #SPINEXT    ; B = 0: 256
        inir
        dec     b               ; 255
        inir
        push    hl              ; (time for the last byte)
        pop     hl
        in      a, (SPI)        ; the 512th, no more after it
        ld      (hl), a
        ret

_spi_write_block:
        ld      bc, #SPI        ; B = 0: 256
        otir
        otir
2$:     in      a, (CTRL)
        rlca
        jr      c, 2$
        ret

_spi_ff:                        ; A = the next byte
        ld      a, #0xFF
        out     (SPI), a
3$:     in      a, (CTRL)
        rlca
        jr      c, 3$
        in      a, (SPI)
        ret

_spi_token:
        ld      de, #0
        ld      b, #3
4$:     call    _spi_ff
        cp      a, #0xFF
        ret     nz
        dec     e
        jr      nz, 4$
        dec     d
        jr      nz, 4$
        djnz    4$
        ret

_spi_ready:
        ld      de, #0
        ld      b, #3
5$:     call    _spi_ff
        cp      a, #0xFF
        ret     z
        dec     e
        jr      nz, 5$
        dec     d
        jr      nz, 5$
        djnz    5$
        ret
