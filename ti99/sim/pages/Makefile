# ti_pages.v alone, against a card model: make test
ROOT           := $(abspath ../../..)
DOCKER_IMAGE   ?= docked-ise-147
VERILATOR_ROOT ?= $(ROOT)/tools/verilator
DRUN           = docker run --rm -u $$(id -u):$$(id -g) -v $(ROOT):/w -w /w/ti99/sim/pages
SEEDS          ?= 1 2 3 4 5 6 7 8
STEPS          ?= 3000
SIM := obj_dir/Vti_pages

$(SIM): ../../rtl/ti_pages.v tb.cpp
	sg docker -c "$(DRUN) --entrypoint /opt/oss-cad-suite/bin/verilator $(DOCKER_IMAGE) --cc --exe -O3 --no-timing -Wno-fatal -Wno-lint --top-module ti_pages --Mdir obj_dir ../../rtl/ti_pages.v tb.cpp"
	$(MAKE) -C obj_dir -f Vti_pages.mk -s OPT_FAST=-O3 VERILATOR_ROOT=$(VERILATOR_ROOT)
test: $(SIM)
	printf '%s\n' $(SEEDS) | xargs -P 8 -I{} $(SIM) {} $(STEPS)
.PHONY: test
