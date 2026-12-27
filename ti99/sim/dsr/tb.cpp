// The disk DSR (../../loader/dsk.c, as compiled for the 9900) against TI's
// own: DISK.BIN, run by the same CPU model with its sector routine (>40E8)
// replaced.  Both get the same calls; what they return, the VDP RAM and the
// disks must be the same.
//
//   tb DISK.BIN loader.bin loader.elf's-symbols seed calls [verbose]
//
// The new one runs as in the core: the TI side calls the stub at >4000, the
// overlay is entered through the LOAD vector and left with RTWP.  Only
// sd_init/sd_read/sd_write are replaced, by a small FAT16 card made here,
// with the disk images in pieces.
#include <cstdarg>
#include <cstdio>
#include <cstring>
#include <fstream>
#include <map>
#include <random>
#include <set>
#include <sstream>
#include <string>
#include <vector>
#define private public          // for its BLWP
#include "cpu.h"
#undef private
typedef std::vector<uint8_t> Bytes;
static std::mt19937 rng;
static int rnd(int n) { return rng() % n; }
static int verbose;

struct Vdp {
    uint8_t ram[0x4000];
    uint16_t a = 0; bool second = false; uint8_t lo = 0, ahead = 0;
    void addr(uint8_t d) {
        if (!second) { lo = d; second = true; return; }
        second = false;
        a = (d & 0x3F) << 8 | lo;
        if (!(d & 0xC0)) { ahead = ram[a]; a = (a + 1) & 0x3FFF; }
    }
    void write(uint8_t d) { second = false; ram[a] = d; a = (a + 1) & 0x3FFF; }
    uint8_t read() { second = false; uint8_t d = ahead; ahead = ram[a]; a = (a + 1) & 0x3FFF; return d; }
};

struct Base : TMS9900 {
    Vdp vdp;
    uint8_t pad[256];
    uint8_t *P(uint16_t a) { return &pad[a & 255]; }
    void w16(uint16_t a, uint16_t v) { pad[a & 254] = v >> 8; pad[a | 1 & 255] = v; }
    uint16_t r16(uint16_t a) { return pad[a & 254] << 8 | pad[(a & 254) | 1]; }
    uint16_t tiReadW(uint16_t a) {
        a &= ~1;
        if (a >= 0x8300 && a < 0x8400) return r16(a & 255);
        if (a >= 0x8800 && a < 0x8C00) return (a & 2 ? 0 : vdp.read()) << 8;
        return 0;
    }
    void tiWriteB(uint16_t a, uint8_t d) {
        if (a >= 0x8300 && a < 0x8400) { pad[a & 255] = d; return; }
        if (a >= 0x8C00 && a < 0x9000) { if (a & 1) return; a & 2 ? vdp.addr(d) : vdp.write(d); return; }
        printf("write %04X=%02X at %04X\n", a, d, getPC());
    }
    void _halt(const char *s) override { printf("HALT %s\n", s); exit(1); }
    int _interruptLevel(int) override { return -1; }     // (0 would be a reset)
    // Call the DSR at entry with GPLWS; the return: 0 straight, 1 skipped, -1 lost
    virtual bool special() = 0;
    virtual void enter() {}
    int call(uint16_t entry) {
        w16(0xE0 + 22, 0x2000); w16(0xE0 + 24, 0x1100); w16(0xE0 + 26, 0x9800);
        w16(0xE0 + 28, 0x0100); w16(0xE0 + 30, 0x8C02);
        w16(0xD0, 0x1100);
        setWP();
        branch(entry);
        for (long n = 0; n < 20000000; ++n) {
            uint16_t pc = getPC();
            if (!inOverlay()) {
                if (pc == 0x2000) return 0;
                if (pc == 0x2002) return 1;
            }
            if (special()) continue;
            uint16_t op = fetch();
            execute(op);
            after(op);
        }
        printf("lost at %04X\n", getPC());
        return -1;
    }
    void setWP() {              // (LWPI 83E0)
        static const uint16_t lwpi[] = {0x02E0, 0x83E0};
        inject = lwpi; injn = 2; branch(0x1000); execute(fetch()); inject = nullptr;
    }
    const uint16_t *inject = nullptr; int injn = 0;
    virtual bool inOverlay() { return false; }
    virtual void after(uint16_t) {}
};

