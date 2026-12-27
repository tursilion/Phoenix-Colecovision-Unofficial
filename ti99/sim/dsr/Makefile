# The disk DSR against TI's (see tb.cpp).  Needs the CPU model of ti99sim
# and TI's DISK.BIN.     make test   many seeds at once
TI99SIM ?= /mnt/d/work/TI/ti_sim_claude/src
DISKROM ?= /mnt/d/work/classic99/roms/DISK.BIN
GCC9900 ?= $(HOME)/newtms9900-gcc/newgcc9900/bin
CALLS   ?= 800
SEEDS   ?= 1 2 3 4 5 6 7 8
L       := ../../loader
tb: tb.cpp calls.h
	g++ -O2 -w -I$(TI99SIM) -o $@ tb.cpp $(TI99SIM)/cpu.cc
test: tb
	$(MAKE) -s -C $(L) loader.bin
	$(GCC9900)/tms9900-nm $(L)/loader.elf > loader.sym
	@for s in $(SEEDS); do timeout 90 ./tb $(DISKROM) $(L)/loader.bin loader.sym $$s $(CALLS) > out.$$s & done; wait; \
	cat $(addprefix out.,$(SEEDS)); test $$(cat $(addprefix out.,$(SEEDS)) | grep -c '  same') = $(words $(SEEDS))
# the same with tiny disks, full most of the time.  LOADT=1 ./tb ... shows which
# sizes of program each takes for the room there is
test-small:
	SMALL=1 $(MAKE) test CALLS=500
.PHONY: test test-small
