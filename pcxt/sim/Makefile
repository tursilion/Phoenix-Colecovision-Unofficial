# Verilator simulation of the Phoenix PC/XT core.
#
#   make            build the simulator (obj_dir/Vpcxt_phoenix)
#   make images     FreeDOS hard disk image and SD card images
#   make boot       boot FreeDOS from sd32.img, print the text screen
#   make DEBUG=1    with --trace-io / --trace-mem (much slower; make clean first)
#
# Verilator runs in the docked-ise-147 image (unless verilator is on the
# PATH); the C++ is compiled on the host against tools/verilator.  The
# memory init files are read from this directory.

ROOT           := $(abspath ../..)
VERILATOR      ?= $(shell command -v verilator)
DOCKER_IMAGE   ?= docked-ise-147
VERILATOR_ROOT ?= $(ROOT)/tools/verilator
PYTHON         ?= $(ROOT)/tools/python/venv/bin/python
FREEDOS        := ../ext/freedos

RTL  := ../rtl
SRCS := $(RTL)/pcxt_phoenix.v $(RTL)/pcxt_mem.v $(RTL)/pcxt_cache.v $(RTL)/pcxt_pager.v $(RTL)/pcxt_sd.v $(RTL)/pcxt_video.v \
        $(RTL)/unit186.v $(RTL)/PIC_8259.v $(RTL)/timer8253.v $(RTL)/KB_8042.v \
        $(wildcard $(RTL)/next186/*.v) $(wildcard $(RTL)/jtopl2/*.v)
MEMS := bios0.hex bios1.hex bios2.hex bios3.hex font8x8.hex dac_default.hex
SIM  := obj_dir/Vpcxt_phoenix

all: $(SIM) $(MEMS)

VARGS := --cc --exe -O3 $(if $(DEBUG),--public-flat-rw -CFLAGS -DTB_DEBUG) -Wno-fatal -Wno-lint -Wno-style -Wno-MULTIDRIVEN \
	  --top-module pcxt_phoenix -I$(RTL)/jtopl2 $(SRCS) tb.cpp

$(SIM): $(SRCS) tb.cpp
ifneq ($(VERILATOR),)
	$(VERILATOR) $(VARGS) --build -j 0
else
	sg docker -c "docker run --rm -u $$(id -u):$$(id -g) -v $(ROOT):/w -w /w/pcxt/sim --entrypoint /opt/oss-cad-suite/bin/verilator $(DOCKER_IMAGE) $(VARGS)"
	$(MAKE) -C obj_dir -f Vpcxt_phoenix.mk -j 8 VERILATOR_ROOT=$(VERILATOR_ROOT)
endif

bios%.hex: ../bios/bios%.hex
	cp $< $@
../bios/bios0.hex ../bios/bios1.hex ../bios/bios2.hex ../bios/bios3.hex: FORCE
	$(MAKE) -C ../bios
font8x8.hex: $(RTL)/font8x8.hex
	cp $< $@
dac_default.hex: $(RTL)/dac_default.hex
	cp $< $@

mbr.bin: mbr.asm
	nasm -f bin $< -o $@

# FreeDOS kernel 2046 (8086, FAT32) and FreeCOM 0.86, GPL
FDURL := https://github.com/FDOS
$(FREEDOS)/kernel/bin/kernel.sys:
	mkdir -p $(FREEDOS)/kernel $(FREEDOS)/freecom
	curl -sL -o $(FREEDOS)/ke86f32.zip $(FDURL)/kernel/releases/download/ke2046/ke2046_86f32.zip
	curl -sL -o $(FREEDOS)/kes.zip $(FDURL)/kernel/releases/download/ke2046/ke2046s.zip
	curl -sL -o $(FREEDOS)/command.zip $(FDURL)/freecom/releases/download/com086/English.zip
	cd $(FREEDOS)/kernel && unzip -qo ../ke86f32.zip && unzip -qo ../kes.zip
	cd $(FREEDOS)/freecom && unzip -qo ../command.zip
fdboot16.bin: $(FREEDOS)/kernel/bin/kernel.sys
	cd $(FREEDOS)/kernel/SOURCE/ke2046/boot && nasm -DISFAT16 -f bin boot.asm -o $(CURDIR)/$@
fdboot12.bin: $(FREEDOS)/kernel/bin/kernel.sys
	cd $(FREEDOS)/kernel/SOURCE/ke2046/boot && nasm -DISFAT12 -f bin boot.asm -o $(CURDIR)/$@

# TOPBENCH 0.40c (Jim Leonard, MIT licence)
TOPB := ../ext/topbench
$(TOPB)/TOPBENCH.EXE:
	mkdir -p $(TOPB)
	curl -sL -o $(TOPB)/topb.zip https://github.com/MobyGamer/TOPBENCH/releases/download/0.40c/TOPBV40C.ZIP
	cd $(TOPB) && unzip -qo topb.zip

tests/adlib.com: tests/adlib.asm
	nasm -f bin $< -o $@
tests/speed.com: tests/speed.asm
	nasm -f bin $< -o $@
tests/vidrw.com: tests/vidrw.asm
	nasm -f bin $< -o $@

# video memory read-back: VIDRW.COM from AUTOEXEC.BAT
sdv.img: tests/vidrw.com mkhdd.py mbr.bin fdboot16.bin
	mkdir -p out
	printf 'VIDRW\r\n' > out/autoexec.vrw
	$(PYTHON) mkhdd.py hdd out/dosv.img --size-mb 32 KERNEL.SYS=$(FREEDOS)/kernel/bin/kernel.sys \
	  COMMAND.COM=$(FREEDOS)/freecom/plainedt/command.com AUTOEXEC.BAT=out/autoexec.vrw VIDRW.COM=tests/vidrw.com
	$(PYTHON) mkhdd.py card $@ fat16 --size-mb 64 DOSV.IMG=out/dosv.img
vidrw: all sdv.img
	$(SIM) --sd sdv.img --keys '2700:|' --ms 12000 --text

# 640K with the page file: MEMTEST.COM 1 from AUTOEXEC.BAT.  The images are in
# the folder PCXT.
tests/memtest.com: tests/memtest.asm
	nasm -f bin $< -o $@
out/PAGEFILE.DAT:
	mkdir -p out
	python3 $(ROOT)/tools/xt_pagefile.py $@
sdm.img: tests/memtest.com out/PAGEFILE.DAT mkhdd.py mbr.bin fdboot16.bin
	printf 'MEMTEST 1\r\n' > out/autoexec.mem
	$(PYTHON) mkhdd.py hdd out/dosm.img --size-mb 32 KERNEL.SYS=$(FREEDOS)/kernel/bin/kernel.sys \
	  COMMAND.COM=$(FREEDOS)/freecom/plainedt/command.com AUTOEXEC.BAT=out/autoexec.mem MEMTEST.COM=tests/memtest.com
	$(PYTHON) mkhdd.py card $@ fat16 --size-mb 64 PCXT/DOSM.IMG=out/dosm.img PCXT/PAGEFILE.DAT=out/PAGEFILE.DAT
memtest: all sdm.img
	$(SIM) --sd sdm.img --keys '1700:|' --ms 9000 --text

# speed levels: SPEED.COM from AUTOEXEC.BAT
sds.img: tests/speed.com mkhdd.py mbr.bin fdboot16.bin
	mkdir -p out
	printf 'SPEED\r\n' > out/autoexec.spd
	$(PYTHON) mkhdd.py hdd out/doss.img --size-mb 32 KERNEL.SYS=$(FREEDOS)/kernel/bin/kernel.sys \
	  COMMAND.COM=$(FREEDOS)/freecom/plainedt/command.com AUTOEXEC.BAT=out/autoexec.spd SPEED.COM=tests/speed.com
	$(PYTHON) mkhdd.py card $@ fat16 --size-mb 64 DOSS.IMG=out/doss.img
speedtest: all sds.img
	$(SIM) --sd sds.img --keys '2700:|' --ms 11000 --text

# Files for a real SD card (out/card): PCXT.IMG, a 32MB FreeDOS hard disk
# with the tests and TOPBENCH, FREEDOS.IMA, a bootable FreeDOS floppy, and the
# page file.  They go into the folder PCXT.
card: out/card/PCXT.IMG out/card/FREEDOS.IMA out/card/PAGEFILE.DAT
out/card/PAGEFILE.DAT:
	mkdir -p out/card
	python3 $(ROOT)/tools/xt_pagefile.py $@
out/card/PCXT.IMG: mkhdd.py mbr.bin fdboot16.bin tests/test13.com tests/adlib.com tests/speed.com tests/vidrw.com tests/memtest.com $(TOPB)/TOPBENCH.EXE
	mkdir -p out/card
	printf '@ECHO OFF\r\nECHO Phoenix PC/XT: TEST13 = MCGA + Adlib, ADLIB = Adlib music, SPEED = speed levels, VIDRW = video memory test, MEMTEST = memory test, TOPBENCH = benchmark\r\n' > out/autoexec.hd
	$(PYTHON) mkhdd.py hdd $@ --size-mb 32 KERNEL.SYS=$(FREEDOS)/kernel/bin/kernel.sys \
	  COMMAND.COM=$(FREEDOS)/freecom/plainedt/command.com AUTOEXEC.BAT=out/autoexec.hd \
	  TEST13.COM=tests/test13.com ADLIB.COM=tests/adlib.com SPEED.COM=tests/speed.com VIDRW.COM=tests/vidrw.com MEMTEST.COM=tests/memtest.com \
	  TOPBENCH.EXE=$(TOPB)/TOPBENCH.EXE DATABASE.INI=$(TOPB)/DATABASE.INI TOPBENCH.TXT=$(TOPB)/TOPBENCH.TXT
out/card/FREEDOS.IMA: mkhdd.py fdboot12.bin tests/adlib.com
	mkdir -p out/card
	printf '@ECHO OFF\r\nECHO Booted from the floppy image\r\n' > out/autoexec.fd
	$(PYTHON) mkhdd.py floppy $@ KERNEL.SYS=$(FREEDOS)/kernel/bin/kernel.sys \
	  COMMAND.COM=$(FREEDOS)/freecom/plainedt/command.com AUTOEXEC.BAT=out/autoexec.fd ADLIB.COM=tests/adlib.com

# simulation card with folders: PCXT has the hard disk, the page file and a
# folder of floppies.  Boots the floppy (chosen in the menu).
sdf.img: out/card/PCXT.IMG out/card/FREEDOS.IMA out/PAGEFILE.DAT
	$(PYTHON) mkhdd.py card $@ fat32 --mbr --size-mb 64 PCXT/PCXT.IMG=out/card/PCXT.IMG \
	  PCXT/FLOPPIES/FREEDOS.IMA=out/card/FREEDOS.IMA PCXT/FLOPPIES/SECOND.IMA=out/card/FREEDOS.IMA \
	  PCXT/PAGEFILE.DAT=out/PAGEFILE.DAT ROOT.IMA=out/card/FREEDOS.IMA README.TXT=Makefile
floppy: all sdf.img
	$(SIM) --sd sdf.img --ms 9500 --text --keys '2700:}}},2900:|,3100:}|,3300:|' --ppm out/fd_ --ppm-every 60

images: dos.img sd32.img sd16.img
autoexec.bat:
	printf 'ECHO Hello from the Phoenix PC/XT\r\nVER\r\n' > $@
dos.img: mkhdd.py mbr.bin fdboot16.bin autoexec.bat
	$(PYTHON) mkhdd.py hdd $@ --size-mb 32 KERNEL.SYS=$(FREEDOS)/kernel/bin/kernel.sys \
	  COMMAND.COM=$(FREEDOS)/freecom/plainedt/command.com AUTOEXEC.BAT=autoexec.bat
sd32.img: dos.img
	$(PYTHON) mkhdd.py card $@ fat32 --mbr --size-mb 64 DOS.IMG=dos.img
sd16.img: dos.img
	$(PYTHON) mkhdd.py card $@ fat16 --size-mb 64 DOS.IMG=dos.img

boot: all sd32.img
	$(SIM) --sd sd32.img --keys '2700:|' --ms 8000 --text --ppm out/boot --ppm-every 30

clean:
	rm -rf obj_dir out $(MEMS) *.img mbr.bin autoexec.bat

FORCE:
.PHONY: all images boot card memtest floppy speedtest vidrw clean FORCE

# MCGA + Adlib test: TEST13.COM runs from AUTOEXEC.BAT
tests/test13.com: tests/test13.asm
	nasm -f bin $< -o $@
sdt.img: tests/test13.com mkhdd.py mbr.bin fdboot16.bin
	printf 'TEST13\r\n' > autoexec.t13
	$(PYTHON) mkhdd.py hdd dost.img --size-mb 32 KERNEL.SYS=$(FREEDOS)/kernel/bin/kernel.sys \
	  COMMAND.COM=$(FREEDOS)/freecom/plainedt/command.com AUTOEXEC.BAT=autoexec.t13 TEST13.COM=tests/test13.com
	$(PYTHON) mkhdd.py card $@ fat16 --size-mb 64 DOST.IMG=dost.img
test13: all sdt.img
	$(SIM) --sd sdt.img --keys '2700:|' --ms 10000 --text --ppm out/t13_ --ppm-every 15 --wav out/t13.wav
