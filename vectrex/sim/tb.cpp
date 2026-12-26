// Vectrex beam model: the digital side is Verilog (vectrex_dig.v), this file
// is the analog side, the beam, the phosphor and the frame buffer, in the
// integer arithmetic planned for the FPGA (54 MHz, 36 clocks per 1.5 MHz CPU
// cycle, 720x576 at 50 Hz with a 432x576 picture in an 8-bit frame buffer).
//
// Component values are from the service manual's logic board schematic:
//   DAC   1.85 mA x 3.6K (R303)  = 26 mV per step, +-3.3 V; C315 47 pF
//   mux   4052 into 0.01 uF hold capacitors (Y, zero reference, Z)
//   ramp  4066 + 10K (R316/R319) into 0.01 uF (C312/C313): 100 us
//   zero  4066 + 220R (R317/R320) across the 0.01 uF
//   /RAMP and /ZERO reach the 4066s through saturated PNPs with 15K to -5 V:
//   quick to close, slow to open
// The deflection amplifiers and the yoke aren't documented well enough:
// "lag" is their total delay, a calibration value.
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <cstdint>
#include <cmath>
#include <string>
#include <vector>
#include <map>
#include <algorithm>
#include "Vvectrex_dig.h"
#include "Vvectrex_dig___024root.h"
#include "verilated.h"

static const int W = 432, H = 576, SUB = 36, FRAME_CYC = 30000, LINE_CYC = 48;

static std::map<std::string, double> P = {
  {"dac",   8},     // DAC settling time constant, clocks (3.6K x 47 pF)
  {"sh",    65},    // sample/hold time constant, clocks (120R x 0.01 uF)
  {"zero",  173},   // zeroing time constant, clocks (320R x 0.01 uF)
  {"ron",   5}, {"roff", 70},   // /RAMP to switch closed / open, clocks (roff sets the height of text)
  {"zon",   5}, {"zoff", 27},   // same for /ZERO
  {"lagx",  7.25}, {"lagy", 6.5}, // delay of the deflection amplifiers and yoke, us
  {"zeta",  0},     // 0 = a pure delay; else second order with this damping
  {"upx",   71.2},  // DAC units x cycles per pixel, vertical
  {"upx_x", 79.0},  // same, horizontal (pixels are 16:15); from the photos
  {"clamp", 23000}, // op-amp saturation (4 V), units x cycles
  {"driftx", 0}, {"drifty", 0},  // offset pots off null, units
  {"gain",  1100},   // energy per clock at Z = 5F
  {"zcut",  8}, {"zgam", 1.5},   // tube cut-off (DAC units) and exponent
  {"fade0", 1}, {"fade1", 1}, {"fade2", 0.5}, {"fade3", 0.1},  // light by display frames since drawn
  {"over",  0.5},   // share of the weaker light added where strokes meet
  {"spot",  0.9},   // beam spot, sigma in pixels (beside the frame buffer's own)
  {"glow",  0.10}, {"glowr", 2.2},
};

struct Shot { double t; std::string name; };
static std::vector<uint8_t> load(const char* f) {
  FILE* h = fopen(f, "rb"); if (!h) { perror(f); exit(1); }
  std::vector<uint8_t> d(65536); d.resize(fread(d.data(), 1, d.size(), h)); fclose(h); return d;
}

// ---- frame buffer: 6 bits of light, 2 bits of age (display frames since it
// was drawn).  Light: square root below the knee, logarithmic above. ----
static const int KNEE = 224;
static uint32_t dec[64];
static double lin8(double c) { return c <= KNEE ? c * c : KNEE * KNEE * pow(2, (c - KNEE) / 10.0); }
static int enc(uint32_t L) {
  int c = int(std::upper_bound(dec, dec + 64, L) - dec) - 1;
  if (c < 63 && L - dec[c] > dec[c + 1] - L) c++;
  return c;
}
static double encf(double L) {
  if (L <= KNEE * KNEE) return sqrt(L);
  return std::min(255.0, KNEE + 10 * log2(L / (KNEE * KNEE)));
}
static uint8_t fb[H][W];
static float shown[H][W];