// ------------------------------------------------------------------ TI's
struct Ti : Base {
    Bytes rom;
    Bytes *disk[4] = {};
    bool prot[4] = {};
    uint16_t _memReadW(uint16_t a) override {
        if (inject) return inject[(a >> 1) & 1];
        if (a >= 0x4000 && a < 0x6000) return rom[a - 0x4000 & ~1] << 8 | rom[(a - 0x4000) | 1];
        return tiReadW(a);
    }
    uint8_t _memReadB(uint16_t a) override {
        if (a >= 0x4000 && a < 0x6000) return rom[a - 0x4000];
        uint16_t w = tiReadW(a);
        return a & 1 ? w : w >> 8;
    }
    void _memWriteB(uint16_t a, uint8_t d) override { tiWriteB(a, d); }
    void _memWriteW(uint16_t a, uint16_t d) override {
        a &= ~1; tiWriteB(a, d >> 8); if (a >= 0x8300 && a < 0x8400) tiWriteB(a | 1, d);
    }
    bool special() override {
        if (getPC() != 0x40E8) return false;
        uint8_t d = *P(0x4C); uint16_t s = r16(0x4A), buf = r16(0x4E);
        *P(0x50) = 0;
        if (d < 1 || d > 3 || !disk[d]) { *P(0x50) = 6; branch(0x4676); return true; }
        if (s * 256u + 256 > disk[d]->size()) { *P(0x50) = 0x23; branch(0x4676); return true; }
        for (int i = 0; i < 256; ++i)
            if (*P(0x4D)) vdp.ram[(buf + i) & 0x3FFF] = (*disk[d])[s * 256 + i];
            else if (prot[d]) { *P(0x50) = 0x34; break; }
            else (*disk[d])[s * 256 + i] = vdp.ram[(buf + i) & 0x3FFF];
        branch(0x4676);
        return true;
    }
    bool dsr() { return false; }
};

