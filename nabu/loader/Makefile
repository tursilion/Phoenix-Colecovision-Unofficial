# Phoenix NABU net CPU program.  Needs cc65 (cl65) on the PATH, or CC65_HOME
# set.  Output: nabu_loader.bin (28K ROM image, $9000-$FFFF) and
# ../rtl/nabu_loader.hex.

ifdef CC65_HOME
CL65 := $(CC65_HOME)/bin/cl65
else
CL65 := cl65
endif

# The adapter and the keyboard are compiled for speed, the rest for size
# (the ROM is nearly full)
CFLAGS := -t none -Cl --cpu 65C02
FAST   := adapter.c keys.c
SMALL  := main.c fdc.c diskio.c pff/pff.c
ASMS   := crt0.s spi.s fatrun.s
SRCS   := $(ASMS) $(FAST) $(SMALL)

all: ../rtl/nabu_loader.hex

nabu_loader.bin: $(SRCS) boot.cfg nabu.h pff/pff.h pff/pffconf.h pff/diskio.h
	for f in $(FAST); do $(CL65) $(CFLAGS) -Oirs -c -o $${f%.c}.o $$f || exit 1; done
	for f in $(SMALL); do $(CL65) $(CFLAGS) -Or -c -o $${f%.c}.o $$f || exit 1; done
	for f in $(ASMS); do $(CL65) $(CFLAGS) -c -o $${f%.s}.o $$f || exit 1; done
	$(CL65) -t none -C boot.cfg -m nabu_loader.map -o $@ $(patsubst %.s,%.o,$(patsubst %.c,%.o,$(SRCS)))

../rtl/nabu_loader.hex: nabu_loader.bin bin2hex.py
	python3 bin2hex.py $< $@

clean:
	rm -f nabu_loader.bin nabu_loader.map *.o pff/*.o

.PHONY: all clean
