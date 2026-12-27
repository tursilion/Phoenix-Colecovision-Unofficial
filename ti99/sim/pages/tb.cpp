// ti_pages.v alone: random pages of a 4M or 512M ROM and a 120K GROM, compared byte
// for byte, from a card with random delays, bad CRCs and refused commands.
//   Vti_pages seed steps
#include "Vti_pages.h"
#include "verilated.h"
#include <cstdint>
#include <cstdio>
#include <cstdlib>
#include <deque>
#include <vector>

static int ROMP = 512;
static const int GROMP = 15;
static std::vector<uint8_t> sram(512 * 1024, 0x55);
static const uint32_t ROM_SEC = 100;
static uint32_t GROM_SEC;
static struct {                 // the card: a hash of the address
    uint8_t operator[](size_t a) const {
        uint64_t h = (a >> 3) * 0x9E3779B97F4A7C15ull;
        h ^= h >> 29; h *= 0xBF58476D1CE4E5B9ull; h ^= h >> 32;
        return h >> (a & 7) * 8;
    }
} card;

struct Card {
    std::deque<uint8_t> out;
    std::vector<uint8_t> cmd;
    bool stream = false, bytes = false, faults = false;
    uint32_t blk = 0;
    long bad_crc = 0, refused = 0, cmds = 0, blocks = 0;
    void block() {
        for (int n = rand() % 8 ? rand() % 4 : rand() % 300; n; --n) out.push_back(0xFF);
        out.push_back(0xFE);
        uint16_t crc = 0;
        int flip = faults && rand() % 400 == 0 ? rand() % 512 : -1;
        if (flip >= 0) ++bad_crc;
        for (int i = 0; i < 512; ++i) {
            size_t a = (size_t)blk * 512 + i;
            uint8_t d = card[a];
            crc ^= d << 8;
            for (int k = 0; k < 8; ++k) crc = crc & 0x8000 ? crc << 1 ^ 0x1021 : crc << 1;
            out.push_back(i == flip ? d ^ 0x10 : d);
        }
        out.push_back(crc >> 8);
        out.push_back(crc);
        ++blk;
        ++blocks;
    }
    uint8_t xfer(bool sel, uint8_t t) {
        if (!sel) {
            cmd.clear();
            out.clear();
            if (stream) { printf("deselected while sending\n"); exit(1); }
            return 0xFF;
        }
        uint8_t r = 0xFF;
        if (out.empty() && stream) block();
        if (!out.empty()) { r = out.front(); out.pop_front(); }
        if (!cmd.empty() || (t & 0xC0) == 0x40) cmd.push_back(t);
        if (cmd.size() == 6) {
            uint32_t arg = cmd[1] << 24 | cmd[2] << 16 | cmd[3] << 8 | cmd[4];
            int c = cmd[0] & 63;
            cmd.clear();
            ++cmds;
            out.clear();
            if (c == 18) {
                if (stream) { printf("CMD18 while sending\n"); exit(1); }
                for (int n = rand() % 4; n; --n) out.push_back(0xFF);
                if (faults && rand() % 60 == 0) {
                    ++refused;
                    out.push_back(0x04);
                } else {
                    out.push_back(0);
                    if (bytes) {
                        if (arg & 511) { printf("bad address\n"); exit(1); }
                        arg >>= 9;
                    }
                    stream = true;
                    blk = arg;
                }
            } else if (c == 12) {
                bool was = stream;
                stream = false;
                out.push_back(rand());              // the stuff byte
                for (int n = rand() % 4; n; --n) out.push_back(0xFF);
                out.push_back(was ? 0 : 4);
                for (int n = rand() % 20; n; --n) out.push_back(0);
            } else { printf("command %d\n", c); exit(1); }
        }
        return r;
    }
};

