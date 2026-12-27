# rtl/tms5200.v against the MAME/Classic99 speech model (needs its source and
# the speech ROM).   make; make test
ROOT      := $(abspath ../../..)
CLASSIC99 ?= /mnt/d/work/classic99
VROOT     := $(ROOT)/tools/verilator
RUNV = sg docker -c "docker run --rm -u $$(id -u):$$(id -g) -v $(ROOT):/w -w /w/ti99/sim/speech --entrypoint /opt/oss-cad-suite/bin/verilator docked-ise-147 $(1)"
all: obj/Vtms5200
ref_model.inc: mkref.py $(CLASSIC99)/SpeechDll/tms5220.cpp
	python3 mkref.py $(CLASSIC99)/SpeechDll $@
obj/Vtms5200: ../../rtl/tms5200.v ../../rtl/tms5200_tab.hex tb.cpp ref.cpp ref.h ref_model.inc
	cp ../../rtl/tms5200_tab.hex .
	$(call RUNV,--cc --exe -O3 --no-timing -Wno-fatal -Wno-lint -Wno-style --public-flat-rw --top-module tms5200 --Mdir obj -CFLAGS '-I.. -w -fpermissive' ../../rtl/tms5200.v tb.cpp ref.cpp)
	$(MAKE) -C obj -f Vtms5200.mk -s -j 8 OPT_FAST=-O2 VERILATOR_ROOT=$(VROOT)
test: obj/Vtms5200
	@for p in 0 1 2 3 4 5 6 7; do ./$< $(CLASSIC99)/roms/SPCHROM.BIN $$p 8 > out.$$p & done; wait; \
	cat out.*; test $$(grep -l 'ALL OK' out.* | wc -l) = 8
clean:
	rm -rf obj ref_model.inc out.* tms5200_tab.hex
.PHONY: all test clean
