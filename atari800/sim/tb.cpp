// Verilator testbench for atari_phoenix (the Atari 800XL core).
//
//   Vatari_phoenix --sd card.img [--ms n] [--until text [--after ms]] [--text]
//      [--ppm prefix] [--ppm-every frames] [--keys "ms:text;;ms:text"]
//      [--joy "ms:hex;;..."] [--poke "ms:sram address=byte;;..."] [--wav file] [--sd-out file] [--ram-out file]
//
// Models the 512Kx8 SRAM (random power-on contents), an SDHC card in SPI mode
// backed by a disk image, a PS/2 keyboard, and captures the picture (720x480
// or 720x576) and sound.  --save writes the machine's state at the end, --load
// goes on from one (times then count from there).  --until stops when the Atari's or the menu's screen shows the text (or one of a|b|c).
// In --keys, | is Enter and {F12}, {ESC}, {DOWN}, {RESET}, ... are other keys.
// SDSLOW=first,later,late in the environment: a slow card (see below).

#include "Vatari_phoenix.h"
#ifndef NETLIST
#include "Vatari_phoenix___024root.h"
#endif
#include "verilated.h"
#include <map>
#include "verilated_save.h"

#include <algorithm>
#include <cstdint>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <deque>
#include <string>
#include <vector>

// ---------------------------------------------------------------------------
// SD card

static void crc16_add(uint16_t &crc, uint8_t d) {
    crc ^= d << 8;
    for (int k = 0; k < 8; ++k)
        crc = (crc & 0x8000) ? (crc << 1) ^ 0x1021 : crc << 1;
}

struct SdCard {
    std::vector<uint8_t> img;
    bool present = false;

    bool last_sclk = false, last_cs_n = true;
    uint8_t rx = 0, tx = 0xFF;
    int bit = 0;
    std::vector<uint8_t> cmd;
    std::deque<uint8_t> out;
    bool idle = true, app = false;
    int acmd41_count = 0;
    int miso = 1;
    long reads = 0, writes = 0;
    bool streaming = false;
    size_t mblk = 0;
    int wstate = 0;         // 0 none, 1 wait token, 2 data
    bool wmulti = false;
    size_t wblk = 0;
    std::vector<uint8_t> wdata;

    bool load(const char *p) {
        FILE *f = fopen(p, "rb");
        if (!f) return false;
        fseek(f, 0, SEEK_END);
        long n = ftell(f);
        fseek(f, 0, SEEK_SET);
        img.resize(n);
        if (fread(img.data(), 1, n, f) != (size_t)n) { fclose(f); return false; }
        fclose(f);
        present = true;
        return true;
    }

    void push_block(size_t blk) {
        out.push_back(0xFE);
        uint16_t crc = 0;
        for (int i = 0; i < 512; ++i) {
            size_t a = blk * 512 + i;
            uint8_t d = a < img.size() ? img[a] : 0;
            out.push_back(d);
            crc16_add(crc, d);
        }
        out.push_back(crc >> 8);
        out.push_back(crc & 0xFF);
        ++reads;
    }

    void command() {
        uint8_t c = cmd[0] & 0x3F;
        uint32_t arg = (cmd[1] << 24) | (cmd[2] << 16) | (cmd[3] << 8) | cmd[4];
        bool was_app = app;
        app = false;
        out.push_back(0xFF);
        uint8_t r1 = idle ? 0x01 : 0x00;
        if (was_app && c == 41) {
            if (++acmd41_count >= 2) idle = false;
            out.push_back(idle ? 0x01 : 0x00);
            return;
        }
        switch (c) {
        case 0:  idle = true; out.push_back(0x01); break;
        case 8:  out.push_back(r1); out.push_back(0); out.push_back(0);
                 out.push_back(0x01); out.push_back(arg & 0xFF); break;
        case 55: app = true; out.push_back(r1); break;
        case 58: out.push_back(r1); out.push_back(0xC0); out.push_back(0xFF);
                 out.push_back(0x80); out.push_back(0x00); break;
        case 16: out.push_back(r1); break;
        case 17: out.push_back(0x00); out.push_back(0xFF); push_block(arg); break;
        case 18: out.push_back(0x00); streaming = true; mblk = arg; break;
        case 12:
            streaming = false;
            out.clear();
            out.push_back(0xFF);
            out.push_back(0x00);
            out.push_back(0x00);
            break;
        case 24: case 25:
            out.push_back(0x00);
            wstate = 1;
            wmulti = c == 25;
            wblk = arg;
            wdata.clear();
            break;
        default: out.push_back(0x04); break;
        }
    }

