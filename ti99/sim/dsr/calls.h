// The calls: random ones, on two disks and an empty drive
static Card card;
static int sizes[2];
static std::map<int, int> hist;
static int compareDisks() {
    int bad = 0;
    for (int d = 0; d < 2; ++d) {
        Bytes o = Card::get(card, nw.card, d ? "DSK2.DSK" : "DSK1.DSK", sizes[d]);
        if (!sameDisk(d ? dB : dA, o)) bad = 1;
    }
    return bad;
}
// Is a disk of ours sound?  0 = yes
static int unsound(const Bytes &d) {
    std::vector<int> use(1600); std::string last;
    auto bad = [&](const char *t, int s) { printf("%s: our disk: %s, sector %d\n", what.c_str(), t, s); return 1; };
    int n = d.size() / 256; bool end = false;
    use[0] = use[1] = 1;
    for (int f = 0; f < 128; ++f) {
        int s = d[256 + f * 2] << 8 | d[257 + f * 2];
        if (!s) { end = true; continue; }
        if (end) return bad("the directory has a hole", 1);
        if (s >= n || use[s]++) return bad("FDR", s);
        const uint8_t *p = &d[s * 256];
        std::string name(p, p + 10);
        if (name <= last) return bad("the names aren't in order", s);
        last = name;
        int k = 0; bool over = false;
        for (int c = 28; c < 256; c += 3) {
            int a = p[c] | (p[c + 1] & 15) << 8, l = p[c + 1] >> 4 | p[c + 2] << 4;
            if (!a) { over = true; if (l) return bad("run", s); continue; }
            if (over || l < k) return bad("runs", s);
            for (; k <= l; ++k, ++a) if (a >= n || use[a]++) return bad("used twice", a);
        }
        if (k != (p[14] << 8 | p[15])) return bad("the FDR's count", s);
        int rec = p[18] | p[19] << 8;
        if (p[12] & 0x80 ? rec > k : p[13] && rec > k * p[13]) return bad("the FDR's records", s);
    }
    for (int i = 0; i < n; ++i) if (use[i] != (d[56 + i / 8] >> (i & 7) & 1)) return bad("the bitmap", i);
    return 0;
}
static Bytes ours(int d) { return Card::get(card, nw.card, d == 2 ? "DSK2.DSK" : "DSK1.DSK", sizes[d - 1]); }
static int broken;
// 1 = the disk was full for only one: TI's doesn't find the last few sectors
static int fullDiffers(int d) {
    int a = ti.vdp.ram[PAB + 1] >> 5, b = nw.vdp.ram[PAB + 1] >> 5;
    if (a == b || d == 3 || (a != 4 && b != 4)) return 0;
    if (b == 4 && freeSpots(ours(d))) return 0;
    // ours must be sound all the same (and what became of TI's)
    printf("full for %s: %s; free sectors TI's %d, ours %d\n", b != 4 ? "TI's only" : "ours only", what.c_str(), freeSpots(d == 2 ? dB : dA), freeSpots(ours(d)));
    if (b == 4 && getenv("SMALL")) {              // TI's has written it all once the file is closed
        for (Base *m : {(Base *)&ti, (Base *)&nw}) m->vdp.ram[PAB] = 1, m->vdp.ram[PAB + 1] &= 31;
        std::string n; int l = ti.vdp.ram[PAB + 9]; n.assign((char *)ti.vdp.ram + PAB + 10, l); n = n.substr(0, n.find('.'));
        for (Base *m : {(Base *)&ti, (Base *)&nw}) m->w16(0x54, n.size()), m->w16(0x56, PAB + 10 + n.size());
        both(8, n); printf("  closed: errors %02X, ours %02X\n", ti.vdp.ram[PAB + 1], nw.vdp.ram[PAB + 1]);
        bool v = verbose; verbose = true; sameDisk(d == 2 ? dB : dA, ours(d)); verbose = v;
    }
    if (unsound(ours(d))) { puts("OURS IS BROKEN"); broken = 1; }
    return ++hist[104], 1;
}
// After such a save: is all of it there on ours?
static void readBack(Pab q, const Bytes &want) {
    std::string n = q.dev + q.rest;
    uint8_t h[10] = {5, 0, 0x20, 0, 0, 0, 0x10, 0, 0, (uint8_t)n.size()};
    memcpy(nw.vdp.ram + PAB, h, 10); memcpy(nw.vdp.ram + PAB + 10, n.data(), n.size()); memset(nw.vdp.ram + 0x2000, 0, 0x1000);
    nw.w16(0x54, q.dev.size()); nw.w16(0x56, PAB + 10 + q.dev.size());
    nw.call(find(nw, 8, q.dev, false));
    bool ok = !(nw.vdp.ram[PAB + 1] >> 5) && !memcmp(nw.vdp.ram + 0x2000, want.data(), want.size());
    printf("  read back %zu bytes: %s\n", want.size(), ok ? "good" : "WRONG"); if (!ok) broken = 1;
}
static Bytes some(int n) { Bytes b(n); for (auto &x : b) x = rng(); return b; }

