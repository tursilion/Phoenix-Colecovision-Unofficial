# Phoenix Apple IIe core

An Apple IIe (enhanced) for the CollectorVision Phoenix: a 65C02, 128K of
RAM (64K main + 64K aux, so 80 columns and double hires), two Disk II
drives in slot 6, a Mockingboard in slot 4, HDMI video and sound, a PS/2
keyboard, and a joystick from the SNES pad or a ColecoVision controller.

Status: in simulation it loads the ROMs and the disks from the SD card,
boots DOS 3.3 (from .DSK and .PO images) and a test disk, runs CATALOG,
and a SAVE ends up in the image file on the card; the menu works while a
program runs, and Ctrl+Reset, 80 columns, the colours and the Mockingboard
work.  It builds and meets timing.  **It has not been tried on hardware
yet.**

Based on:
- the 65C02 (`rtl/wdc65c02`, by Jamie Blanks) and the IIe's address
  decoding and switches from the [MiSTer Apple-II core](https://github.com/MiSTer-devel/Apple-II_MiSTer)
  (Stephen Edwards' Apple II+, György Szombathelyi's IIe; GPL),
- the AY sound engine of the Gyruss core (`../gyruss/core/rtl/ay5x.v`,
  after MikeJ's YM2149), and the SD loader of the NES core (Petit FatFs).

The video, the Disk II, the 6522 VIAs and the rest are new.  The core is
GPLv3 (`LICENSE`).

## Using it

1. Copy the Apple's ROMs to the SD card (FAT16 or FAT32), in a folder
   `APPLE2` or in the root.  They are Apple's and not included:
   - `APPLE2E.ROM`: the 16K enhanced IIe ROM, $C000-$FFFF (AppleWin's
     `Apple2e_Enhanced.rom`, or MAME's `apple2ee` set: `342-0303-a.e8`
     then `342-0304-a.e10` joined into one file; if the halves are the
     wrong way round the loader swaps them),
   - `DISK2.ROM`: the 256-byte Disk II boot ROM (341-0027, MAME's
     `341-0027-a.p5`),
   - `VIDEO.ROM` (optional): the enhanced video ROM (342-0265 or the
     2764 342-0273); the first 2K is used.  Without it the text uses the
     menu font.
2. Copy disk images there too: 140K `.DSK` / `.DO` (DOS 3.3 order) and
   `.PO` (ProDOS order), in any folders.  For the changes to be saved, a
   file must not be fragmented on the card (copy it to a freshly formatted
   card); a fragmented or read-only file goes in write-protected.
3. Install `build/CORE19.PHX` with the Phoenix boot loader.
4. Power up with the card inserted.  The disk menu opens in the `APPLE2`
   folder (or the root): pick a disk for drive 1 and the Apple boots it.

The disk menu (F12, SNES Select or ColecoVision *):

| | |
|---|---|
| Up/Down, PgUp/PgDn, Home/End | move (SNES/ColecoVision: up/down, left/right = page) |
| Enter (fire 1) | open a folder, or put the disk in the drive and go back to the Apple (at power-on: drive 1 boots) |
| 1 / 2 / Tab (fire 2) | which drive |
| 0 or Delete | eject |
| Backspace | up a folder (also the `..` entry) |
| R | put the disk in drive 1 and restart the Apple from it |
| F5 | read the SD card again (after changing it) |
| Esc, F12 (menu button) | back to the Apple (at power-on: start it) |

The Apple is frozen while the menu is open.  Changed tracks are written to
the image file on the card when the drive stops (a second after the last
access) and before another disk goes into that drive.  Don't take the card
out while a drive is running.  If the card was out in the meantime, the
core reads it again and finds the files by name before it writes.

| Keys | |
|---|---|
| Left Alt / left Windows | Open Apple |
| Right Alt / right Windows | Closed Apple |
| Backspace / arrows | the Apple's arrow keys ($08 $15 $0B $0A) |
| Delete | DELETE ($7F) |
| Caps Lock | caps lock (on at power-up) |
| Ctrl+Alt+Del | Ctrl+Reset |
| Ctrl+Alt+Backspace | restart (Ctrl+Open Apple+Reset: boots drive 1) |
| F8 | fast disk on/off (on at power-up) |
| F9 | monitor: colour, white, green, amber |
| F12 | disk menu |
| Reset button | back to the loader, as at power-on |

Fast disk: while a drive is turning, the Apple runs about five times
faster, and the disk turns faster with it, so programs see the usual
timing (like AppleWin's enhanced disk speed).  DOS 3.3 boots in about 4
seconds instead of 13.  The Mockingboard keeps real time, so music plays
at the right speed, but animations and speaker sounds during loading run
fast.
If a program misbehaves while loading, F8 turns it off.

The joystick: the SNES pad's D-pad or the ColecoVision stick moves paddles
0 and 1 to their ends (and back to the middle); A/X or left fire is button
0, B/Y or right fire button 1.

The RGB LED blinks off and on while a drive turns with a disk in it, while the SD
card is in use, and as long as changes are not on the card yet: don't switch off
before it is steady.

## What it is

| | |
|---|---|
| CPU | 65C02 at 1.0137MHz (0.7% slower than a real IIe: 17030 cycles per HDMI frame, locked to the picture); about 5x faster while a drive turns ("fast disk", F8) |
| Memory | 64K main + 64K aux, the language card, the IIe's soft switches (80STORE, RAMRD/WRT, ALTZP, CXROM, C3ROM, ...) |
| Video | 40/80-column text (flashing, MouseText with the real video ROM), lores, double lores, hires, double hires, mixed; 560x192 in the middle of 640x480, each line doubled.  Colour like an NTSC monitor (the colour of the last four dots), text in white; the vertical blank flag and the floating bus follow the picture |
| Disk | two Disk II drives in slot 6, 140K images read and written (DOS 3.3 and ProDOS order) |
| Sound | the speaker, a Mockingboard (two 6522 VIAs, two AY-3-8910s) in slot 4, in stereo |
| Not there | the Mockingboard's speech chip (SSI-263 / Votrax), .NIB and .WOZ images (copy-protected disks that need the raw nibbles), cassette, serial and printer cards, the mouse, a clock, hard disks |

## How it works

- `rtl/a2_phoenix.v`: the Apple: clocks, the CPU's bus cycles, the IIe's
  memory map and switches, keyboard and game port, the SRAM, the SD card,
  the loader's "overlay" mode, and the sound.  The comment at the top has
  the memory map and the loader's registers.
- `rtl/a2_video.v`: the picture, made from memory a line at a time, and the
  menu's on-screen display.
- `rtl/a2_disk.v`: the Disk II.  The disk images stay whole in the SRAM;
  the nibbles are made from the sectors as the disk turns, and the nibbles
  the Apple writes are decoded back into the sectors.
- `rtl/mockingboard.v`, `rtl/via6522.v`, `rtl/ay2.v`: the Mockingboard.
- `rtl/a2_keyboard.v`: PS/2 to Apple keys.
- `rtl/a2_phoenix_top.vhd`: top level (the pins of `rtl/phoenix.ucf`).
- `loader/`: the loader and menu (C, cc65, Petit FatFs).  It runs on the
  Apple's own CPU: at power-on, and from an NMI that the core gives the
  running Apple for the menu or to write back the disks.  During it the
  CPU sees the loader's memory instead of the Apple's.
- `sim/`: Verilator simulation, with models of the SRAM, an SD card and a
  PS/2 keyboard, and a test disk (`sim/tests/boot.s`).

## Building

```sh
cd apple2e/build && make       # loader, ISE build, CORE19.PHX
```

Resource use: 4,603 LUTs (50%), 13 RAMB16 + 4 RAMB8.
Timing is met at 25MHz.

## Simulation

```sh
cd apple2e/sim
make test       # boots the test disk: menu, Mockingboard, a sector written
                # and checked in the card image, colour bars, F12 menu
```

`make roms` takes the Apple's ROMs from the MiSTer core (fetched into
`ext/`) for the simulation only.  The testbench (`tb.cpp`) writes frames
(`--ppm`, `ppm2png.py` converts them), audio (`--wav`), the text screen
(`--text`, `--text80`), the card after the run (`--sd-out`), and types keys
(`--keys ms:text`).  `make TRACE=1` (after `rm -rf obj_dir`) adds traces.
