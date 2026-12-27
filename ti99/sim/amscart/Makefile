# The big AMS's test cartridge, TIAMS8.BIN
GCC9900 ?= $(HOME)/newtms9900-gcc/newgcc9900/bin
X := $(GCC9900)/tms9900-
OUT ?= .
all: main.c start.s link.ld
	$(X)as -o $(OUT)/start.o start.s
	$(X)gcc -O1 -std=c99 -Wall -fno-builtin -S -o $(OUT)/main.s main.c
	! grep -n "subreg extend" $(OUT)/main.s
	$(X)as -o $(OUT)/main.o $(OUT)/main.s
	$(X)ld -T link.ld -o $(OUT)/ams.elf $(OUT)/start.o $(OUT)/main.o $(shell $(X)gcc -print-libgcc-file-name)
	$(X)objcopy -O binary $(OUT)/ams.elf $(OUT)/ams.bin
	python3 -c "d = open('$(OUT)/ams.bin', 'rb').read(); assert len(d) <= 8192; open('$(OUT)/TIAMS8.BIN', 'wb').write(d.ljust(8192, b'\0'))"
.PHONY: all
