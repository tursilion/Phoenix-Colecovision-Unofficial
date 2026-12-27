// ti_sid.v against the C64 core's SID: random writes, the same samples.
//   Vsid_cmp seed cycles
#include "Vsid_cmp.h"
#include <cstdio>
#include <cstdlib>
int main(int, char **argv) {
    int seed = atoi(argv[1]); long cycles = atol(argv[2]);
    srand(seed);
    auto *t = new Vsid_cmp;
    auto clk = [&](bool both) { t->clk = 1; t->clk_t = both; t->eval(); t->clk = t->clk_t = 0; t->eval(); };
    t->reset = 1;
    for (int i = 0; i < 40; ++i) clk(true);
    t->reset = 0;
    long loud = 0, writes = 0;
    int every = 20 << rand() % 8;
    for (long c = 0; c < cycles; ++c) {
        if (c % 20000 == 0) every = 20 << rand() % 8;
        bool w = rand() % every == 0;
        t->a = rand() % 32;
        t->di = rand();
        if (t->a == 24) t->di |= 8;                                  // audible
        if (t->a % 7 >= 5 && t->a < 21 && rand() % 2) t->di &= 0x33;  // and fast
        if (t->a % 7 == 4 && t->a < 21 && rand() % 4) t->di &= ~8;
        writes += w;
        // the C64's cycle has 54 clocks, this core's 25
        for (int i = 0; i < 54; ++i) {
            t->tick_c = t->tick_t = i == 0;
            t->we_c = t->we_t = w && i == 0;
            clk(i < 25);
        }
        loud += abs((short)t->out_t) > 1000;
        if (t->out_c != t->out_t) {
            printf("seed %d: cycle %ld: %d, C64 %d\n", seed, c, (short)t->out_t, (short)t->out_c);
            return 1;
        }
    }
    printf("seed %d: OK, %ld cycles, %ld writes, loud %ld%%\n", seed, cycles, writes, loud * 100 / cycles);
}
