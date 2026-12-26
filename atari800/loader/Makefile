# The I/O processor of the Phoenix Atari 800XL core.  Needs cc65 (cl65) on the PATH, or CC65_HOME set.
# Output: a8_loader.bin (28K ROM image, $9000-$FFFF) and ../rtl/a8_loader.hex.

ifdef CC65_HOME
CL65 := $(CC65_HOME)/bin/cl65
else
CL65 := cl65
endif

CFLAGS := -t none -Oirs --cpu 6502
SRCS   := crt0.s main.c sio.c diskio.c spi.s uart.s stub.s pff/pff.c

all: ../rtl/a8_loader.hex

a8_loader.bin: $(SRCS) boot.cfg a8.h pff/pff.h pff/pffconf.h pff/diskio.h
	$(CL65) $(CFLAGS) -C boot.cfg -m a8_loader.map -o $@ $(SRCS)

../rtl/a8_loader.hex: a8_loader.bin bin2hex.py
	python3 bin2hex.py $< $@

# cc65's known optimizer bug
check:
	python3 ../../tools/cc65_check.py $(filter-out -t none,$(CFLAGS)) -- *.c pff/*.c

clean:
	rm -f a8_loader.bin a8_loader.map *.o pff/*.o

.PHONY: all check clean