// ------------------------------------------------------------------ ours
struct New : Base {
    Bytes rom, card;
    uint8_t ram[0x4000], win[64][0x2000], osd[0x800];
    int w0 = 0, w1 = 0;
    bool out = true, ov = true, leave = false, romon = false, reset = false, enterNow = false;
    uint16_t why = 4, frames = 0;
    std::vector<uint16_t> keys;
    std::map<std::string, uint16_t> sym;
    long reads = 0, writes = 0;
    int lowsp = 0xFFFF, polls = 0;
    bool inOverlay() override { return ov; }
    uint8_t &at(uint16_t a) {
        if (a >= 0xC000) return ram[a - 0xC000];
        if (a >= 0xA000) return win[w1][a - 0xA000];
        return win[w0][a - 0x8000];
    }
    uint16_t port(int n) {
        switch (n) {
        case 0x04: return out ? 0x60 : 0x40;
        case 0x0E: return frames++ >> 6 & 255;
        case 0x10: { if (keys.empty() || ++polls < 200) return 0; uint16_t k = keys[0]; keys.erase(keys.begin()); return k | 0x100; }
        case 0x14: return why;
        case 0x80: return vdp.read() << 8;
        }
        return 0;
    }
    void portw(int n, uint16_t d) {
        switch (n) {
        case 0x08: w0 = d & 63; break;
        case 0x0A: w1 = d & 63; break;
        case 0x14: why = 0; break;
        case 0x16: leave = true; break;
        case 0x18: reset = true; break;
        case 0x84: vdp.write(d >> 8); break;
        case 0x86: vdp.addr(d >> 8); break;
        }
    }
    uint16_t _memReadW(uint16_t a) override {
        if (inject) return inject[(a >> 1) & 1];
        a &= ~1;
        if (!ov) {
            if (a >= 0x4000 && a < 0x5000 && romon) return win[24][a - 0x3000] << 8 | win[24][(a - 0x3000) | 1];
            return tiReadW(a);
        }
        if (a < 0x7000) return a + 1u < rom.size() ? rom[a] << 8 | rom[a + 1] : 0;
        if (a < 0x7800) return osd[a - 0x7000] << 8 | osd[a - 0x6FFF];
        if (a < 0x8000) return port(a - 0x7800);
        if (a >= 0xC000 && a < 0xC100) return r16(a);
        return at(a) << 8 | at(a + 1);
    }
    uint8_t _memReadB(uint16_t a) override { uint16_t w = _memReadW(a); return a & 1 ? w : w >> 8; }
    void _memWriteB(uint16_t a, uint8_t d) override {
        if (!ov) { tiWriteB(a, d); return; }
        if (a >= 0xC000 && a < 0xC100) { pad[a & 255] = d; return; }
        if (a >= 0x8000) { at(a) = d; return; }
        if (a >= 0x7000 && a < 0x7800) { osd[a - 0x7000] = d; return; }
        printf("overlay byte write %04X at %04X\n", a, getPC()); exit(1);
    }
    void _memWriteW(uint16_t a, uint16_t d) override {
        a &= ~1;
        if (!ov) { tiWriteB(a, d >> 8); if (a >= 0x8300 && a < 0x8400) tiWriteB(a | 1, d); return; }
        if (a >= 0x7800 && a < 0x8000) { portw(a - 0x7800, d); return; }
        if (a < 0x7000) { printf("write to ROM %04X at %04X\n", a, getPC()); exit(1); }
        _memWriteB(a, d >> 8); _memWriteB(a | 1, d);
    }
    void _cruBitOutput(uint16_t base, uint16_t off, uint8_t st) override {
        uint16_t a = base + off * 2;
        if (a == 0x1100) romon = st;
        else if (a == 0x1102 && st) enterNow = true;
        else printf("CRU %04X %d\n", a, st);
    }
    uint16_t reg(int n) { return _memReadW(getWP() + n * 2); }
    bool special() override {
        if (!ov) return false;
        int sp = reg(10);
        if (sp >= 0xF000 && getWP() == 0xC100 && sp < lowsp) lowsp = sp;
        uint16_t pc = getPC();
        bool rd = pc == sym["sd_read"], wr = pc == sym["sd_write"];
        if (pc != sym["sd_init"] && !rd && !wr) return false;
        out = false;                            // (sd_init)
        if (rd || wr) {
            size_t s = ((size_t)reg(1) << 16 | reg(2)) * 512;
            uint16_t p = reg(3);
            if (s + 512 > card.size()) { printf("SD sector %zu\n", s / 512); exit(1); }
            for (int i = 0; i < 512; ++i)
                if (rd) _memWriteB(p + i, card[s + i]); else card[s + i] = _memReadB(p + i);
            rd ? ++reads : ++writes;
        }
        // (from its own generator: the calls don't depend on how often the loader reads)
        static std::mt19937 junk(1);
        _memWriteW(getWP() + 2, junk() & 255);  // R1: 0 as a byte, anything below
        for (int r : {0, 2, 3, 4, 5, 6, 7, 8}) _memWriteW(getWP() + r * 2, junk());
        branch(reg(11));
        return true;
    }
    void after(uint16_t op) override {
        if (enterNow) { enterNow = false; if (rnd(2)) execute(fetch()); ov = true; why |= 1; _blwp(4); }
        else if (ov && op == 0x0380 && leave) { ov = leave = false; }
    }
    void power() {              // start the overlay, ESC in the menu, until it resets the TI
        _blwp(0);
        for (long n = 0; !reset; ++n) {
            if (n > 20000000) { printf("the menu doesn't end: at %04X WP %04X R10 %04X R11 %04X\n", getPC(), getWP(), reg(10), reg(11)); screen(); exit(1); }
            if (special()) continue;
            uint16_t op = fetch(); execute(op); after(op);
        }
        if (verbose) screen();
        ov = false; reset = false;
    }
    void screen() { for (int y = 0; y < 30; ++y) { for (int x = 0; x < 40; ++x) putchar(osd[y * 40 + x] & 127); puts(""); } }
};