int main(int argc, char **argv) {
    int seed = atoi(argv[1]), steps = atoi(argv[2]);
    srand(seed);
    if ((seed + 1) / 2 % 2 == 0) ROMP = 65536;
    GROM_SEC = ROM_SEC + ROMP * 16 + 7;
    Card sd;
    sd.faults = seed % 2 == 0;
    sd.bytes = seed % 3 == 0;
    auto *t = new Vti_pages;
    int from30 = seed % 4 == 1, to29 = seed % 4 == 3;
    int to59 = !to29 && seed % 5 == 0;
    int lo = from30 ? 30 : 25, hi = to29 ? 29 : to59 ? 59 : 61;
    t->to59 = to59;
    bool rom_on = !to29;
    t->from30 = from30;
    t->to29 = to29;
    t->bytes = sd.bytes;
    t->rom_on = rom_on;
    t->rom_at = ROM_SEC * (sd.bytes ? 512 : 1);
    t->grom_at = GROM_SEC * (sd.bytes ? 512 : 1);
    t->rom_mask = ROMP - 1;
    t->on = 0;
    t->stop = 0;
    t->card_out = 0;
    long clk = 0, busy = 0, misses = 0, worst = 0;
    int ack_in = 0;
    uint8_t pend = 0xFF;
    auto tick = [&] {
        // the glue: a byte takes 16 clocks, an SRAM write 1-10
        t->clk = 0;
        t->eval();
        bool go = t->go, wr = t->wr, sel = t->sel;
        uint8_t tx = t->txd;
        t->wr_ack = 0;
        if (wr && ack_in == 0) ack_in = 1 + rand() % 10;
        else if (wr && --ack_in == 0) {
            t->wr_ack = 1;
            int p = t->wr_a >> 13;
            if (p < lo || p > hi) { printf("seed %d: write to page %d\n", seed, p); exit(1); }
            sram[t->wr_a] = t->wr_d;
        }
        t->eval();
        t->clk = 1;
        t->eval();
        if (busy && --busy == 0) { t->rxd = pend; t->spi_busy = 0; }
        if (go) {
            if (busy) { printf("go while busy\n"); exit(1); }
            busy = 16;
            t->spi_busy = 1;
            pend = sd.xfer(sel, tx);
        }
        ++clk;
    };
    for (int i = 0; i < 80; ++i) tick();
    t->on = 1;
    int page = 0;
    auto check = [&](int slot, uint32_t sec, int pg, const char *w) {
        for (int i = 0; i < 8192; ++i)
            if (sram[slot * 8192 + i] != card[(size_t)(sec + pg * 16) * 512 + i]) {
                printf("seed %d: %s page %d in slot %d differs at %04X\n", seed, w, pg, slot, i);
                exit(1);
            }
    };
    for (int s = 0; s < steps; ++s) {
        bool g = !rom_on || rand() % 3 == 0;
        int k = rand() % 10;
        if (rand() % 40 == 0) {              // the menu
            t->stop = 1;
            for (int n = rand() % 40000; n; --n) tick();
            long c0 = clk;
            while (t->busy) {
                tick();
                if (clk - c0 > 5000000) { printf("seed %d: busy for ever\n", seed); exit(1); }
            }
            for (int n = rand() % 1000; n; --n) {
                tick();
                if (t->busy || t->sel) { printf("not stopped\n"); exit(1); }
            }
            t->stop = 0;
        }
        if (g) {
            t->grom_page = rand() % GROMP;
            t->grom_need = 1;
        } else {
            page = k < 4 ? page + 1 : k < 6 ? rand() % 40 : k < 9 ? rand() % ROMP : page;
            page &= ROMP - 1;
            t->rom_page = page;
            if (rand() % 6 == 0) {           // switched, not read
                for (int n = rand() % 30000; n; --n) tick();
                continue;
            }
        }
        t->eval();
        long c0 = clk;
        while (g ? !t->grom_ok : !t->rom_ok) {
            tick();
            if (clk - c0 > 30000000) { printf("seed %d: waits for ever\n", seed); exit(1); }
        }
        if (clk - c0 > 200) ++misses;
        if (clk - c0 > worst) worst = clk - c0;
        if (t->err) { printf("seed %d: err\n", seed); exit(1); }
        int n = rand() % 4 ? rand() % 2000 : rand() % 250000;   // the page stays while it is used
        if (g) check(t->grom_slot, GROM_SEC, t->grom_page, "GROM");
        else check(t->rom_slot, ROM_SEC, page, "ROM");
        t->grom_need = 0;
        while (n--) tick();
        if (g) {
            t->grom_need = 1;
            t->eval();
            if (!t->grom_ok) { printf("seed %d: GROM page lost\n", seed); exit(1); }
            check(t->grom_slot, GROM_SEC, t->grom_page, "GROM later");
            t->grom_need = 0;
        } else {
            if (!t->rom_ok) { printf("seed %d: ROM page lost\n", seed); exit(1); }
            check(t->rom_slot, ROM_SEC, page, "ROM later");
        }
    }
    printf("seed %d: OK, %d pages, %d steps, %ld misses, %ld commands, %ld blocks, %ld bad CRCs, %ld refused, worst wait %.1f ms\n",
           seed, ROMP, steps, misses, sd.cmds, sd.blocks, sd.bad_crc, sd.refused, worst / 25000.0);
}
