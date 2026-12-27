# ti_sid.v against c64_sid.v: make test
ROOT           := $(abspath ../../..)
DOCKER_IMAGE   ?= docked-ise-147
VERILATOR_ROOT ?= $(ROOT)/tools/verilator
DRUN           = docker run --rm -u $$(id -u):$$(id -g) -v $(ROOT):/w -w /w/ti99/sim/sid
SEEDS          ?= 1 2 3 4 5 6 7 8
CYCLES         ?= 2000000
SIM := obj_dir/Vsid_cmp
SRC := sid_cmp.v ../../rtl/ti_sid.v ../../../c64/rtl/c64_sid.v

$(SIM): $(SRC) tb.cpp
	sg docker -c "$(DRUN) --entrypoint /opt/oss-cad-suite/bin/verilator $(DOCKER_IMAGE) --cc --exe -O3 --no-timing -Wno-fatal -Wno-lint --top-module sid_cmp --Mdir obj_dir $(SRC) tb.cpp"
	$(MAKE) -C obj_dir -f Vsid_cmp.mk -s OPT_FAST=-O3 VERILATOR_ROOT=$(VERILATOR_ROOT)
test: $(SIM)
	cp ../../rtl/ti_sidfc.hex ../../../c64/rtl/c64_sidfc.hex .
	printf '%s\n' $(SEEDS) | xargs -P 8 -I{} $(SIM) {} $(CYCLES)
.PHONY: test
