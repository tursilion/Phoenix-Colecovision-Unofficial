// The F18A alone: 32 sprites on one line (and 32 more lines below), and how
// many are drawn for each value of VR30 (sprites per line), with the jumper
// at 4 and at 32.
#include "Vf18a_core.h"
#include "verilated.h"
#include <cstdio>
#include <vector>
static Vf18a_core *t;
static int x, y, lastb = 1, lastv = 1, frames;
static std::vector<int> pix(640 * 480);
static void clk25() {                   // 4 clocks of 100MHz to one of 25MHz
    t->clk_25m0_i = 1;
    for (int i = 0; i < 4; ++i) {
        if (i == 2) t->clk_25m0_i = 0;
        t->clk_100m0_i = 1; t->eval();
        t->clk_100m0_i = 0; t->eval();
    }
    if (!t->blank_o) {
        if (lastb) { x = 0; ++y; }
        if (y >= 0 && y < 480 && x < 640) pix[y * 640 + x] = t->red_o << 8 | t->grn_o << 4 | t->blu_o;
        ++x;
    }
    lastb = t->blank_o;
    if (!t->vsync_o && lastv) { ++frames; y = -1; }
    lastv = t->vsync_o;
}
static void wr(int mode, int d) {
    t->mode_i = mode; t->cd_i = d;
    clk25(); t->csw_n_i = 0; for (int i = 0; i < 10; ++i) clk25();
    t->csw_n_i = 1; for (int i = 0; i < 40; ++i) clk25();
}
static void reg(int r, int v) { wr(1, v); wr(1, 0x80 | r); }
static void at(int a) { wr(1, a & 255); wr(1, a >> 8 | 0x40); }
static void frame(int n) { int f = frames + n; while (frames < f) clk25(); }

int main() {
    bool ok = true;
    for (int jumper = 1; jumper >= 0; --jumper) {
        t = new Vf18a_core;
        t->csw_n_i = t->csr_n_i = 1; t->sprite_max_i = jumper; t->reset_n_i = 0;
        for (int i = 0; i < 1000; ++i) clk25();
        t->reset_n_i = 1;
        for (int i = 0; i < 1000; ++i) clk25();
        reg(0, 0); reg(1, 0xC0); reg(2, 0); reg(3, 0x0E); reg(4, 1); reg(5, 6); reg(6, 1); reg(7, 1);
        reg(57, 0x1C); reg(57, 0x1C);               // unlock
        at(0); for (int i = 0; i < 768; ++i) wr(0, 0);
        at(0x380); for (int i = 0; i < 32; ++i) wr(0, 0x11);
        at(0x800); for (int i = 0; i < 8; ++i) wr(0, 0);
        for (int i = 0; i < 8; ++i) wr(0, 0x7E);     // sprite pattern 1
        at(0x300); for (int i = 0; i < 32; ++i) { wr(0, 80); wr(0, i * 8); wr(0, 1); wr(0, 15); }
        printf("jumper: %d sprites a line\n", jumper ? 4 : 32);
        static const int vals[] = {-1, 1, 4, 5, 8, 16, 30, 31, 32, 0};
        for (int v : vals) {
            if (v >= 0) reg(30, v);
            frame(2);
            int n = 0;                              // screen line 84: sprites 81-88
            for (int i = 0, was = 0; i < 640; ++i) {
                int on = pix[(48 + 84 * 2) * 640 + i] == 0xFFF;
                if (on && !was) ++n;
                was = on;
            }
            int want = (v < 0 || (v & 31) == 0) ? (jumper ? 4 : 32) : (v & 31) == 31 ? 32 : v & 31;
            if (n != want) ok = false;
            if (v < 0) printf("  VR30 not written: %d sprites%s\n", n, n == want ? "" : "  WRONG");
            else printf("  VR30 = %2d: %d sprites%s\n", v, n, n == want ? "" : "  WRONG");
        }
    }
    printf(ok ? "OK\n" : "FAILED\n");
    return !ok;
}
