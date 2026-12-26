# Simulates the netlist that XST makes, in the testbench of ../: for faults that
# the board has and the simulation of the source hasn't.  Slow (1s of the
# Atari takes about 5 minutes).  Run ../Makefile first (the ROMs in *.hex).
#   make && ./obj_dir/Vatari_phoenix --sd card.img --text --ppm x ...
# Compare what the two do with --trace (all SRAM accesses, 8 bytes each: the clock;
# address, WE, OE, data).
REPO := $(abspath ../../..)
VL   := $(REPO)/tools/verilator
DR    = docker run --rm -v $(REPO):/w -w /w/atari800/sim/postsyn
LIC  ?= $(HOME)/Docked-ISE-147/Xilinx.lic
HEX  := $(notdir $(wildcard ../../rtl/*.hex))

obj_dir/Vatari_phoenix: prims.v ps_only.v ../tb.cpp
	sg docker -c "$(DR) -u $$(id -u):$$(id -g) --entrypoint /opt/oss-cad-suite/bin/verilator docked-ise-147 --default-language 1364-2005 --cc --exe --savable -O3 --x-assign fast --x-initial fast --no-timing -Wno-fatal -Wno-lint -Wno-style -CFLAGS -DNETLIST --top-module atari_phoenix prims.v ps_only.v ../tb.cpp"
	$(MAKE) -C obj_dir -f Vatari_phoenix.mk -s -j 12 VERILATOR_ROOT=$(VL) CXX=clang++ LINK=clang++ OPT_FAST="-O2 -march=native"

ps_only.v: ps_net.v
	sed -e 's/^`timescale/\/\//' -e '/^`ifndef GLBL/,$$d' $< > $@

ps_net.v: ps.prj ps.xst $(wildcard ../../rtl/*.v ../../rtl/*.vhd ../../rtl/*/*.vhd*) $(addprefix ../../rtl/,$(HEX))
	cp $(addprefix ../../rtl/,$(HEX)) .
	sg docker -c "$(DR) -u 0 -v $(LIC):/root/.Xilinx/Xilinx.lic docked-ise-147 bash -c 'mkdir -p xst_tmp; xst -intstyle silent -ifn ps.xst -ofn ps.syr > xst.log 2>&1 && netgen -intstyle silent -sim -ofmt verilog -w ps.ngc ps_net.v > netgen.log 2>&1; chown -R $$(id -u):$$(id -g) .'"

clean:
	rm -rf obj_dir xst_tmp xst_hdp _xmsgs ps_only.v ps_net.* ps.ngc ps.syr ps_xst.xrpt *.log *.hex *.lso
