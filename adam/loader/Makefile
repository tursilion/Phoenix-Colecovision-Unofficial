# Phoenix ADAM net CPU program.  Needs cc65 (cl65) on the PATH, or CC65_HOME
# set.  Output: adam_loader.bin (20K ROM image, $B000-$FFFF) and
# ../rtl/adam_loader.hex.

ifdef CC65_HOME
CL65 := $(CC65_HOME)/bin/cl65
else
CL65 := cl65
endif

CFLAGS := -t none -Oirs --cpu 65C02
SRCS   := crt0.s main.c net.c keys.c diskio.c spi.s pff/pff.c

all: ../rtl/adam_loader.hex

adam_loader.bin: $(SRCS) boot.cfg adam.h pff/pff.h pff/pffconf.h pff/diskio.h
	$(CL65) $(CFLAGS) -C boot.cfg -m adam_loader.map -o $@ $(SRCS)

../rtl/adam_loader.hex: adam_loader.bin bin2hex.py
	python3 bin2hex.py $< $@

clean:
	rm -f adam_loader.bin adam_loader.map *.o pff/*.o

.PHONY: all clean
