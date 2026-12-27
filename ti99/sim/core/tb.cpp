// Verilator testbench for ti_phoenix (the TI-99/4A core).
//
//   Vti_phoenix --sd card.img [--ms n] [--ppm prefix] [--ppm-every frames]
//      [--keys ms:text,...] [--joy ms:bits,...] [--wav file] [--ram file]
//      [--sd-out file] [--menu-gap ms] [--text] [--vram file] [--until text]
//
// Models the 512Kx8 SRAM (random power-on contents), an SDHC card in SPI
// mode backed by a disk image, a PS/2 keyboard (scan code set 2) typing
// scripted text, and captures the 640x480 output.
// --joy (hex): joystick 1 in bits 0-5 (up, down, left, right, fire, second
// button), 40 the menu button, joystick 2 in bits 8-12, the keypads
// inverted in bits 16-19 and 20-23 (F: key 0 ... 5: REDO, 4: BACK).
// --ram writes the 512K SRAM at the end.  With FAST: --text prints the text
// screen at the end, or the menu if it is open (OFFSET=1 for TI BASIC's
// characters); --vram writes the VRAM and the VDP's registers, for
// ../../../msx/sim/tests/vram2png.py; --until ends the run when the text is
// in the VRAM; PCTRACE=ms samples the program counter (words) from then on,
// ITRACE=ms,n shows n steps of it with R0-R3,
// PGTRACE=1 the times the CPU waited for a page,
// KEYMS=n the time a key is down and up (60).
//
// Keys: ordinary characters, plus '|' Enter, '`' Esc, '~' Alt-F12, '_'
// Alt-F11, '%' F5, '{' up, '}' down, '<' Backspace, '&' End, '\\' Caps Lock.  A key is held
// for 60ms (not in the first group, for the menu), 60ms between keys;
// --menu-gap sets the time between the keys of the first --keys entry.

#include "Vti_phoenix.h"
#ifdef FAST
#include "Vti_phoenix___024root.h"
#endif
#include "verilated.h"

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
        case 17: out.push_back(0x00); out.push_back(0xFF); push_block(arg);
                 if (getenv("SDTRACE")) fprintf(stderr, "SD read %u\n", arg); break;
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
            else if (b == 0xFD) {
                wstate = 0; out.clear(); out.push_back(0xFF); out.push_back(0x00);
                if (slow_later) busy_arm = slow_later * 25000;      // busy after the end, too
            }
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
                    busy_arm = (writes == 1 ? slow_first : slow_later) * 25000;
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
    std::deque<uint16_t> q;         // 0x100: a 60ms pause (between keys), 0x101: menu_gap
    long menu_gap = 1500000, key_gap = getenv("KEYMS") ? atoi(getenv("KEYMS")) * 25000 : 1500000;
    int state = 0, bitn = 0, phase = 0;
    long timer = 0;
    uint16_t frame = 0;
    bool clk = true, dat = true;
    static const int HALF = 1000;   // 40us half period

    void step() {
        if (state == 0) {
            clk = true; dat = true;
            if (timer > 0) { --timer; return; }
            if (!q.empty()) {
                if (q.front() >= 0x100) { timer = q.front() == 0x100 ? key_gap : menu_gap; q.pop_front(); return; }
                uint8_t b = q.front(); q.pop_front();
                int par = 1; for (int i = 0; i < 8; ++i) par ^= (b >> i) & 1;
                frame = (1 << 10) | (par << 9) | (b << 1);
                state = 1; bitn = 0; phase = 0; timer = HALF * 4;
            }
            return;
        }
        if (--timer > 0) return;
        timer = HALF;
        if (phase == 0) { dat = (frame >> bitn) & 1; clk = false; phase = 1; }
        else { clk = true; phase = 0; if (++bitn == 11) { state = 0; timer = HALF * 8; } }
    }
};

static void make_break(std::vector<uint8_t> &v, std::initializer_list<uint8_t> code) {
    for (uint8_t b : code) v.push_back(b);
    if (code.size() == 2) { v.push_back(0xE0); v.push_back(0xF0); v.push_back(*(code.begin() + 1)); }
    else { v.push_back(0xF0); v.push_back(*code.begin()); }
}

