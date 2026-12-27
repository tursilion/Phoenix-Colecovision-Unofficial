# Command-line ISE 14.7 build of the Phoenix PC/XT core.
#
#   make            BIOS, synthesis, implementation, bitstream and core file
#   make clean
#
# ISE_SETTINGS points at ISE's settings script; without it every ISE tool
# runs in the docked-ise-147 Docker image.  The core file goes to
# $(CORE_FILE); its slot number is in the name.

ISE_SETTINGS ?= /opt/Xilinx/14.7/ISE_DS/settings64.sh
PART         := xc6slx16-2-csg324
TOP          := pcxt_phoenix_top
CORE_FILE    ?= CORE18.PHX
CORE_NAME    := PC XT
CORE_ISSUE   ?= 257

REPO := ../..
RTL  := $(REPO)/rtl
PRTL := ../rtl
UCF  := $(RTL)/phoenix.ucf

VHDL := \
  $(RTL)/dcm_pll/clk_sys_pll.vhd \
  $(RTL)/HDMI/encoder.vhd \
  $(RTL)/HDMI/hdmidelay.vhd \
  $(RTL)/HDMI/hdmi.vhd \
  $(RTL)/HDMI/hdmi_out_xilinx.vhd \
  $(RTL)/peripheral/snespad/snespad_pack-p.vhd \
  $(RTL)/peripheral/snespad/snespad_comp-pack.vhd \
  $(RTL)/peripheral/snespad/snespad_ctrl.vhd \
  $(RTL)/peripheral/snespad/snespad_pad.vhd \
  $(RTL)/peripheral/snespad/snespad.vhd \
  $(REPO)/nes/rtl/cv_pads.vhd \
  $(RTL)/peripheral/activity_led.vhd \
  $(PRTL)/pcxt_phoenix_top.vhd

VERILOG := \
  $(RTL)/HDMI/hdmidataencoder.v \
  $(PRTL)/pcxt_phoenix.v \
  $(PRTL)/pcxt_mem.v \
  $(PRTL)/pcxt_cache.v \
  $(PRTL)/pcxt_pager.v \
  $(PRTL)/pcxt_sd.v \
  $(PRTL)/pcxt_video.v \
  $(PRTL)/unit186.v \
  $(PRTL)/PIC_8259.v \
  $(PRTL)/timer8253.v \
  $(PRTL)/KB_8042.v \
  $(wildcard $(PRTL)/next186/*.v) \
  $(wildcard $(PRTL)/jtopl2/*.v)

# Loaded with $readmemh by bare name, so they must be in the XST directory.
MEMFILES := bios0.hex bios1.hex bios2.hex bios3.hex font8x8.hex dac_default.hex

BITGEN_OPTS := \
  -g CRC:Enable \
  -g DonePipe:Yes \
  -g next_config_register_write:Enable \
  -g SPI_buswidth:1 \
  -g Binary:Yes \
  -g ConfigRate:26 \
  -g UnusedPin:Pullnone

ifneq ($(wildcard $(ISE_SETTINGS)),)
ISE = . $(ISE_SETTINGS) > /dev/null &&
else
ISE_IMAGE ?= docked-ise-147
ISE_LIC   ?= $(HOME)/Docked-ISE-147/Xilinx.lic
REPO_ABS  := $(abspath $(REPO))
ISE = docker run --rm -u 0 -v $(REPO_ABS):/workspace \
  -v $(ISE_LIC):/root/.Xilinx/Xilinx.lic \
  -w /workspace/$(patsubst $(REPO_ABS)/%,%,$(CURDIR)) $(ISE_IMAGE)
endif

all: $(CORE_FILE)

bios%.hex: ../bios/bios%.hex
	cp $< $@
../bios/bios0.hex ../bios/bios1.hex ../bios/bios2.hex ../bios/bios3.hex: FORCE
	$(MAKE) -C ../bios
font8x8.hex: $(PRTL)/font8x8.hex
	cp $< $@
dac_default.hex: $(PRTL)/dac_default.hex
	cp $< $@

$(TOP).prj: Makefile
	rm -f $@.new
	for f in $(VHDL); do echo "vhdl work \"$$f\"" >> $@.new; done
	for f in $(VERILOG); do echo "verilog work \"$$f\"" >> $@.new; done
	cmp -s $@.new $@ && rm $@.new || mv $@.new $@

$(TOP).xst: Makefile
	printf '%s\n' \
	  'set -tmpdir xst_tmp' \
	  'set -xsthdpdir xst_hdp' \
	  'run' \
	  '-ifn $(TOP).prj' \
	  '-ofn $(TOP)' \
	  '-ofmt NGC' \
	  '-p $(PART)' \
	  '-top $(TOP)' \
	  '-opt_mode Speed' \
	  '-opt_level 1' \
	  '-keep_hierarchy soft' \
	  > $@.new
	cmp -s $@.new $@ && rm $@.new || mv $@.new $@

$(TOP).ngc: $(TOP).prj $(TOP).xst $(VHDL) $(VERILOG) $(MEMFILES)
	mkdir -p xst_tmp xst_hdp
	$(ISE) xst -ifn $(TOP).xst -ofn $(TOP).syr

$(TOP).ngd: $(TOP).ngc $(UCF) $(TOP).ucf
	cat $(UCF) $(TOP).ucf > $(TOP)_all.ucf
	$(ISE) ngdbuild -p $(PART) -uc $(TOP)_all.ucf $(TOP).ngc $@

$(TOP)_map.ncd: $(TOP).ngd
	$(ISE) map -p $(PART) -w -ol high -pr b -o $@ $< $(TOP).pcf

$(TOP).ncd: $(TOP)_map.ncd
	$(ISE) par -w -ol high $< $@ $(TOP).pcf
	$(ISE) trce -v 3 -u 10 $@ $(TOP).pcf -o $(TOP).twr

$(TOP).bit: $(TOP).ncd
	$(ISE) bitgen -w $(BITGEN_OPTS) $< $@ $(TOP).pcf

$(TOP).bin: $(TOP).bit

bin2phx: $(REPO)/Utils/src_bin2phx/bin2phx.c
	gcc -Wall -O2 -o $@ $<

$(CORE_FILE): $(TOP).bit bin2phx FORCE
	./bin2phx $(TOP).bin $@ "$(CORE_NAME)" $(CORE_ISSUE)

clean:
	rm -rf xst_tmp xst_hdp _xmsgs xlnx_auto_0_xdb *.prj *.xst *.syr *.ngc *.ngr *.lso \
	  *.ngd *.bld *.ncd *.pcf *.map *.mrp *.ngm *.par *.pad *.unroutes *.xpi *.ptwx \
	  *.twr *.twx *.bgn *.drc *.bit *.bin *.xml *.xrpt *.html *.csv *.txt \
	  *_pad.* *_all.ucf *.PHX bin2phx $(MEMFILES) webtalk.log usage_statistics_webtalk.html

FORCE:

.PHONY: all clean FORCE
