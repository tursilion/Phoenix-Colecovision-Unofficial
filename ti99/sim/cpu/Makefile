# Lockstep test of rtl/tms9900.v against Classic99's CPU (needs its source).
#   make            build        make test   8 seeds at once, about a minute
ROOT      := $(abspath ../../..)
CLASSIC99 ?= /mnt/d/work/classic99/console
VROOT     := $(ROOT)/tools/verilator
SECS      ?= 45
RUNV = sg docker -c "docker run --rm -u $$(id -u):$$(id -g) -v $(ROOT):/w -w /w/ti99/sim/cpu --entrypoint /opt/oss-cad-suite/bin/verilator docked-ise-147 $(1)"
VF = --cc --exe -O3 --no-timing -Wno-fatal -Wno-lint -Wno-style

all: obj_new/Vtms9900
ref_cpu.cpp: mkref.py $(CLASSIC99)/cpu9900.cpp $(CLASSIC99)/cpu9900.h
	python3 mkref.py $(CLASSIC99) $@
obj_new/Vtms9900: ../../rtl/tms9900.v tb.cpp new.h ref_cpu.cpp ref_shim.h ref_api.inc ref.h
	$(call RUNV,$(VF) --top-module tms9900 --Mdir obj_new -CFLAGS '-I.. -DDUT_HOOKS=\\\"new.h\\\"' ../../rtl/tms9900.v tb.cpp ref_cpu.cpp)
	$(MAKE) -C obj_new -f Vtms9900.mk -s -j 8 OPT_FAST=-O2 VERILATOR_ROOT=$(VROOT)
test: obj_new/Vtms9900
	@for s in 1 2 3 4 5 6; do ./$< $(SECS) $$s > out.$$s & done; \
	for s in 7 8; do ./$< $(SECS) $$s -turbo > out.$$s & done; wait; cat out.*; test $$(grep -l 'ALL OK' out.* | wc -l) = 8
clean:
	rm -rf obj_* ref_cpu.cpp out.*
.PHONY: all test clean
