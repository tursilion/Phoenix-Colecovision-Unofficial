// The core's Verilog against an SRAM model.  BEAM: only the analog side and the
// beam, fed with pins recorded by the model (tb -rec); else the whole core.
//   -cart 0  (BEAM) without the CPU's cartridge reads (default: one a cycle)
//   -look n  (BEAM) the look, 3 = like the model
//   -rot t       turn the picture at t ms (repeatable)
//   -show 1      (BEAM) the beam never quite off   -key t  press Scroll Lock at t ms (whole core)
//   -play f.rec  (BEAM)      -ms n    milliseconds to run
//   -o prefix    pictures    -every n one picture every n display frames
//   -pins f      record the pins like tb -rec (whole core)
//   -b t:len:mask  buttons in ms (repeatable): 1-8 = 1-4, 10 up, 20 down, 40 left, 80 right
//   -sd image    SD card (loader, obj_boot)   -reset t:len  the reset button, ms
//   -snd f       sound, raw signed 16 bits, 48 kHz (whole core)
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <cstdint>
#include <string>
#include <vector>
#include "verilated.h"
#include "sdcard.h"
#ifdef BEAM
#include "Vbeam_test.h"
typedef Vbeam_test Top;
#else
#include "Vvectrex_phoenix.h"
typedef Vvectrex_phoenix Top;
#endif
static uint8_t sram[1 << 19];
int main(int argc, char** argv) {
  std::string out = "out/c"; FILE *play = nullptr, *pins = nullptr, *snd = nullptr; double ms = 100; int every = 1, look = 3, cart = 1;
  std::vector<int> rots, pks; int show = 0; int r0 = 0, rl = 0; struct Key { int t, l; unsigned m; }; std::vector<Key> keys; SdCard sd; std::string dump; (void)r0; (void)rl;
  for (int i = 1; i + 1 < argc; i += 2) {
    std::string a = argv[i]; const char* v = argv[i + 1];
    if (a == "-play") play = fopen(v, "rb"); else if (a == "-ms") ms = atof(v); else if (a == "-o") out = v;
    else if (a == "-snd") snd = fopen(v, "wb");
    else if (a == "-show") show = atoi(v); else if (a == "-key") pks.push_back(atoi(v));
    else if (a == "-rot") rots.push_back(atoi(v));
    else if (a == "-cart") cart = atoi(v);
    else if (a == "-look") look = atoi(v);
    else if (a == "-every") every = atoi(v); else if (a == "-pins") pins = fopen(v, "wb"); else if (a == "-b") { Key k; sscanf(v, "%d:%d:%x", &k.t, &k.l, &k.m); keys.push_back(k); }
    else if (a == "-reset") sscanf(v, "%d:%d", &r0, &rl); else if (a == "-dump") dump = v; else if (a == "-sd") { if (!sd.load(v)) { perror(v); return 1; } }
    else { printf("?%s\n", a.c_str()); return 1; }
  }
  Verilated::randReset(2);
  uint32_t r = 7; for (auto& b : sram) { r = r * 1103515245 + 12345; b = r >> 16; }
#ifdef BEAM
  memset(sram, 0, 0x60000);                        // the core clears it at power-on
#endif
  Top* t = new Top; long n = long(ms * 54000), clash = 0, over = 0, late = 0, writes = 0;
  std::vector<uint8_t> img(720 * 576); int x = 0, y = 0, frame = 0; int side = 0, W = 432, X0 = 144; bool pv = true, ph = true, seen = false; int sub = 0;
#ifdef BEAM
  t->look = look; t->cpu_on = cart; t->show = show;
#else
  (void)look; (void)cart; (void)show;
#endif
  t->reset = 1; long c0; if (play && fread(&c0, 8, 1, play) != 1) return 1;
  if (pins) { long z = 0; fwrite(&z, 8, 1, pins); }
  std::vector<long> wrote(1 << 19); long i_last = 0;
  int since = 9; uint32_t lasta = 1 << 20; bool lwe = true;
  for (long i = 0; i < n; i++) {
    if (i == 200) t->reset = 0;
#ifdef BEAM
    if (play && i % 9 == 0) { uint8_t p[3]; if (fread(p, 3, 1, play) != 1) break; t->pb = p[0]; t->pa = p[1]; t->zero_n = p[2] & 1; t->blank_n = p[2] >> 1 & 1; }
    if (t->overflow) { over++; if (i > 54000 * 100) late++; }
#else
    if (snd && i % 1125 == 0) { int16_t v = t->audio; fwrite(&v, 2, 1, snd); }
    double now = i / 54000.0; t->pad_a = 0; for (auto& k : keys) if (now >= k.t && now < k.t + k.l) t->pad_a |= k.m;
    if (i > 200) t->reset = now >= r0 && now < r0 + rl;
    sd.step(t->sd_cs_n, t->sd_sclk, t->sd_mosi); t->sd_miso = sd.miso; t->sd_cd_n = !sd.present; t->pad_b = 0; t->analog_btn = 0;
    if (pins && t->dbg_ce && i > 200) { uint8_t p[3] = {uint8_t(t->dbg_pins >> 8 & 1 ? 0x80 : 0), uint8_t(t->dbg_pins), uint8_t((t->dbg_pins >> 9 & 1) | (t->dbg_pins >> 10 & 1) << 1)}; fwrite(p, 3, 1, pins); }
#endif
    { int on = 0; for (int z : rots) {
#ifdef BEAM
      if (i / 54000.0 >= z) on ^= 1; }
      t->rot_want = on; }
#else
      if (i / 54000.0 >= z && i / 54000.0 < z + 40) on = 1; }
      t->rot_btn = on; }
    // PS/2: 7E, 7E again 10 ms later (held), E0 (another key's), F0 7E; 80 us a bit
    t->ps2_clk = 1; t->ps2_data = 1;
    for (int z : pks) { const uint8_t b[5] = {0x7E, 0x7E, 0x1C, 0xF0, 0x7E}; const double at[5] = {0, 10, 20, 30, 31.5};
      for (int k = 0; k < 5; k++) { double u = (i / 54000.0 - z - at[k]) / 0.08; if (u < 0 || u >= 11) continue; int j = int(u);
        t->ps2_data = j == 0 ? 0 : j <= 8 ? b[k] >> (j - 1) & 1 : j == 9 ? !__builtin_parity(b[k]) : 1; t->ps2_clk = !(u - j > 0.25 && u - j < 0.75); } }