static std::vector<uint8_t> scancodes(char c) {
    static const char *keys = "abcdefghijklmnopqrstuvwxyz1234567890 .,-;/='";
    static const uint8_t codes[] = {0x1C,0x32,0x21,0x23,0x24,0x2B,0x34,0x33,0x43,0x3B,0x42,0x4B,0x3A,
        0x31,0x44,0x4D,0x15,0x2D,0x1B,0x2C,0x3C,0x2A,0x1D,0x22,0x35,0x1A,
        0x16,0x1E,0x26,0x25,0x2E,0x36,0x3D,0x3E,0x46,0x45,0x29,0x49,0x41,0x4E,0x4C,0x4A,0x55,0x52};
    std::vector<uint8_t> v;
    switch (c) {
    case '|': make_break(v, {0x5A}); return v;
    case '`': make_break(v, {0x76}); return v;
    case '~': v.push_back(0x11); make_break(v, {0x07}); v.push_back(0xF0); v.push_back(0x11); return v;   // Alt-F12
    case '_': v.push_back(0x11); make_break(v, {0x78}); v.push_back(0xF0); v.push_back(0x11); return v;   // Alt-F11
    case '*': make_break(v, {0x7C}); return v;
    case '+': v = {0x14, 0x11, 0x55, 0xF0, 0x55, 0xF0, 0x11, 0xF0, 0x14}; return v;     // Ctrl-Alt-=
    case '[': v = {0x1C}; return v;             // A goes down and stays
    case ']': v = {0xF0, 0x1C}; return v;       // and up
    case '%': make_break(v, {0x03}); return v;
    case '^': make_break(v, {0x0D}); return v;
    case '{': make_break(v, {0xE0, 0x75}); return v;
    case '}': make_break(v, {0xE0, 0x72}); return v;
    case '!': make_break(v, {0x05}); return v;
    case '@': make_break(v, {0x06}); return v;
    case '#': make_break(v, {0x04}); return v;
    case '\\': return {0x58, 0xF0, 0x58};     // Caps Lock
    case '&': make_break(v, {0xE0, 0x69}); return v;
    case '<': make_break(v, {0x66}); return v;
    case '$':
        v.push_back(0x14); v.push_back(0x11);
        make_break(v, {0xE0, 0x71});
        v.push_back(0xF0); v.push_back(0x11); v.push_back(0xF0); v.push_back(0x14);
        return v;
    }
    bool shift = false;
    if (c >= 'A' && c <= 'Z') { c = c - 'A' + 'a'; shift = true; }
    if (c == ':') { c = ';'; shift = true; }
    if (c == '"') { v.push_back(0x12); make_break(v, {0x52}); v.push_back(0xF0); v.push_back(0x12); return v; }
    if (c == '(') { c = '9'; shift = true; }
    if (c == ')') { c = '0'; shift = true; }
    const char *p = strchr(keys, c);
    if (!p) return v;
    uint8_t code = codes[p - keys];
    if (shift) v.push_back(0x12);
    v.push_back(code); v.push_back(0xF0); v.push_back(code);
    if (shift) { v.push_back(0xF0); v.push_back(0x12); }
    return v;
}

// ---------------------------------------------------------------------------

static std::vector<std::pair<double, std::string>> parse_list(const std::string &s) {
    std::vector<std::pair<double, std::string>> r;
    size_t p = 0;
    while (p < s.size()) {
        size_t c = s.find(':', p), e = c;
        do e = s.find(',', e + 1);              // the next ",number:"
        while (e != std::string::npos && !isdigit(s[e + 1]));
        if (e == std::string::npos) e = s.size();
        r.push_back({atof(s.substr(p, c - p).c_str()), s.substr(c + 1, e - c - 1)});
        p = e + 1;
    }
    return r;
}

