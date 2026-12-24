# Verilator simulation of the Phoenix NABU PC core.
#
#   make            build the simulator (obj_dir/Vnabu_phoenix)
#   make sd.img     SD card: the ROM and the test media in NABU/ (the ROM
#                   from NABU_ROM, the media from ../ext; see the README)
#   make test       start the test program: menu, loading over the HCCA,
#                   keyboard and joystick (checked in the NABU's RAM)
#
# The F18A and the YM2149 are VHDL (shared with the ColecoVision core);
# GHDL turns them into Verilog for Verilator (f18a_core_syn.v,
# ym2149_audio_syn.v).  The F18A's tile line buffer is a Xilinx
# primitive, replaced by f18a_tile_linebuf_sim.vhd here.
#
# GHDL and Verilator run in the docked-ise-147 image (unless verilator is
# on the PATH); the C++ is compiled on the host against tools/verilator.

ROOT           := $(abspath ../..)
VERILATOR      ?= $(shell command -v verilator)
DOCKER_IMAGE   ?= docked-ise-147
VERILATOR_ROOT ?= $(ROOT)/tools/verilator
PYTHON         ?= $(ROOT)/tools/python/venv/bin/python
NABU_ROM       ?= /mnt/d/work/phoenix/classic99Nabu/dist/NABU_ROM_90020060_revA.BIN
EXT            := ../ext
DOCKER         := sg docker -c
DRUN           = docker run --rm -u $$(id -u):$$(id -g) -v $(ROOT):/w -w /w/nabu/sim

RTL  := ../rtl
F18A := $(ROOT)/rtl/f18a
F18A_SRCS := f18a_version.vhd f18a_single_port_ram.vhd f18a_vram.vhd f18a_color.vhd \
	f18a_counters.vhd f18a_div32x16.vhd f18a_gpu.vhd f18a_cpu.vhd f18a_sprites.vhd \
	f18a_tiles.vhd f18a_vga_cont_640_60.vhd f18a_core.vhd
SRCS := $(RTL)/nabu_phoenix.v $(RTL)/nabu_osd.v $(RTL)/nabu_ps2.v \
        $(wildcard $(RTL)/tv80/*.v) \
        $(RTL)/wdc65c02/cpu_65c02.v $(RTL)/wdc65c02/cpu_alu.v \
        f18a_core_syn.v ym2149_audio_syn.v
MEMS := nabu_font.hex nabu_loader.hex
OBJ  ?= obj_dir
SIM  := $(OBJ)/Vnabu_phoenix

all: $(SIM) $(MEMS)

VARGS := --cc --exe -O3 --no-timing $(if $(TRACE),+define+NABU_TRACE) -Wno-fatal -Wno-lint -Wno-style \
	  --top-module nabu_phoenix --Mdir $(OBJ) $(SRCS) tb.cpp

$(SIM): $(SRCS) tb.cpp
ifneq ($(VERILATOR),)
	$(VERILATOR) $(VARGS) --build -j 0
else
	$(DOCKER) "$(DRUN) --entrypoint /opt/oss-cad-suite/bin/verilator $(DOCKER_IMAGE) $(VARGS)"
	$(MAKE) -C $(OBJ) -f Vnabu_phoenix.mk -j 8 VERILATOR_ROOT=$(VERILATOR_ROOT)
endif

GHDL := export PATH=/opt/oss-cad-suite/bin:\$$PATH; mkdir -p ghdlwork; ghdl
f18a_core_syn.v: f18a_tile_linebuf_sim.vhd $(addprefix $(F18A)/,$(F18A_SRCS))
	$(DOCKER) "$(DRUN) --entrypoint bash $(DOCKER_IMAGE) -c '$(GHDL) -a --workdir=ghdlwork --std=08 -fsynopsys f18a_tile_linebuf_sim.vhd $(addprefix /w/rtl/f18a/,$(F18A_SRCS)) && ghdl --synth --workdir=ghdlwork --std=08 -fsynopsys --out=verilog f18a_core > $@'"
	sed -i -E 's/\bbyte\b/byte_s/g' $@    # a SystemVerilog keyword
ym2149_audio_syn.v: $(ROOT)/rtl/audio/ym2149_audio.vhd
	$(DOCKER) "$(DRUN) --entrypoint bash $(DOCKER_IMAGE) -c '$(GHDL) -a --workdir=ghdlwork --std=08 -fsynopsys /w/rtl/audio/ym2149_audio.vhd && ghdl --synth --workdir=ghdlwork --std=08 -fsynopsys --out=verilog ym2149_audio > $@'"

nabu_font.hex: $(RTL)/nabu_font.hex
	cp $< $@
nabu_loader.hex: $(RTL)/nabu_loader.hex
	cp $< $@
$(RTL)/nabu_loader.hex: FORCE
	$(MAKE) -C ../loader
$(RTL)/nabu_font.hex: $(RTL)/gen_font.py
	cd $(RTL) && python3 gen_font.py

# Test media
tests/test.bin: tests/test.asm
	cd tests && pasmo test.asm test.bin
tests/TEST.NAB: tests/test.bin
	cp $< $@

# The card: NABU/NABU.ROM, NABU/TEST.NAB, the arcade games in NABU/GAMES,
# cycle 1 in NABU/CYCLE1, Ishkur CP/M (from the Internet Adapter's
# bundle) in NABU/CPM
GAMES := $(EXT)/dl/NABU_Arcade
CPMD  := $(EXT)/dl/NABU_Server_Linux_v2.0/cpm
sd.img: tests/TEST.NAB mksd.py $(NABU_ROM)
	rm -f $@
	$(PYTHON) mksd.py $@ fat32 --size-mb 320 --cluster-kb 4 NABU/NABU.ROM=$(NABU_ROM) NABU/TEST.NAB=tests/TEST.NAB \
	  $$(test -d $(GAMES) && echo NABU/GAMES/PACMAN.NAB=$(GAMES)/pac-man.nabu \
	     NABU/GAMES/GALAXIAN.NAB=$(GAMES)/GALAXIAN.nabu NABU/GAMES/NABUTRIS.NAB=$(GAMES)/Nabutris.nabu) \
	  $$(test -d $(EXT)/cycles/cycle1 && for f in $(EXT)/cycles/cycle1/*.pak; do \
	       b=$$(basename $$f .pak); echo NABU/CYCLE1/$$b.PAK=$$f; done) \
	  $$(test -d $(CPMD) && echo NABU/CPM/BOOT.NAB=$(CPMD)/NDSK_BOOT.nabu NABU/CPM/CPM22.SYS=$(CPMD)/cpm22.sys \
	     NABU/CPM/FONT.GRB=$(CPMD)/FONT.GRB NABU/CPM/NDSK_A.IMG=$(CPMD)/NDSK_A.IMG)

# Menu: Enter on [Start the NABU]... the list is: [Start], [Reset], folders
# (../ CPM/ CYCLE1/ GAMES/), TEST.NAB: down 6 times, Enter.  Then the test
# program echoes keys and the joystick into its RAM.  --warm skips the
# ROM's self test (seconds).
TEST_KEYS := 800:}}}}}}|,1800:ab
TEST_STICK := 1950:18
test: all sd.img
	mkdir -p out
	./$(SIM) --warm --sd sd.img --ram out/ram.bin --ms 2100 \
	  --ppm out/test --ppm-every 30 --keys '$(TEST_KEYS)' --stick '$(TEST_STICK)'
	python3 tests/check.py out/ram.bin

clean:
	rm -rf obj_dir obj_tr out ghdlwork $(MEMS) sd.img tests/*.bin tests/TEST.NAB

.PHONY: all test clean FORCE
