# Phoenix C64 loader.  Needs cc65 (cl65) on the PATH, or CC65_HOME set.
# Output: c64_loader.bin (24K ROM image, $A000-$FFFF) and ../rtl/c64_loader.hex.

ifdef CC65_HOME
CL65 := $(CC65_HOME)/bin/cl65
else
CL65 := cl65
endif

CFLAGS := -t none -Oirs --cpu 6502
SRCS   := crt0.s main.c diskio.c spi.s pff/pff.c

all: ../rtl/c64_loader.hex

c64_loader.bin: $(SRCS) boot.cfg c64.h pff/pff.h pff/pffconf.h pff/diskio.h
	$(CL65) $(CFLAGS) -C boot.cfg -m c64_loader.map -o $@ $(SRCS)

../rtl/c64_loader.hex: c64_loader.bin bin2hex.py
	python3 bin2hex.py $< $@

# cc65's known optimizer bug
check:
	python3 ../../tools/cc65_check.py $(filter-out -t none,$(CFLAGS)) -- *.c pff/*.c

clean:
	rm -f c64_loader.bin c64_loader.map *.o pff/*.o

.PHONY: all check clean
