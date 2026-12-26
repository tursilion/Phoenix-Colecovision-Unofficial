# Phoenix Atari 800XL core

An Atari 800XL (or 130XE, or 800 with 48K) for the CollectorVision Phoenix, with
two disk drives that use disk images straight from the SD card, cartridges up to
256K, programs (`.XEX`), NTSC or PAL, HDMI video and sound, a PS/2 keyboard and two
joysticks.  It is an Atari 5200, too.

Based on:
- ANTIC, GTIA, POKEY and the PIA of Mark Watson's Atari 800 core, from
  [MiSTer's version](https://github.com/MiSTer-devel/Atari800_MiSTer) (commit
  79a6da5).  **His licence is for non-commercial use: anything that is sold, also as a
  binary, needs his permission.**  See `LICENSE.txt`,
- the T65 6502 (Daniel Wallner and others, BSD style licence) for both CPUs,
- the HDMI output and the SD loader of the other cores here (Petit FatFs).

The memory, the cartridges, the disk drives, the video output, the keyboard and the
rest are new.

## Using it

1. Copy the ROMs to the SD card (FAT16 or FAT32), in a folder `ATARI800` or `ATARI` or
   in the root.  Only the first is needed.  They are Atari's and not included;
   Altirra's replacements (free, from its "ROM set") work too, by the second names:

   | | size | names |
   |---|---|---|
   | the XL's operating system | 16384 | `ATARIXL.ROM` or `ALTIRRXL.ROM` (altirraos-xl.rom) |
   | BASIC | 8192 | `ATARIBAS.ROM` or `ALTIRBAS.ROM` (atbasic.rom) |
   | the 800's operating system | 10240 | `ATARIOSB.ROM` or `ALTIROSB.ROM` (altirraos-800.rom) |
   | the 5200's | 2048 | `ATARI52.ROM`, `5200.ROM` or `ALTIR52.ROM` (altirraos-5200.rom) |

2. Copy your software there too, in any folders:
   - disks: `.ATR` and `.XFD`, with sectors of 128 or 256 bytes and up to 65535 of them,
   - programs: `.XEX`, `.COM`, `.EXE`,
   - cartridges: `.CAR`, or `.ROM`/`.BIN` without a header (then the size decides: 2K-16K
     plain, 32K-256K XEGS, 40K Bounty Bob),
   - 5200 cartridges: `.A52` or `.CAR`.
3. Install `build/CORE24.PHX` with the Phoenix boot loader.
4. Power up with the card inserted and choose.

The menu (F12 or SNES Select; the Atari stands still while it is
open) stays until you leave it with G, W, Esc or R.  It shows each key next to what it changes:

| | |
|---|---|
| Up/Down, PgUp/PgDn, Home/End | move (pads: up/down, left/right = page) |
| Enter (fire 2) | open a folder, or insert the disk (in drive 1), cartridge or program |
| 2 | insert the disk in drive 2 |
| R (fire 1) | insert it and start the Atari; a disk takes a cartridge and a program out |
| G | start or restart the Atari with what is inserted |
| W | the Atari's RESET key (not after a change that needs a start) |
| Esc, F12 | back to the Atari where it was; if a cartridge, a program or the model was changed, the same as G |
| E / D / X / T | take out disk 1 / disk 2 / the cartridge / the program |
| Backspace | up a folder (also the `..` entry) |
| M | the model: 800XL (64K), 130XE (128K), 800 (48K, with the 800's OS), 5200 |
| V | NTSC or PAL |
| B | BASIC: auto (only when no disk, cartridge or program is in), on, off |
| F | fast disk (below) |
| J | swap the joysticks (also Scroll Lock at any time) |
| K | the keyboard: a PC's symbols or the Atari's layout (below) |
| A | NTSC's artifact colors of high resolution graphics |
| F5 | read the SD card again (after changing it) |

M, V and B take effect at the next start.  Enter with a disk and then Esc is how to
change disks in a game.  The settings are not kept when the power is off.

Writes go to the image on the card at once, unless the file or the image is read
only.  An image that is shorter than its header says is taken as empty after its end.  The RGB LED goes off and on while the SD card is at work.  Files may be
fragmented.

### Disks

With "Fast disk" (as it is at first) the operating system's disk routine is answered at
once, which takes nearly no time.  Programs with disk routines of their own talk to
the drives over the emulated serial bus: at a 1050's speed, or, when they know the
"ultra speed" of the US Doubler and others, three times as fast (POKEY's divisor 8).
Turn "Fast disk" off when a program doesn't like it, or for the real thing.  Drives
are 1050s or better; the disk's rotation isn't emulated, so copy protected disks
(`.ATX`) don't work.

A program (`.XEX`) begins without DOS; drive 1 has its own disk again when the
program is loaded.

### Keyboard

The symbols are where a US PC keyboard has them (`Keys=PC` in the menu), so Shift+2 is
`@` and Shift+' is `"`.  With K they are where the Atari has them (`Keys=Atari`: `<` `>`
right of 0, `-` `=` right of P, `+` `*` right of the semicolon).

The other keys, in both:

| PC key | Atari key |
|---|---|
| F2 or F8 / F3 or F7 / F4 or F6 | OPTION / SELECT / START |
| F1, F5 | HELP |
| F11, Pause, End | BREAK |
| Alt, Windows, `` ` `` | the inverse video key |
| cursor keys | Control with `-` `=` `+` `*` |
| Home / Insert / Delete | clear / insert / delete a character |

(Holding F2, or F8, at a start is not needed to turn BASIC off: see B above.)

### Controllers

The SNES pad and the ColecoVision controller in port 1 are joystick 1, the
ColecoVision controller in port 2 is joystick 2.  The second button is the space
bar.  SNES Start, L and R are START, SELECT and OPTION.  The ColecoVision
controllers' keypads are only for the 5200 (below).

### Cartridges

`.CAR` types 1-3, 8-15, 17, 18, 21-23, 26-30, 33-36, 39-41, 44-46, 50, 51, 53-55, 57 and
58: plain ones, OSS, Williams, Express, Diamond, SpartaDOS X, XEGS, MegaCart, Atrax,
Bounty Bob, Phoenix, Blizzard, AtariMax 128K, Turbosoft and SIC!.  For the 5200 see below.

### Atari 5200

Choosing an `.A52` file, or a `.CAR` of the types 4, 6, 7, 16, 19, 20 or 71-73, makes the
machine a 5200; a disk, a program or another cartridge makes it a computer again.
(With the model 5200 chosen by hand, `.ROM` and `.BIN` are 5200 cartridges as well.)  Up to 32K,
Bounty Bob (40K) and Super Carts of 64K to 256K work.

16K cartridges were made with one or two chips, which are in different places, and
the file doesn't say which.  The core looks at the program; if a game doesn't start,
change it with B (`16K cart`).

| 5200 | SNES pad | ColecoVision controller | PC keyboard |
|---|---|---|---|
| stick | directions | stick | |
| lower / upper button | A, X / B, Y | left / right | |
| START, PAUSE, RESET | Start, L, R | alt mode: 1, 2, 3 | F4, F3, F2 |
| 0-9 | | 0-9 | 0-9 |
| * and # | | alt mode: 0; # | comma and full stop (or Return) |

`*` on a ColecoVision controller isn't sent to the 5200 but changes the keypad to alt mode and
back, once for each press.  In alt mode 1, 2 and 3 are START, PAUSE and RESET, 0 is `*`, and the others are
as usual.  Each controller has its own mode, and after every start both have their normal keys.

The 5200's sticks are analog.  `Stick=snaps` (K in the menu) has them at an end while
you push and in the middle otherwise, as most games like it.  With `Stick=stays` a push
moves them and they stay where they are, for games in which the position counts, such as
those for the Trak-Ball or with paddles.  The 5200 is always NTSC, and has no RESET (W).
Controllers 3 and 4 are not there.

### Not there

Cassettes, printers and modems, paddles, light pens, a second POKEY, RAM beyond
128K, and the 65C816.

## Status

The 800XL works on hardware with the genuine ROMs, also restarts and disk access.  The 5200 is new and
has only been in the simulator.  In the simulator:

- all tests of `sim/tests/run.py` pass: BASIC, keyboard, joysticks, sound, both video standards,
  disks both ways (with writes checked on the card), DOS 2.5, programs, 23 cartridges of different types, 10 for the 5200 and its controllers,
  slow and fragmented SD cards, Altirra's ROMs,
- 56 of the 57 programs of the Acid800 1.2 test suite pass.  "Blocked NMIs" doesn't: on a real 6502 an
  NMI is lost when it comes in the middle of a BRK, and not here,
- Star Raiders II, Total Daze (on the 130XE) and some smaller demos start as they should.

`hwtest/` (not in git) has files for a first try on hardware.

## How it works

`rtl/atari_phoenix.v` begins with the timing, the memory map and the registers.  In
short: everything runs at 54MHz, and an Atari cycle takes 30 or 31 clocks, such that a
frame of the Atari is exactly one HDMI frame (720x480 at 60Hz or 720x576 at 50Hz;
0.03% fast in NTSC, 0.28% in PAL).  A ring of eight lines doubles the lines.  All of
the Atari's memory is in the SRAM.  A second 6502 with its own ROM (`loader/`) is the menu
and the disk drives.

| | |
|---|---|
| `rtl/atari_phoenix_top.vhd` | the board: clocks, controllers, HDMI |
| `rtl/atari_phoenix.v` | the machine and the I/O processor |
| `rtl/a8_cart.v`, `a8_keys.v`, `a8_uart.v`, `a8_video.v`, `a8_sticks.v` | cartridges, keyboard, the drives' serial port, picture, the 5200's sticks |
| `rtl/watson/` | Mark Watson's chips; the only changes are the size given to GTIA's port `TRIG` and ANTIC's `cycle_length` (30) |
| `rtl/gen_tables.py` | makes the keyboard map and the palette |
| `sim/postsyn/` | simulates the netlist that XST makes |
| `loader/` | the I/O processor's program: `main.c` menu, `sio.c` drives and programs, `stub.s` the code in the Atari's page D1xx |

## Building

`make` in `build/` (ISE 14.7, or its Docker image; needs cc65) gives `CORE24.PHX`.

`make -j6` in `sim/` builds the simulation (Verilator and GHDL from the Docker image), `make
test` runs the tests, `tests/acid.py <folder>` those of
[Acid800](https://www.virtualdub.org/altirra.html).

