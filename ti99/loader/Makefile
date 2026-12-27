# Phoenix TI-99/4A loader and menu, for the 9900 itself (tms9900-gcc:
# https://github.com/mburkley/tms9900-gcc, gcc patch 1.35).
# Output: ../rtl/ti_loader.hex, the overlay's 28K ROM.

GCC9900 ?= $(HOME)/newtms9900-gcc/newgcc9900/bin
X       := $(GCC9900)/tms9900-
CFLAGS  := -Os -std=c99 -Wall -fno-builtin
OBJS    := lib.o menu.o fat.o sd.o keys.o dsk.o

all: ../rtl/ti_loader.hex

# "subreg extend" where a function saves its registers is a compiler bug: it
# goes through R0, which points at the stack there, and the return address and
# registers are lost. If the check fails, change the function until it doesn't.
%.o: %.c ti.h
	$(X)gcc $(CFLAGS) -S -o $*.gen.asm $<
	! grep -n "subreg extend" $*.gen.asm
	$(X)as -o $@ $*.gen.asm
%.o: %.s
	$(X)as -o $@ $<
loader.elf: $(OBJS) link.ld
	$(X)ld -T link.ld -Map loader.map -o $@ $(OBJS) $(shell $(X)gcc -print-libgcc-file-name)
	! grep "libgcc.a(_ashrsi3.o)\|libgcc.a(_lshrsi3.o)" loader.map   # see lib.s
loader.bin: loader.elf
	$(X)objcopy -O binary $< $@
../rtl/ti_loader.hex: loader.bin bin2hex.py
	python3 bin2hex.py $< $@
loader.lst: loader.elf
	$(X)objdump -d $< > $@

clean:
	rm -f *.gen.asm *.o *.elf *.bin *.map *.lst

.PHONY: all clean
