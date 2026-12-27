# The test cartridge: TITEST8.BIN, 256K, 32 banks
GCC9900 ?= $(HOME)/newtms9900-gcc/newgcc9900/bin
X := $(GCC9900)/tms9900-
OUT ?= .
$(OUT)/TITEST8.BIN: main.c start.s link.ld Makefile
	$(X)as -o $(OUT)/start.o start.s
	$(X)gcc -O1 -std=c99 -Wall -fno-builtin -c -o $(OUT)/main.o main.c
	$(X)ld -T link.ld -o $(OUT)/titest.elf $(OUT)/start.o $(OUT)/main.o $(shell $(X)gcc -print-libgcc-file-name)
	$(X)objcopy -O binary $(OUT)/titest.elf $(OUT)/titest.bin
	python3 -c "d=open('$(OUT)/titest.bin','rb').read(); assert len(d)<=8188; d+=bytes(8188-len(d)); open('$@','wb').write(b''.join(d+bytes((0,b,0,0)) for b in range(32)))"