int main(int argc, char **argv) {
    int led_last = 0; long led_n = 0, led_at = 0;     // disk activity
    Verilated::commandArgs(argc, argv);
    const char *sd_path = nullptr, *ppm = nullptr, *wav = nullptr, *sd_out = nullptr, *ram_out = nullptr;
    double ms = 2000, menu_gap = 60;
    const char *until = nullptr;
    bool found = false, text = false; const char *vram_out = nullptr;
    int ppm_every = 0;
    std::vector<std::pair<double, std::string>> keys, joys, types;
    for (int i = 1; i < argc; ++i) {
        std::string a = argv[i];
        if (a == "--sd" && i + 1 < argc) sd_path = argv[++i];
        else if (a == "--sd-out" && i + 1 < argc) sd_out = argv[++i];
        else if (a == "--ms" && i + 1 < argc) ms = atof(argv[++i]);
        else if (a == "--ppm" && i + 1 < argc) ppm = argv[++i];
        else if (a == "--ppm-every" && i + 1 < argc) ppm_every = atoi(argv[++i]);
        else if (a == "--wav" && i + 1 < argc) wav = argv[++i];
        else if (a == "--ram" && i + 1 < argc) ram_out = argv[++i];
        else if (a == "--text") text = true;
        else if (a == "--vram" && i + 1 < argc) vram_out = argv[++i];
        else if (a == "--until" && i + 1 < argc) until = argv[++i];
        else if (a == "--menu-gap" && i + 1 < argc) menu_gap = atof(argv[++i]);
        else if (a == "--keys" && i + 1 < argc) keys = parse_list(argv[++i]);
        else if (a == "--type" && i + 1 < argc) types = parse_list(argv[++i]);
        else if (a == "--joy" && i + 1 < argc) joys = parse_list(argv[++i]);
    }

    SdCard sd;
    if (sd_path && !sd.load(sd_path)) { fprintf(stderr, "can't read %s\n", sd_path); return 1; }

    std::vector<uint8_t> sram(512 * 1024);
    srand(12345);
    for (auto &b : sram) b = rand();

    Ps2Kbd kbd;
    kbd.menu_gap = (long)(menu_gap * 25000);
    auto *top = new Vti_phoenix;
    top->clk = 0; top->clk100 = 0; top->reset = 1;
    top->sd_miso = 1;
    top->sd_cd_n = sd.present ? 0 : 1;
    top->ps2_clk = 1; top->ps2_data = 1;
    top->pad1 = 15; top->pad2 = 15; top->menu_btn = 0;
    top->joy1 = 0; top->joy2 = 0;
    top->eval();

    std::vector<uint8_t> frame(640 * 480 * 3);
    int x = 0, y = -1, frames = 0;
    bool last_blank = true, last_vs = true;
    FILE *wf = nullptr;
    long wav_samples = 0;
    if (const char* e = getenv("SDSLOW"))
        sscanf(e, "%ld,%ld,%ld", &sd.slow_first, &sd.slow_later, &sd.slow_late);
    if (wav) { wf = fopen(wav, "wb"); uint8_t h[44] = {0}; fwrite(h, 1, 44, wf); }
    long clocks = (long)(ms * 25000.0);
    size_t type_i = 0; long type_wait = 0;
    size_t key_i = 0, joy_i = 0;

    long spoken = 0;                                         // speech samples, 8kHz
    long pw_now = 0, pw_n = 0, pw_all = 0, pw_worst = 0;     // the CPU's waits for pages
    for (long c = 0; c < clocks; ++c) {
        // 25MHz rises with the 100MHz clock
        top->clk = 1; top->clk100 = 1;
        if (c == 2500) top->reset = 0;
        // RESETMS=t the reset button; CARDMS=t,len the card is out for len ms
        static const long rst_at = getenv("RESETMS") ? atol(getenv("RESETMS")) * 25000 : -1;
        static double cd_at = -1, cd_len = 0;
        if (c == 0 && getenv("CARDMS")) sscanf(getenv("CARDMS"), "%lf,%lf", &cd_at, &cd_len);
        if (c == rst_at) top->reset = 1;
        if (rst_at > 0 && c == rst_at + 250000) top->reset = 0;
        if (cd_at > 0 && sd.present) top->sd_cd_n = c >= cd_at * 25000 && c < (cd_at + cd_len) * 25000;
        top->eval();
        uint32_t a = top->sram_addr & 0x7FFFF;
        if (!top->sram_we_n && top->sram_doe) sram[a] = top->sram_dout;
        top->sram_din = (!top->sram_oe_n && top->sram_we_n) ? sram[a] : 0xFF;

        // out of its socket (over 20ms) the card is dead, and starts anew
        if (cd_len > 20 && sd.present && top->sd_cd_n) {
            sd.idle = true; sd.app = false; sd.acmd41_count = 0; sd.streaming = false; sd.wstate = 0;
            sd.cmd.clear(); sd.out.clear(); sd.miso = 1; sd.bit = 0; sd.tx = 0xFF; sd.last_cs_n = true;
        } else
        sd.step(top->sd_cs_n, top->sd_sclk, top->sd_mosi);
#ifdef FAST
        if (top->rootp->ti_phoenix__DOT__pg_wait) ++pw_now;
        else if (pw_now) {
            if (getenv("PGTRACE") && pw_now > 250) printf("%.1f ms: a page %.2f ms late\n", c / 25000.0, pw_now / 25000.0);
            if (pw_now > 250) ++pw_n;
            pw_all += pw_now;
            if (pw_now > pw_worst) pw_worst = pw_now;
            pw_now = 0;
        }
#endif
#ifdef FAST
        if (c % 3125 == 0 && top->rootp->ti_phoenix__DOT__sp_s) ++spoken;
#endif
        if (top->led != led_last) { led_last = top->led; ++led_n; led_at = c; }
        top->sd_miso = sd.miso;
        kbd.step();
        top->ps2_clk = kbd.clk;
        top->ps2_data = kbd.dat;
        while (key_i < keys.size() && c >= (long)(keys[key_i].first * 25000)) {
            for (char ch : keys[key_i].second) {
                bool held = key_i == 0;     // the menu's keys needn't be held
                for (uint8_t sc : scancodes(ch)) {
                    // hold it for 60ms, as the BIOS looks every 50ms
                    if (!held && sc == 0xF0) { kbd.q.push_back(0x100); held = true; }
                    kbd.q.push_back(sc);
                }
                kbd.q.push_back(key_i == 0 ? 0x101 : 0x100);
            }
            ++key_i;
        }
        while (joy_i < joys.size() && c >= (long)(joys[joy_i].first * 25000)) {
            int v = strtol(joys[joy_i].second.c_str(), nullptr, 16);
            top->joy1 = v & 0x3F; top->joy2 = (v >> 8) & 0x1F; top->pad1 = ~(v >> 16) & 15; top->pad2 = ~(v >> 20) & 15;
            top->menu_btn = (v >> 6) & 1;
            ++joy_i;
        }
        // video
        if (!top->vid_blank) {
            if (last_blank) { x = 0; ++y; }
            if (y >= 0 && y < 480 && x < 640) {
                uint8_t *p = &frame[(y * 640 + x) * 3];
                p[0] = top->vid_r; p[1] = top->vid_g; p[2] = top->vid_b;
            }
            ++x;
        }
        last_blank = top->vid_blank;
        if (!top->vid_vsync_n && last_vs) {
            ++frames;
            if (ppm && ppm_every && frames % ppm_every == 0) {
                char name[256];
                snprintf(name, sizeof name, "%s%04d.ppm", ppm, frames);
                FILE *f = fopen(name, "wb");
                fprintf(f, "P6 640 480 255\n");
                fwrite(frame.data(), 1, frame.size(), f);
                fclose(f);
            }
            y = -1;
        }
        last_vs = top->vid_vsync_n;
        if (wf && c % 520 == 0) {   // ~48kHz
            int16_t s[2] = {(int16_t)top->audio, (int16_t)top->audio};
            fwrite(s, 2, 2, wf);
            ++wav_samples;
        }
#ifdef FAST
        if (until && c % 250000 == 0) {
            size_t n = strlen(until);
            for (size_t k = 0; k + n <= 16384 && !found; ++k)
                found = !memcmp(&top->rootp->ti_phoenix__DOT__f18a__DOT__vram[k], until, n);
            if (found) { fprintf(stderr, "found \"%s\" at %ld ms\n", until, c / 25000); break; }
        }
#endif
#ifdef FAST
        // ITRACE=ms,n: the next n accesses that change the PC, with R0-R3
        if (static const char *it = getenv("ITRACE"); it) {
            static long from = atol(it), n = strchr(it, ',') ? atol(strchr(it, ',') + 1) : 200;
            static int last = -1;
            int pc = top->rootp->ti_phoenix__DOT__cpu__DOT__pc * 2;
            if (c / 25000 >= from && n > 0 && pc != last) {
                last = pc;
                --n;
                int w = top->rootp->ti_phoenix__DOT__cpu__DOT__wp * 2;
                fprintf(stderr, "I %ld %04X %04X", c, pc, w);
                if (w >= 0x8300 && w < 0x83F0)
                    for (int r = 0; r < 4; ++r) {
                        int m = 20 * 8192 + (w & 0xFF) + r * 2;
                        fprintf(stderr, " %02X%02X", sram[m], sram[m + 1]);
                    }
                fprintf(stderr, "\n");
            }
        }
        // WTRACE=address: the writes of this scratchpad byte (hex, 00-FF)
        if (static const char *wt = getenv("WTRACE"); wt && !top->sram_we_n && a == 20 * 8192 + strtoul(wt, nullptr, 16))
            fprintf(stderr, "W %.2f ms %02X GROM %04X\n", c / 25000.0, top->sram_dout, top->rootp->ti_phoenix__DOT__g_a);
        if (getenv("PCTRACE") && c % 25000 == 0 && c / 25000 >= atol(getenv("PCTRACE")))
            fprintf(stderr, "PC %04X WP %04X bank %d\n", top->rootp->ti_phoenix__DOT__cpu__DOT__pc,
                    top->rootp->ti_phoenix__DOT__cpu__DOT__wp, top->rootp->ti_phoenix__DOT__cart_bank);
#endif
        if (c % 2500000 == 0)
            fprintf(stderr, "%ld ms, %d frames, sd reads %ld writes %ld\n", c / 25000, frames, sd.reads, sd.writes);

#ifdef FAST
        top->clk = 0; top->eval();
#else
        top->clk100 = 0; top->eval();
        top->clk100 = 1; top->eval();
        top->clk100 = 0; top->eval();
        top->clk = 0; top->clk100 = 1; top->eval();
        top->clk100 = 0; top->eval();
        top->clk100 = 1; top->eval();
        top->clk100 = 0; top->eval();
#endif
    }

    if (ppm) {
        char name[256];
        snprintf(name, sizeof name, "%slast.ppm", ppm);
        FILE *f = fopen(name, "wb");
        fprintf(f, "P6 640 480 255\n");
        fwrite(frame.data(), 1, frame.size(), f);
        fclose(f);
    }
#ifdef FAST
    if (vram_out) {
        FILE *f = fopen(vram_out, "wb");
        for (int k = 0; k < 16384; ++k) fputc(top->rootp->ti_phoenix__DOT__f18a__DOT__vram[k], f);
        for (int k = 0; k < 8; ++k) fputc(top->rootp->ti_phoenix__DOT__f18a__DOT__vr[k], f);
        fclose(f);
    }
    if (text) {
        auto *q = top->rootp;
        bool menu = q->ti_phoenix__DOT__osd_on;
        int cols = menu ? 40 : (q->ti_phoenix__DOT__f18a__DOT__vr[1] & 0x10) ? 40 : 32;
        int base = (q->ti_phoenix__DOT__f18a__DOT__vr[2] & 15) << 10;
        int off = cols == 32 ? 0x60 : 0;
        if (cols == 32 && !getenv("OFFSET")) off = 0;
        for (int r = 0; r < (menu ? 30 : 24); ++r) {
            for (int k = 0; k < cols; ++k) {
                int i = r * 40 + k, w = q->ti_phoenix__DOT__osd__DOT__osd[i >> 1];
                int b = menu ? (i & 1 ? w : w >> 8) & 0x7F
                             : q->ti_phoenix__DOT__f18a__DOT__vram[(base + r * cols + k) & 0x3FFF] - off;
                putchar(b >= 32 && b < 127 ? b : ' ');
            }
            putchar('\n');
        }
    }
#endif
    if (wf) {
        uint32_t data = wav_samples * 4;
        uint8_t h[44] = {'R','I','F','F'};
        uint32_t v = 36 + data; memcpy(h + 4, &v, 4);
        memcpy(h + 8, "WAVEfmt ", 8);
        v = 16; memcpy(h + 16, &v, 4);
        uint16_t w = 1; memcpy(h + 20, &w, 2);
        w = 2; memcpy(h + 22, &w, 2);
        v = 48077; memcpy(h + 24, &v, 4);
        v = 48077 * 4; memcpy(h + 28, &v, 4);
        w = 4; memcpy(h + 32, &w, 2);
        w = 16; memcpy(h + 34, &w, 2);
        memcpy(h + 36, "data", 4); memcpy(h + 40, &data, 4);
        fseek(wf, 0, SEEK_SET); fwrite(h, 1, 44, wf); fclose(wf);
    }
    if (ram_out) {
        FILE *f = fopen(ram_out, "wb");
        fwrite(sram.data(), 1, sram.size(), f);
        fclose(f);
    }
    if (sd_out) {
        FILE *f = fopen(sd_out, "wb");
        fwrite(sd.img.data(), 1, sd.img.size(), f);
        fclose(f);
    }
    fprintf(stderr, "done: %d frames, sd reads %ld writes %ld\n", frames, sd.reads, sd.writes);
    if (spoken) printf("speech: %.2f s not silent\n", spoken / 8000.0);
    if (pw_all) printf("page waits: %ld, %.1f ms, the longest %.2f ms\n", pw_n, pw_all / 25000.0, pw_worst / 25000.0);
    fprintf(stderr, "disk activity (LED): %ld changes, now %s, since %ld ms\n", led_n, led_last ? "ON" : "off", (long)(led_at / 25000));
    delete top;
    return until && !found ? 2 : 0;
}