    void byte_received(uint8_t b) {
        if (wstate == 1) {
            if (b == 0xFE || b == 0xFC) { wstate = 2; wdata.clear(); }
            else if (b == 0xFD) { wstate = 0; out.clear(); out.push_back(0xFF); out.push_back(0x00); }
            return;
        }
        if (wstate == 2) {
            wdata.push_back(b);
            if (wdata.size() == 514) {
                if ((wblk + 1) * 512 <= img.size())
                    memcpy(&img[wblk * 512], wdata.data(), 512);
                ++writes;
                fprintf(stderr, "SD write block %zu\n", wblk);
                ++wblk;
                wstate = wmulti ? 1 : 0;
                out.clear();
                out.push_back(0x05);
                // SDSLOW=first,later,late: the card is busy this many ms after
                // its first write and the others, from "late" bytes after the
                // response on (as slow real cards are)
                if (slow_first || slow_later) {
                    for (int i = 0; i < slow_late; ++i) out.push_back(0xFF);
                    busy_arm = (writes == 1 ? slow_first : slow_later) * 54000;
                } else
                    for (int i = 0; i < 4; ++i) out.push_back(0x00);
            }
            return;
        }
        if (cmd.empty() && (b & 0xC0) != 0x40)
            return;
        cmd.push_back(b);
        if (cmd.size() == 6) {
            out.clear();
            command();
            cmd.clear();
        }
    }

    void stream() {
        if (!streaming || out.size() > 2) return;
        out.push_back(0xFF);
        push_block(mblk++);
    }

    long slow_first = 0, slow_later = 0, slow_late = 0, busy_arm = 0, busy = 0;

    void step(bool cs_n, bool sclk, bool mosi) {
        stream();
        if (busy) --busy;
        if (cs_n) {
            if (!last_cs_n) { bit = 0; cmd.clear(); wstate = 0; streaming = false; }
            miso = 1;
        } else {
            if (last_cs_n) { bit = 0; tx = 0xFF; miso = 1; }
            if (sclk && !last_sclk) {
                rx = (rx << 1) | (mosi ? 1 : 0);
                if (++bit == 8) { bit = 0; if (!busy) byte_received(rx); }
            }
            if (!sclk && last_sclk) {
                if (bit == 0) {
                    if (busy_arm && out.empty()) { busy = busy_arm; busy_arm = 0; }
                    if (busy) tx = 0x00;
                    else if (!out.empty()) { tx = out.front(); out.pop_front(); }
                    else tx = 0xFF;
                }
                miso = (tx >> (7 - bit)) & 1;
            }
        }
        last_sclk = sclk;
        last_cs_n = cs_n;
    }
};

// ---------------------------------------------------------------------------
// PS/2 keyboard: sends scan codes

struct Ps2Kbd {
    std::deque<uint8_t> q;
    int state = 0, bitn = 0, phase = 0;
    long timer = 0;
    uint16_t frame = 0;
    bool clk = true, dat = true;
    static const int HALF = 2160;   // 40us half period

