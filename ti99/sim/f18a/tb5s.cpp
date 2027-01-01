// The F18A alone, locked: the sprite number in the status byte.  While
// sprites are processed it counts from 0 to the >D0 that ends the list, or
// 31, on every line; it stops at the fifth sprite when 5S sets, and at the
// end of the frame when F sets, until the status is read.
#include "Vf18a_core.h"
#include "verilated.h"
#include <cstdio>
static Vf18a_core *t;
static int lastv = 1, frames, row, lastb = 1;
static bool ok = true;
static void clk25() {
    t->clk_25m0_i = 1;
    for (int i = 0; i < 4; ++i) {
        if (i == 2) t->clk_25m0_i = 0;
        t->clk_100m0_i = 1; t->eval();
        t->clk_100m0_i = 0; t->eval();
    }
    if (!t->blank_o && lastb) ++row;            // display row, 0-479
    lastb = t->blank_o;
    if (!t->vsync_o && lastv) { ++frames; row = -1; }
    lastv = t->vsync_o;
}
static void run(int n) { while (n--) clk25(); }
static void wr(int mode, int d) {
    t->mode_i = mode; t->cd_i = d;
    clk25(); t->csw_n_i = 0; run(10); t->csw_n_i = 1; run(40);
}
static int st() {
    t->mode_i = 1; clk25(); t->csr_n_i = 0; run(10);
    int v = t->cd_o; t->csr_n_i = 1; run(10);
    return v;
}
static void reg(int r, int v) { wr(1, v); wr(1, 0x80 | r); }
static void at(int a) { wr(1, a & 255); wr(1, a >> 8 | 0x40); }
static void torow(int r) { while (row >= r) clk25(); while (row < r) clk25(); }
static void check(const char *what, int got, int want) {
    if (got != want) ok = false;
    printf("  %-46s %02X%s", what, got, got == want ? "\n" : "  WRONG");
    if (got != want) printf(", should be %02X\n", want);
}
// n sprites 6 lines apart (off each other's lines), >D0 after them
static void list(int n, int first = 0, int step = 6) {
    at(0x300);
    for (int i = 0; i < 32; ++i) {
        wr(0, i == n ? 0xD0 : first + i * step);
        wr(0, i * 8); wr(0, 1); wr(0, 15);
    }
}
// the status at the end of a frame that was not polled
static int whole() { torow(440); st(); torow(440); return st(); }

