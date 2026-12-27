# The F18A core alone: sprites per line (VR30)
ROOT := $(abspath ../../..)
VERILATOR_ROOT ?= $(ROOT)/tools/verilator
test: obj_dir/Vf18a_core
	./obj_dir/Vf18a_core
obj_dir/Vf18a_core: tb.cpp ../core/f18a_core_syn.v
	sg docker -c "docker run --rm -u $$(id -u):$$(id -g) -v $(ROOT):/w -w /w/ti99/sim/f18a --entrypoint /opt/oss-cad-suite/bin/verilator docked-ise-147 --cc --exe -O3 --no-timing -Wno-fatal -Wno-lint -Wno-style --top-module f18a_core --Mdir obj_dir ../core/f18a_core_syn.v tb.cpp"
	$(MAKE) -C obj_dir -f Vf18a_core.mk -s -j 8 VERILATOR_ROOT=$(VERILATOR_ROOT)
.PHONY: test
