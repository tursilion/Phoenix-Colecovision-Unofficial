# Vectrex for the Phoenix

The core simulates the beam, not lines: every 54 MHz clock the analog
voltages move, and the beam adds light to a frame buffer where it is. A C++
model (`sim/tb.cpp`) came first, to settle how that should be done.

Status (2026-12-26): finished; runs on hardware, with the SD card loader and the analog
stick (Hyperchase).

## SD card
FAT16 or FAT32, cartridges as `.VEC`, `.BIN` or `.GAM` anywhere on the card, up to
64K (over 32K, PB6 is the bank) and 200 entries a folder. Stick: move, left/right
page; button 4 opens, 1 goes back (or tries the card again). Mine Storm needs no
card. Reset restarts the game; held for a second it returns to the menu.

## The core
- `rtl/vectrex_analog.v` DAC, hold capacitors, switches, integrators, deflection
- `rtl/vectrex_beam.v` light into pixels, frame buffer, SRAM, picture (576p50)
- `rtl/vectrex_phoenix.v` 6809, 6522, sound, sticks; clock plan at its top
- `rtl/vectrex_phoenix_top.vhd` clocks, controllers, HDMI
- `rtl/gen_tables.py` brightness, fading and light tables
- `rtl/vectrex_sd.v`, `loader/` SD card port and the menu: 6809 C (gcc6809 from Vide)
  that draws with the system ROM. Never print a single character with the ROM's
  Print_Str: its spacing count wraps, which takes 10 ms and misplaces it.
- `build/` `make` gives `CORE25.PHX`

Controls: buttons 1-4 = SNES Y X B A or ColecoVision keypad 1-4 (left fire =
4, right fire = 3). SNES Select or ColecoVision `*` switches the stick between
digital and analog (sweeps to the end in 0.75 s, and back when released).

