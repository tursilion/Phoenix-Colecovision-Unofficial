# ti_keys.v against the C code of Tursi's keyboard adapter (KB_SRC), which
# is compiled here but not kept.
ROOT           := $(abspath ../../..)
KB_SRC         ?= /mnt/d/work/Atmel/KeyboardGCC
VERILATOR_ROOT ?= $(ROOT)/tools/verilator
DRUN = docker run --rm -u $$(id -u):$$(id -g) -v $(ROOT):/w -w /w/ti99/sim/keys

test: obj_dir/Vti_keys
	for s in 1 2 3 4; do ./obj_dir/Vti_keys 3000000 $$s & done; wait

ref_kb.inc: $(KB_SRC)/kb.c $(KB_SRC)/Scancodes.h
	sed '/#include/d' $(KB_SRC)/Scancodes.h > $@
	sed '/#include/d; s/^\t*reset();/;/; s/\*reset)()=NULL/*reset)()=0;(void)reset/' $(KB_SRC)/kb.c >> $@

obj_dir/Vti_keys: ref_kb.inc tb.cpp shim.h ../../rtl/ti_keys.v
	cp ../../rtl/ti_keymap.hex .
	sg docker -c "$(DRUN) --entrypoint /opt/oss-cad-suite/bin/verilator docked-ise-147 --cc --exe -O3 --no-timing -Wno-fatal -Wno-lint -Wno-style -CFLAGS '-w -fpermissive' --top-module ti_keys --Mdir obj_dir ../../rtl/ti_keys.v tb.cpp"
	$(MAKE) -C obj_dir -f Vti_keys.mk -s -j 8 VERILATOR_ROOT=$(VERILATOR_ROOT)
.PHONY: test
