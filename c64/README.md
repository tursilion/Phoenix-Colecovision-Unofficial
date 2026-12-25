# Phoenix Commodore 64 core

A Commodore 64 for the CollectorVision Phoenix, with a complete 1541 disk
drive (its own 6502, both 6522s and the disk electronics, so fast loaders
have the real hardware to talk to), bank-switched cartridges, a 128K RAM
expansion, 6581 or 8580 SID, NTSC or PAL, HDMI video and sound, a PS/2
keyboard and two joysticks.

See "Status" below for what has been tried.

Based on:
- the VIC-II from [VIC-II Kawari](https://github.com/randyrossi/vicii-kawari)
  (Randy Rossi, GPLv3), without its extensions; `rtl/kawari/convert.py` makes
  the files here from the original's,
- the T65 6502 (Daniel Wallner and others, BSD style licence) for both CPUs,
- the 6522 by Gideon Zweijtzer (GPLv3), as used in MiSTer's C64 core,
- the SD loader of the NES core (Petit FatFs).

The SID, the CIAs, the disk mechanism, the RAM expansion, the video output and
the rest are new.  MiSTer's VIC-II and SID are not used: they descend from
FPGA64, whose licence is for personal and educational use only.  The core is
GPLv3 (`LICENSE`).

## Using it

1. Copy the ROMs to the SD card (FAT16 or FAT32), in a folder `C64` or in the
   root.  They are Commodore's and not included.  VICE's files work as they
   are; for each, any of these names:

   | | size | names |
   |---|---|---|
   | BASIC | 8K | `BASIC.ROM`, `BASIC` |
   | KERNAL | 8K | `KERNAL.ROM`, `KERNAL` |
   | characters | 4K | `CHARGEN.ROM`, `CHARGEN`, `CHAR.ROM` |
   | 1541 DOS | 16K | `DOS1541.ROM`, `DOS1541`, `C1541.ROM`, `1541.ROM` |

2. Copy your software there too, in any folders: `.D64` (35 or 40 tracks),
   `.PRG`, `.T64` (its first program) and `.CRT`.  For changes to be saved, a
   `.D64` must not be fragmented on the card (copy it to a freshly formatted
   card); a fragmented or read-only file goes in write protected.
3. Install `build/CORE23.PHX` with the Phoenix boot loader.
4. Power up with the card inserted and choose a program.

The menu (F12, SNES Select or ColecoVision *; the C64 stands still while it is
open):

| | |
|---|---|
| Up/Down, PgUp/PgDn, Home/End | move (pads: up/down, left/right = page) |
| Enter (fire 2) | open a folder, or insert the disk, cartridge or program; the menu stays open |
| R (fire 1) | insert it and start: for a disk, the C64 types `LOAD"*",8,1` and `RUN` |
| G | start or restart the C64 and the drive with what is inserted |
| Esc, F12 | back to the C64 where it was; if a cartridge or program was changed, the same as G |
| E / X / T | take out the disk / cartridge / program |
| Backspace | up a folder (also the `..` entry) |
| V | NTSC or PAL (restarts nothing by itself: press G after it) |
| S | SID 6581 or 8580 |
| U | the RAM expansion; best before a restart |
| J | swap the joystick ports (also F9 at any time) |
| K | the keyboard: a PC's symbols or the C64's layout (below) |
| F5 | read the SD card again (after changing it) |

Enter with a disk image and then Esc is how to change disks in a game.  A
cartridge and a program replace each other; R on a disk takes a cartridge out,
but for Epyx FastLoad.

The settings are not kept when the power is off.  Changed tracks are written
to the `.D64` when the drive's motor stops, a few seconds after its last
work.  The RGB LED goes off and on while the SD card or the 1541 is at work or
changes are not on the card yet: don't switch off before it is steady.  (After a
disk error it is steady once the motor stops; a real 1541's light would go on
flashing.)

### Faster disks

- Epyx FastLoad: insert its `.CRT` with Enter, then press R on the disk.
- JiffyDOS: use its C64 KERNAL (8K) and 1541 ROM (16K) as `KERNAL.ROM` and
  `DOS1541.ROM`.  Not tried yet.

Many games have a fast loader of their own; it works at its usual speed.

### Keyboard

Letters and digits are where they are.  The symbols are where a US PC keyboard
has them (`Keys PC` in the menu), so Shift+2 is `@` and Shift+' is `"`.  With K
in the menu they are where the C64 has them (`Keys C64`).

