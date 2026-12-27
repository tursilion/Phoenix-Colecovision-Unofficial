// Lockstep test of the TMS9900 core against Classic99's CPU.
//   tb [seconds] [seed] [-turbo] [-v]
// Runs random instructions from random registers and memory; compares
// PC, WP, ST, every memory access in order, CRU bits, and the cycles.
#include DUT_HOOKS
#include "verilated.h"
#include "ref.h"
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <ctime>
#include <map>
#include <string>
#include <vector>
#include <algorithm>

struct Acc { char k; uint16_t a, v; bool operator==(const Acc &o) const { return k == o.k && a == o.a && v == o.v; } };
static uint16_t mem[2][32768];
static std::vector<Acc> log_[2];
static uint32_t s0;
static uint32_t rnd() { s0 ^= s0 << 13; s0 ^= s0 >> 17; s0 ^= s0 << 5; return s0; }
static uint32_t cruseed;
static bool slow(uint16_t a) { return !(a < 0x2000 || (a & 0xFC00) == 0x8000); }
static int crubit(uint16_t a) { uint32_t h = (a * 2654435761u) ^ cruseed; h ^= h >> 15; return (h >> 7) & 1; }
static int refwait;
enum READACCESSTYPE { ACCESS_READ = 0, ACCESS_RMW, ACCESS_FREE };
uint16_t romword(uint16_t a, READACCESSTYPE) { a &= 0xFFFE; if (slow(a)) refwait += 4; uint16_t v = mem[0][a >> 1]; log_[0].push_back({'r', a, v}); return v; }
void wrword(uint16_t a, uint16_t v) { a &= 0xFFFE; if (slow(a)) refwait += 4; mem[0][a >> 1] = v; log_[0].push_back({'w', a, v}); }
void wcru(uint16_t a, int v) { log_[0].push_back({'o', (uint16_t)(a & 0xFFF), (uint16_t)v}); }
int rcru(uint16_t a) { a &= 0xFFF; log_[0].push_back({'i', a, 0}); return crubit(a); }