// ------------------------------------------------------------------
static Bytes file(const char *p) {
    std::ifstream f(p, std::ios::binary); std::stringstream s; s << f.rdbuf(); std::string t = s.str();
    if (t.empty()) { printf("can't read %s\n", p); exit(1); }
    return Bytes(t.begin(), t.end());
}
static Bytes blank(const char *name, int sectors) {     // as Disk Manager makes it
    Bytes d(sectors * 256, 0xE5);
    std::fill(d.begin(), d.begin() + 512, 0);
    memset(&d[0], ' ', 10); memcpy(&d[0], name, strlen(name));
    d[10] = sectors >> 8; d[11] = sectors; d[12] = 9; memcpy(&d[13], "DSK ", 4); d[17] = 40; d[18] = 1; d[19] = 1;
    for (int i = 0; i < 1600; ++i) if (i < 2 || i >= sectors) d[56 + i / 8] |= 1 << (i & 7);
    return d;
}
// A FAT16 card of 32M, 2K clusters; the files' clusters go to and fro
struct Card {
    static const int CL = 4, FATS = 64, ROOT = 1 + 2 * FATS, DATA = ROOT + 32;
    Bytes b = Bytes(65536 * 512);
    int next = 2, dirs = 0, sub;
    std::map<std::string, std::vector<int>> where;
    void w2(size_t a, int v) { b[a] = v; b[a + 1] = v >> 8; }
    void entry(size_t a, std::string n, int attr, int cl, size_t size) {
        std::string e = "           "; size_t p = n.find('.');
        for (size_t i = 0; i < n.size() && i < p; ++i) e[i] = n[i];
        if (p != std::string::npos) for (size_t i = 0; i < 3; ++i) e[8 + i] = n[p + 1 + i];
        memcpy(&b[a], e.data(), 11); b[a + 11] = attr; w2(a + 26, cl); w2(a + 28, size); w2(a + 30, size >> 16);
    }
    Card() {
        b[0] = 0xEB; w2(11, 512); b[13] = CL; w2(14, 1); b[16] = 2; w2(17, 512); w2(19, 0); b[21] = 0xF8; w2(22, FATS);
        w2(32, 0); w2(34, 1); b[510] = 0x55; b[511] = 0xAA;
        sub = next++; w2(512 + sub * 2, 0xFFFF);
        entry(ROOT * 512, "TI99", 0x10, sub, 0);
    }
    size_t cluster(int c) { return ((size_t)(c - 2) * CL + DATA) * 512; }
    void add(std::string n, const Bytes &d, int attr, int piece) {      // piece: clusters in a row
        std::vector<int> c; int k = (d.size() + CL * 512 - 1) / (CL * 512);
        for (int i = 0; i < k; ++i) { if (piece && i % piece == 0 && i) next += 1 + rnd(5); c.push_back(next++); }
        for (int i = 0; i < k; ++i) {
            w2(512 + c[i] * 2, i + 1 < k ? c[i + 1] : 0xFFFF);
            for (size_t j = 0; j < CL * 512 && i * CL * 512 + j < d.size(); ++j) b[cluster(c[i]) + j] = d[i * CL * 512 + j];
        }
        entry(cluster(sub) + 32 * dirs++, n, attr, c[0], d.size());
        where[n] = c;
    }
    static Bytes get(Card &k, const Bytes &card, std::string n, size_t size) {
        Bytes d(size);
        for (size_t i = 0; i < size; ++i) d[i] = card[k.cluster(k.where[n][i / (CL * 512)]) + i % (CL * 512)];
        return d;
    }
};

static Ti ti;
static New nw;
static Bytes dA, dB;

static uint16_t find(Base &m, int list, const std::string &name, bool isTi) {
    auto rb = [&](uint16_t a) { return isTi ? ti._memReadB(a) : (nw.romon = true, nw._memReadB(a)); };
    auto rw = [&](uint16_t a) { return (uint16_t)(rb(a) << 8 | rb(a + 1)); };
    uint16_t p = rw(0x4000 + list);
    for (; p; p = rw(p)) {
        bool eq = rb(p + 4) == name.size();
        for (size_t i = 0; eq && i < name.size(); ++i) eq = rb(p + 5 + i) == (uint8_t)name[i];
        if (eq || list == 4) return rw(p + 2);
    }
    printf("%s has no entry\n", name.c_str()); exit(1);
}

