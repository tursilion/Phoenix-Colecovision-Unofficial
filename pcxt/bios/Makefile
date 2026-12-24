# Phoenix PC/XT BIOS: 32K at F000:8000, split into four byte lanes for the
# block RAM (bios0.hex = bytes 0, 4, 8, ...).
#
# Needs JWasm (tools/jwasm-src, built with `make -f GccUnix.mak`).

REPO  := ../..
JWASM ?= $(REPO)/tools/jwasm-src/build/GccUnixR/jwasm
RTL   := ../rtl

all: bios0.hex bios1.hex bios2.hex bios3.hex

$(JWASM):
	$(MAKE) -C $(REPO)/tools/jwasm-src -f GccUnix.mak

font8x8.inc: $(RTL)/font8x8.bin mkinc.py
	python3 mkinc.py $< font8x8 8 > $@
dac_default.inc: $(RTL)/dac_default.bin mkinc.py
	python3 mkinc.py $< dac_table 12 > $@

bios.bin: bios.asm pcxt_ext.inc pcxt_fd.inc font8x8.inc dac_default.inc $(JWASM)
	$(JWASM) -q -bin -Fl=bios.lst -Fo=$@ bios.asm
	@test $$(stat -c %s $@) -eq 32768 || { echo "bios.bin is not 32K"; rm -f $@; exit 1; }

bios0.hex bios1.hex bios2.hex bios3.hex: bios.bin mkinc.py
	python3 mkinc.py --lanes $<

clean:
	rm -f bios.bin bios.lst bios.err *.hex font8x8.inc dac_default.inc

.PHONY: all clean
