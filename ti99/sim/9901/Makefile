# ti_9901.v alone, against a model of it: make test
ROOT           := $(abspath ../../..)
VERILATOR_ROOT ?= $(ROOT)/tools/verilator
DRUN = docker run --rm -u $$(id -u):$$(id -g) -v $(ROOT):/w -w /w/ti99/sim/9901
SIM := obj_dir/Vti_9901

test: $(SIM)
	for s in 1 2 3 4; do $(SIM) $$s || exit 1; done
$(SIM): ../../rtl/ti_9901.v tb.cpp
	sg docker -c "$(DRUN) --entrypoint /opt/oss-cad-suite/bin/verilator docked-ise-147 --cc --exe -O3 --no-timing -Wno-fatal -Wno-lint --top-module ti_9901 --Mdir obj_dir ../../rtl/ti_9901.v tb.cpp"
	$(MAKE) -C obj_dir -f Vti_9901.mk -s VERILATOR_ROOT=$(VERILATOR_ROOT)
.PHONY: test
