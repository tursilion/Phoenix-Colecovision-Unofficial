# Verilator simulation of the Phoenix Atari 800XL core.
#
#   make -j6        build the simulator (obj_dir/Vatari_phoenix)
#   make test       the tests (tests/run.py; JOBS=8 at a time)
#
# The Atari's ROMs come from A8_ROMS (ATARIXL.ROM, ATARIBAS.ROM, ATARIOSB.ROM).
# GHDL turns the VHDL (Mark Watson's chips, the T65) into Verilog; it
# and Verilator run in the docked-ise-147 image, the C++ is compiled on the host.

ROOT           := $(abspath ../..)
VERILATOR_ROOT ?= $(ROOT)/tools/verilator
PYTHON         ?= $(ROOT)/tools/python/venv/bin/python
A8_ROMS        ?= /mnt/d/emu/atari8
DRUN           = docker run --rm -u $$(id -u):$$(id -g) -v $(ROOT):/w -w /w/atari800/sim

RTL  := ../rtl
W    := watson
VHDS := t65/T65_Pack.vhd t65/T65_MCode.vhd t65/T65_ALU.vhd t65/T65.vhd a8_t65.vhd
CHIPV := $(addprefix $(W)/,delay_line.vhdl latch_delay_line.vhdl wide_delay_line.vhdl synchronizer.vhdl generic_ram_infer.vhdl \
  complete_address_decoder.vhdl simple_counter.vhdl syncreset_enable_divider.vhd antic_counter.vhdl antic_dma_clock.vhdl antic.vhdl \
  gtia_player.vhdl gtia_priority.vhdl gtia_priority_store.vhdl gtia.vhdl pokey_poly_4.vhdl pokey_poly_5.vhdl pokey_poly_17_9.vhdl \
  pokey_noise_filter.vhdl pokey_countdown_timer.vhdl pokey_keyboard_scanner.vhdl pokey.vhdl pia.vhdl)
SRCS := $(wildcard $(RTL)/*.v) t65_syn.v antic_syn.v gtia_syn.v pokey_syn.v pia_syn.v t65_gate.v
MEMS := a8_font.hex a8_loader.hex a8_keymap.hex a8_palette.hex a8_volume.hex
SIM  := obj_dir/Vatari_phoenix

all: $(SIM) $(MEMS)

VARGS := --default-language 1364-2005 --cc --exe --savable -O3 --x-assign fast --x-initial fast --no-timing -Wno-fatal -Wno-lint -Wno-style --top-module atari_phoenix $(SRCS) tb.cpp

PROFDATA ?= $(firstword $(shell which llvm-profdata llvm-profdata-14))

# A card with nothing but the ROMs
out/roms.img: mksd.py
	mkdir -p out
	$(PYTHON) mksd.py $@ fat16 $(foreach r,ATARIXL ATARIBAS ATARIOSB,ATARI800/$(r).ROM=$(A8_ROMS)/$(r).ROM)

# clang with a profile of a short run is twice as fast as gcc
VMAKE = $(MAKE) -C obj_dir -f Vatari_phoenix.mk -s -j 16 VERILATOR_ROOT=$(VERILATOR_ROOT) CXX=clang++ LINK=clang++
PROF  = $(CURDIR)/obj_dir/prof
$(SIM): $(SRCS) tb.cpp $(MEMS) out/roms.img
	rm -rf obj_dir
	sg docker -c "$(DRUN) --entrypoint /opt/oss-cad-suite/bin/verilator docked-ise-147 $(VARGS)"
	$(VMAKE) OPT_FAST="-O2 -march=native -fprofile-generate=$(PROF)" USER_LDFLAGS=-fprofile-generate=$(PROF)
	./$(SIM) --sd out/roms.img --keys "340:{ESC}" --ms 700 --quiet
	$(PROFDATA) merge -o $(PROF).data $(PROF)
	rm -f obj_dir/*.o obj_dir/*.a obj_dir/*.gch $(SIM)
	$(VMAKE) OPT_FAST="-O3 -march=native -fprofile-use=$(PROF).data"

# (ALU_QS: GHDL gives the ALU's output the name of T65's signal ALU_Q)
GHDLP = sg docker -c "$(DRUN) --entrypoint bash docked-ise-147 -c 'export PATH=/opt/oss-cad-suite/bin:\$$PATH; mkdir -p ghdlwork/$(1); $(2)'"
G     = ghdl
GOPT  = --std=08 -fsynopsys -frelaxed
t65_syn.v: $(addprefix $(RTL)/,$(VHDS))
	$(call GHDLP,t65,for f in $(VHDS); do sed s/ALU_Q/ALU_QS/g ../rtl/\$$f > ghdlwork/\$$(basename \$$f); done; $(G) -a --workdir=ghdlwork/t65 $(GOPT) $(addprefix ghdlwork/,$(notdir $(VHDS))) && $(G) --synth --workdir=ghdlwork/t65 $(GOPT) --out=verilog a8_t65 > $@)
	sed -i 's/^module a8_t65$$/module a8_t65_core/' $@     # (t65_gate.v)
# (sub-entities of the same name but other generics differ from file to file, so each gets a prefix)
%_syn.v: $(addprefix $(RTL)/,$(CHIPV))
	$(call GHDLP,$*,$(G) -a --workdir=ghdlwork/$* $(GOPT) $(addprefix $(RTL)/,$(CHIPV)) && $(G) --synth --workdir=ghdlwork/$* $(GOPT) --out=verilog $* > $@)
	python3 prefix.py $@ $*

$(MEMS): %.hex: $(RTL)/%.hex
	cp $< $@

JOBS ?= 8
test: all
	$(PYTHON) tests/gen.py out/tests
	A8_ROMS=$(A8_ROMS) $(PYTHON) tests/run.py -j $(JOBS) $(T)

clean:
	rm -rf obj_dir out ghdlwork *_syn.v $(MEMS)

.PHONY: all test clean