// One call to both.  0 = the same
static std::string what;
static int both(int list, std::string name) {
    uint16_t ea = find(ti, list, name, true), eb = find(nw, list, name, false);
    int a = ti.call(ea), b = nw.call(eb);
    if (a != b) { printf("%s: returns %d, ours %d\n", what.c_str(), a, b); return 1; }
    return 0;
}

// What of a disk counts: as TI's DSR sees it
static int freeSpots(const Bytes &d) { int n = 0; for (int i = 0; i < 1600; ++i) n += !(d[56 + i / 8] >> (i & 7) & 1); return n; }
static bool sameDisk(const Bytes &x, const Bytes &y) {
    bool ok = true;
    auto diff = [&](const char *t, int s, int i) {
        if (ok) printf("  disks differ: %s, sector %d byte %d: %02X, ours %02X\n", t, s, i, x[s * 256 + i], y[s * 256 + i]);
        ok = false;
    };
    for (int i = 0; i < 256; ++i) if (x[i] != y[i]) diff("sector 0", 0, i);
    for (int i = 0; i < 256; ++i) if (x[256 + i] != y[256 + i]) diff("directory", 1, i);
    if (!ok && verbose) for (int f = 0; f < 127; ++f) {
        int s = x[256 + f * 2] << 8 | x[257 + f * 2]; if (!s) break;
        for (const Bytes *z : {&x, &y}) { printf("  %.10s", &(*z)[s * 256]); for (int i = 12; i < 40; ++i) printf(" %02X", (*z)[s * 256 + i]); puts("");
            if ((*z)[s * 256 + 12] & 0x80) { int a = (*z)[s * 256 + 28] | ((*z)[s * 256 + 29] & 15) << 8, n = (*z)[s * 256 + 18];
                for (int k = 0; k < n && k < 40; ++k) { const uint8_t *q = &(*z)[(a + k) * 256]; printf("    "); int m = 0; while (m < 256 && q[m] != 0xFF) { printf(" %d", q[m]); m += q[m] + 1; } printf("%s", m < 256 ? ";" : "!"); } puts(""); } }
    }
    for (int f = 0; f < 127 && ok; ++f) {
        int s = x[256 + f * 2] << 8 | x[257 + f * 2];
        if (!s) break;
        const uint8_t *p = &x[s * 256];
        bool prog = p[12] & 1, var = p[12] & 0x80;
        int n = p[14] << 8 | p[15], used = p[18] | p[19] << 8;
        for (int i = 0; i < 20; ++i) {
            if (i >= 10 && i < 12) continue;
            if (p[i] != y[s * 256 + i]) diff("FDR", s, i);
        }
        bool end = false;
        int k = 0;
        for (int c = 28; c < 256; c += 3) {
            int a = p[c] | (p[c + 1] & 15) << 8, l = p[c + 1] >> 4 | p[c + 2] << 4;
            if (!a) end = true;
            for (int i = 0; i < 3; ++i) if ((!end || i == 0) && p[c + i] != y[s * 256 + c + i]) diff("FDR's runs", s, c + i);
            if (end) break;
            for (; k <= l; ++k, ++a) {
                const uint8_t *q = &x[a * 256]; int m = 256;
                if (prog) m = k == n - 1 && p[16] ? p[16] : 256;
                else if (var) { if (k >= used) m = 0; else { m = 0; while (m < 256 && q[m] != 0xFF) m += q[m] + 1; ++m; if (m > 256) m = 256; } }
                else m = 0;             // (records not written: see the reads)
                for (int i = 0; i < m; ++i) if (q[i] != y[a * 256 + i]) diff(prog ? "program" : "records", a, i);
            }
        }
    }
    return ok;
}

