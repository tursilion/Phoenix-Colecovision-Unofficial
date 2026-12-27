# Command-line ISE 14.7 build of the Phoenix TI-99/4A core.
#
#   make            loader, synthesis, implementation, bitstream and core file
#   make clean
#
# ISE_SETTINGS points at ISE's settings script; without it every ISE tool
# runs in the docked-ise-147 Docker image.  The core file goes to
# $(CORE_FILE); its slot number is in the name.

ISE_SETTINGS ?= /opt/Xilinx/14.7/ISE_DS/settings64.sh
PART         := xc6slx16-2-csg324
TOP          := ti_phoenix_top
CORE_FILE    ?= CORE26.PHX
CORE_NAME    := TI-99-4A
CORE_ISSUE   ?= 257
# Placement cost table: the F18A's 100MHz paths have little slack, and
# which tables meet timing changes with the design.
MAP_SEED     ?= 3

REPO := ../..
RTL  := $(REPO)/rtl
PRTL := ../rtl
UCF  := $(RTL)/phoenix.ucf

F18A := $(RTL)/f18a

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
  $(RTL)/peripheral/cv_keys_pack.vhd \
  $(RTL)/audio/sn76489_audio.vhd \
  $(F18A)/f18a_version.vhd \
  $(F18A)/f18a_single_port_ram.vhd \
  $(F18A)/f18a_vram.vhd \
  $(F18A)/f18a_color.vhd \
  $(F18A)/f18a_counters.vhd \
  $(F18A)/f18a_div32x16.vhd \
  $(F18A)/f18a_gpu.vhd \
  $(F18A)/f18a_cpu.vhd \
  $(F18A)/f18a_sprites.vhd \
  $(F18A)/f18a_tile_linebuf.vhd \
  $(F18A)/f18a_tiles.vhd \
  $(F18A)/f18a_vga_cont_640_60.vhd \
  $(F18A)/f18a_core.vhd \
  $(REPO)/nes/rtl/cv_pads.vhd \
  $(RTL)/peripheral/activity_led.vhd \
  $(PRTL)/ti_sound.vhd \
  $(PRTL)/ti_phoenix_top.vhd

VERILOG := \
  $(RTL)/HDMI/hdmidataencoder.v \
  $(PRTL)/ti_phoenix.v \
  $(PRTL)/ti_pages.v \
  $(PRTL)/ti_sid.v \
  $(PRTL)/tms5200.v \
  $(PRTL)/ti_osd.v \
  $(PRTL)/ti_ps2.v \
  $(PRTL)/ti_keys.v \
  $(PRTL)/ti_9901.v \
  $(PRTL)/tms9900.v

# Loaded with $readmemh by bare name, so they must be in the XST directory.
MEMFILES := ti_loader.hex ti_font.hex ti_keymap.hex ti_sidfc.hex tms5200_tab.hex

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

ti_loader.hex: $(PRTL)/ti_loader.hex
	cp $< $@
$(PRTL)/ti_loader.hex: FORCE
	$(MAKE) -C ../loader
ti_font.hex ti_keymap.hex ti_sidfc.hex tms5200_tab.hex: %.hex: $(PRTL)/%.hex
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

$(TOP).ngd: $(TOP).ngc $(UCF)
	$(ISE) ngdbuild -p $(PART) -uc $(UCF) $(TOP).ngc $@

$(TOP)_map.ncd: $(TOP).ngd
	$(ISE) map -p $(PART) -w -ol high -pr b -t $(MAP_SEED) \
	  -logic_opt on -register_duplication on -o $@ $< $(TOP).pcf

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
