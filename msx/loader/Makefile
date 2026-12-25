# Phoenix MSX loader and menu (SDCC 4.2, Z80; pasmo for the boot sector).
# Output: msx_loader.bin (the overlay's 24K ROM) and ../rtl/msx_loader.hex.

SDCC := sdcc -mz80 --std-sdcc99 --opt-code-size
LINK := --no-std-crt0 --code-loc 0x0100 --data-loc 0xC000
OBJS := crt0.rel spi.rel scan.rel main.rel carts.rel disk.rel tape.rel files.rel keys.rel diskio.rel boot_code.rel pff.rel
SIZE := 24576

all: ../rtl/msx_loader.hex

%.rel: %.s
	sdasz80 -plosgff $@ $<
%.rel: %.c msx.h pff/pff.h pff/pffconf.h pff/diskio.h
	$(SDCC) -c -o $@ $<
pff.rel: pff/pff.c pff/pff.h pff/pffconf.h pff/diskio.h
	$(SDCC) -c -o $@ $<
boot_code.c: bootsect.asm gen_boot.py
	pasmo bootsect.asm bootsect.bin
	python3 gen_boot.py

msx_loader.ihx: $(OBJS)
	$(SDCC) $(LINK) -o $@ $(OBJS)

# The code must fit in the ROM, the variables below the stack
msx_loader.bin: msx_loader.ihx check_size.py
	python3 check_size.py msx_loader.map $(SIZE)
	makebin -s $(SIZE) $< $@

../rtl/msx_loader.hex: msx_loader.bin bin2hex.py
	python3 bin2hex.py $< $@

clean:
	rm -f *.rel *.lst *.sym *.ihx *.map *.noi *.lk *.bin $(patsubst %.rel,%.asm,$(filter-out boot_code.rel crt0.rel spi.rel scan.rel,$(OBJS)))

.PHONY: all clean