    void step() {
        if (state == 0) {
            clk = true; dat = true;
            if (!q.empty()) {
                uint8_t b = q.front(); q.pop_front();
                if (!b) { state = 2; timer = 54000L * 22; return; }
                int par = 1; for (int i = 0; i < 8; ++i) par ^= (b >> i) & 1;
                frame = (1 << 10) | (par << 9) | (b << 1);
                state = 1; bitn = 0; phase = 0; timer = HALF * 4;
            }
            return;
        }
        if (--timer > 0) return;
        if (state == 2) { state = 0; return; }
        timer = HALF;
        if (phase == 0) { dat = (frame >> bitn) & 1; clk = false; phase = 1; }
        else { clk = true; phase = 0; if (++bitn == 11) { state = 0; timer = HALF * 8; } }
    }
};

// Text for the C64 and the menu; {F1}, {UP}, ... below
static const struct { const char *name; int code; bool shift; } named[] = {
    {"ENTER", 0x5A, 0}, {"ESC", 0x76, 0}, {"F1", 0x05, 0}, {"F3", 0x04, 0}, {"F5", 0x03, 0}, {"F7", 0x83, 0},
    {"F2", 0x06, 0}, {"F12", 0x07, 0}, {"UP", 0x175, 0}, {"DOWN", 0x172, 0}, {"LEFT", 0x16B, 0},
    {"RIGHT", 0x174, 0}, {"PGUP", 0x17D, 0}, {"PGDN", 0x17A, 0}, {"HOME", 0x16C, 0}, {"END", 0x169, 0},
    {"BS", 0x66, 0}, {"LBRACE", 0x54, 1}, {"BAR", 0x5D, 1}, {"RBRACE", 0x5B, 1}, {"BREAK", 0x78, 0}, {"F4", 0x0C, 0}, {"F6", 0x0B, 0}, {"F8", 0x0A, 0},
    {"INS", 0x170, 0}, {"DEL", 0x171, 0}, {nullptr, 0, 0}};

static void one_key(std::vector<uint8_t> &v, int code, bool shift) {
    if (shift) v.push_back(0x12);
    if (code & 0x100) v.push_back(0xE0);
    v.push_back(code & 0xFF);
    v.push_back(0);                         // 0 = hold it for a while
    if (code & 0x100) v.push_back(0xE0);
    v.push_back(0xF0);
    v.push_back(code & 0xFF);
    if (shift) { v.push_back(0xF0); v.push_back(0x12); }
    v.push_back(0);
}

static std::vector<uint8_t> scancodes(const std::string &s) {
    // (a PC's US keys)
    static const char *keys = "abcdefghijklmnopqrstuvwxyz1234567890 `-=[]\\;',./";
    static const uint8_t codes[] = {0x1C,0x32,0x21,0x23,0x24,0x2B,0x34,0x33,0x43,0x3B,0x42,0x4B,0x3A,
        0x31,0x44,0x4D,0x15,0x2D,0x1B,0x2C,0x3C,0x2A,0x1D,0x22,0x35,0x1A,
        0x16,0x1E,0x26,0x25,0x2E,0x36,0x3D,0x3E,0x46,0x45,0x29,
        0x0E,0x4E,0x55,0x54,0x5B,0x5D,0x4C,0x52,0x41,0x49,0x4A};
    static const char *sh = "!@#$%^&*()~_+:\"<>?", *un = "1234567890`-=;',./";
    std::vector<uint8_t> v;
    for (size_t i = 0; i < s.size(); ++i) {
        char c = s[i];
        bool shift = false;
        // (the Atari's OS takes the same key again only after it was up for three frames)
        if (i && c == s[i - 1]) v.insert(v.end(), 3, 0);
        if (c == '{') {
            size_t e = s.find('}', i);
            std::string n = s.substr(i + 1, e - i - 1);
            i = e;
            if (n == "RESET") {
                for (int b : {0x14, 0x11, 0xE0, 0x71, 0, 0xE0, 0xF0, 0x71, 0xF0, 0x11, 0xF0, 0x14}) v.push_back(b);
                continue;
            }
            if (n[0] == 'x') {                      // {x12 1E 00}: scan codes, 00 waits
                for (size_t j = 1; j + 1 < n.size(); j += 3) v.push_back(strtol(n.substr(j, 2).c_str(), nullptr, 16));
                continue;
            }
            for (auto *k = named; k->name; ++k)
                if (n == k->name) one_key(v, k->code, k->shift);
            continue;
        }
        if (c == '|') { one_key(v, 0x5A, false); continue; }
        if (const char *q = strchr(sh, c)) { c = un[q - sh]; shift = true; }
        if (c >= 'A' && c <= 'Z') { c += 32; shift = true; }
        const char *p = strchr(keys, c);
        if (p) one_key(v, codes[p - keys], shift);
    }
    return v;
}

