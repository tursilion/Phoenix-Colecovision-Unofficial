# The test cartridges for pages from the card: TIPAGE8.BIN, TIUBER8/G/E.BIN
# and, with GIGA=--giga, TIGIGA8.BIN (128M); GIGA=--huge, TIHUGE8.BIN (512M).
GCC9900 ?= $(HOME)/newtms9900-gcc/newgcc9900/bin
X := $(GCC9900)/tms9900-
OUT ?= .
all: main.c start.s link.ld mkcart.py
	$(X)as -o $(OUT)/start.o start.s
	$(X)gcc -O1 -std=c99 -Wall -fno-builtin -S -o $(OUT)/main.s main.c
	! grep -n "subreg extend" $(OUT)/main.s
	$(X)as -o $(OUT)/main.o $(OUT)/main.s
	$(X)ld -T link.ld -o $(OUT)/pages.elf $(OUT)/start.o $(OUT)/main.o $(shell $(X)gcc -print-libgcc-file-name)
	$(X)objcopy -O binary $(OUT)/pages.elf $(OUT)/pages.bin
	python3 mkcart.py $(OUT)/pages.bin 0x$$($(X)nm $(OUT)/pages.elf | sed -n 's/^0*\([0-9a-f]\{4\}\) . start$$/\1/p') $(OUT) $(GIGA)
.PHONY: all
