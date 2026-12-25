# Verilator simulation of the Phoenix C64 core.
#
#   make            build the simulator (obj_dir/Vc64_phoenix)
#   make test       the tests (tests/run.py; JOBS=8 at a time)
#
# The C64's own ROMs come from C64_ROMS (VICE's files: c64/basic, kernal and
# chargen, drives/dos1541).  GHDL turns the VHDL (T65, 6522) into Verilog; it
# and Verilator run in the docked-ise-147 image, the C++ is compiled on the host.

ROOT           := $(abspath ../..)
VERILATOR_ROOT ?= $(ROOT)/tools/verilator
PYTHON         ?= $(ROOT)/tools/python/venv/bin/python
C64_ROMS       ?= /mnt/d/emu/c64
DRUN           = docker run --rm -u $$(id -u):$$(id -g) -v $(ROOT):/w -w /w/c64/sim

RTL  := ../rtl
VHDS := t65/T65_Pack.vhd t65/T65_MCode.vhd t65/T65_ALU.vhd t65/T65.vhd c64_t65.vhd via6522.vhd
SRCS := $(wildcard $(RTL)/*.v) $(filter-out %/common.v,$(wildcard $(RTL)/kawari/*.v)) t65_syn.v via_syn.v t65_gate.v
MEMS := c64_font.hex c64_loader.hex c64_keymap.hex c64_sidfc.hex
SIM  := obj_dir/Vc64_phoenix

all: $(SIM) $(MEMS)

VARGS := --default-language 1364-2005 --cc --exe --savable -O3 --x-assign fast --x-initial fast -DSIM_GATE=1 --no-timing -I$(RTL)/kawari -Wno-fatal -Wno-lint -Wno-style --top-module c64_phoenix $(SRCS) tb.cpp

PROFDATA ?= $(firstword $(shell which llvm-profdata llvm-profdata-14))

# A card with nothing but the ROMs
out/roms.img: mksd.py
	mkdir -p out
	$(PYTHON) mksd.py $@ fat16 C64/BASIC.ROM=$(C64_ROMS)/c64/basic C64/KERNAL.ROM=$(C64_ROMS)/c64/kernal C64/CHARGEN.ROM=$(C64_ROMS)/c64/chargen C64/DOS1541.ROM=$(C64_ROMS)/drives/dos1541

# clang with a profile of a short run is twice as fast as gcc
VMAKE = $(MAKE) -C obj_dir -f Vc64_phoenix.mk -s -j 16 VERILATOR_ROOT=$(VERILATOR_ROOT) CXX=clang++ LINK=clang++
PROF  = $(CURDIR)/obj_dir/prof
$(SIM): $(SRCS) tb.cpp $(MEMS) out/roms.img
	rm -rf obj_dir
	sg docker -c "$(DRUN) --entrypoint /opt/oss-cad-suite/bin/verilator docked-ise-147 $(VARGS)"
	$(VMAKE) OPT_FAST="-O2 -march=native -fprofile-generate=$(PROF)" USER_LDFLAGS=-fprofile-generate=$(PROF)
	./$(SIM) --sd out/roms.img --keys "340:{ESC}" --ms 420 --quiet
	$(PROFDATA) merge -o $(PROF).data $(PROF)
	rm -f obj_dir/*.o obj_dir/*.a obj_dir/*.gch $(SIM)
	$(VMAKE) OPT_FAST="-O3 -march=native -fprofile-use=$(PROF).data"

# (ALU_QS: GHDL gives the ALU's output the name of T65's signal ALU_Q)
GHDL = sg docker -c "$(DRUN) --entrypoint bash docked-ise-147 -c 'export PATH=/opt/oss-cad-suite/bin:\$$PATH; mkdir -p ghdlwork; for f in $(VHDS); do sed s/ALU_Q/ALU_QS/g ../rtl/\$$f > ghdlwork/\$$(basename \$$f); done; ghdl -a --workdir=ghdlwork --std=08 -fsynopsys $(addprefix ghdlwork/,$(notdir $(VHDS))) && ghdl --synth --workdir=ghdlwork --std=08 -fsynopsys --out=verilog $(1) > $@'"
t65_syn.v: $(addprefix $(RTL)/,$(VHDS))
	$(call GHDL,c64_t65)
	sed -i 's/^module c64_t65$$/module c64_t65_core/' $@     # (t65_gate.v)
via_syn.v: t65_syn.v
	$(call GHDL,iecdrv_via6522)

$(MEMS): %.hex: $(RTL)/%.hex
	cp $< $@

JOBS ?= 8
test: all
	C64_ROMS=$(C64_ROMS) $(PYTHON) tests/run.py -j $(JOBS) $(T)

clean:
	rm -rf obj_dir out ghdlwork *_syn.v $(MEMS)

.PHONY: all test clean