// ---------------------------------------------------------------------------

// "ms:value;ms:value"
static std::vector<std::pair<double, std::string>> parse_list(const std::string &s) {
    std::vector<std::pair<double, std::string>> r;
    size_t p = 0;
    while (p < s.size()) {
        size_t c = s.find(':', p), e = s.find(";;", c);
        if (e == std::string::npos) e = s.size();
        r.push_back({atof(s.substr(p, c - p).c_str()), s.substr(c + 1, e - c - 1)});
        p = e + 2;
    }
    return r;
}

static std::vector<uint8_t> sram(512 * 1024);

// The Atari's text screen (GRAPHICS 0, at SAVMSC), or the menu's when it is on
static Vatari_phoenix *top;
static std::string screen() {
    std::string s;
#ifdef NETLIST
    bool osd = false;       // postsyn/: the signals' names are gone, only the Atari's own text
#else
    auto *r = top->rootp;
    bool osd = r->atari_phoenix__DOT__osd_on;
#endif
    unsigned at = sram[0x58] | sram[0x59] << 8;
    for (int y = 0; y < (osd ? 30 : 24); ++y) {
        std::string l;
        for (int x = 0; x < 40; ++x) {
            int c;
#ifndef NETLIST
            if (osd) c = r->atari_phoenix__DOT__video__DOT__osd[y * 40 + x] & 0x7F;
            else
#endif
            {
                c = sram[(at + y * 40 + x) & 0xFFFF] & 0x7F;
                c = c < 64 ? c + 32 : c < 96 ? c - 64 : c;
            }
            l += c >= 32 && c < 127 ? (char)c : '#';
        }
        while (!l.empty() && l.back() == ' ') l.pop_back();
        s += l + "\n";
    }
    return s;
}

// one of the texts in "a|b|c" is on the screen
static bool found(const std::string &until) {
    std::string s = screen();
    for (size_t p = 0, e; p <= until.size(); p = e + 1) {
        e = std::min(until.find('|', p), until.size());
        if (s.find(until.substr(p, e - p)) != std::string::npos) return true;
    }
    return false;
}

