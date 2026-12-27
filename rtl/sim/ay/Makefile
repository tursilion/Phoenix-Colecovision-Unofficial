# ym2149_audio's mixing (ay_tb.vhd):  make test
ROOT := $(abspath ../../..)
SRC  ?= $(ROOT)/rtl/audio/ym2149_audio.vhd
OUT  ?= /tmp/ay_tb
test:
	mkdir -p $(OUT) && cp $(SRC) $(OUT)/ym.vhd && cp ay_tb.vhd $(OUT)/
	sg docker -c "docker run --rm -u $$(id -u):$$(id -g) -v $(OUT):/w -w /w --entrypoint bash docked-ise-147 -c 'export PATH=/opt/oss-cad-suite/bin:\$$PATH; ghdl -a --std=08 -fsynopsys ym.vhd ay_tb.vhd && ghdl -e --std=08 -fsynopsys ay_tb && ghdl -r --std=08 -fsynopsys ay_tb'" 2>&1 | sed 's/.*(report note): //' | tee $(OUT)/log
	grep -q "ALL OK" $(OUT)/log
.PHONY: test