#endif
#ifdef BEAM
    side = 0;
#else
    side = 1;                                      // the core starts on its side
#endif
    for (int z : rots) if (i / 54000.0 >= z + 25) side ^= 1;
    W = side ? 675 : 432; X0 = side ? 22 : 144;
    i_last = i;
    // SRAM: data only after the address has been up for more than one clock
    if (t->sram_addr != lasta) { since = 0; lasta = t->sram_addr; } else since++;
    if (!t->sram_we_n) { if (i > 400) if (!t->sram_doe || !t->sram_oe_n) clash++; sram[t->sram_addr] = t->sram_dout; wrote[t->sram_addr] = i; writes++; if (since < 1 && i > 400) clash++; }
    if (t->sram_doe && !t->sram_oe_n && i > 400) clash++;
    t->sram_din = (t->sram_oe_n || since < 1) ? 0xAA : sram[t->sram_addr];
    t->clk = 0; t->eval(); t->clk = 1; t->eval();
    // picture: two clocks a pixel, position from the syncs
    if (pv && !t->vid_vsync_n) { if (seen && frame % every == 0) { char fn[200]; snprintf(fn, sizeof fn, "%s_%03d.pgm", out.c_str(), frame); FILE* f = fopen(fn, "wb"); fprintf(f, "P5 %d 576 255\n", W); for (int l = 0; l < 576; l++) fwrite(&img[l * 720 + X0], 1, W, f); fclose(f);
        long edge = 0; for (int l = 0; l < 576; l++) for (int k = 0; k < 720; k++) if (k < X0 || k >= X0 + W) edge += img[l * 720 + k]; if (edge) printf("frame %d: light outside the picture %ld\n", frame, edge); }
      seen = true; frame++; y = -44 - 0; sub = 0; }
    if (ph && !t->vid_hsync_n) { x = -132 * 2; y++; }
    pv = t->vid_vsync_n; ph = t->vid_hsync_n;
    if (!t->vid_blank && x >= 0 && x < 1440 && y >= 0 && y < 576) img[y * 720 + x / 2] = t->vid;
    x++;
  }
  { long old = 0; for (int k = 0; k < W * 576; k++) if (sram[k] & 63 && i_last - wrote[k] > 54000L * 105) old++; printf("  pixels not erased after 105 ms: %ld\n", old); }
  printf("%s: %d frames, %ld SRAM writes/frame, bus clashes %ld, queue overflows %ld (%ld after 100 ms)\n", out.c_str(), frame, writes / (frame ? frame : 1), clash, over, late);
  if (!dump.empty()) { FILE* f = fopen(dump.c_str(), "wb"); fwrite(sram + 0x60000, 1, 65536, f); fclose(f); }   // the cartridge
  if (pins) fclose(pins);
  if (snd) fclose(snd);
}
