// ti_keys.v against the keyboard adapter's own C code: random typing, with
// repeats, chords and lock keys, and the matrix compared after every code.
#include "shim.h"
#include "ref_kb.inc"
#include <cstdlib>
#include <vector>
#include "Vti_keys.h"
#include "verilated.h"

static Vti_keys *t;
static int hot11, hot12;
static void clk() {
    t->clk = 0; t->eval(); t->clk = 1; t->eval();
    hot11 += t->altf11; hot12 += t->altf12;
}
static const int tc[6] = {7, 3, 5, 1, 6, 2};     // the console's columns

int main(int argc, char **argv) {
    long n = argc > 1 ? atol(argv[1]) : 3000000, codes = 0;
    int bad = 0, known = 0;
    srand(argc > 2 ? atoi(argv[2]) : 1);
    t = new Vti_keys;
    t->reset = 1; t->alpha_n = 1; clk(); clk(); t->reset = 0;
    std::vector<int> down;                       // keys held: code | ext << 8
    std::vector<uint8_t> hist;
    auto send = [&](uint8_t c) {
        ++codes;
        hist.push_back(c);
        if (hist.size() > 24) hist.erase(hist.begin());
        // toggling a lock with a shift key held leaves the adapter's bit
        // low (it writes &= where the comment says it lets go); ours goes up
        unsigned char before = ticols[7];
        int cnt = fctnrefcount + shiftrefcount + ctrlrefcount;
        // after a blocked Alt-= its "key up" stays set, and the next key is
        // lost; ours forgets it
        bool blocked = c == 0x55 && !ctrlrefcount && fctnrefcount;
        decode(c);
        if (blocked) is_up = isextended = 0;
        if (cnt && !(fctnrefcount + shiftrefcount + ctrlrefcount) && (ticols[7] & 0x70) != 0x70 && ticols[7] == before) {
            ticols[7] |= 0x70;
            ++known;
        }
        t->code = c; t->stb = 1; clk(); t->stb = 0;
        for (int i = 0; i < 12; ++i) clk();
        for (int k = 0; k < 6; ++k) {
            t->col = k; t->alpha_n = 1; t->eval();
            if (t->rows != ticols[tc[k]] && bad++ < 5) {
                printf("code %ld: column %d is %02X, should be %02X; codes:", codes, k, t->rows, ticols[tc[k]]);
                for (int h : hist) printf(" %02X", h);
                printf("\n");
            }
        }
        t->alpha_n = 0; t->eval();
        if (t->rows != (capslock ? 0xEF : 0xFF) && bad++ < 5) printf("caps lock differs\n");
        t->alpha_n = 1;
    };
    auto key = [&](int k, bool up) {
        if (k >> 8) send(0xE0);
        if (up) send(0xF0);
        send(k & 0xFF);
    };
    static const int mods[] = {0x12, 0x59, 0x14, 0x11, 0x114, 0x111, 0x11F, 0x127};
    static const int locks[] = {0x58, 0x77, 0x7E};
    static const int arrows[] = {0x175, 0x16B, 0x172, 0x174, 0x75, 0x6B, 0x72, 0x74, 0x71, 0x55};
    while (codes < n && bad < 5) {
        int r = rand() % 100;
        if (r < 35 && down.size() < 5) {
            int k, q = rand() % 20;
            if (q < 5) k = mods[rand() % 8];
            else if (q == 5) k = locks[rand() % 3];
            else if (q < 9) k = arrows[rand() % 10];
            else if (q < 11) k = 0x100 | rand() % 0x80;
            else { k = rand() % 0x84; if (k > 0x7F) k = 0x83; }
            if ((k & 0xFF) == 0 || k == 0x158 || k == 0x177) continue;    // no such keys
            bool have = false;
            for (int d : down) have |= d == k;
            if (have) continue;
            down.push_back(k);
            key(k, false);
        } else if (r < 45 && !down.empty())
            key(down.back(), false);             // it repeats
        else if (r == 45) { send(0xE1); send(0x14); send(0x77); send(0xE1); send(0xF0); send(0x14); send(0xF0); send(0x77); }
        else if (r == 46 && rand() % 20 == 0) { decode(0xAA); ticols[7] |= 0x70; t->code = 0xAA; t->stb = 1; clk(); t->stb = 0; clk(); clk(); clk(); }
        else if (!down.empty() && (r > 55 || down.size() == 5)) {
            int i = rand() % down.size();
            int k = down[i];
            down.erase(down.begin() + i);
            key(k, true);
        }
    }
    printf("%ld codes, %d differences (%d lock toggles with a shift held); Alt-F11 %d, Alt-F12 %d: %s\n",
           codes, bad, known, hot11, hot12, bad || codes < n || !hot11 || !hot12 ? "FAILED" : "OK");
    return bad != 0;
}
