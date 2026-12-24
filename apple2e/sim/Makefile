# Verilator simulation of the Phoenix Apple IIe core.
#
#   make            build the simulator (obj_dir/Va2_phoenix)
#   make roms       the Apple's ROMs for the simulation (from the MiSTer
#                   Apple-II core, fetched into ../ext; not for the card)
#   make sd.img     SD card: ROMs in APPLE2/, the test disk APPLE2/TEST.DSK
#   make test       boot the test disk: menu, boot, Mockingboard, sector
#                   write (checked in the card image), colour bars, F12 menu
#
# Verilator runs in the docked-ise-147 image (unless verilator is on the
# PATH); the C++ is compiled on the host against tools/verilator.

ROOT           := $(abspath ../..)
VERILATOR      ?= $(shell command -v verilator)
DOCKER_IMAGE   ?= docked-ise-147
VERILATOR_ROOT ?= $(ROOT)/tools/verilator
PYTHON         ?= $(ROOT)/tools/python/venv/bin/python
MISTER         := ../ext/Apple-II_MiSTer

RTL  := ../rtl
SRCS := $(RTL)/a2_phoenix.v $(RTL)/a2_video.v $(RTL)/a2_disk.v $(RTL)/a2_keyboard.v \
        $(RTL)/mockingboard.v $(RTL)/via6522.v $(RTL)/ay2.v \
        $(RTL)/wdc65c02/cpu_65c02.v $(RTL)/wdc65c02/cpu_alu.v
MEMS := a2_font.hex a2_loader.hex
SIM  := obj_dir/Va2_phoenix

all: $(SIM) $(MEMS)

VARGS := --cc --exe -O3 $(if $(TRACE),+define+A2_TRACE) -Wno-fatal -Wno-lint -Wno-style \
	  --top-module a2_phoenix $(SRCS) tb.cpp

$(SIM): $(SRCS) tb.cpp
ifneq ($(VERILATOR),)
	$(VERILATOR) $(VARGS) --build -j 0
else
	sg docker -c "docker run --rm -u $$(id -u):$$(id -g) -v $(ROOT):/w -w /w/apple2e/sim --entrypoint /opt/oss-cad-suite/bin/verilator $(DOCKER_IMAGE) $(VARGS)"
	$(MAKE) -C obj_dir -f Va2_phoenix.mk -j 8 VERILATOR_ROOT=$(VERILATOR_ROOT)
endif

a2_font.hex: $(RTL)/a2_font.hex
	cp $< $@
a2_loader.hex: $(RTL)/a2_loader.hex
	cp $< $@
$(RTL)/a2_loader.hex: FORCE
	$(MAKE) -C ../loader
$(RTL)/a2_font.hex: $(RTL)/gen_font.py
	cd $(RTL) && python3 gen_font.py

# The Apple's ROMs, for the simulation only (Apple's copyright)
$(MISTER)/rtl/roms/apple2e.hex:
	git clone -q --depth 1 https://github.com/MiSTer-devel/Apple-II_MiSTer.git $(MISTER)
roms/APPLE2E.ROM: $(MISTER)/rtl/roms/apple2e.hex
	mkdir -p roms
	python3 -c "import sys; d=bytes(int(x,16) for x in open(sys.argv[1]).read().split()); open(sys.argv[2],'wb').write(d)" $< $@
roms/DISK2.ROM: $(MISTER)/rtl/roms/apple2e.hex
	mkdir -p roms
	cp $(MISTER)/rtl/roms/slot6.rom $@
roms/VIDEO.ROM: $(MISTER)/rtl/roms/apple2e.hex
	mkdir -p roms
	cp "$(MISTER)/rtl/roms/Apple IIe Video UK-US - Enhanced - 342-0273-A -  Part1 - 2732.bin" $@
roms: roms/APPLE2E.ROM roms/DISK2.ROM roms/VIDEO.ROM

# Test disk
tests/wdata.inc: tests/mkdisk.py
	python3 tests/mkdisk.py inc $@
tests/boot.bin: tests/boot.s tests/boot.cfg tests/wdata.inc
	cd tests && ca65 -o boot.o boot.s && ld65 -C boot.cfg -o boot.bin boot.o
tests/TEST.DSK: tests/boot.bin tests/mkdisk.py
	python3 tests/mkdisk.py disk $< $@

sd.img: roms tests/TEST.DSK mksd.py
	$(PYTHON) mksd.py $@ fat32 APPLE2/APPLE2E.ROM=roms/APPLE2E.ROM APPLE2/DISK2.ROM=roms/DISK2.ROM \
	  APPLE2/VIDEO.ROM=roms/VIDEO.ROM APPLE2/TEST.DSK=tests/TEST.DSK

TEST_KEYS := 400:}|,8300:~,8800:`
test: all sd.img
	mkdir -p out
	./$(SIM) --sd sd.img --sd-out out/sd_after.img --ms 9500 --ppm out/test --ppm-every 30 \
	  --wav out/test.wav --keys '$(TEST_KEYS)' --text
	$(PYTHON) -c "from pyfatfs.PyFatFS import PyFatFS; fs=PyFatFS('out/sd_after.img'); open('out/TEST_after.DSK','wb').write(fs.readbytes('/APPLE2/TEST.DSK'))"
	python3 tests/mkdisk.py check out/TEST_after.DSK

clean:
	rm -rf obj_dir out roms $(MEMS) sd.img tests/*.bin tests/*.o tests/wdata.inc tests/TEST.DSK

.PHONY: all roms test clean FORCE
