// Verilator testbench for pcxt_phoenix.
//
// Environment, for a card that isn't perfect: SDLAT = us before every block
// read, SDBUSY = us busy after every block written, SDCRC = n: every nth block
// read arrives with a bad CRC, SDBAD = n: with a bad byte that the CRC doesn't
// show, SDOUT = ms,ms: the card is out from then till
// then (and must be set up again).
//
//   tb --sd card.img [--ms n] [--ppm prefix] [--ppm-every frames]
//      [--text] [--keys ms:text,...] [--wav file] [--trace-io]
//
// Models the 512Kx8 SRAM (random power-on contents), an SDHC card in SPI
// mode backed by a disk image (CMD0/8/9/12/16/17/18/24/25/55/58, ACMD41),
// a PS/2 keyboard (typing scripted text), and captures the 640x480 output.
// --text prints the 80x25 text screen (from video memory) at the end.

#include "Vpcxt_phoenix.h"
#include "verilated.h"
#ifdef TB_DEBUG
#include "Vpcxt_phoenix___024root.h"
#endif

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
    std::string path;
    bool present = false, dirty = false;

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

    int lat = 0, busy = 4, badcrc = 0, bad = 0;      // bytes, bytes, blocks
    bool out_now = false;
    SdCard() {
        if (const char *e = getenv("SDLAT")) lat = atof(e) / 0.75;
        if (const char *e = getenv("SDBUSY")) busy = atof(e) / 0.75;
        if (const char *e = getenv("SDBAD")) bad = atoi(e);
        if (const char *e = getenv("SDCRC")) badcrc = atoi(e);
    }
    void remove(bool o) {
        if (o == out_now) return;
        out_now = o;
        idle = true; acmd41_count = 0; app = false;
        out.clear(); cmd.clear(); wstate = 0; streaming = false; last_cs_n = true;
        fprintf(stderr, "the card is %s\n", o ? "OUT" : "back");
    }

    bool load(const char *p) {
        FILE *f = fopen(p, "rb");
        if (!f) return false;
        fseek(f, 0, SEEK_END);
        long n = ftell(f);
        fseek(f, 0, SEEK_SET);
        img.resize(n);
        if (fread(img.data(), 1, n, f) != (size_t)n) { fclose(f); return false; }
        fclose(f);
        path = p;
        present = true;
        return true;
    }

    void push_block(size_t blk) {
        for (int i = 0; i < lat; ++i) out.push_back(0xFF);
        out.push_back(0xFE);
        uint16_t crc = 0;
        for (int i = 0; i < 512; ++i) {
            size_t a = blk * 512 + i;
            uint8_t d = a < img.size() ? img[a] : 0;
            if (bad && i == 100 && reads > 1200 && reads % bad == 0) d ^= 4;
            out.push_back(d);
            crc16_add(crc, d);
        }
        if (badcrc && reads % badcrc == badcrc - 1) crc ^= 0x10;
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
        if (idle && (c == 17 || c == 18 || c == 24 || c == 25)) { out.push_back(0x05); return; }
        switch (c) {
        case 0:  idle = true; out.push_back(0x01); break;
        case 8:  out.push_back(r1); out.push_back(0); out.push_back(0);
                 out.push_back(0x01); out.push_back(arg & 0xFF); break;
        case 9: {   // CSD v2: C_SIZE = size / 512K - 1
            out.push_back(r1);
            out.push_back(0xFF);
            uint32_t cs = img.size() / (512 * 1024) - 1;
            uint8_t csd[16] = {0x40, 0x0E, 0x00, 0x32, 0x5B, 0x59, 0x00,
                               (uint8_t)((cs >> 16) & 0x3F), (uint8_t)(cs >> 8), (uint8_t)cs,
                               0x7F, 0x80, 0x0A, 0x40, 0x00, 0x01};
            out.push_back(0xFE);
            uint16_t crc = 0;
            for (int i = 0; i < 16; ++i) { out.push_back(csd[i]); crc16_add(crc, csd[i]); }
            out.push_back(crc >> 8);
            out.push_back(crc & 0xFF);
            break;
        }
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
                dirty = true;
                ++wblk;
                wstate = wmulti ? 1 : 0;
                out.clear();
                out.push_back(0x05);
                for (int i = 0; i < busy; ++i) out.push_back(0x00);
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

    void step(bool cs_n, bool sclk, bool mosi) {
        if (out_now) { miso = 1; return; }
        stream();
        if (cs_n) {
            if (!last_cs_n) { bit = 0; cmd.clear(); wstate = 0; streaming = false; }
            miso = 1;
        } else {
            if (last_cs_n) { bit = 0; tx = 0xFF; miso = 1; }
            if (sclk && !last_sclk) {
                rx = (rx << 1) | (mosi ? 1 : 0);
                if (++bit == 8) { bit = 0; byte_received(rx); }
            }
            if (!sclk && last_sclk) {
                if (bit == 0) {
                    if (!out.empty()) { tx = out.front(); out.pop_front(); }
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
// PS/2 keyboard: sends scan codes (set 2), acks host commands

struct Ps2Kbd {
    std::deque<uint8_t> q;      // bytes to send
    int state = 0;              // 0 idle, 1 sending, 2 receiving
    int bitn = 0, phase = 0;
    long timer = 0;             // 25MHz clocks to the next half bit
    uint16_t frame = 0;
    uint8_t rxbyte = 0;
    bool clk = true, dat = true;
    bool host_clk_low = false, host_dat_low = false;
    long inhibit = 0;
    static const int HALF = 1000;   // 40us half period (12.5kHz)

    long now = 0;
    void cmd(uint8_t b) {
        fprintf(stderr, "%ld ms: keyboard got %02X\n", now / 25000, b);
        q.push_back(0xFA);
        if (b == 0xFF) q.push_back(0xAA);
        if (b == 0xF2) { q.push_back(0xAB); q.push_back(0x83); }
    }

    void step() {
        ++now;
        bool line_clk = clk && !host_clk_low;
        if (host_clk_low) { inhibit++; } else if (inhibit) {
            // host released the clock after holding it: a send request if data is low
            if (inhibit > 2000 && host_dat_low && state == 0) { state = 2; bitn = 0; phase = 0; timer = HALF; rxbyte = 0; }
            inhibit = 0;
        }
        (void)line_clk;
        if (state == 0) {
            clk = true; dat = true;
            if (!q.empty() && !host_clk_low) {
                uint8_t b = q.front(); q.pop_front();
                int par = 1; for (int i = 0; i < 8; ++i) par ^= (b >> i) & 1;
                frame = (1 << 10) | (par << 9) | (b << 1);    // start 0, data, parity, stop
                state = 1; bitn = 0; phase = 0; timer = HALF * 4;
            }
            return;
        }
        if (--timer > 0) return;
        timer = HALF;
        if (state == 1) {
            if (phase == 0) { dat = (frame >> bitn) & 1; clk = false; phase = 1; }
            else { clk = true; phase = 0; if (++bitn == 11) { state = 0; timer = HALF * 4; } }
        } else if (state == 2) {
            // device clocks the host's bits in: 8 data, parity, stop, then ack
            if (phase == 0) { clk = false; phase = 1;
                if (bitn >= 1 && bitn <= 8) rxbyte |= (host_dat_low ? 0 : 1) << (bitn - 1);
            } else { clk = true; phase = 0;
                if (++bitn == 11) { dat = false; }
                if (bitn == 12) { dat = true; state = 0; cmd(rxbyte); }
            }
        }
    }
};

// Scan codes for typing.  The BIOS switches the keyboard to set 1, which
// the model doesn't track: it simply sends set 1.  '|' is Enter, '~' is
// Ctrl+Alt+F12, '^' is Caps Lock, '@' is Alt, '`' is Esc, '%' is F5, '<' / '>' are
// Ctrl+Alt+Keypad - / +, '{' / '}' are up / down, '_' is Backspace.
static std::vector<uint8_t> scancodes(char c) {
    static const char *keys = "abcdefghijklmnopqrstuvwxyz1234567890 \r.\\-;";
    static const uint8_t codes[] = {0x1E,0x30,0x2E,0x20,0x12,0x21,0x22,0x23,0x17,0x24,0x25,0x26,0x32,
        0x31,0x18,0x19,0x10,0x13,0x1F,0x14,0x16,0x2F,0x11,0x2D,0x15,0x2C,
        0x02,0x03,0x04,0x05,0x06,0x07,0x08,0x09,0x0A,0x0B,0x39,0x1C,0x34,0x2B,0x0C,0x27};
    std::vector<uint8_t> v;
    if (c == '^') { v.push_back(0x3A); v.push_back(0xBA); return v; }   // Caps Lock
    if (c == '@') { v.push_back(0x38); v.push_back(0xB8); return v; }   // Alt
    if (c == '`') { v.push_back(0x01); v.push_back(0x81); return v; }   // Esc
    if (c == '%') { v.push_back(0x3F); v.push_back(0xBF); return v; }   // F5
    if (c == '{') { v.push_back(0x48); v.push_back(0xC8); return v; }   // up
    if (c == '}') { v.push_back(0x50); v.push_back(0xD0); return v; }   // down
    if (c == '_') { v.push_back(0x0E); v.push_back(0x8E); return v; }   // Backspace
    // as a person types: Ctrl+Alt+F12 still held / let go, Enter down / up, grey arrow down / up
    switch (c) {
    case '(': return {0x1D, 0x38, 0x58, 0xD8};
    case '!': return {0x1D, 0x38, 0xE0, 0x53, 0xE0, 0xD3, 0xB8, 0x9D};      // Ctrl+Alt+Del
    case ')': return {0xB8, 0x9D};
    case '[': return {0x1C};
    case ']': return {0x9C};
    case '=': return {0xE0, 0x50};
    case '+': return {0xE0, 0xD0};
    }
    if (c == '<' || c == '>') {
        uint8_t k = c == '<' ? 0x4A : 0x4E;
        for (uint8_t b : {(uint8_t)0x1D, (uint8_t)0x38, k, (uint8_t)(k | 0x80), (uint8_t)0xB8, (uint8_t)0x9D}) v.push_back(b);
        return v;
    }
    if (c == '~') {
        for (uint8_t k : {0x1D, 0x38, 0x58, 0xD8, 0xB8, 0x9D}) v.push_back(k);
        return v;
    }
    bool shift = false;
    if (c >= 'A' && c <= 'Z') { c = c - 'A' + 'a'; shift = true; }
    if (c == ':') { c = ';'; shift = true; }
    const char *p = strchr(keys, c);
    if (!p) return v;
    uint8_t code = codes[p - keys];
    if (shift) v.push_back(0x2A);
    v.push_back(code); v.push_back(code | 0x80);
    if (shift) v.push_back(0xAA);
    return v;
}

// ---------------------------------------------------------------------------

int main(int argc, char **argv) {
    int led_last = 0; long led_n = 0, led_at = 0;     // disk activity
    Verilated::commandArgs(argc, argv);
    const char *sd_path = nullptr, *ppm = nullptr, *wav = nullptr;
    double ms = 2000;
    int ppm_every = 0;
    bool text = false, trace_io = false;
    std::vector<std::pair<double, std::string>> keys;
    for (int i = 1; i < argc; ++i) {
        std::string a = argv[i];
        if (a == "--sd" && i + 1 < argc) sd_path = argv[++i];
        else if (a == "--ms" && i + 1 < argc) ms = atof(argv[++i]);
        else if (a == "--ppm" && i + 1 < argc) ppm = argv[++i];
        else if (a == "--ppm-every" && i + 1 < argc) ppm_every = atoi(argv[++i]);
        else if (a == "--wav" && i + 1 < argc) wav = argv[++i];
        else if (a == "--text") text = true;
        else if (a == "--trace-io") trace_io = true;
        else if (a == "--keys" && i + 1 < argc) {
            std::string s = argv[++i];
            size_t p = 0;
            while (p < s.size()) {
                size_t c = s.find(':', p), e = s.find(',', c);
                if (e == std::string::npos) e = s.size();
                keys.push_back({atof(s.substr(p, c - p).c_str()), s.substr(c + 1, e - c - 1)});
                p = e + 1;
            }
        }
    }
    long trace_mem = 0, trace_from = 0;
    for (int i = 1; i < argc; ++i) {
        if (std::string(argv[i]) == "--trace-mem" && i + 1 < argc) trace_mem = atol(argv[i + 1]);
        if (std::string(argv[i]) == "--trace-from" && i + 1 < argc) trace_from = atol(argv[i + 1]);
    }

    SdCard sd;
    if (sd_path && !sd.load(sd_path)) { fprintf(stderr, "can't read %s\n", sd_path); return 1; }

    double out_from = 1e9, out_to = 1e9;
    if (const char *e = getenv("SDOUT")) sscanf(e, "%lf,%lf", &out_from, &out_to);

    std::vector<uint8_t> sram(512 * 1024);
    srand(12345);
    for (auto &b : sram) b = rand();

    Ps2Kbd kbd;
    auto *top = new Vpcxt_phoenix;
    top->clk = 0; top->mclk = 0; top->reset = 1;
    top->sd_miso = 1;
    top->ps2_clk_i = 1; top->ps2_data_i = 1;
    top->joy = 0;
    top->eval();

    std::vector<uint8_t> frame(640 * 480 * 3);
    int x = 0, y = -1, frames = 0;
    bool last_blank = true, last_vs = true;
    FILE *wf = nullptr;
    long wav_samples = 0;
    if (wav) { wf = fopen(wav, "wb"); uint8_t h[44] = {0}; fwrite(h, 1, 44, wf); }
    long clocks = (long)(ms * 25000.0);
    size_t key_i = 0;
    int last_creq = 0;

    for (long t = 0; t < clocks * 4; ++t) {
        bool rise25 = (t & 3) == 0, fall25 = (t & 3) == 2;
        top->mclk = 1;
        if (rise25) top->clk = 1;
        if (t == 2500 * 4) top->reset = 0;
        top->eval();
        // SRAM
        uint32_t a = top->sram_addr & 0x7FFFF;
        if (!top->sram_we_n && top->sram_doe) sram[a] = top->sram_dout;
        top->sram_din = (!top->sram_oe_n && top->sram_we_n) ? sram[a] : 0xFF;
        if (rise25) {
            long c = t / 4;
            if (c % 25000 == 0) sd.remove(c / 25000 >= out_from && c / 25000 < out_to);
            sd.step(top->sd_cs_n, top->sd_sclk, top->sd_mosi);
            if (top->led != led_last) { led_last = top->led; ++led_n; led_at = c; }
            top->sd_miso = sd.miso;
            kbd.host_clk_low = top->ps2_clk_low;
            kbd.host_dat_low = top->ps2_data_low;
            kbd.step();
            top->ps2_clk_i = kbd.clk && !top->ps2_clk_low;
            top->ps2_data_i = kbd.dat && !top->ps2_data_low;
            while (key_i < keys.size() && c >= (long)(keys[key_i].first * 25000)) {
                for (char ch : keys[key_i].second)
                    for (uint8_t sc : scancodes(ch == '|' ? '\r' : ch)) kbd.q.push_back(sc);
                ++key_i;
            }
#ifdef TB_DEBUG
            auto *r = top->rootp;
            if (trace_mem > 0 && c >= trace_from && r->pcxt_phoenix__DOT__cache__DOT__c_req != last_creq) {
                fprintf(stderr, "%8ld MISS %s\n", c, r->pcxt_phoenix__DOT__cache__DOT__c_flush ? "flush" : "");
            }
            last_creq = r->pcxt_phoenix__DOT__cache__DOT__c_req;
            if (trace_io && r->pcxt_phoenix__DOT__io_rd && (r->pcxt_phoenix__DOT__PORT_ADDR & 0xfffb) == 0x60)
                fprintf(stderr, "%8ld IN  %04x %02x\n", c, r->pcxt_phoenix__DOT__PORT_ADDR, r->pcxt_phoenix__DOT__PORT_IN & 0xff);
            if (trace_io && r->pcxt_phoenix__DOT__io_wr)
                fprintf(stderr, "%8ld OUT %04x %04x\n", c, r->pcxt_phoenix__DOT__PORT_ADDR, r->pcxt_phoenix__DOT__CPU_DOUT);
            if (trace_mem > 0 && c >= trace_from && r->pcxt_phoenix__DOT__MREQ && r->pcxt_phoenix__DOT__CE) {
                fprintf(stderr, "%8ld MEM %05x %s\n", c, (r->pcxt_phoenix__DOT__ADDR & 0xfffff), r->pcxt_phoenix__DOT__WR ? "W" : "R");
                --trace_mem;
            }
#endif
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
                int16_t s = top->audio;
                fwrite(&s, 2, 1, wf);
                ++wav_samples;
            }
            if (c % 2500000 == 0)
                fprintf(stderr, "%ld ms, %d frames, sd reads %ld writes %ld\n", c / 25000, frames, sd.reads, sd.writes);
        }
        top->eval();
        top->mclk = 0;
        if (fall25) top->clk = 0;
        top->eval();
    }

    if (ppm) {
        char name[256];
        snprintf(name, sizeof name, "%slast.ppm", ppm);
        FILE *f = fopen(name, "wb");
        fprintf(f, "P6 640 480 255\n");
        fwrite(frame.data(), 1, frame.size(), f);
        fclose(f);
    }
    if (wf) {
        uint32_t data = wav_samples * 2;
        uint8_t h[44] = {'R','I','F','F'};
        uint32_t v = 36 + data; memcpy(h + 4, &v, 4);
        memcpy(h + 8, "WAVEfmt ", 8);
        v = 16; memcpy(h + 16, &v, 4);
        uint16_t w = 1; memcpy(h + 20, &w, 2); memcpy(h + 22, &w, 2);
        v = 48077; memcpy(h + 24, &v, 4);
        v = 48077 * 2; memcpy(h + 28, &v, 4);
        w = 2; memcpy(h + 32, &w, 2);
        w = 16; memcpy(h + 34, &w, 2);
        memcpy(h + 36, "data", 4); memcpy(h + 40, &data, 4);
        fseek(wf, 0, SEEK_SET); fwrite(h, 1, 44, wf); fclose(wf);
    }
    if (text) {
        for (int r = 0; r < 25; ++r) {
            std::string line;
            for (int c = 0; c < 80; ++c) {
                uint8_t ch = sram[0x78000 + (r * 80 + c) * 2];
                line += (ch >= 32 && ch < 127) ? (char)ch : (ch == 0 ? ' ' : '.');
            }
            while (!line.empty() && line.back() == ' ') line.pop_back();
            printf("|%s\n", line.c_str());
        }
    }
    fprintf(stderr, "done: %d frames, sd reads %ld writes %ld\n", frames, sd.reads, sd.writes);
    fprintf(stderr, "disk activity (LED): %ld changes, now %s, since %ld ms\n", led_n, led_last ? "ON" : "off", (long)(led_at / 25000));
    delete top;
    return 0;
}