The picture has a sharp spot with a faint glow, chosen by the user on hardware
from four (`look` in `vectrex_beam.v`; 3 is the model's softer one).

Brightness and fading are tables (`rtl/gen_tables.py`): SOFT holds bright lines
back, BRIGHT is the overall brightness, FADE is the light by display frames since a
pixel was drawn. Comparing with
the model (`cmp_pics.py`) needs `gen_tables.py model` and `-look 3`; run
`gen_tables.py` again afterwards.

Power-up RAM: the system ROM never sets its random seed (C87D-C87F), it only
increments the first byte, so a Vectrex relies on the RAM's random contents at
power-on. With zeros, Mine Storm puts nearly all mines of the first two or three
fields on the right (seen on hardware). The core fills the RAM once at power-on
from a hash of the whole SRAM (0.35 s). The simulation reads 256 bytes only.

Tests, in `sim/`: `make core beam` (Verilator).
- `obj_core/Vvectrex_phoenix -ms 1000 -pins out/core.rec -o out/c` runs the whole
  core; `cmp_pins.py model.rec out/core.rec` compares its chips' pins with a
  recording of the model made from reset (`-s 0.1 -rec`): they must be equal.
- `obj_beam/Vbeam_test -play out/sweep.rec -ms 170 -o out/h` replays a recording
  through the analog and beam Verilog; `cmp_pics.py` compares its picture with
  the model's from the same recording and the same parameters.
- `make boot out/sd16.img out/sd32.img`, then `obj_boot/Vvectrex_phoenix -sd out/sd16.img
  -ms 1000 -o out/b` runs the loader (`-b`, `-reset`, `-dump`: top of `tb_core.cpp`).
- `make stick` checks the analog sweep in all eight directions.
- `-snd f` stores the sound. The start-up tune begins 5.2 s after reset, not on
  the VECTREX screen; its first note is 294 Hz.

Results: 17.5 s from reset, 709,401 pin changes, all equal to the model in value
and time. Pictures of five scenes: 1.5-3.1 of 255 rms from the model's.

## The model

- `rtl/mc6809is.v` cycle-accurate 6809 (Greg Miller, copied from `williams/`;
  alone 3,735-4,256 LUTs of the LX16's 9,112)
- `rtl/via6522.v` 6522, timing to the half cycle
- `sim/vectrex_dig.v` 6809 + 6522 + RAM + ROMs, for the simulation only
- `sim/tb.cpp` analog side, beam, phosphor and frame buffer in C++, in the
  integer arithmetic planned for the FPGA. Parameters are at its top.
- `hwtest/` the system ROM (with Mine Storm) and Clean Sweep

## Picture on its side
The core starts with the picture on its side, for a monitor turned the same way
round as for the arcade cores (`rot`). SNES L or R, or keypad 0, turns it upright
and back. On its side it is 675 x 576 pixels, 1.25 times as
large: the most that fits. The analog board turns and scales the beam's position,
so there is no second buffer and no delay. The frame buffer is 389K; cartridges are
above it at 60000, the loader's RAM at 70000. The scan needs 1350 of a line's 1728
clocks, so the beam and the erasing go before it while it has time in hand. The
SRAM is cleared at power-on; after turning, the screen is dark for 7 frames while
the old picture is erased. `sim/scenes.sh` plays the recorded scenes both ways
(`make beam`); `tb_core -rot ms` turns, `make full` simulates the power-on too.

## Showing the retraces
Scroll Lock on a PS/2 keyboard switches this on and off (`rtl/vectrex_key.v`): the
beam then always has a little light (`SHOW` in `vectrex_analog.v`), also when it is
blanked or its brightness is zero. With the beam always on there can be more pixels
than the SRAM takes; the retraces then have gaps, the real lines don't (`busy`).
Simulation: `-show 1` (beam), `-key ms` (whole core).

## Use
The build and the simulation need the system ROM (8K, with Mine Storm) as
`hwtest/exec_rom.bin`. It is public domain and included; the games used here aren't.

    cd sim; make; mkdir -p out
    ./obj_dir/Vvectrex_dig -o out/sweep -c ../hwtest/SWEEP.bin -b 13:0.1:8 \
        -b 16:0.1:8 -b 19:0.1:8 -t 24.4 -s 23.9 -rec out/sweep.rec
    ./obj_dir/Vvectrex_dig -o out/try -play out/sweep.rec -t 99 -s 23.9 -p roff=95
    ./sheet.sh out/sweep.png 1 out/sweep_23.90.pgm

Give `-o` first. `-c` cartridge (none = Mine Storm), `-t` seconds to run, `-s`
take a picture (repeatable), `-b time:length:mask` press buttons (8 = button 4),
`-j x,y` joystick, `-p name=value` parameter (list at the top of `tb.cpp`).
`-rec` stores the chips' pins and `-play` runs only the analog side from them:
seconds instead of a minute. `-trace t` lists the beam signals for 20 ms,
`-bus t` the CPU's bus, `-ops file` instruction lengths for `cycles.py`, which
checks them against the 6809 datasheet.

## What it showed
Reference: photos of the user's Vectrex in `hwtest/pics`.

- CPU: 34 million instructions (BIOS, Mine Storm, Clean Sweep, Super Space
  Acer), all with the datasheet's length.
- 64K cartridges: PB6 is the bank, high at reset (Super Space Acer).
- Voltages on the hold capacitors need 16 fraction bits. With 8 they stop a
  quarter DAC step short, and every ramp drifts: text leaned.
- Deflection delay (`lagx`, `lagy`; not in the schematic): about 7 us, as a
  plain delay. Clean Sweep draws its maze like text (a long ramp per column,
  shift register patterns every 19 cycles), so its corners show the delay. Mine
  Storm turns the beam off only 7-9 us after the ramp, so a soft low-pass with
  the same delay leaves gaps in the mines.
- `roff`, the ramp switch opening late (a saturated PNP), makes small text
  taller: a text row is two short ramps, so it counts twice. 1.3 us is the most
  the maze allows. Real text is still a little taller.
- Persistence: games redraw at anything from 50 down to 30 Hz or less, so
  nothing may assume a rate. A pixel is 6 bits of light + 2 bits of age; a
  redraw replaces older light, and light holds for two display frames, then
  drops. Super Space Acer's ship menu (28.6 Hz) shows the same light in every
  display frame; Mine Storm in play (44 Hz) 89-108%.
- SRAM about 36% busy (1 clock a read, 2 a write, 4 a read-modify-write at
  54 MHz; only lit pixels are written back). The queue stayed below 10 pixels.

Set by eye: `gain`, `zcut`, `zgam`, `spot`, `glow`, `fade0`-`fade3`, picture size.
Not modelled: sound, CRT geometry, the slight left lean of real text.
