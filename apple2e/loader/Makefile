# Phoenix Apple IIe loader.  Needs cc65 (cl65) on the PATH, or CC65_HOME set.
# Output: a2_loader.bin (20K ROM image, $B000-$FFFF) and ../rtl/a2_loader.hex.

ifdef CC65_HOME
CL65 := $(CC65_HOME)/bin/cl65
else
CL65 := cl65
endif

CFLAGS := -t none -Oirs --cpu 65C02
SRCS   := crt0.s main.c font.c diskio.c spi.s pff/pff.c

all: ../rtl/a2_loader.hex

a2_loader.bin: $(SRCS) boot.cfg a2.h pff/pff.h pff/pffconf.h pff/diskio.h
	$(CL65) $(CFLAGS) -C boot.cfg -m a2_loader.map -o $@ $(SRCS)

../rtl/a2_loader.hex: a2_loader.bin bin2hex.py
	python3 bin2hex.py $< $@

clean:
	rm -f a2_loader.bin a2_loader.map *.o pff/*.o

.PHONY: all clean