int main(int argc, char **argv) {
    Verilated::commandArgs(argc, argv);
    const char *sd_path = nullptr, *ppm = nullptr, *wav = nullptr, *sd_out = nullptr, *ram_out = nullptr;
    const char *save = nullptr, *load = nullptr;
    std::string until;
    double ms = 2000, after = 0;
    long bus = 0;
    long rst_at = -1;
    double bus_from = 0, trace_from = 0;
    FILE *trace = nullptr;
    int bus_at = -1;
    int ppm_every = 0, seed = 12345;
    bool no_card = false, text = false, pcs = false, quiet = false;
    std::vector<std::pair<double, std::string>> keys, joys, pokes;
    for (int i = 1; i < argc; ++i) {
        std::string a = argv[i];
        if (a == "--sd") sd_path = argv[++i];
        else if (a == "--sd-out") sd_out = argv[++i];
        else if (a == "--ram-out") ram_out = argv[++i];
        else if (a == "--ms") ms = atof(argv[++i]);
        else if (a == "--until") until = argv[++i];
        else if (a == "--after") after = atof(argv[++i]);
        else if (a == "--ppm") ppm = argv[++i];
        else if (a == "--ppm-every") ppm_every = atoi(argv[++i]);
        else if (a == "--wav") wav = argv[++i];
        else if (a == "--text") text = true;
        else if (a == "--pcs") pcs = true;
        else if (a == "--reset") rst_at = atol(argv[++i]) * 54000;     // ms
        else if (a == "--trace") trace = fopen(argv[++i], "wb");    // SRAM accesses, from --trace-from (ms) on
        else if (a == "--trace-from") trace_from = atof(argv[++i]);
        else if (a == "--bus") bus = atol(argv[++i]);
        else if (a == "--at") bus_at = strtol(argv[++i], nullptr, 16);      // --bus begins with this instruction
        else if (a == "--bus-from") bus_from = atof(argv[++i]);
        else if (a == "--save") save = argv[++i];
        else if (a == "--load") load = argv[++i];
        else if (a == "--no-card") no_card = true;
        else if (a == "--quiet") quiet = true;
        else if (a == "--seed") seed = atoi(argv[++i]);
        else if (a == "--keys") keys = parse_list(argv[++i]);
        else if (a == "--poke") pokes = parse_list(argv[++i]);
        else if (a == "--joy") joys = parse_list(argv[++i]);
        else { fprintf(stderr, "unknown option %s\n", a.c_str()); return 1; }
    }

    SdCard sd;
    if (sd_path && !sd.load(sd_path)) { fprintf(stderr, "can't read %s\n", sd_path); return 1; }
    srand(seed);
    for (auto &b : sram) b = rand();

    Ps2Kbd kbd;
    top = new Vatari_phoenix;
    top->clk = 0; top->reset = 1;
    top->sd_miso = 1;
    top->sd_cd_n = sd.present && !no_card ? 0 : 1;
    top->ps2_clk = 1; top->ps2_data = 1;
    top->joy_a = 0; top->joy_b = 0; top->menu_btn = 0; top->pad_con = 0; top->key_a = top->key_b = 15;
    top->eval();

    const int W = 720;
    std::vector<uint8_t> frame(W * 576 * 3);
    int x = 0, y = -1, frames = 0, height = 480;
    long vs_at = 0, vs_len = 0;
    bool last_blank = true, last_vs = true, px = false;
    if (const char* e = getenv("SDSLOW"))
        sscanf(e, "%ld,%ld,%ld", &sd.slow_first, &sd.slow_later, &sd.slow_late);
    FILE *wf = nullptr;
    long wav_samples = 0;
    if (wav) { wf = fopen(wav, "wb"); uint8_t h[44] = {0}; fwrite(h, 1, 44, wf); }
    long clocks = (long)(ms * 54000.0);
    size_t key_i = 0, joy_i = 0, poke_i = 0;
    auto shot = [&](const char *tag) {
        std::string name = std::string(ppm) + tag + ".ppm";
        FILE *f = fopen(name.c_str(), "wb");
        fprintf(f, "P6 %d %d 255\n", W, height);
        fwrite(frame.data(), 1, W * height * 3, f);
        fclose(f);
    };

    std::map<int, long> pc_d, pc_c;
    long c = 0;
    // The whole machine, with the clock low.  (The picture and the keyboard
    // model start afresh; the card is the one given, already set up.)
    if (load) {
        VerilatedRestore o;
        o.open(load);
        o.read(&c, sizeof c);
        o.read(sram.data(), sram.size());
        o.read(&px, sizeof px);
        o >> *top;
        o.close();
        sd.idle = false;
        clocks += c;                            // all times count from here
        if (rst_at >= 0) rst_at += c;
        bus_from += c / 54000.0;
        trace_from += c / 54000.0;
        for (auto &k : keys) k.first += c / 54000.0;
        for (auto &k : joys) k.first += c / 54000.0;
        for (auto &k : pokes) k.first += c / 54000.0;
    }
    long blinks = 0, blink_at = 0;
    int last_blink = 0;
    for (; c < clocks; ++c) {
        top->clk = 1;
        if (c == 2500) top->reset = 0;
        if (c == rst_at) top->reset = 1;             // the board's reset button
        if (rst_at >= 0 && c == rst_at + 54000 * 5) top->reset = 0;
        top->eval();
        uint32_t a = top->sram_addr & 0x7FFFF;
        if (!top->sram_we_n && top->sram_doe) sram[a] = top->sram_dout;
        top->sram_din = (!top->sram_oe_n && top->sram_we_n) ? sram[a] : 0xFF;

        sd.step(top->sd_cs_n, top->sd_sclk, top->sd_mosi);
        top->sd_miso = sd.miso;
        kbd.step();
        top->ps2_clk = kbd.clk;
        top->ps2_data = kbd.dat;
        while (key_i < keys.size() && c >= (long)(keys[key_i].first * 54000)) {
            for (uint8_t sc : scancodes(keys[key_i].second)) kbd.q.push_back(sc);
            ++key_i;
        }
        while (joy_i < joys.size() && c >= (long)(joys[joy_i].first * 54000)) {
            // hex: OPTION, SELECT, START (15:13), menu button (bit 12), port 2's pad (11:6), port 1's (5:0)
            int v = strtol(joys[joy_i].second.c_str(), nullptr, 16);
            top->joy_a = v & 0x3F;
            top->joy_b = (v >> 6) & 0x3F;
            top->menu_btn = (v >> 12) & 1;
            top->pad_con = (v >> 13) & 7;
            top->key_a = ~(v >> 16) & 15;            // ColecoVision keypads, inverted: 0 none
            top->key_b = ~(v >> 20) & 15;
            ++joy_i;
        }

        while (poke_i < pokes.size() && c >= (long)(pokes[poke_i].first * 54000)) {
            unsigned a, d;
            if (sscanf(pokes[poke_i].second.c_str(), "%x=%x", &a, &d) == 2) sram[a & 0x7FFFF] = d;
            ++poke_i;
        }

        if (top->led != last_blink) { last_blink = top->led; ++blinks; blink_at = c; }

        // video: a pixel every second clock
        px = !px;
        if (px) {
            if (!top->vid_blank) {
                if (last_blank) { x = 0; ++y; }
                if (y >= 0 && y < 576 && x < W) {
                    uint8_t *p = &frame[(y * W + x) * 3];
                    p[0] = top->vid_r; p[1] = top->vid_g; p[2] = top->vid_b;
                }
                ++x;
            }
            last_blank = top->vid_blank;
            if (!top->vid_vsync_n && last_vs) {
                ++frames;
                height = y >= 480 ? 576 : 480;
                vs_len = c - vs_at;
                vs_at = c;
                if (ppm && ppm_every && frames % ppm_every == 0) {
                    char tag[16];
                    snprintf(tag, sizeof tag, "%04d", frames);
                    shot(tag);
                }
                y = -1;
                if (!until.empty() && frames % 4 == 0 && found(until)) {
                    until.clear();
                    clocks = std::min(clocks, c + (long)(after * 54000));
                    if (!quiet) fprintf(stderr, "found at %ld ms\n", c / 54000);
                }
            }
            last_vs = top->vid_vsync_n;
        }
        if (wf && c % 1125 == 0) {  // 48kHz
            int16_t s = (int16_t)top->audio;
            fwrite(&s, 2, 1, wf);
            ++wav_samples;
        }
        if (!quiet && c % 5400000 == 0)
            fprintf(stderr, "%ld ms, %d frames, sd reads %ld writes %ld\n", c / 54000, frames, sd.reads, sd.writes);
#ifndef NETLIST
        if (bus) {                              // the Atari CPU's first cycles after a reset
            auto *r = top->rootp;
            if (r->atari_phoenix__DOT__cpu_ce && c >= bus_from * 54000 &&
                (bus_at < 0 || (r->atari_phoenix__DOT__cpu_sync && r->atari_phoenix__DOT__cpu_a == bus_at))) {
                bus_at = -1;
                printf("%04X %c%c %02X\n", r->atari_phoenix__DOT__cpu_a, r->atari_phoenix__DOT__cpu_rw ? 'r' : 'W',
                       r->atari_phoenix__DOT__cpu_sync ? '*' : ' ',
                       r->atari_phoenix__DOT__cpu_rw ? r->atari_phoenix__DOT__md : r->atari_phoenix__DOT__cpu_do);
                if (!--bus) clocks = c;
            }
        }
        if (pcs && c > clocks - 54000 * 5) {    // where the CPUs were in the last 5ms
            auto *r = top->rootp;
            ++pc_d[r->atari_phoenix__DOT__dA];
            ++pc_c[r->atari_phoenix__DOT__cpu_a];
        }
#endif
        if (trace && c >= trace_from * 54000) {
            static uint32_t last = ~0u;
            uint32_t v = top->sram_addr | top->sram_we_n << 19 | top->sram_oe_n << 20 | (top->sram_we_n ? 0 : (uint32_t)top->sram_dout << 21);
            if (v != last) { uint32_t w[2] = {(uint32_t)c, v}; fwrite(w, 4, 2, trace); last = v; }
        }
        top->clk = 0;
        top->eval();
    }
    for (auto *m : {&pc_d, &pc_c}) {
        if (!pcs) break;
        std::vector<std::pair<long, int>> v;
        for (auto &e : *m) v.push_back({e.second, e.first});
        std::sort(v.rbegin(), v.rend());
        fprintf(stderr, m == &pc_d ? "I/O:  " : "Atari:");
        for (size_t i = 0; i < v.size() && i < 24; ++i) fprintf(stderr, " %04X", v[i].second);
        fprintf(stderr, "\n");
    }

    fprintf(stderr, "end: %ld ms, frame %ld clocks, sd reads %ld writes %ld\n", c / 54000, vs_len, sd.reads, sd.writes);
    fprintf(stderr, "activity LED: %ld changes, the last at %ld ms\n", blinks, blink_at / 54000);
    if (!until.empty()) fprintf(stderr, "NOT FOUND: %s\n", until.c_str());
    if (ppm) shot("last");
    if (save) {
        VerilatedSave o;
        o.open(save);
        o.write(&c, sizeof c);
        o.write(sram.data(), sram.size());
        o.write(&px, sizeof px);
        o << *top;
        o.close();
    }
    if (wf) {
        uint32_t data = wav_samples * 2;
        uint8_t h[44] = {'R','I','F','F'};
        auto put32 = [&](int o, uint32_t v) { for (int i = 0; i < 4; ++i) h[o + i] = v >> (8 * i); };
        put32(4, data + 36);
        memcpy(h + 8, "WAVEfmt ", 8);
        put32(16, 16); h[20] = 1; h[22] = 1;
        put32(24, 48000); put32(28, 96000); h[32] = 2; h[34] = 16;
        memcpy(h + 36, "data", 4); put32(40, data);
        fseek(wf, 0, SEEK_SET);
        fwrite(h, 1, 44, wf);
        fclose(wf);
    }
    if (text) fputs(screen().c_str(), stdout);
    if (ram_out) { FILE *f = fopen(ram_out, "wb"); fwrite(sram.data(), 1, sram.size(), f); fclose(f); }
    if (sd_out) { FILE *f = fopen(sd_out, "wb"); fwrite(sd.img.data(), 1, sd.img.size(), f); fclose(f); }
    delete top;
    return until.empty() ? 0 : 2;
}
