# Verilator simulation of the Phoenix Coleco ADAM core.
#
#   make            build the simulator (obj_dir/Vadam_phoenix)
#   make roms       the ADAM's ROMs for the simulation (from the MiSTer
#                   ColecoAdam core, fetched into ../ext; not for the card)
#   make sd.img     SD card: ROMs and the test media in ADAM/
#   make test       boot the test disk: menu, boot, keyboard, block write
#                   (checked in the card image), F12 menu
#
# The F18A and the SN76489 are VHDL (shared with the ColecoVision core);
# GHDL turns them into Verilog for Verilator (f18a_core_syn.v,
# sn76489_audio_syn.v).  The F18A's tile line buffer is a Xilinx
# primitive, replaced by f18a_tile_linebuf_sim.vhd here.
#
# GHDL and Verilator run in the docked-ise-147 image (unless verilator is
# on the PATH); the C++ is compiled on the host against tools/verilator.

ROOT           := $(abspath ../..)
VERILATOR      ?= $(shell command -v verilator)
DOCKER_IMAGE   ?= docked-ise-147
VERILATOR_ROOT ?= $(ROOT)/tools/verilator
PYTHON         ?= $(ROOT)/tools/python/venv/bin/python
MISTER         := ../ext/ColecoAdam_MiSTer
DOCKER         := sg docker -c
DRUN           = docker run --rm -u $$(id -u):$$(id -g) -v $(ROOT):/w -w /w/adam/sim

RTL  := ../rtl
F18A := $(ROOT)/rtl/f18a
F18A_SRCS := f18a_version.vhd f18a_single_port_ram.vhd f18a_vram.vhd f18a_color.vhd \
	f18a_counters.vhd f18a_div32x16.vhd f18a_gpu.vhd f18a_cpu.vhd f18a_sprites.vhd \
	f18a_tiles.vhd f18a_vga_cont_640_60.vhd f18a_core.vhd
SRCS := $(RTL)/adam_phoenix.v $(RTL)/adam_osd.v $(RTL)/adam_ps2.v \
        $(wildcard $(RTL)/tv80/*.v) \
        $(RTL)/wdc65c02/cpu_65c02.v $(RTL)/wdc65c02/cpu_alu.v \
        f18a_core_syn.v sn76489_audio_syn.v
MEMS := adam_font.hex adam_loader.hex
OBJ  ?= obj_dir
SIM  := $(OBJ)/Vadam_phoenix

all: $(SIM) $(MEMS)

VARGS := --cc --exe -O3 --no-timing $(if $(TRACE),+define+ADAM_TRACE) -Wno-fatal -Wno-lint -Wno-style \
	  --top-module adam_phoenix --Mdir $(OBJ) $(SRCS) tb.cpp

$(SIM): $(SRCS) tb.cpp
ifneq ($(VERILATOR),)
	$(VERILATOR) $(VARGS) --build -j 0
else
	$(DOCKER) "$(DRUN) --entrypoint /opt/oss-cad-suite/bin/verilator $(DOCKER_IMAGE) $(VARGS)"
	$(MAKE) -C $(OBJ) -f Vadam_phoenix.mk -j 8 VERILATOR_ROOT=$(VERILATOR_ROOT)
endif

GHDL := export PATH=/opt/oss-cad-suite/bin:\$$PATH; mkdir -p ghdlwork; ghdl
f18a_core_syn.v: f18a_tile_linebuf_sim.vhd $(addprefix $(F18A)/,$(F18A_SRCS))
	$(DOCKER) "$(DRUN) --entrypoint bash $(DOCKER_IMAGE) -c '$(GHDL) -a --workdir=ghdlwork --std=08 -fsynopsys f18a_tile_linebuf_sim.vhd $(addprefix /w/rtl/f18a/,$(F18A_SRCS)) && ghdl --synth --workdir=ghdlwork --std=08 -fsynopsys --out=verilog f18a_core > $@'"
	sed -i -E 's/\bbyte\b/byte_s/g' $@    # a SystemVerilog keyword
sn76489_audio_syn.v: $(ROOT)/rtl/audio/sn76489_audio.vhd
	$(DOCKER) "$(DRUN) --entrypoint bash $(DOCKER_IMAGE) -c '$(GHDL) -a --workdir=ghdlwork --std=08 -fsynopsys /w/rtl/audio/sn76489_audio.vhd && ghdl --synth --workdir=ghdlwork --std=08 -fsynopsys --out=verilog -gMIN_PERIOD_CNT_G=17 sn76489_audio > $@'"

adam_font.hex: $(RTL)/adam_font.hex
	cp $< $@
adam_loader.hex: $(RTL)/adam_loader.hex
	cp $< $@
$(RTL)/adam_loader.hex: FORCE
	$(MAKE) -C ../loader
$(RTL)/adam_font.hex: $(RTL)/gen_font.py
	cd $(RTL) && python3 gen_font.py

# The ADAM's ROMs, for the simulation only (Coleco's copyright)
$(MISTER)/rtl/WRITER.ROM:
	git clone -q --depth 1 https://github.com/MiSTer-devel/ColecoAdam_MiSTer.git $(MISTER)
roms/WRITER.ROM: $(MISTER)/rtl/WRITER.ROM
	mkdir -p roms
	cp $< $@
roms/EOS.ROM: $(MISTER)/rtl/WRITER.ROM
	mkdir -p roms
	head -c 8192 $(MISTER)/rtl/EOS.ROM > $@
roms/COLECO.ROM: $(MISTER)/rtl/WRITER.ROM
	mkdir -p roms
	python3 -c "import sys; d=bytes(int(x,16) for x in open(sys.argv[1]).read().split()); open(sys.argv[2],'wb').write(d)" $(MISTER)/rtl/bios.hex $@
roms: roms/WRITER.ROM roms/EOS.ROM roms/COLECO.ROM

# Test media
tests/boot.bin: tests/boot.asm
	cd tests && pasmo boot.asm boot.bin
tests/TEST.DSK: tests/boot.bin tests/mkdisk.py
	python3 tests/mkdisk.py disk $< $@

sd.img: roms tests/TEST.DSK mksd.py
	rm -f $@
	$(PYTHON) mksd.py $@ fat32 ADAM/WRITER.ROM=roms/WRITER.ROM ADAM/EOS.ROM=roms/EOS.ROM \
	  ADAM/COLECO.ROM=roms/COLECO.ROM ADAM/TEST.DSK=tests/TEST.DSK

TEST_KEYS := 600:}}}|,750:`,2200:ab
test: all sd.img
	mkdir -p out
	./$(SIM) --sd sd.img --sd-out out/sd_after.img --ram out/ram.bin --ms 2700 \
	  --ppm out/test --ppm-every 30 --keys '$(TEST_KEYS)'
	$(PYTHON) -c "from pyfatfs.PyFatFS import PyFatFS; fs=PyFatFS('out/sd_after.img'); open('out/TEST_after.DSK','wb').write(fs.readbytes('/ADAM/TEST.DSK'))"
	python3 tests/mkdisk.py check out/TEST_after.DSK
	python3 -c "import sys; d=open('out/ram.bin','rb').read(); sys.exit(0 if d[0xE000:0xE002] == b'ab' else 'keys not received: %r' % d[0xE000:0xE002])"
	python3 -c "print('keys: OK')"

clean:
	rm -rf obj_dir obj_tr out roms ghdlwork $(MEMS) sd.img sd0.img tests/*.bin tests/TEST.DSK

.PHONY: all roms test clean FORCE
