// ti_9901.v: random CRU reads and writes against a model of the pins, the
// clock mode and the keyboard's outputs.  No 3MHz ticks: the timer stands
// still, so that the clock mode reads what was loaded.
#include "Vti_9901.h"
#include "verilated.h"
#include <cstdio>
#include <cstdlib>

static Vti_9901 top;
static void clk() { top.clk = 0; top.eval(); top.clk = 1; top.eval(); }

static bool pin[16], mode;
static int load_, dec_, rdr_;      // rdr_: what the clock mode reads, frozen in it
static void rst_pins() { for (int i = 0; i < 16; ++i) pin[i] = i != 9; }

int main(int argc, char **argv) {
    srand(argc > 1 ? atoi(argv[1]) : 1);
    top.vdp_int_n = 1; top.rows = 0xFF; top.reset = 1;
    for (int i = 0; i < 4; ++i) clk();
    top.reset = 0;
    for (int i = 0; i < 17; ++i) clk();
    rst_pins();
    long resets = 0, exits = 0;
    const long n = 2000000;
    for (long k = 0; k < n; ++k) {
        int a = rand() % 32, d = rand() & 1, wr = rand() & 1;
        if (a == 15 && wr && !d && mode && rand() % 8) d = 1;       // not too many resets
        top.bit_a = a; top.d = d;
        top.rows = rand();
        clk(); clk();
        int bad = 0;
        if (!mode) rdr_ = dec_;
        if (wr) {
            top.we = 1; clk(); top.we = 0;
            if (a >= 16) { exits += mode; mode = false; if (a != 27) pin[a - 16] = d; }
            else if (a == 0) mode = d;
            else if (mode && a == 15) { if (!d) { mode = false; rst_pins(); ++resets; for (int i = rand() % 4 + 16; i; --i) clk(); } }
            else if (mode) { load_ = (load_ & ~(1 << (a - 1))) | d << (a - 1); if (load_) dec_ = load_; }
        } else {
            int want = a >= 16 ? pin[a - 16] : a == 0 ? mode
                     : mode ? (a == 15 ? 0 : rdr_ >> (a - 1) & 1)
                     : a >= 3 && a <= 10 ? top.rows >> (a - 3) & 1 : 1;
            top.re = 1; top.eval();
            bad = top.q != want;
            clk(); top.re = 0;
            if (a >= 16) { exits += mode; mode = false; }
        }
        if (top.col != (pin[2] | pin[3] << 1 | pin[4] << 2) || top.alpha_n != pin[5]) bad |= 2;
        if (bad) { printf("step %ld: %s bit %d (%d): wrong (%d)\n", k, wr ? "write" : "read", a, d, bad); return 1; }
    }
    printf("ok: %ld steps, %ld soft resets, clock mode left %ld times by a pin\n", n, resets, exits);
}