struct Pab { std::string dev, rest; uint8_t op, fl, len, count; uint16_t buf, rec; };
static const uint16_t PAB = 0x1000;
static int pabCall(const Pab &q, const Bytes &data, uint8_t *out = nullptr) {
    std::string n = q.dev + q.rest;
    uint8_t h[10] = {q.op, q.fl, (uint8_t)(q.buf >> 8), (uint8_t)q.buf, q.len, q.count, (uint8_t)(q.rec >> 8), (uint8_t)q.rec, 0, (uint8_t)n.size()};
    int bad = 0;
    for (Base *m : {(Base *)&ti, (Base *)&nw}) {
        memcpy(m->vdp.ram + PAB, h, 10); memcpy(m->vdp.ram + PAB + 10, n.data(), n.size());
        if (data.size()) memcpy(m->vdp.ram + q.buf, data.data(), data.size());
        m->w16(0x54, q.dev.size()); m->w16(0x56, PAB + 10 + q.dev.size());
    }
    char t[200]; snprintf(t, sizeof t, "op %d %s fl %02X len %d count %d rec %d", q.op, n.c_str(), q.fl, q.len, q.count, q.rec); what = t;
    bad |= both(8, q.dev);
    if (verbose) { printf("%s ->", t); for (int i = 0; i < 9; ++i) printf(" %02X", ti.vdp.ram[PAB + i]); puts(""); }
    int e = ti.vdp.ram[PAB + 1] >> 5;
    for (int i = 0; i < 10; ++i) {
        if (e == 4 && i == 4) continue;                 // (the disk is full: TI's sets it or not)
        if (e && i >= 5 && i <= 7 && ti.vdp.ram[PAB + 1] == nw.vdp.ram[PAB + 1]) continue;
        if (ti.vdp.ram[PAB + i] != nw.vdp.ram[PAB + i]) { printf("%s: PAB+%d %02X, ours %02X\n", t, i, ti.vdp.ram[PAB + i], nw.vdp.ram[PAB + i]); bad = 1; break; }
    }
    if (out) memcpy(out, ti.vdp.ram + PAB, 10);
    return bad;
}
static int sameVdp(int a, int n) {
    for (int i = 0; i < n; ++i)
        if (ti.vdp.ram[a + i] != nw.vdp.ram[a + i]) { printf("%s: VDP %04X %02X, ours %02X\n", what.c_str(), a + i, ti.vdp.ram[a + i], nw.vdp.ram[a + i]); return 1; }
    return 0;
}
static int sub(char op, std::map<int, int> w, const char *t) {
    for (Base *m : {(Base *)&ti, (Base *)&nw}) for (auto &x : w) m->w16(x.first, x.second);
    what = t;
    int bad = both(10, std::string(1, op));
    if (verbose) printf("%s drive %d, %04X \"%.10s\", \"%.10s\" -> 8350 %04X\n", t, w[0x4C] >> 8, w[0x4C] & 255, ti.vdp.ram + 0x1200, ti.vdp.ram + 0x1210, ti.r16(0x50));
    if ((ti.r16(0x50) >> 8 != 0) != (nw.r16(0x50) >> 8 != 0) || (op >= 0x12 && ti.r16(0x50) >> 8 != nw.r16(0x50) >> 8)) { printf("%s: 8350 %04X, ours %04X\n", t, ti.r16(0x50), nw.r16(0x50)); bad = 1; }
    return bad;
}
static void name10(uint16_t a, std::string n) {
    n.resize(10, ' ');
    for (Base *m : {(Base *)&ti, (Base *)&nw}) memcpy(m->vdp.ram + a, n.data(), 10);
}

#include "calls.h"

int main(int argc, char **argv) {
    if (argc < 6) return 1;
    ti.rom = file(argv[1]); nw.rom = file(argv[2]);
    std::ifstream s(argv[3]); std::string l;
    while (std::getline(s, l)) { std::istringstream q(l); std::string a, t, n; q >> a >> t >> n; nw.sym[n] = strtoul(a.c_str(), 0, 16); }
    int seed = atoi(argv[4]); rng.seed(seed); verbose = argc > 6;
    memset(nw.ram, 0xA7, sizeof nw.ram); memset(nw.win, 0x5B, sizeof nw.win);
    return run(atol(argv[5]), seed);
}