All of the C64's graphics characters can still be typed.  Shift and Commodore
with a letter are as always; the ones on the symbol keys are:

| C64 | `Keys PC` |
|---|---|
| Shift+@ / Shift+* / Shift+pound | `{` / `}` / `|` |
| Shift+- / Shift+plus | `_` / Shift+numeric pad plus |
| pi (Shift+up arrow) | `~` |
| Commodore+@ / * / pound | Left Alt with `[` / `]` / `\` |
| Commodore+plus / - | Left Alt with `=` / `-` |
| pound / up arrow / left arrow | `\` / `^` / `` ` `` |

The other keys, in both:

| PC key | C64 key |
|---|---|
| Esc | RUN/STOP |
| Page Up, F11 | RESTORE |
| Left Alt, left Windows | Commodore |
| Ctrl | CTRL |
| Home / Backspace / Delete | CLR HOME / INST DEL / up arrow |
| Insert | pound |
| End | up arrow |
| F1-F8, cursor keys | the same, with Shift where the C64 needs it |
| Ctrl+Alt+Del | reset the C64 |

`Keys C64` only: `-` `=` are `+` `-`; `[` `]` `\` are `@` `*` `=`; `;` `'` are
`:` `;`; `` ` `` is the left arrow.

### Joysticks

The SNES pad and the ColecoVision controller in port 1 are the joystick in
control port 2, the ColecoVision controller in port 2 is the one in control
port 1; F9 or J swaps them.  The second button is the space bar.  The Phoenix's
reset button goes back to the loader, as at power-on.

## What it does and doesn't

- Cartridges: normal 8K, 16K and Ultimax, Ocean, Magic Desk, C64 Game
  System/System 3, Dinamic, Fun Play, Super Games and Epyx FastLoad, up to
  192K, or up to 384K without a disk in the drive.  No freezers (Action
  Replay and the like), no EasyFlash.
- The RAM expansion can't be used with a cartridge of more than 64K.
- `.D64` only: no `.G64`, so originals with copy protection on the disk
  itself won't work.  One drive.
- No tape, mouse, paddles, printer or user port.
- SID: the filter and the combined waveforms are approximations.
- NTSC runs 0.2% fast and PAL 0.25% slow, to stay in step with the HDMI
  picture (720x480 at 59.94Hz, 720x576 at 50Hz), so scrolling is smooth and
  there is no tearing.

## Building

`cd build && make` needs cc65, python3, gcc, and ISE 14.7 (or the
docked-ise-147 Docker image).  `cd loader && make check` looks for a known
code generation bug of cc65's.

`cd sim && make test` runs the regression tests in Verilator (Docker image,
clang, mkfs.fat, pyfatfs, and VICE's ROMs in `$C64_ROMS`).

For how it works inside, see the comment at the top of `rtl/c64_phoenix.v`.

## Status

It fits (83% of the LUTs, 98% of the slices in use) and meets timing.

On hardware, the first version ran Altered Beast, Nightmare on Elm Street,
Dragon's Lair and OutRun from disk images; the controllers, NTSC and PAL work.
Since then, not tried on hardware yet: the 6581's sound no longer pops (three
loud voices overflowed), the PC keyboard layout, the menu that stays open, and
the LED.

In simulation, with the whole core and a model of the SD card, these work:

- NTSC and PAL up to the BASIC prompt, the menu, going back to a running program;
- the disk: the directory, LOAD, SAVE with the change in the `.D64` on the card
  (also with a slow card), the first tracks of a format;
- cartridges (test ones): 8K, 16K, Ocean 128K and 256K, Magic Desk, Game System,
  Dinamic, Fun Play, Epyx FastLoad;
- the RAM expansion: store, fetch, swap, compare, fixed addresses, $FF00 start;
- a frame's length in cycles, the CIAs' clock and timers, sprite collisions;
- the SID's waveforms, pitch, envelope, filter and $D418 samples;
- both joysticks, and every symbol of the keyboard.

Of the VIC-II test programs that come with Kawari, `phi1timing` and
`sprite-sprite` show success; `sprite-gfx-collision-cycle` shows a failure (one
of its seven values is off by a cycle).  Written but not tested: Super Games and
Ultimax cartridges, 40 track disks, the CIAs' serial port.