static DUT top;
#define R top.rootp
static int lat, clocks, ticks; static bool frz;
static bool turbo;
static int hold, holdleft; static uint16_t holda; static bool holdw, inacc;   // a device that pulls READY low
static void clk() {
   top.clk = 0; top.eval();
   // 3MHz ticks from 25MHz
   static int frac; frac += 3; top.tick = frac >= 25; if (top.tick) { frac -= 25; ticks++; }
   top.slow = slow(top.mem_addr);
   top.mem_ack = 0;
   if (top.mem_req && !inacc) { inacc = true; holdleft = hold && top.mem_addr == holda && top.mem_we == holdw ? hold : 0; }
   top.freeze = frz || (top.mem_req && holdleft > 0);
   if (top.mem_req && holdleft > 0) { if (top.tick) holdleft--; }
   else if (top.mem_req) {
      if (lat-- <= 0) {
         inacc = false;
         top.mem_ack = 1;
         uint16_t &m = mem[1][top.mem_addr >> 1];
         if (top.mem_we) { m = top.mem_wdata; log_[1].push_back({'w', (uint16_t)top.mem_addr, (uint16_t)m}); }
         else { top.mem_rdata = m; log_[1].push_back({'r', (uint16_t)top.mem_addr, m}); }
         lat = 1 + rnd() % 3;
      }
   }
   top.cru_in = crubit(top.cru_addr);
   if (top.cru_stb) log_[1].push_back({'o', (uint16_t)top.cru_addr, (uint16_t)top.cru_out});
   top.clk = 1; top.eval(); clocks++;
}
static const char *name(uint16_t i) {
   static const char *t2[] = {"SZC","SZCB","S","SB","C","CB","A","AB","MOV","MOVB","SOC","SOCB"};
   if (i >= 0x4000) return t2[(i >> 12) - 4];
   static const char *t3[] = {"COC","CZC","XOR","XOP","LDCR","STCR","MPY","DIV"};
   if (i >= 0x2000) return t3[(i >> 10) & 7];
   if (i >= 0x1D00) return i < 0x1E00 ? "SBO" : i < 0x1F00 ? "SBZ" : "TB";
   if (i >= 0x1000) return "Jxx";
   if (i >= 0x0C00) return "ill";
   static const char *sh[] = {"SRA","SRL","SLA","SRC"};
   if (i >= 0x0800) return sh[(i >> 8) & 3];
   static const char *o1[] = {"BLWP","B","X","CLR","NEG","INV","INC","INCT","DEC","DECT","BL","SWPB","SETO","ABS","ill","ill"};
   if (i >= 0x0400) return o1[(i >> 6) & 15];
   static const char *im[] = {"LI","AI","ANDI","ORI","CI","STWP","STST","LWPI","LIMI","ill","IDLE","RSET","RTWP","CKON","CKOF","LREX"};
   if (i >= 0x0200) return im[(i >> 5) & 15];
   return "ill";
}
#ifdef DIRECTED
// Chains of instructions at real speed, and LOAD, IDLE, freeze
#define FAIL(...) do { printf(__VA_ARGS__); printf("\nDIFFERENCES\n"); return 1; } while (0)
static bool wait_fetch() { int k = 0; do clk(); while (ST_ != 0 && ++k < 5000); return k < 5000; }
static int directed() {
   int op = 0; (void)op; bool t = turbo; long steps = 0; int worst = 0;
   turbo = false; top.turbo = 0;
   for (int c = 0; c < 3000; c++) {
      Regs r; r.pc = rnd() & 0xFFFE; r.wp = rnd() & 0xFFFE; r.st = rnd();
      SETTLE; ref_set(r); POKE; ticks = 0; int cyc = 0;
      for (int i = 0; i < 60; i++) {
         uint16_t w = mem[0][ref_get().pc >> 1];
         if ((w & 0xFFE0) == 0x0340 || (w & 0xFFC0) == 0x0480) break;
         cruseed = rnd(); refwait = 0; log_[0].clear(); log_[1].clear();
         cyc += ref_step(); cyc += refwait;
         while (ST_ == 0) clk();                      // paying, then it starts
         if (!wait_fetch()) FAIL("chain: stuck");
         Regs a = ref_get(), b = GETREGS; steps++;
         if (a.pc != b.pc || a.wp != b.wp || a.st != b.st) FAIL("chain: %04X at step %d: pc %04X/%04X st %04X/%04X", w, i, a.pc, b.pc, a.st, b.st);
      }
      while (DEBT > 0) clk();
      int late = ticks + DEBT - cyc; if (abs(late) > worst) worst = abs(late);
      if (memcmp(mem[0], mem[1], sizeof mem[0])) FAIL("chain: memory differs");
   }
   printf("chains: %ld instructions, elapsed time off by at most %d cycles per chain\n", steps, worst);
   if (worst > 0) FAIL("chain: timing");
   auto put = [](uint16_t a, uint16_t v) { mem[0][a >> 1] = mem[1][a >> 1] = v; };
   // LOAD: not masked by LIMI 0, not directly after a BLWP
   put(0xFFFC, 0x8380); put(0xFFFE, 0x0200); put(0x0200, 0x0380);
   put(0x0100, 0x0420); put(0x0102, 0x0110); put(0x0110, 0x83A0); put(0x0112, 0x0120); put(0x0120, 0x1000); put(0x0122, 0x1000);
   Regs r{0x0100, 0x8300, 0xC000}; SETTLE; POKE; top.load_req = 1; R->tms9900__DOT__noint = 1;
   log_[1].clear(); clk(); wait_fetch();              // the BLWP itself
   if (GETREGS.pc != 0x0120) FAIL("LOAD: BLWP went to %04X", GETREGS.pc);
   while (ST_ == 0) clk(); wait_fetch();
   if (GETREGS.pc != 0x0122) FAIL("LOAD taken directly after a BLWP");
   int acks = 0; while (ST_ == 0) { clk(); acks += top.load_ack; } top.load_req = 0; do clk(); while (ST_ != 0);
   Regs b = GETREGS;
   if (acks != 1 || b.pc != 0x0200 || b.wp != 0x8380 || mem[1][0x839A >> 1] != 0x83A0 || mem[1][0x839C >> 1] != 0x0122 || mem[1][0x839E >> 1] != 0xC000)
      FAIL("LOAD: acks %d pc %04X wp %04X", acks, b.pc, b.wp);
   int done = 0; while (ST_ == 0) clk(); while (ST_ != 0) { clk(); done += top.rtwp_done; }
   b = GETREGS; if (done != 1 || b.pc != 0x0122 || b.wp != 0x83A0) FAIL("RTWP: done %d pc %04X", done, b.pc);
   // IDLE waits for an unmasked interrupt
   put(0x0100, 0x0340); put(4, 0x8380); put(6, 0x0200); r = {0x0100, 0x8300, 0x0002};
   SETTLE; POKE; for (int i = 0; i < 3000; i++) clk();
   if (ST_ == 0 || GETREGS.pc != 0x0102) FAIL("IDLE doesn't wait");
   top.int_req = 1; wait_fetch(); while (ST_ == 0) clk(); top.int_req = 0; wait_fetch(); b = GETREGS;
   if (b.pc != 0x0200 || (b.st & 15) != 0 || mem[1][0x839C >> 1] != 0x0102) FAIL("IDLE: pc %04X st %04X", b.pc, b.st);
   // The loops of "TI Cycle Testing": Tursi's logic analyzer measurements of
   // a 1981 99/4A.  Program, workspace, MOVB, its address, hold, cycles.
   struct L { const char *n; uint16_t p, w, op, a; int h, c; } loops[] = {
      {"read 16-bit RAM",   0xA000, 0xB000, 0xD020, 0x8300, 0, 38}, {"write 16-bit RAM",  0xA000, 0xB000, 0xD800, 0x8300, 0, 34},
      {"read 8-bit RAM",    0x8300, 0x8320, 0xD020, 0xA000, 0, 26}, {"write 8-bit RAM",   0x8300, 0x8320, 0xD800, 0xA000, 0, 30},
      {"read VDP",          0xA000, 0x8300, 0xD020, 0x8800, 0, 34}, {"write VDP",         0xA000, 0x8300, 0xD800, 0x8C00, 0, 38},
      {"write sound",       0xA000, 0x8300, 0xD800, 0x8400, 28, 66},
      {"read speech",       0xA000, 0x8300, 0xD020, 0x9000, 48, 82}, {"write speech",     0xA000, 0x8300, 0xD800, 0x9400, 64, 102},
      {"read GROM data",    0xA000, 0x8300, 0xD020, 0x9800, 19, 53}, {"read GROM address", 0xA000, 0x8300, 0xD020, 0x9802, 13, 47},
      {"write GROM address 1", 0xA000, 0x8300, 0xD800, 0x9C02, 15, 53}, {"write GROM address 2", 0xA000, 0x8300, 0xD800, 0x9C02, 21, 59},
      {"write GROM data",   0xA000, 0x8300, 0xD800, 0x9C00, 22, 60} };
   for (auto &l : loops) {
      put(l.p, l.op); put(l.p + 2, l.a); put(l.p + 4, 0x10FD); r = {l.p, l.w, 0}; SETTLE; POKE;
      hold = l.h; holda = l.a; holdw = (l.op & 0xFF00) == 0xD800;
      auto turn = [&] { int k = 0; do clk(); while (!(ST_ == 3 && top.mem_iaq && top.mem_addr == l.p) && ++k < 9999); do clk(); while (ST_ != 0); };
      turn(); turn(); ticks = 0; for (int i = 0; i < 300; i++) turn();
      int jmp = l.p == 0x8300 ? 10 : 14, want = 300 * (l.c + jmp); hold = 0;
      if (abs(ticks - want) > 1) FAIL("%s: %.2f cycles, measured %d", l.n, ticks / 300.0 - jmp, l.c);
   }
   printf("14 loops as measured on a 99/4A OK\n");
   // freeze adds its time
   put(0x0100, 0x1000); r = {0x0100, 0x8300, 0}; SETTLE; POKE; ticks = 0;
   frz = true; for (int i = 0; i < 1000; i++) clk(); frz = false; int f = ticks;
   while (GETREGS.pc != 0x0104 && GETREGS.pc != 0x0102) clk(); while (ST_ != 0 || DEBT > 0) clk();
   if (f < 100 || ticks < f + 9) FAIL("freeze: %d of %d ticks", f, ticks);
   printf("LOAD, RTWP, IDLE, freeze OK\n");
   turbo = t; top.turbo = t; return 0;
}
#else
static int directed() { return 0; }
#endif
int main(int argc, char **argv) {
   int secs = argc > 1 ? atoi(argv[1]) : 20; s0 = argc > 2 ? atoi(argv[2]) : 1; s0 = s0 * 2654435761u + 77;
   bool verbose = false;
   for (int i = 3; i < argc; i++) { if (!strcmp(argv[i], "-turbo")) turbo = true; if (!strcmp(argv[i], "-v")) verbose = true; }
   for (int i = 0; i < 32768; i++) mem[0][i] = mem[1][i] = rnd();
   ref_init(); top.turbo = turbo; top.freeze = 0; top.int_req = 0; top.load_req = 0;
   top.reset = 1; for (int i = 0; i < 4; i++) clk(); top.reset = 0;
   std::map<std::string, std::map<std::string, long>> bad; std::map<std::string, long> cnt;
   long n = 0, shown = 0, tclk = 0, tcyc = 0; clock_t t0;
   SETTLE;                                // the reset wrote R13-R15
   memcpy(mem[0], mem[1], sizeof mem[0]);
   if (HAVE_INT) { int e = directed(); if (e) return e; memcpy(mem[0], mem[1], sizeof mem[0]); }
   t0 = clock();                          // after the directed tests
   while (clock() - t0 < (long)secs * CLOCKS_PER_SEC) {
      // wait for the core to be about to fetch, with its debt paid
      SETTLE;
      Regs r; r.pc = rnd() & 0xFFFE; r.wp = rnd() & 0xFFFE; r.st = rnd();
      if (rnd() % 3 == 0) r.wp = 0x8300 | (rnd() & 0xE0);
      if (rnd() % 3 == 0) r.pc = 0x0100 + (rnd() & 0x1EFE);
      // a mix that gives every instruction a fair share
      uint16_t op = rnd();
      switch (rnd() % 8) { case 0: op = 0x0200 | (op & 0x1FF); break; case 1: op = 0x0400 | (op & 0x3FF); break;
        case 2: op = 0x0800 | (op & 0x3FF); break; case 3: op = 0x1000 | (op & 0xFFF); break; case 4: op = 0x2000 | (op & 0x1FFF); break; default: ; }
      if ((op & 0xFFE0) == 0x0340) continue;              // IDLE waits for ever
      mem[0][r.pc >> 1] = mem[1][r.pc >> 1] = op;
      if (rnd() % 4 == 0) { static const uint16_t sp[] = {0, 1, 0x7FFF, 0x8000, 0xFFFF, 0x8001, 0x00FF, 0xFF00};
         for (int i = 0; i < 16; i++) if (rnd() & 1) { int a = ((r.wp >> 1) + i) & 0x7FFF; if (a != r.pc >> 1) mem[0][a] = mem[1][a] = sp[rnd() & 7]; } }
      bool x = (op & 0xFFC0) == 0x0480;
      if (x) {                                            // no X of an X or IDLE
         int t = op >> 4 & 3, w = ((r.wp >> 1) + (op & 15)) & 0x7FFF; uint16_t ea = t == 0 ? w << 1 : t == 2 ? 0 : mem[0][w];
         if (t == 2) ea = mem[0][((r.pc >> 1) + 1) & 0x7FFF] + ((op & 15) ? mem[0][w] : 0);
         uint16_t o2 = mem[0][ea >> 1]; if (t == 3 && (ea >> 1) == w) continue;
         if ((o2 & 0xFFC0) == 0x0480 || (o2 & 0xFFE0) == 0x0340) continue; }
      cruseed = rnd();
      bool doint = HAVE_INT && rnd() % 16 == 0 && (r.st & 15);
      ref_set(r); POKE;
      log_[0].clear(); log_[1].clear(); refwait = 0; clocks = ticks = 0;
      int cyc = doint ? ref_int() : ref_step(); cyc += refwait;
      top.int_req = doint;
      int dcyc = 0; RUN; top.int_req = 0;
      Regs a = ref_get(), b = GETREGS;
      n++; tclk += clocks; tcyc += cyc;
      std::string nm = doint ? "(interrupt)" : name(op); cnt[nm]++;
      auto &L = log_[0], &M = log_[1];
      // the CRU's input bits show in the result; the reference's log has them
      L.erase(std::remove_if(L.begin(), L.end(), [](const Acc &q) { return q.k == 'i'; }), L.end());
      // indexed operands: Classic99 leaves the order of reading the
      // displacement and the register to the C++ compiler; take ours
      for (size_t i = 1; i + 1 < L.size() && L.size() == M.size(); i++)
         if (L[i].k == 'r' && L[i+1].k == 'r' && !(L[i] == M[i]) && L[i] == M[i+1] && L[i+1] == M[i]
             && (uint16_t)(L[i].a - r.pc - 2) <= 4) std::swap(L[i], L[i+1]);
      std::string why;
      if (a.pc != b.pc || a.wp != b.wp) why = "pc/wp"; else if (a.st != b.st) why = "flags";
      else if (memcmp(mem[0], mem[1], 4)) why = "memory";
      std::vector<Acc> w0, w1; for (auto &q : L) if (q.k != 'r') w0.push_back(q); for (auto &q : M) if (q.k != 'r') w1.push_back(q);
      if (why.empty() && !(w0 == w1)) why = "writes";
      if (!why.empty()) bad[nm]["result: " + why]++;
      auto S0 = L, S1 = M; auto lt = [](const Acc &p, const Acc &q) { return p.a != q.a ? p.a < q.a : p.k != q.k ? p.k < q.k : p.v < q.v; };
      std::sort(S0.begin(), S0.end(), lt); std::sort(S1.begin(), S1.end(), lt);
      bool acc = !(S0 == S1), ord = !acc && !(L == M), cy = dcyc != cyc && !turbo;
      if (acc) bad[nm]["accesses"]++; else if (ord) bad[nm]["order"]++;
      if (cy) bad[nm]["cycles"]++;
      if (verbose && (!why.empty() || acc || cy || ord) && shown++ < 12) {
         printf("%s %04X pc %04X wp %04X st %04X  %s cycles %d/%d\n ref pc %04X wp %04X st %04X:", nm.c_str(), op, r.pc, r.wp, r.st, why.c_str(), cyc, dcyc, a.pc, a.wp, a.st);
         for (auto &q : L) printf(" %c%04X=%04X", q.k, q.a, q.v); printf("\n dut pc %04X wp %04X st %04X:", b.pc, b.wp, b.st);
         for (auto &q : M) printf(" %c%04X=%04X", q.k, q.a, q.v); printf("\n"); }
      if (!why.empty() || acc) for (auto *l : {&L, &M}) for (auto &q : *l) if (q.k == 'w') mem[1][q.a >> 1] = mem[0][q.a >> 1];
   }
   printf("%ld instructions, %.1f clocks each, %.1f cycles each\n", n, (double)tclk / n, (double)tcyc / n);
   long nb = 0;
   for (auto &p : bad) { printf("%-12s of %6ld:", p.first.c_str(), cnt[p.first]); for (auto &q : p.second) { printf("  %s %ld", q.first.c_str(), q.second); nb += q.second; } printf("\n"); }
   if (n < 100000) { printf("too few instructions compared\nDIFFERENCES\n"); return 1; }
   printf(nb ? "DIFFERENCES\n" : "ALL OK\n"); return nb != 0;
}