// ---- the 2x2 write-combining window in front of the frame buffer ----
struct Cell { int x, y; uint64_t e; bool used; };
static Cell win[4];
static long evicts = 0; static int evict_now = 0;
static void evict(Cell& c) {
  if (c.used && (c.e >> 8) && c.x >= 0 && c.x < W && c.y >= 0 && c.y < H) {
    // light from an earlier pass is replaced, so a game's own frame rate
    // doesn't change the brightness; strokes of the same pass add up
    uint8_t& f = fb[c.y][c.x];
    uint64_t L = std::min<uint64_t>(c.e >> 8, dec[63]);
    if (!(f >> 6)) { uint64_t o = dec[f & 63], lo = std::min(o, L), hi = std::max(o, L); L = std::min<uint64_t>(hi + uint64_t(lo * P["over"]), dec[63]); }
    f = uint8_t(enc(uint32_t(L)));
    evicts++; evict_now++;
  }
  c.used = false; c.e = 0;
}
static int64_t lastx = 0, lasty = 0;
static double maxspeed = 0;
static void deposit(int64_t px16, int64_t py16, uint32_t e) {   // position in 1/16 pixel
  int x = int(px16 >> 4), y = int(py16 >> 4), fx = px16 & 15, fy = py16 & 15;
  for (auto& c : win) if (c.used && (c.x < x || c.x > x + 1 || c.y < y || c.y > y + 1)) evict(c);
  for (int i = 0; i < 4; i++) {
    int cx = x + (i & 1), cy = y + (i >> 1);
    int w = ((i & 1) ? fx : 16 - fx) * ((i >> 1) ? fy : 16 - fy);
    Cell& c = win[(cx & 1) | (cy & 1) << 1];
    if (!c.used) { c.used = true; c.x = cx; c.y = cy; c.e = 0; }
    c.e += uint64_t(e) * w;
  }
}

