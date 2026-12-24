# Phoenix NABU net CPU program.  Needs cc65 (cl65) on the PATH, or CC65_HOME
# set.  Output: nabu_loader.bin (28K ROM image, $9000-$FFFF) and
# ../rtl/nabu_loader.hex.

ifdef CC65_HOME
CL65 := $(CC65_HOME)/bin/cl65
else
CL65 := cl65
endif

CFLAGS := -t none -Oirs -Cl --cpu 65C02
SRCS   := crt0.s main.c adapter.c keys.c diskio.c spi.s fatrun.s pff/pff.c

all: ../rtl/nabu_loader.hex

nabu_loader.bin: $(SRCS) boot.cfg nabu.h pff/pff.h pff/pffconf.h pff/diskio.h
	$(CL65) $(CFLAGS) -C boot.cfg -m nabu_loader.map -o $@ $(SRCS)

../rtl/nabu_loader.hex: nabu_loader.bin bin2hex.py
	python3 bin2hex.py $< $@

clean:
	rm -f nabu_loader.bin nabu_loader.map *.o pff/*.o

.PHONY: all clean
