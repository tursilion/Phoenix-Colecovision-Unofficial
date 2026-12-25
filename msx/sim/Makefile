# Verilator simulation of the Phoenix MSX core.
#
#   make            build the simulator (obj_dir/Vmsx_phoenix)
#   make FAST=1     the quick one, with vdp_model.v for the F18A (obj_fast)
#   make test       the functional tests (tests/run.py; JOBS=8 at a time)
#
# The MSX's own ROMs (for the tests with BASIC, disks and tapes) come from
# MSX_ROMS, C-BIOS from CBIOS (its 0.29a release, unpacked).
#
# The F18A and the YM2149 are VHDL (shared with the ColecoVision core);
# GHDL turns them into Verilog for Verilator.  GHDL and Verilator run in the
# docked-ise-147 image (unless verilator is on the PATH); the C++ is
# compiled on the host against tools/verilator.

ROOT           := $(abspath ../..)
VERILATOR      ?= $(shell command -v verilator)
DOCKER_IMAGE   ?= docked-ise-147
VERILATOR_ROOT ?= $(ROOT)/tools/verilator
PYTHON         ?= $(ROOT)/tools/python/venv/bin/python
MSX_ROMS       ?= /mnt/d/emu/msx
CBIOS          ?= ../ext/cbios-0.29a/roms
DOCKER         := sg docker -c
DRUN           = docker run --rm -u $$(id -u):$$(id -g) -v $(ROOT):/w -w /w/msx/sim

RTL  := ../rtl
F18A := $(ROOT)/rtl/f18a
F18A_SRCS := f18a_version.vhd f18a_single_port_ram.vhd f18a_vram.vhd f18a_color.vhd \
	f18a_counters.vhd f18a_div32x16.vhd f18a_gpu.vhd f18a_cpu.vhd f18a_sprites.vhd \
	f18a_tiles.vhd f18a_vga_cont_640_60.vhd f18a_core.vhd
SRCS := $(wildcard $(RTL)/*.v) $(wildcard $(RTL)/tv80/*.v) ym2149_audio_syn.v \
        $(if $(FAST),vdp_model.v,f18a_core_syn.v)
MEMS := msx_font.hex msx_loader.hex msx_keymap.hex
OBJ  ?= $(if $(FAST),obj_fast,obj_dir)
SIM  := $(OBJ)/Vmsx_phoenix

all: $(SIM) $(MEMS)

VARGS := --cc --exe -O3 --no-timing $(if $(TRACE),+define+MSX_TRACE) $(if $(FAST),-CFLAGS -DFAST) -Wno-fatal -Wno-lint -Wno-style \
	  --top-module msx_phoenix --Mdir $(OBJ) $(SRCS) tb.cpp

$(SIM): $(SRCS) tb.cpp
ifneq ($(VERILATOR),)
	$(VERILATOR) $(VARGS) --build -j 0
else
	$(DOCKER) "$(DRUN) --entrypoint /opt/oss-cad-suite/bin/verilator $(DOCKER_IMAGE) $(VARGS)"
	$(MAKE) -C $(OBJ) -f Vmsx_phoenix.mk -s -j 16 OPT_FAST=-O3 VERILATOR_ROOT=$(VERILATOR_ROOT)
endif

GHDL := export PATH=/opt/oss-cad-suite/bin:\$$PATH; mkdir -p ghdlwork; ghdl
f18a_core_syn.v: f18a_tile_linebuf_sim.vhd $(addprefix $(F18A)/,$(F18A_SRCS))
	$(DOCKER) "$(DRUN) --entrypoint bash $(DOCKER_IMAGE) -c '$(GHDL) -a --workdir=ghdlwork --std=08 -fsynopsys f18a_tile_linebuf_sim.vhd $(addprefix /w/rtl/f18a/,$(F18A_SRCS)) && ghdl --synth --workdir=ghdlwork --std=08 -fsynopsys --out=verilog f18a_core > $@'"
	sed -i -E 's/\bbyte\b/byte_s/g' $@    # a SystemVerilog keyword
ym2149_audio_syn.v: $(ROOT)/rtl/audio/ym2149_audio.vhd
	$(DOCKER) "$(DRUN) --entrypoint bash $(DOCKER_IMAGE) -c '$(GHDL) -a --workdir=ghdlwork --std=08 -fsynopsys /w/rtl/audio/ym2149_audio.vhd && ghdl --synth --workdir=ghdlwork --std=08 -fsynopsys --out=verilog ym2149_audio > $@'"

$(MEMS): %.hex: $(RTL)/%.hex
	cp $< $@
$(RTL)/msx_loader.hex: FORCE
	$(MAKE) -C ../loader
FORCE:

JOBS ?= 8
test:
	$(MAKE) FAST=1
	MSX_ROMS=$(wildcard $(MSX_ROMS)) CBIOS=$(abspath $(CBIOS)) $(PYTHON) tests/run.py -j $(JOBS) $(T)

clean:
	rm -rf obj_dir obj_fast obj_tr out ghdlwork $(MEMS)

.PHONY: all test clean FORCE