// >11, format: ours alone (TI's works the controller chip).  A disk of the
// tracks, sides and density asked for, or as much as the image has room for
static int format(int d) {
    static const int T[][3] = {{40, 1, 1}, {40, 2, 1}, {40, 1, 2}, {40, 2, 2}, {35, 1, 1}};
    const int *t = T[rnd(5)];
    Bytes before[2] = {ours(1), ours(2)};
    int want = t[0] * t[1] * (t[2] == 2 ? 18 : 9);
    if (d < 3) want = std::min(want, sizes[d - 1] / 256);
    nw.w16(0x4C, d << 8 | t[0]); nw.w16(0x50, t[2] << 8 | t[1]); nw.w16(0x4A, 0x1234);
    nw.call(find(nw, 10, "\x11", false));
    ++hist[0x11];
    int e = nw.r16(0x50) >> 8, bad = 0;
    if ((e != 0) != (d == 3)) bad = 1;
    if (!e && nw.r16(0x4A) != want) bad = 1;
    for (int k = 1; k <= 2; ++k) {
        Bytes now = ours(k), &b = before[k - 1];
        if (k == d) std::fill(b.begin(), b.begin() + want * 256, 0xE5);
        if (now != b) bad = 2;
    }
    if (bad) printf("format drive %d, %dx%d density %d: error %02X, %d sectors, wanted %d%s\n", d, t[0], t[1], t[2], e, nw.r16(0x4A), want, bad == 2 ? ", disks wrong" : "");
    return bad;
}
// One round: until the calls are done, or an error closes a file that was
// written to: TI's then forgets what it hasn't written yet (its FDR), ours
// doesn't.
static long total;
static int round_(long calls, int seed) {
    static const int S[] = {360, 720, 400, 1440, 1600, 60};
    int a = S[seed % 6], b = S[(seed / 6 + 1) % 6];
    if (getenv("SMALL")) { a = 44 + seed % 5 * 4; b = 48 + seed % 7 * 4; }     // full most of the time
    card = Card();
    dA = blank("DISKA", a); dB = blank("B", b); sizes[0] = dA.size(); sizes[1] = dB.size();
    card.add("994AROM.BIN", Bytes(8192, 1), 0, 0); card.add("994AGROM.BIN", Bytes(24576, 2), 0, 0);
    card.add("DSK1.DSK", dA, 0, 0); card.add("DSK2.DSK", dB, 0, 12);
    nw.card = card.b;
    ti.disk[1] = &dA; ti.disk[2] = &dB;
    nw.keys.clear();                    // 1, D, ENTER: DSK1.DSK; 2, D, ENTER: DSK2.DSK; ESC
    for (int k : {0x16, 0x23, 0x5A, 0x1E, 0x23, 0x5A, 0x76}) for (int c : {k, 0xF0, k}) nw.keys.push_back(c);
    nw.out = nw.ov = true; nw.why = 4; nw.polls = 0; nw.w0 = nw.w1 = 0; nw.romon = false;
    nw.power();
    for (Base *m : {(Base *)&ti, (Base *)&nw}) { memset(m->pad, 0, 256); memset(m->vdp.ram, 0x33, 0x4000); m->w16(0x70, 0x3FFF); }
    what = "power-up";
    int bad = both(4, "");
    if (ti.r16(0x70) != nw.r16(0x70)) { printf("8370 %04X, ours %04X\n", ti.r16(0x70), nw.r16(0x70)); bad = 1; }
    bad |= sameVdp(ti.r16(0x70) + 1, 5);
    if (getenv("LOADT")) {              // which sizes are too big for the room there is?
        for (int size : {1, 100, 255, 256, 257, 511, 512, 513, 767, 768, 2550}) {
            Pab q; q.dev = "DSK1"; q.rest = ".T"; q.buf = 0x2000; q.len = q.count = q.fl = 0; q.op = 6; q.rec = size; uint8_t o[10]; pabCall(q, some(size), o);
            q.op = 5; std::string t[2];
            for (int k = 0; k < size + 600; ++k) { q.rec = k; for (Base *m : {(Base *)&ti, (Base *)&nw}) (void)m; freopen("/dev/null", "w", stdout); pabCall(q, {}, o); freopen("/dev/stderr", "w", stdout);
                t[0] += "01"[!(ti.vdp.ram[PAB + 1] >> 5)]; t[1] += "01"[!(nw.vdp.ram[PAB + 1] >> 5)]; }
            for (int x = 0; x < 2; ++x) { fprintf(stderr, "size %d %s accepts:", size, x ? "ours" : "TI's"); for (size_t i = 0, j; i < t[x].size(); i = j) { for (j = i; j < t[x].size() && t[x][j] == t[x][i]; ++j); if (t[x][i] == '1') fprintf(stderr, " %zu-%zu", i, j - 1); } fprintf(stderr, "\n"); }
        }
        exit(0);
    }
    static const char *names[] = {"A", "FILE1", "FILE2", "LONGNAME10", "Z-9", "B", "MM", "Q", "W", "XYZ"};
    static const char *odd[] = {"TOOLONGNAME", "", "A B", "A.B"};
    std::map<std::string, uint8_t> openAs;      // name -> flags
    std::set<std::string> dirty;
    bool over = false;
    long n;
    for (n = 0; !over && n < calls && !bad; ++n) {
        int dn = rnd(40) ? 1 + rnd(2) : 3, r = rnd(100);
        if (openAs.empty() && rnd(4) == 0) r = 90 + rnd(10);
        if (getenv("SMALL") && rnd(2)) r = 60 + rnd(10);       // save
        Pab q; q.dev = "DSK" + std::to_string(dn); q.rest = std::string(".") + (rnd(60) ? names[rnd(10)] : odd[rnd(4)]);
        std::string key = std::to_string(dn) + q.rest;
        if (rnd(12) == 0) { q.dev = "DSK"; q.rest = (dn == 1 ? ".DISKA" : dn == 2 ? ".B" : ".NONE") + q.rest; }
        q.buf = 0x1100; q.len = 0; q.count = 0; q.rec = 0; q.fl = 0;
        uint8_t out[10];
        
        bool isOpen = openAs.count(key);
        if (!isOpen && openAs.size() && rnd(3)) {       // mostly the open ones
            auto it = openAs.begin(); std::advance(it, rnd(openAs.size()));
            key = it->first; q.dev = "DSK" + key.substr(0, 1); q.rest = key.substr(1); isOpen = true; dn = key[0] - '0';
        }
        if (q.rest == "." ) {                           // the catalog
            q.op = 0; q.fl = rnd(8) ? 0x0C | rnd(2) : rnd(32); q.len = rnd(4) ? rnd(2) * 38 : rnd(256);
            bad |= pabCall(q, {}, out);
            if (!(out[1] >> 5)) {
                int seq = rnd(2);
                for (int i = 0; i < 20 && !bad; ++i) {
                    q.op = 2; q.rec = seq ? i : rnd(128);     // (more: TI's reports 5 or 6)
                    q.len = 38; bad |= pabCall(q, {}, out);
                    if (openAs.empty()) bad |= sameVdp(0x1100, 38);
                }
                q.op = 1; bad |= pabCall(q, {}, out);
                if (q.op != 1) { q.op = 1; bad |= pabCall(q, {}, out); }
            }
            continue;
        }
        if (isOpen && r < 88) {
            uint8_t f = openAs[key];
            q.fl = f; q.len = rnd(256);
            int k = rnd(20);
            int cnt = 1 + rnd(rnd(3) ? 4 : 30);
            q.op = k < 9 ? 3 : k < 17 ? 2 : k == 17 ? 4 : k == 18 ? 1 : 9;
            if ((f & 6) == 4 && q.op == 3 && rnd(9)) q.op = 2;
            if ((f & 2) && q.op == 2 && rnd(9)) q.op = 3;
            if ((f & 2) && q.op == 2 && dirty.count(key)) q.op = 3;
            if (q.op == 1 || q.op == 4 || q.op == 9) cnt = 1;
            q.rec = rnd(3) ? rnd(12) : rnd(200);
            if (getenv("SMALL") && !(f & 0x10) && rnd(4) == 0) q.rec = 240 + rnd(300);
            uint8_t rl = 0;
            for (int i = 0; i < cnt && !bad; ++i) {
                q.count = f & 0x10 ? rnd(rnd(4) ? 81 : 254) : 0;
                Bytes d = q.op == 3 ? some(256) : Bytes();
                ++hist[q.op];
                bad |= pabCall(q, d, out);
                if (fullDiffers(dn)) { bad = 0; over = true; break; }
                if (q.op == 2 && !(out[1] >> 5)) {
                    // a record never written has different rubbish
                    if (f & 0x10) bad |= sameVdp(0x1100, out[5]);
                }
                q.rec = out[6] << 8 | out[7];
                if (out[1] >> 5) { ++hist[100 + (out[1] >> 5)]; openAs.erase(key); over = dirty.count(key); break; }
                if (q.op == 3) dirty.insert(key);
                if (q.op == 1) openAs.erase(key);
            }
            (void)rl;
        } else if (r < 60 || (isOpen && r < 92)) {      // open
            q.op = 0; q.fl = rnd(32);
            if ((q.fl & 6) == 6 && rnd(5)) q.fl |= 0x10;
            q.len = rnd(3) ? 0 : (rnd(2) ? 80 : rnd(256)); q.rec = rnd(6) ? 0 : rnd(100);
            if (rnd(3)) { q.fl = (q.fl & 7) | 0x10; if (q.len > 1) q.len = 80; }
            if (getenv("SMALL") && rnd(4) == 0) q.len = 1, q.fl &= 0x0F;    // 256 in a sector
            ++hist[0];
            bad |= pabCall(q, {}, out);
            if (fullDiffers(dn)) { bad = 0; over = true; break; }
            if (!(out[1] >> 5)) { openAs[key] = q.fl; dirty.erase(key); if ((q.fl & 6) == 2 || (q.fl & 6) == 0) dirty.insert(key); } else ++hist[100 + (out[1] >> 5)];
        } else if (r < 70) {                            // save, load
            int len = rnd(3) ? rnd(3000) : 256 * rnd(8);
            if (!len) continue;     // (0 bytes: TI's fills the disk)
            q.buf = 0x2000; q.rec = len; q.op = 6; ++hist[6];
            if (isOpen) continue;
            Bytes data = some(len);
            bad |= pabCall(q, data, out);
            if (fullDiffers(dn)) { if (!(nw.vdp.ram[PAB + 1] >> 5)) readBack(q, data); bad = 0; over = true; break; }
            // (full for both: TI's may stop a sector sooner, so the disks differ from here on)
            if (getenv("SMALL") && out[1] >> 5 == 4) { if (dn < 3) bad |= unsound(ours(dn)); ++hist[104]; over = true; break; }
            if (rnd(2)) { q.op = 5; q.rec = rnd(4) ? 0x1000 : rnd(3000) | 1;  // (n * 256: TI's refuses some that fit)
                bad |= pabCall(q, {}, out); if (!(out[1] >> 5)) bad |= sameVdp(0x2000, len); }
        } else if (r < 74) {
            q.op = 5; q.buf = 0x2000; q.rec = 0x1000; ++hist[5]; bad |= pabCall(q, {}, out);
            if (!(out[1] >> 5)) bad |= sameVdp(0x2000, 256);
        } else if (r < 80) {
            if (isOpen && rnd(4)) continue;
            q.op = 7; ++hist[7]; bad |= pabCall(q, {}, out); if (!(out[1] >> 5)) openAs.erase(key);
        } else if (r < 84) { q.op = 9; ++hist[9]; bad |= pabCall(q, {}, out); }
        else if (r < 85) { q.op = rnd(3) ? 8 : 1 + rnd(4);
            if (q.op == 8 && q.dev == "DSK") q.op = 1 + rnd(4);   // (TI's: no error, a stray flag bit)
            ++hist[8]; bad |= pabCall(q, {}, out); }
        else if (r < 90) {                              // protection
            name10(0x1200, names[rnd(10)]);
            bad |= sub(0x12, {{0x4C, dn << 8 | (rnd(3) ? 0 : 0xFF)}, {0x4E, 0x1200}, {0x50, 0}}, "protect"); ++hist[0x12];
        } else if (r < 94) {
            if (openAs.size()) continue;
            name10(0x1200, names[rnd(10)]); name10(0x1210, names[rnd(10)]);
            bad |= sub(0x13, {{0x4C, dn << 8}, {0x4E, 0x1200}, {0x50, 0x1210}}, "rename"); ++hist[0x13];
            if (ti.r16(0x50) >> 8) over = true;         // TI's may leave the new name "open"
        } else if (r < 98) {                            // direct
            if (openAs.size()) continue;
            int in = rnd(3) != 0, cnt = rnd(3) * rnd(6), first = rnd(6);
            if (!in && cnt) first = 0;                  // (sectors never written have different rubbish)
            Bytes x = some(5 * 256 + 1);                // records that make sense to op 2
            for (size_t i = 0; i < x.size(); ++i) if (i % 256 % 51 == 0) x[i] = i % 256 == 255 ? 0xFF : 50;
            for (Base *m : {(Base *)&ti, (Base *)&nw}) memcpy(m->vdp.ram + 0x2000, x.data(), x.size());
            name10(0x1200, names[rnd(10)]);
            std::map<int, int> w = {{0x4C, dn << 8 | cnt}, {0x4E, 0x1200}, {0x50, 0x2000}, {0x20, 0x2000}, {0x22, first}, {0x24, 0}, {0x26, 0}, {0x28, 0}};
            if (!in && !cnt) { w[0x24] = rnd(2) ? 0x0100 : 0x8003; w[0x26] = rnd(256) << 8 | 80; w[0x28] = first << 8; if (w[0x24] == 0x0100) w[0x26] &= 0xFF00, w[0x28] = 0; }
            bad |= sub(in ? 0x14 : 0x15, w, in ? "direct in" : "direct out"); ++hist[in ? 0x14 : 0x15];
            if (!in && !cnt && first && !bad && !ti.r16(0x50)) {  // give it contents
                w[0x4C] = dn << 8 | first; w[0x22] = 0; bad |= sub(0x15, w, "direct out, new");
            }
            for (int i = 0x20; i < 0x2A; i += 2)
                if (!bad && ti.r16(i) != nw.r16(i)) { printf("%s: 83%02X %04X, ours %04X\n", what.c_str(), i, ti.r16(i), nw.r16(i)); bad = 1; }
            if (!bad && in && cnt && !ti.r16(0x50) && ti.r16(0x4C) != nw.r16(0x4C)) { printf("%s: 834C %04X, ours %04X\n", what.c_str(), ti.r16(0x4C), nw.r16(0x4C)); bad = 1; }
        } else if (r < 99) {                            // a sector
            if (openAs.size()) continue;
            int s = rnd(8) ? rnd(60) : rnd(2000);
            bad |= sub(0x10, {{0x4C, dn << 8 | 1}, {0x4E, 0x2000}, {0x50, s}}, "sector"); ++hist[0x10];
            if (!bad && ti.r16(0x4A) != nw.r16(0x4A)) { printf("834A %04X, ours %04X\n", ti.r16(0x4A), nw.r16(0x4A)); bad = 1; }
            if (!bad && !ti.r16(0x50) && s < 2) bad |= sameVdp(0x2000, 256);
        } else {
            if (openAs.size()) continue;
            int k = 1 + rnd(9);
            bad |= sub(0x16, {{0x4C, k << 8}, {0x50, 0}}, "files"); ++hist[0x16];
            if (!bad && ti.r16(0x70) != nw.r16(0x70)) { printf("files %d: 8370 %04X, ours %04X\n", k, ti.r16(0x70), nw.r16(0x70)); bad = 1; }
            if (!bad) bad |= sameVdp(ti.r16(0x70) + 1, 5);
        }
        if (getenv("FDR")) { Bytes o = Card::get(card, nw.card, "DSK2.DSK", sizes[1]);
            for (int f = 0; f < 127; ++f) { int s = o[256 + f * 2] << 8 | o[257 + f * 2]; if (!s) break;
                if (!memcmp(&o[s * 256], getenv("FDR"), strlen(getenv("FDR")))) { printf("   ours"); for (int i = 12; i < 34; ++i) printf(" %02X", o[s * 256 + i]); puts(""); } } }
        for (int d = 1; d <= 2; ++d) bad |= unsound(ours(d));
        bad |= broken;
        if (getenv("SMALL") && openAs.empty() && !over) {   // sectors that TI's lost: used, but by no file
            const Bytes &t = dn == 2 ? dB : dA; int m = t.size() / 256, lost = 0; std::vector<int> u(1600); u[0] = u[1] = 1;
            for (int f = 0; f < 127; ++f) { int s = t[256 + f * 2] << 8 | t[257 + f * 2]; if (!s) break; u[s] = 1; int k = 0;
                for (int c = 28; c < 256; c += 3) { const uint8_t *p = &t[s * 256 + c]; int a = p[0] | (p[1] & 15) << 8, l = p[1] >> 4 | p[2] << 4; if (!a) break; for (; k <= l; ++k) u[a++] = 1; } }
            for (int i = 0; i < m; ++i) lost += (t[56 + i / 8] >> (i & 7) & 1) && !u[i];
            if (lost && q.op == 6) printf("TI's lost %d sectors: %s -> error %d\n", lost, what.c_str(), ti.vdp.ram[PAB + 1] >> 5);
        }
        // TI's writes back later: compare when all is closed
        if (!bad && !over && openAs.empty()) bad |= compareDisks();
    }
    if (!bad) bad = format(1 + rnd(3));
    total += n;
    if (verbose && bad) puts("this round's calls end here");
    return bad;
}
static int run(long calls, int seed) {
    int bad = 0, rounds = 0;
    while (!bad && total < calls) { bad = round_(calls - total, seed + rounds * 7); ++rounds; }
    printf("seed %d: %ld calls in %d rounds, SD %ld reads %ld writes, lowest stack %04X%s\n",
           seed, total, rounds, nw.reads, nw.writes, nw.lowsp, bad ? "  DIFFERENT" : "  same");
    if (verbose || seed == 1 || getenv("SMALL")) { for (auto &h : hist) printf(h.first >= 100 ? " err%d:%d" : " %02X:%d", h.first >= 100 ? h.first - 100 : h.first, h.second); puts(""); }
    return bad;
}
