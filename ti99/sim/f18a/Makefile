# The F18A core alone: sprites per line (VR30), and the sprite number in the
# status byte (tb5s.cpp)
ROOT := $(abspath ../../..)
VERILATOR_ROOT ?= $(ROOT)/tools/verilator
SYN ?= ../core/f18a_core_syn.v
OBJ ?= obj
test: $(OBJ)_tb/Vf18a_core $(OBJ)_tb5s/Vf18a_core
	./$(OBJ)_tb/Vf18a_core & a=$$!; ./$(OBJ)_tb5s/Vf18a_core 0 & b=$$!; \
	./$(OBJ)_tb5s/Vf18a_core 1 & c=$$!; wait $$a && wait $$b && wait $$c
$(OBJ)_%/Vf18a_core: %.cpp $(SYN)
	sg docker -c "docker run --rm -u $$(id -u):$$(id -g) -v $(ROOT):/w -w /w/ti99/sim/f18a --entrypoint /opt/oss-cad-suite/bin/verilator docked-ise-147 --cc --exe -O3 --no-timing -Wno-fatal -Wno-lint -Wno-style --top-module f18a_core --Mdir $(OBJ)_$* $(SYN) $*.cpp"
	$(MAKE) -C $(OBJ)_$* -f Vf18a_core.mk -s -j 8 VERILATOR_ROOT=$(VERILATOR_ROOT)
../core/f18a_core_syn.v: $(wildcard $(ROOT)/rtl/f18a/*.vhd)
	$(MAKE) -C ../core f18a_core_syn.v
.PHONY: test
