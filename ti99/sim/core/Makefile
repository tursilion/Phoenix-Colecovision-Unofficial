# Verilator simulation of the Phoenix TI-99/4A core.
#
#   make            the whole core (obj_dir/Vti_phoenix)
#   make FAST=1     the quick one, with vdp_model.v for the F18A (obj_fast)
#
# The F18A and the sound chip are VHDL (shared with the ColecoVision core);
# GHDL turns them into Verilog.  GHDL and Verilator run in the
# docked-ise-147 image; the C++ is compiled on the host against
# tools/verilator.

ROOT           := $(abspath ../../..)
DOCKER_IMAGE   ?= docked-ise-147
VERILATOR_ROOT ?= $(ROOT)/tools/verilator
DOCKER         := sg docker -c
DRUN           = docker run --rm -u $$(id -u):$$(id -g) -v $(ROOT):/w -w /w/ti99/sim/core

RTL  := ../../rtl
F18A := $(ROOT)/rtl/f18a
F18A_SRCS := f18a_version.vhd f18a_single_port_ram.vhd f18a_vram.vhd f18a_color.vhd \
	f18a_counters.vhd f18a_div32x16.vhd f18a_gpu.vhd f18a_cpu.vhd f18a_sprites.vhd \
	f18a_tiles.vhd f18a_vga_cont_640_60.vhd f18a_core.vhd
SRCS := $(addprefix $(RTL)/,ti_phoenix.v ti_pages.v ti_sid.v tms5200.v ti_osd.v ti_ps2.v ti_keys.v ti_9901.v tms9900.v) \
        sn76489_audio_syn.v $(if $(FAST),vdp_model.v,f18a_core_syn.v)
MEMS := ti_font.hex ti_loader.hex ti_keymap.hex ti_sidfc.hex tms5200_tab.hex
OBJ  ?= $(if $(FAST),obj_fast,obj_dir)
SIM  := $(OBJ)/Vti_phoenix

all: $(SIM) $(MEMS)

$(SIM): $(SRCS) tb.cpp
	$(DOCKER) "$(DRUN) --entrypoint /opt/oss-cad-suite/bin/verilator $(DOCKER_IMAGE) --cc --exe -O3 --no-timing $(if $(FAST),-CFLAGS -DFAST) -Wno-fatal -Wno-lint -Wno-style --top-module ti_phoenix --Mdir $(OBJ) $(SRCS) tb.cpp"
	$(MAKE) -C $(OBJ) -f Vti_phoenix.mk -s -j 16 OPT_FAST=-O3 VERILATOR_ROOT=$(VERILATOR_ROOT)

GHDL := export PATH=/opt/oss-cad-suite/bin:\$$PATH; mkdir -p ghdlwork; ghdl
f18a_core_syn.v: f18a_tile_linebuf_sim.vhd $(addprefix $(F18A)/,$(F18A_SRCS))
	$(DOCKER) "$(DRUN) --entrypoint bash $(DOCKER_IMAGE) -c '$(GHDL) -a --workdir=ghdlwork --std=08 -fsynopsys f18a_tile_linebuf_sim.vhd $(addprefix /w/rtl/f18a/,$(F18A_SRCS)) && ghdl --synth --workdir=ghdlwork --std=08 -fsynopsys --out=verilog f18a_core > $@'"
	sed -i -E 's/\bbyte\b/byte_s/g' $@    # a SystemVerilog keyword
sn76489_audio_syn.v: $(ROOT)/rtl/audio/sn76489_audio.vhd $(RTL)/ti_sound.vhd
	$(DOCKER) "$(DRUN) --entrypoint bash $(DOCKER_IMAGE) -c '$(GHDL) -a --workdir=ghdlwork --std=08 -fsynopsys /w/rtl/audio/sn76489_audio.vhd /w/ti99/rtl/ti_sound.vhd && ghdl --synth --workdir=ghdlwork --std=08 -fsynopsys --out=verilog ti_sound > $@'"

$(MEMS): %.hex: $(RTL)/%.hex
	cp $< $@
$(RTL)/ti_loader.hex: FORCE
	$(MAKE) -s -C ../../loader
FORCE:

.PHONY: all FORCE
