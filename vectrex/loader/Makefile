# Phoenix Vectrex core's loader (gcc6809) -> ../rtl/vx_loader.hex, the boot
# ROM at 0000-3FFF in boot mode (rtl/vectrex_phoenix.v).
#
# No libgcc: Vide's is built for another ABI (its 16-bit helpers crash), so the
# link fails on any helper call; libsi.s has the 32-bit ones.

GCC09 ?= /mnt/d/work/vectrex/Vide.w64/C/Linux64/bin
CC1    := $(GCC09)/cc1
AS     := $(GCC09)/as6809
LD     := $(GCC09)/aslink
CFLAGS := -quiet -Os -W -Wall -I pff
OUT    := obj
HEX    := ../rtl/vx_loader.hex
OBJS   := $(addprefix $(OUT)/,crt0.rel vec.rel libsi.rel main.rel diskio.rel pff.rel)
HDRS   := phoenix.h pff/pff.h pff/diskio.h pff/pffconf.h

all: $(HEX)
$(OUT):
	mkdir -p $@
$(OUT)/%.rel: %.s | $(OUT)
	$(AS) -g -o $@ $<
$(OUT)/%.s: %.c $(HDRS) | $(OUT)
	$(CC1) $(CFLAGS) $< -o $@
$(OUT)/pff.s: pff/pff.c $(HDRS) | $(OUT)
	$(CC1) $(CFLAGS) $< -o $@
$(OUT)/%.rel: $(OUT)/%.s
	$(AS) -g -o $@ $<
$(OUT)/boot.ihx: $(OBJS)
	$(LD) -n -m -w -i -b .text=0x0000 -b .bss=0xC880 $@ $(OBJS) > $(OUT)/link.log 2>&1; \
	  cat $(OUT)/link.log; ! grep -q Undefined $(OUT)/link.log || (rm -f $@; false)
	@python3 -c "import re,sys; m=open('$(OUT)/boot.map').read(); \
	  f=lambda n:[int(x,16) for x in re.search(r'^\.'+n+r'\s+([0-9A-F]+)\s+([0-9A-F]+)',m,re.M).groups()]; \
	  t,b=f('text'),f('bss'); print('code %d bytes, variables %d' % (t[1],b[1])); \
	  sys.exit(t[1] > 0x4000 or b[1] > 0x180)"
$(HEX): $(OUT)/boot.ihx ihx2hex.py
	python3 ihx2hex.py $< $@
clean:
	rm -rf $(OUT)
.PHONY: all clean