int main(int argc, char** argv) {
  std::string bios = "../hwtest/exec_rom.bin", cart, out = "out/v";
  std::vector<Shot> shots; double tend = 3; FILE* trace = nullptr; double t0 = 0;
  struct Key { double t, d; int m; }; std::vector<Key> keys;
  std::string opsf; std::map<std::string, long> ops; std::vector<uint8_t> ib; int icyc = 0; bool istart = false; uint16_t ipc = 0;
  FILE *recf = nullptr, *playf = nullptr; FILE* busf = nullptr; double bus0 = 0;
  int jx = 0, jy = 0;
  for (int i = 1; i < argc; i++) {
    std::string a = argv[i]; auto n = [&] { return std::string(argv[++i]); };
    if (a == "-c") cart = n();
    else if (a == "-o") out = n();
    else if (a == "-t") tend = atof(n().c_str());
    else if (a == "-s") shots.push_back({atof(n().c_str()), ""});       // frame ending after this time
    else if (a == "-b") { Key k; sscanf(n().c_str(), "%lf:%lf:%x", &k.t, &k.d, (unsigned*)&k.m); keys.push_back(k); }
    else if (a == "-j") sscanf(n().c_str(), "%d,%d", &jx, &jy);
    else if (a == "-trace") { t0 = atof(n().c_str()); trace = fopen((out + ".trace").c_str(), "w"); }
    else if (a == "-rec") recf = fopen(n().c_str(), "wb");    // the chips' pins, from 0.2 s before the first picture
    else if (a == "-play") playf = fopen(n().c_str(), "rb");  // no CPU: replay such a file
    else if (a == "-ops") opsf = n();                 // instruction lengths, for cycles.py
    else if (a == "-bus") { bus0 = atof(n().c_str()); busf = fopen((out + ".bus").c_str(), "w"); }
    else if (a == "-p") { std::string s = n(); auto q = s.find('='); if (!P.count(s.substr(0, q))) { printf("no parameter %s\n", s.c_str()); return 1; } P[s.substr(0, q)] = atof(s.c_str() + q + 1); }
    else { printf("unknown option %s\n", a.c_str()); return 1; }
  }
  for (int c = 0; c < 64; c++) dec[c] = c ? uint32_t(lin8(c * 4 + 3)) : 0;
  const double fade[4] = {P["fade0"], P["fade1"], P["fade2"], P["fade3"]};

  Verilated::randReset(2); Verilated::randSeed(1);
  auto* top = new Vvectrex_dig; auto* r = top->rootp;
  for (int i = 0; i < 65536; i++) r->vectrex_dig__DOT__cart[i] = 0xFF;
  auto b = load(bios.c_str()); for (size_t i = 0; i < 8192 && i < b.size(); i++) r->vectrex_dig__DOT__bios[i] = b[i];
  if (!cart.empty()) { auto c = load(cart.c_str()); for (size_t i = 0; i < 65536; i++) if (c.size() > 32768 ? i < c.size() : (i & 0x7FFF) < c.size()) r->vectrex_dig__DOT__cart[i] = c[c.size() > 32768 ? i : i & 0x7FFF]; }   // up to 32K: in both banks
  uint32_t rnd = 1; for (int i = 0; i < 1024; i++) { rnd = rnd * 1103515245 + 12345; r->vectrex_dig__DOT__ram[i] = rnd >> 16; }

  // analog state; voltages in 1/65536 DAC step (with only 8 fraction bits the hold
  // capacitors stop a quarter step short and text leans), integrators in
  // 1/256 step x clocks
  const int64_t UC = 256 * SUB;                    // one unit x cycle
  int32_t vdac = 0, shy = 0, shr = 0, shz = 0, pot = 0;
  int64_t xi = 0, yi = 0, x1 = 0, x2 = 0, y1 = 0, y2 = 0;
  int rampcnt = 0, zerocnt = 0; bool rampsw = false, zerosw = false;
  const int kdac = int(65536 / P["dac"]), ksh = int(65536 / P["sh"]), kz = int(65536 / P["zero"]);
  const int ron = int(P["ron"]), roff = int(P["roff"]), zon = int(P["zon"]), zoff = int(P["zoff"]);
  // deflection: second order, delay = 2 zeta / w; or a pure delay
  const double zeta = P["zeta"]; const bool lag2 = zeta > 0;
  const double wx = lag2 ? 2 * zeta / (P["lagx"] * 54) : 0, wy = lag2 ? 2 * zeta / (P["lagy"] * 54) : 0;
  const int64_t k1x = int64_t(65536 * wx), k1y = int64_t(65536 * wy), k2x = int64_t(65536 * 2 * zeta * wx), k2y = int64_t(65536 * 2 * zeta * wy);
  const int dlx = lag2 ? 0 : int(P["lagx"] * 54), dly = lag2 ? 0 : int(P["lagy"] * 54);
  std::vector<int64_t> dx(4096), dy(4096); unsigned di = 0;
  const int64_t clampv = int64_t(P["clamp"] * UC);
  const int32_t dfx = int32_t(P["driftx"] * 256), dfy = int32_t(P["drifty"] * 256);
  const int64_t mulx = int64_t(16.0 * (1LL << 40) / (P["upx_x"] * UC)), muly = int64_t(16.0 * (1LL << 40) / (P["upx"] * UC));
  uint32_t ztab[256];
  for (int z = 0; z < 256; z++) { double v = (int8_t)z, c = P["zcut"]; ztab[z] = v <= c ? 0 : uint32_t(P["gain"] * pow((v - c) / (0x5F - c), P["zgam"]) + 0.5); }

  uint8_t ay[16] = {0}; int aysel = 0;
  bool pblank = false, pramp = false, pzero = false; int lit = 0;
  double fifo = 0, fifomax = 0, busy = 0; long cyc = 0; long evframe = 0, evmax = 0;
  long banks = 0; int lastpb = 0xFF; int lc = 0; std::vector<long> loops; double light = 0; std::vector<double> lights; size_t si = 0;
  long tcyc = long(tend * 1.5e6);
  double first = tend; for (auto& q : shots) first = std::min(first, q.t);
  const long skip = trace ? 0 : std::max(0L, long((first - 0.2) * 1.5e6));

  top->reset = 1; top->clk = 0; top->pa_in = 0xFF; top->pb_in = 0xFF; top->ca1 = 1; top->eval();
  if (playf) { cyc = 0; if (fread(&cyc, 8, 1, playf) != 1) { printf("bad recording\n"); return 1; } }
  const long t00 = playf ? cyc : skip;
  if (recf) { long c0 = skip; fwrite(&c0, 8, 1, recf); }
  const long pstart = playf ? cyc : 0;
  for (cyc = pstart; cyc < tcyc; cyc++) {
    if (cyc == 20) top->reset = 0;
    double t = cyc / 1.5e6;
    int btn = 0xFF; for (auto& k : keys) if (t >= k.t && t < k.t + k.d) btn &= ~k.m;
    evict_now = 0;
    // the CPU's bus during this cycle (its last clock is the next one)
    if (!opsf.empty() || busf) {
      if (busf && t >= bus0 && t < bus0 + 0.02) fprintf(busf, "%ld %04x %c %02x %d\n", cyc, top->addr, top->rnw ? 'r' : 'W', top->data, top->lic);
      if (cyc > 100) {
        if (istart) { if (ib.empty()) ipc = top->addr; if (ib.size() < 5) { ib.push_back(top->data); } icyc++; }
        if (top->lic) {
          if (istart && !opsf.empty()) {
            char k[64]; auto rd = [&](uint16_t a) { return a >= 0xE000 ? r->vectrex_dig__DOT__bios[a & 0x1FFF] : a < 0x8000 ? r->vectrex_dig__DOT__cart[(top->pb_out & 0x40) << 9 | a] : r->vectrex_dig__DOT__ram[a & 0x3FF]; };
            snprintf(k, sizeof k, "%02x %02x %02x %02x %d %d", rd(ipc), rd(ipc + 1), rd(ipc + 2), rd(ipc + 3), 0, icyc); ops[k]++;
          }
          istart = true; ib.clear(); icyc = 0;
        }
      }
    }
    for (int ph = 0; ph < 4; ph++) {
      uint8_t pin[3];
      if (playf) { if (fread(pin, 3, 1, playf) != 1) { tcyc = cyc; break; } }
      else { top->clk = 1; top->eval(); top->clk = 0; top->eval(); pin[0] = top->pb_out; pin[1] = top->pa_out; pin[2] = top->zero_n | top->blank_n << 1; }
      if (recf && cyc >= skip) fwrite(pin, 3, 1, recf);
      const int pb = pin[0], pa = pin[1];
      if ((pb ^ lastpb) & 0x40) banks++;
      lastpb = pb;
      // sound chip: only its registers and the button port
      const int bc = pb >> 3 & 3;
      if (bc == 3) aysel = pa & 15; else if (bc == 2) ay[aysel] = pa;
      top->pa_in = bc == 1 ? (aysel == 14 ? btn : ay[aysel]) : 0xFF;
      // joystick comparator
      const int ptarget = ((pb >> 1 & 3) == 0 ? jx : (pb >> 1 & 3) == 1 ? jy : 0) * 65536;
      top->pb_in = pot > vdac ? 0xFF : 0xDF;
      if (!playf) top->eval();

      const int32_t dactgt = int32_t(int8_t(pa)) * 65536;
      if (cyc < skip) { vdac = dactgt; if (!(pb & 1)) pot = ptarget; continue; }   // nothing to see yet
      const bool ramp = !(pb & 0x80), zero = !(pin[2] & 1), blank = !(pin[2] & 2);
      if (trace && t >= t0 && t < t0 + 0.02 && (ramp != pramp || zero != pzero || blank != pblank))
        fprintf(trace, "%ld.%d ramp %d zero %d beam %d dac %4d y %5.1f z %5.1f ref %5.1f pos %7.1f %7.1f\n", cyc, ph, ramp, zero, !blank, int8_t(pa), shy / 65536.0, shz / 65536.0, shr / 65536.0, double(xi) / UC, double(yi) / UC);
      pramp = ramp; pzero = zero; pblank = blank;

      for (int s = 0; s < SUB / 4; s++) {
        vdac += int32_t((int64_t(dactgt - vdac) * kdac) >> 16);
        if (!(pb & 1)) {
          switch (pb >> 1 & 3) {
            case 0: shy += int32_t((int64_t(vdac - shy) * ksh) >> 16); break;
            case 1: shr += int32_t((int64_t(vdac - shr) * ksh) >> 16); break;
            case 2: shz += int32_t((int64_t(vdac - shz) * ksh) >> 16); break;
          }
          pot += (ptarget - pot) >> 6;
        }
        // the switches follow their control lines late
        if (ramp == rampsw) rampcnt = 0; else if (++rampcnt >= (ramp ? ron : roff)) { rampsw = ramp; rampcnt = 0; }
        if (zero == zerosw) zerocnt = 0; else if (++zerocnt >= (zero ? zon : zoff)) { zerosw = zero; zerocnt = 0; }
        // integrators
        if (rampsw) { xi += (vdac - shr + 128) >> 8; yi += (shy - shr + 128) >> 8; }
        xi += dfx; yi += dfy;
        if (zerosw) { xi -= (xi * kz) >> 16; yi -= (yi * kz) >> 16; }
        xi = std::max(-clampv, std::min(clampv, xi)); yi = std::max(-clampv, std::min(clampv, yi));
        // the integrators' outputs sit on the zero reference (RC = 150 cycles)
        const int64_t xo = xi - ((int64_t(shr) * 150 * SUB) >> 8), yo = yi - ((int64_t(shr) * 150 * SUB) >> 8);
        // deflection
        if (lag2) {      // x1, y1 = speed / w
          x1 += ((xo - x2) * k1x - x1 * k2x) >> 16; x2 += (x1 * k1x) >> 16;
          y1 += ((yo - y2) * k1y - y1 * k2y) >> 16; y2 += (y1 * k1y) >> 16;
        } else { dx[di & 4095] = xo; dy[di & 4095] = yo; x2 = dx[(di - dlx) & 4095]; y2 = dy[(di - dly) & 4095]; di++; }
        // beam
        const uint32_t e = blank ? 0 : ztab[uint8_t(int8_t(std::max(-128, std::min(127, shz >> 16))))];
        if (e) {
          const int64_t px = (W / 2) * 16 + ((x2 * mulx) >> 40), py = (H / 2) * 16 - ((y2 * muly) >> 40);
          deposit(px, py, e);
          lit++;
        } else for (auto& c : win) if (c.used) evict(c);
      }
    }
    // the BIOS counts its frames at C825 (Wait_Recal)
    { int l = r->vectrex_dig__DOT__ram[0x26]; if (l != lc) { lc = l; loops.push_back(cyc); } }
    // ---- scan-out, one line per 48 cycles: show, then let the light decay ----
    if (cyc < skip) continue;
    static double scanclk = 0; static bool capture = false;
    const int fc = int(cyc % FRAME_CYC);
    if (fc % LINE_CYC == 0) {
      const int line = fc / LINE_CYC;
      if (line == 0) capture = si < shots.size() && t >= shots[si].t;
      scanclk = 0;
      if (line < H) {
        int nz = 0;
        for (int x = 0; x < W; x++) {
          uint8_t& f = fb[line][x]; const double L = dec[f & 63] * fade[f >> 6];
          shown[line][x] = float(L); light += L;
          if (f & 63) { nz++; f = f >> 6 == 3 ? 0 : f + 64; }
        }
        scanclk = (W + 2 * nz + 54) / double(LINE_CYC);   // 1 clock a read, 2 a write, 27 turnarounds
      }
      if (line == H) { if (t > first) lights.push_back(light); light = 0; }
      if (line == H && capture) {
        char fn[256]; snprintf(fn, sizeof fn, "%s_%.2f.pgm", out.c_str(), shots[si].t); si++;
        FILE* f = fopen(fn, "wb"); if (!f) { perror(fn); return 1; }
        fprintf(f, "P5 %d %d 255\n", W, H);
        // the spot's width, and a wider, weaker glow added to it
        auto blur = [&](const std::vector<double>& in, double sg) {
          const int R = 7; double k[2 * R + 1], ks = 0; for (int i = -R; i <= R; i++) ks += k[i + R] = exp(-i * i / (2 * sg * sg));
          std::vector<double> A(W * H), B(W * H);
          for (int y = 0; y < H; y++) for (int x = 0; x < W; x++) for (int i = -R; i <= R; i++) if (x + i >= 0 && x + i < W) A[y * W + x] += in[y * W + x + i] * k[i + R] / ks;
          for (int y = 0; y < H; y++) for (int x = 0; x < W; x++) for (int i = -R; i <= R; i++) if (y + i >= 0 && y + i < H) B[y * W + x] += A[(y + i) * W + x] * k[i + R] / ks;
          return B; };
        std::vector<double> in(W * H); for (int i = 0; i < W * H; i++) in[i] = shown[i / W][i % W];
        auto S = blur(in, P["spot"]), G = blur(in, P["glowr"]);
        for (int i = 0; i < W * H; i++) fputc(int(encf(S[i] + P["glow"] * G[i])), f);
        fclose(f);
      }
    }
    if (fc == 0) { evmax = std::max(evmax, evframe); evframe = 0; }
    evframe += evict_now;
    fifo += evict_now; double can = (SUB - 2 - scanclk) / 4.0;   // CPU 2 clocks; read-modify-write 4
    double done = std::min(fifo, can); fifo -= done; busy += done * 4 + 2 + scanclk; fifomax = std::max(fifomax, fifo);
  }
  printf("%s: %.1f s, PC %04x; beam on %.1f%%; pixels to SRAM %.0f/frame (max %ld); SRAM busy %.1f%%, queue max %.0f\n",
    out.c_str(), tend, unsigned(top->regs[3] >> 0 & 0xFFFF), 100.0 * lit / (double(tcyc - t00) * SUB), evicts / ((tcyc - t00) / double(FRAME_CYC)), evmax, 100 * busy / (double(tcyc - t00) * SUB), fifomax);
  if (lights.size() > 3) { lights.erase(lights.begin(), lights.begin() + 2); double lo = 1e30, hi = 0, m = 0; for (double l : lights) lo = std::min(lo, l), hi = std::max(hi, l), m += l / lights.size(); printf("  light per display frame: %.0f%% to %.0f%% of the average\n", 100 * lo / m, 100 * hi / m); }
  if (banks) printf("  bank switches: %ld\n", banks);
  if (loops.size() > 60 && !playf) {
    long lo = 1 << 30, hi = 0, sum = 0; for (size_t i = loops.size() - 50; i < loops.size(); i++) { long d = loops[i] - loops[i - 1]; lo = std::min(lo, d); hi = std::max(hi, d); sum += d; }
    printf("  game frames, last 50: %.1f Hz average, %ld to %ld cycles (30000 = 50 Hz)\n", 1.5e6 * 50 / sum, lo, hi);
  }
  if (recf) fclose(recf);
  if (trace) fclose(trace);
  if (busf) fclose(busf);
  if (!opsf.empty()) { FILE* f = fopen(opsf.c_str(), "w"); for (auto& k : ops) fprintf(f, "%s %ld\n", k.first.c_str(), k.second); fclose(f); }
  return 0;
}
