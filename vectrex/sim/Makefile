# Vectrex beam model: Verilator for the digital side, C++ for the rest.
#   make          build obj_dir/Vvectrex_dig
# Verilator runs in the docked-ise-147 image unless it is on the PATH; the C++
# is compiled on the host against tools/verilator.
ROOT           := $(abspath ../..)
VERILATOR      ?= $(shell command -v verilator)
DOCKER_IMAGE   ?= docked-ise-147
VERILATOR_ROOT ?= $(ROOT)/tools/verilator
SRCS := vectrex_dig.v ../rtl/mc6809is.v ../rtl/via6522.v
SIM  := obj_dir/Vvectrex_dig
VARGS := --cc --exe -O3 -Wno-fatal -Wno-lint -Wno-style --x-initial unique -CFLAGS -O2 \
	  --top-module vectrex_dig $(SRCS) tb.cpp

$(SIM): $(SRCS) tb.cpp
ifneq ($(VERILATOR),)
	$(VERILATOR) $(VARGS)
	$(MAKE) -C obj_dir -f Vvectrex_dig.mk -j 8
else
	sg docker -c "docker run --rm -u $$(id -u):$$(id -g) -v $(ROOT):/w -w /w/vectrex/sim --entrypoint /opt/oss-cad-suite/bin/verilator $(DOCKER_IMAGE) $(VARGS)"
	$(MAKE) -C obj_dir -f Vvectrex_dig.mk -j 8 VERILATOR_ROOT=$(VERILATOR_ROOT)
endif

# The core's Verilog (tb_core.cpp): core = everything, beam = analog + beam only
R    := ../rtl
CORE := $(R)/vectrex_analog.v $(R)/vectrex_beam.v
ALL  := $(CORE) $(R)/vectrex_phoenix.v $(R)/vectrex_stick.v $(R)/vectrex_key.v $(R)/vectrex_sd.v $(R)/via6522.v $(R)/mc6809is.v ../../apple2e/rtl/ay2.v
CARGS := --cc --exe -O3 -Wno-fatal -Wno-lint -Wno-style --x-initial unique -CFLAGS -O2
VRUN  := sg docker -c "docker run --rm -u $$(id -u):$$(id -g) -v $(ROOT):/w -w /w/vectrex/sim --entrypoint /opt/oss-cad-suite/bin/verilator $(DOCKER_IMAGE)
core beam: vhex
vhex:
	$(MAKE) -C ../build $(notdir vx_dec.hex vx_lit.hex vx_thr.hex vx_fade.hex vx_z.hex vx_tone.hex vx_bios.hex vx_loader.hex)
	cp ../build/vx_*.hex .
core: $(ALL) tb_core.cpp
	$(VRUN) $(CARGS) -GSEED_BITS=8 -GBOOT=0 --Mdir obj_core --top-module vectrex_phoenix $(ALL) tb_core.cpp"
	$(MAKE) -C obj_core -f Vvectrex_phoenix.mk -j 8 VERILATOR_ROOT=$(VERILATOR_ROOT)
beam: $(CORE) beam_test.v tb_core.cpp
	$(VRUN) $(CARGS) -CFLAGS -DBEAM --Mdir obj_beam --top-module beam_test $(CORE) beam_test.v tb_core.cpp"
	$(MAKE) -C obj_beam -f Vbeam_test.mk -j 8 VERILATOR_ROOT=$(VERILATOR_ROOT)
# The analog stick, all eight directions (after "make core")
V := ../../tools/verilator/include
stick:
	g++ -O2 -std=c++17 -Iobj_core -I$(V) -I$(V)/vltstd stick_test.cpp obj_core/Vvectrex_phoenix__ALL.a $(V)/verilated.cpp $(V)/verilated_threads.cpp -lpthread -o obj_core/stick_test
	for d in 0 1 2 3 4 5 6 7; do ./obj_core/stick_test $$d & done; wait
# The whole core with its loader and an SD card (tb_core -sd)
boot: vhex $(ALL) tb_core.cpp
	$(VRUN) $(CARGS) -GSEED_BITS=8 --Mdir obj_boot --top-module vectrex_phoenix $(ALL) tb_core.cpp"
	$(MAKE) -C obj_boot -f Vvectrex_phoenix.mk -j 8 VERILATOR_ROOT=$(VERILATOR_ROOT)
# The same, reading and clearing the whole SRAM at power-on as the FPGA does (0.7 s)
full: vhex $(ALL) tb_core.cpp
	$(VRUN) $(CARGS) --Mdir obj_full --top-module vectrex_phoenix $(ALL) tb_core.cpp"
	$(MAKE) -C obj_full -f Vvectrex_phoenix.mk -j 8 VERILATOR_ROOT=$(VERILATOR_ROOT)
# A test card: long names, folders, a 64K cartridge, a file that isn't one
out/sd16.img out/sd32.img: ../../nes/sim/mksd.py
	head -c 3000 /dev/zero > out/junk.bin; head -c 70000 /dev/zero > out/big.bin
	../../tools/python/venv/bin/python ../../nes/sim/mksd.py $@ $(if $(findstring 16,$@),fat16,fat32 --mbr) "Clean Sweep (World).vec"=../hwtest/SWEEP.bin \
	  SSA.BIN=../hwtest/ssa_64k.bin "not a game.bin"=out/junk.bin TOOBIG.BIN=out/big.bin README.TXT=../README.md \
	  $(foreach n,1 2 3 4 5 6 7 8 9,"Homebrew/Test game number $(n).vec"=../hwtest/SWEEP.bin)
.PHONY: full boot core beam vhex stick