int main(int argc, char **argv) {               // [0 or 1]: only that jumper
    char s[80];
    for (int jumper = 1; jumper >= 0; --jumper) {
        if (argc > 1 && argv[1][0] - '0' != jumper) continue;
        t = new Vf18a_core; row = 0;
        printf("jumper: %d sprites a line\n", jumper ? 4 : 32);
        t->csw_n_i = t->csr_n_i = 1; t->sprite_max_i = jumper; t->reset_n_i = 0;
        run(1000); t->reset_n_i = 1; run(1000);
        reg(0, 0); reg(1, 0xC0); reg(2, 0); reg(3, 0x0E); reg(4, 1); reg(5, 6); reg(6, 1); reg(7, 1);
        at(0x808); for (int i = 0; i < 8; ++i) wr(0, 0x7E);
        static const int ns[] = {0, 1, 2, 5, 20, 31, 32};
        for (int n : ns) {
            list(n); sprintf(s, ">D0 at %d, end of frame", n);
            check(s, whole(), 0x80 | (n > 31 ? 31 : n));
        }
        check("read again in the border: held", st(), 31);
        torow(20); check("top border: held", st(), 31);

        // the count runs on every line: polled all over the picture, it is
        // never above the end, is seen on the way up, and ends each line there
        list(20);
        torow(440); st(); torow(100);
        int seen = 0, bad = 0;
        while (row < 400) { int v = st(); if (v > 20) ++bad; else seen |= 1 << v; }
        check("polled, over the end (count)", bad, 0);
        int k = 0; for (int i = 0; i <= 20; ++i) k += seen >> i & 1;
        printf("  polled: %d of the 21 numbers seen\n", k);
        if (k < 3 || !(seen >> 20 & 1)) { ok = false; printf("  WRONG\n"); }

        // F holds it: a new list doesn't show until the status is read
        list(20); torow(440); st(); torow(440); list(3); torow(300); torow(300);
        check("F not read, list changed: held", st(), 0x94);
        torow(440); check("next frame: the new list", st(), 0x83);

        // five on a line, after three that aren't: the fifth is number 7
        list(32); at(0x300);
        for (int i = 0; i < 32; ++i) { wr(0, i < 3 ? 10 + i * 10 : i < 8 ? 100 : 130 + i - 8); wr(0, i * 8); wr(0, 1); wr(0, 15); }
        at(0x300 + 8 * 4); wr(0, 0xD0);
        check("fifth sprite is number 7, end of frame", whole(), 0xC7);
        torow(440); st(); torow(48 + 90 * 2); check("above it, not latched", st() & 0x40, 0);
        torow(48 + 120 * 2); check("below it, latched", st(), 0x47);
        run(1700); check("read: counts to the >D0 again", st(), 8);

        // measured on a 9918A (Tursi): the status after a whole frame, and
        // read again at once.  a sprites on line 100, the rest on lineb
        static const int hw[][5] = {{4, 4, 0, 0xA4, 4}, {5, 5, 0, 0xE4, 5}, {6, 6, 0, 0xE4, 6},
                                    {11, 6, 140, 0xE4, 11}, {10, 5, 60, 0xE9, 10}};
        for (auto &h : hw) {
            at(0x300);
            for (int i = 0; i < 32; ++i) {
                wr(0, i == h[0] ? 0xD0 : i < h[1] ? 100 : h[2]);
                wr(0, 50 + i); wr(0, 1); wr(0, 15);
            }
            torow(440); st(); torow(440); int a = st(), b = st();
            sprintf(s, "9918A: %d sprites%s", h[0], h[2] ? h[2] < 100 ? ", 5-9 above 0-4" : ", 0-5 above 6-10" : " on a line");
            check(s, a, h[3]); check("  read again", b, h[4]);
        }

        // display off: a 9918A doesn't process sprites.  Six on line 100
        for (int unl = 0; unl < 2; ++unl) {
            if (unl) { reg(57, 0x1C); reg(57, 0x1C); }
            printf("  %s\n", unl ? "unlocked" : "locked");
            at(0x300);
            for (int i = 0; i < 32; ++i) { wr(0, i == 6 ? 0xD0 : 100); wr(0, 50 + i); wr(0, 1); wr(0, 15); }
            int hit = 0xE4 & (unl ? 0xE0 : 0xFF), m = unl ? 0xE0 : 0xFF;
            check("display on: 5S and hit", whole() & m, hit);
            reg(1, 0x80); check("display off: neither", whole() & 0xE0, 0x80);
            check("display off, next frame", whole() & 0xE0, 0x80);
            reg(1, 0xC0); check("on again: both", whole() & m, hit);
            torow(440); st(); torow(48 + 60 * 2); reg(1, 0x80);
            check("off above the sprites: neither", (torow(440), st()) & 0xE0, 0x80);
            reg(1, 0xC0); torow(440); st(); torow(48 + 130 * 2); reg(1, 0x80);
            check("off below them: both", (torow(440), st()) & 0xE0, 0xE0);
            torow(48 + 60 * 2); reg(1, 0xC0);
            check("on above them: both", (torow(440), st()) & 0xE0, 0xE0);
            reg(1, 0x80); torow(440); st(); torow(48 + 130 * 2); reg(1, 0xC0);
            check("on below them: neither", (torow(440), st()) & 0xE0, 0x80);
            if (unl) reg(57, 0);
        }

        // text mode, locked: sprites are off, nothing new is reported
        list(5); check("graphics", whole(), 0x85);
        reg(1, 0xD0); check("text mode, no 5S and no hit", whole() & 0xE0, 0x80);
        reg(1, 0xC0); check("graphics again", whole(), 0x85);
        delete t; t = 0;
    }
    printf(ok ? "OK\n" : "FAILED\n");
    return !ok;
}
