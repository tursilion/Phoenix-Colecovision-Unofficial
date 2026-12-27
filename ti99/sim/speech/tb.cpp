// rtl/tms5200.v against the MAME/Classic99 model, sample by sample.
//   tb SPCHROM.BIN part parts [out.wav]
#include "Vtms5200.h"
#include "Vtms5200___024root.h"
#include "verilated.h"
#include "ref.h"
#include <cstdio>
#include <cstdlib>
#include <string>
#include <vector>
static Vtms5200 t; static std::vector<uint8_t> rom; static uint32_t rs = 12345;
static uint32_t rnd() { rs ^= rs << 13; rs ^= rs >> 17; rs ^= rs << 5; return rs; }
static long samples, loud, bad; static std::vector<int16_t> wav; static int lat, slow_;
static std::string what;
static void clk() {
   t.clk = 0; t.eval(); t.rom_ack = 0;
   if (t.rom_req && lat-- <= 0) { t.rom_ack = 1; t.rom_data = t.rom_addr < rom.size() ? rom[t.rom_addr] : 0; lat = slow_ ? rnd() % 60 : 0; }
   t.clk = 1; t.eval(); t.tick = t.wr = t.rd = 0;
}
#define ST t.rootp->tms5200__DOT__state
static void settle() { for (int k = 0; k < 3; k++) clk(); for (int k = 0; ST != 0 && k < 5000; k++) clk(); if (ST) { printf("stuck in %d\n", ST); exit(1); } }
static void fail(const char *f, int a, int b) { if (bad++ < 10) { printf("%s, sample %ld: ", what.c_str(), samples); printf(f, a, b); printf("\n"); } }
static int clip(int v) { v = v > 2047 ? 2047 : v < -2048 ? -2048 : v; return v >> 4; }
static void sample() {
   int r = ref_sample(); t.tick = 1; clk(); int k = 0; do { clk(); k++; } while (ST != 0 && k < 9000);
   samples++; int s = (int8_t)t.sample; if (s) loud++; wav.push_back(s * 256);
   if (s != clip(r)) fail("sample %d, wanted %d", s, clip(r));
}
static bool full() { return t.rootp->tms5200__DOT__wpend; }
static void write(uint8_t v) {                          // waits like a CPU
   t.din = v; t.wr = 1; clk(); settle();
   while (!ref_write(v)) { if (!full()) fail("READY high, wanted low", 0, 0); sample(); settle(); }
   settle(); if (full()) fail("READY low, wanted high", 0, 0);
}
static uint8_t read() {
   uint8_t w = ref_read(); t.rd = 1; clk(); int k = 0; do { clk(); } while (!t.ready && k++ < 5000);
   if (t.dout != w) fail("read %02X, wanted %02X", t.dout, w); return w;
}
static void addr(int a) { for (int i = 0; i < 5; i++) write(0x40 | (a >> (4 * i) & 15)); }
static void drain() { int k = 0; while ((read() & 0x80) && k++ < 80000) sample(); if (k >= 80000) fail("never stops", 0, 0); for (int i = 0; i < 40; i++) sample(); }
int main(int argc, char **argv) {
   FILE *f = fopen(argv[1], "rb"); if (!f) return 2; rom.resize(32768); if (fread(rom.data(), 1, 32768, f) != 32768) return 2; fclose(f);
   int part = atoi(argv[2]), parts = atoi(argv[3]); ref_init(rom.data(), 32768);
   t.reset = 1; for (int i = 0; i < 4; i++) clk(); t.reset = 0; settle();
   // the words: a tree of name, two links, address and length
   struct W { std::string n; int a, l; }; std::vector<W> w; std::vector<int> st{1};
   while (!st.empty() && w.size() < 1000) { int p = st.back(); st.pop_back(); int n = rom[p]; if (!n || n > 40 || p + n + 9 > 32768) { printf("bad tree at %04X\n", p); return 2; }
      auto g = [&](int q) { return rom[q] << 8 | rom[q + 1]; }; int q = p + 1 + n;
      w.push_back({std::string((char *)&rom[p + 1], n), g(q + 5), rom[q + 7]}); if (g(q)) st.push_back(g(q)); if (g(q + 2)) st.push_back(g(q + 2)); }
   size_t done = 0;
   for (size_t i = part; i < w.size(); i += parts, done++) {
      slow_ = i & 1;
      what = w[i].n + " (Speak)"; addr(w[i].a); if (rnd() & 1) for (int k = rnd() % 60; k--;) sample();
      write(0x50); for (int k = rnd() % 300; k--;) sample(); read();
      if (rnd() % 4 == 0) { write(0x50); write(0x00); }  // ignored while talking
      if (rnd() % 8 == 0) { write(0x70); what += " after a reset"; }
      drain();
      what = w[i].n + " (Speak External)"; write(0x60);
      for (int k = 0; k < w[i].l; k++) { uint8_t v = rom[w[i].a + k], r = 0; for (int b = 0; b < 8; b++) r |= (v >> b & 1) << (7 - b); write(r); if (rnd() % 8 == 0) { sample(); read(); } }
      if (rnd() % 3 == 0) for (int k = 0; k < 12; k++) write(0xFF);   // else it runs dry
      drain();
      what = w[i].n + " (ROM access)"; int a = 1 + rnd() % 32000; addr(a);
      for (int k = 0; k < 5; k++) { write(0x10); read(); } if (rnd() & 1) { write(0x30); write(0x10); read(); read(); }
   }
   printf("part %d: %zu of %zu words, %ld samples (%ld not silent), %ld differences\n", part, done, w.size(), samples, loud, bad);
   if (argc > 4) { FILE *o = fopen(argv[4], "wb"); uint32_t n = wav.size() * 2; auto u = [&](uint32_t v, int c) { fwrite(&v, 1, c, o); };
      fwrite("RIFF", 1, 4, o); u(n + 36, 4); fwrite("WAVEfmt ", 1, 8, o); u(16, 4); u(1, 2); u(1, 2); u(8000, 4); u(16000, 4); u(2, 2); u(16, 2); fwrite("data", 1, 4, o); u(n, 4); fwrite(wav.data(), 2, wav.size(), o); fclose(o); }
   bool ok = !bad && done && loud > 1000; printf(ok ? "ALL OK\n" : "DIFFERENCES\n"); return !ok;
}
