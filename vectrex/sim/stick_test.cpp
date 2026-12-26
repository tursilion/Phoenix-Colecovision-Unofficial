// The analog stick through the whole core: turn it on, hold each direction for
// 0.9 s, let go for 0.9 s.  Checks the end, the direction, the time and that it
// comes back to 0 and stays there.   stick_test 0-7: player 1 right left down
// up, player 2 the same
#include "Vvectrex_phoenix.h"
#include "Vvectrex_phoenix___024root.h"
#include <cstdio>
#include <cstdlib>
#define R(x) ((int8_t)r->vectrex_phoenix__DOT__##x)
int main(int, char** v) {
  int d = atoi(v[1]), bit = 7 - (d & 3); Verilated::randReset(2);
  auto* t = new Vvectrex_phoenix; auto* r = t->rootp; t->reset = 1; t->sram_din = 0x5A;
  auto pos = [&](int k) { return k == 0 ? R(j1x) : k == 1 ? R(j1y) : k == 2 ? R(j2x) : R(j2y); };
  int axis = (d >> 2) * 2 + ((d & 3) > 1), sign = (d & 3) == 0 || (d & 3) == 3 ? 1 : -1, bad = 0, last = 0; double full = 0, back = 0;
  for (long i = 0; i < 54000L * 1900; i++) {
    double ms = i / 54000.; if (i == 200) t->reset = 0;
    t->analog_btn = ms > 20 && ms < 60; int p = ms > 100 && ms < 1000 ? 1 << bit : 0; t->pad_a = d < 4 ? p : 0; t->pad_b = d < 4 ? 0 : p;
    t->clk = 0; t->eval(); t->clk = 1; t->eval();
    if (i < 54000 * 70) { last = pos(axis); continue; }
    int q = pos(axis); if (abs(q - last) > 1) bad++;
    if (ms < 1000 && q * sign < last * sign) bad++;
    if (ms > 1000.1 && q * sign > last * sign) bad++;
    last = q;
    for (int k = 0; k < 4; k++) if (k != axis && pos(k)) bad++;
    if (!full && q == 127 * sign) full = ms - 100; if (full && !back && ms > 1000 && q == 0) back = ms - 1000;
  }
  printf("stick %d: end after %.0f ms, back after %.0f ms, now %d, errors %d: %s\n", d, full, back, last, bad, !bad && full && back && !last ? "ok" : "WRONG");
}
