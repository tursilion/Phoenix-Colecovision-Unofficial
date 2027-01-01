# HDMI: "no picture on some TVs" notes

Status 2026-12-27: **parked until we have more information.** No code changed, nothing tested on hardware.
Reports so far give no TV models, symptoms or board batch.

## Known facts
- revA0 owners had the problem **before** the current cores, when cores used `TMDS_33` (reported by Tursi).
  So going back to `TMDS_33` probably won't solve it.
- Keep `LVDS_33` for all cores: a deliberate choice as the most likely to work on both batches.
  `TMDS_33` is expected to give no picture on the 2nd batch.

| | revA0 (1st batch) | 2nd batch |
|---|---|---|
| HDMI path | FPGA pins direct to connector, via TPD12S521 (ESD only) | level shifter, apparently AC-coupled |
| Original service core | `TMDS_33` | `LVDS_33` |

- Evidence: `DOCs/FPGACV_mini6.pdf` video page (March 2019; not labelled revA0, matched by date);
  commits `dab3829` (AC coupled signals) and `2164da1` (new LVDS level-shifter);
  `gameMenus/service/human notes.txt` (bitstream comparison).
- Missing: 2nd batch schematic and level shifter part number.
- On the schematic the TV's ID (EDID) and hot-plug lines don't reach the FPGA, so it can't detect the display type.

## Suspects in our code (from reading it; unproven)
1. **Short lines:** `rtl/f18a/f18a_vga_cont_640_60.vhd` has `HMAX = 795` = 796 pixels per line, standard is 800.
   There since Aug 2019 (`f844691`, 793 before that), so it predates the current cores. Affects Coleco and
   probably the other F18A cores (Adam, MSX, NABU, TI-99); most others use 800.
   Careful: `f18a_counters.vhd` depends on it, and 800 drops 59.8 Hz to 59.5 Hz.
2. **Video mode not declared:** `rtl/HDMI/hdmidataencoder.v` sends VIC 0; 640x480p60 is VIC 1 (fix the checksum too).
   C64 and Atari 800 have their own copies with proper codes (2 / 17).
3. **Vsync position:** vsync changes at pixel 0; CEA-861 has it change at the start of hsync (pixel 656).
4. **Audio always on:** some DVI monitors show nothing when audio packets are mixed in (emard's readme).
5. **Signal level:** `LVDS_33` into a direct connection (revA0) is off-spec, but see the first fact above.

## Questions for affected members
- Board batch? TV model? No signal, flicker, or picture without sound?
- Does NES (800-pixel lines) work where Coleco (796) fails?
- Do C64 / Atari 800 (720x480, mode declared) work where NES fails?
- Does an HDMI switch or powered splitter in between help? If so, suspect signal level.

## Test builds to try (not built)
1. `LVDS_33` + fixes 1-3.
2. Same, with `I_AUDIO_ENABLE => '0'`.
3. Low priority, revA0 only: current core with `TMDS_33`.

## Where the HDMI code came from
- Original: https://github.com/fintros/hdmi-audio (Alexey Spirkov; last commit March 2016, no TV fixes),
  based on https://github.com/charcole/NeoGeoHDMI
- Fork: https://github.com/emard/hdmi-audio (Nov 2016; audio enable input)
- Possible reference or replacement: https://github.com/hdl-util/hdmi (active, MIT/Apache; has vsync alignment
  and control-period fixes). Alexey's fork of it, https://github.com/fintros/hdmi, has no TV-related fixes.
