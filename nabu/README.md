# Phoenix NABU PC core

A NABU Personal Computer for the CollectorVision Phoenix: the Z80 at
3.58MHz with 64K of RAM and the boot ROM, the F18A video chip from the
ColecoVision core (a TMS9918A, plus its enhanced modes), the AY-3-8910,
the NABU keyboard on PS/2, the two joysticks in the DB9 ports or on the
SNES pad, and the NABU network adapter, answering the NABU from the SD
card: the original NABU network's cycles, homebrew programs, and NHACP
storage (CP/M).

Status: simulation only, not tried on hardware yet.  In simulation it
loads and runs the NABU network's cycle 1 (its title screen), Pac-Man from
the arcade bundle, and Ishkur CP/M (`DIR`, and `SAVE` writes to the disk
image), with the 4K ROM; and a test program with the 8K ROM.

Based on:
- the F18A (`../rtl/f18a`, Matthew Hagerty) and the YM2149 / AY-3-8910
  (`../rtl/audio`, Matthew Hagerty) of the ColecoVision core,
- tv80 (`rtl/tv80`, Guy Hutchison, MIT licence), the 65C02
  (`rtl/wdc65c02`, Jamie Blanks), Petit FatFs and the loader and menu of
  the ADAM core.

The adapter's protocols follow nabud (Jason R. Thorpe, BSD licence) and
Nick Daniels' NabuNetworkEmulator (BSD licence); the hardware follows
MAME's NABU PC driver (Brian Johnson, BSD licence) and the annotated
disassembly of the NABU ROM from NabuNetwork.com.  No code of theirs is
in the core.  The core is GPLv3 (`LICENSE`).

## Using it

1. Copy the NABU's boot ROM to the SD card (FAT32), in a folder `NABU`
   or in the root, named `NABU.ROM`.  It is not included.  Use the 4K ROM
   (90020060 rev A, `NabuPC-U53-90020060-RevA-2732.bin`): the network's
   programs and the homebrew are made for it.  The 8K rev B ROM (the
   floppy one) loads too, but it puts the programs at 240Dh instead of
   140Dh, so most of them don't run with it.
2. Copy software into `NABU` (any folders inside it):
   - programs: `.nabu` files.  The core can only read 8.3 names, so
     rename them to 8 letters and the extension `.NAB` (`PACMAN.NAB`; a
     long name such as `pac-man.nabu` would show up as `PAC-MA~1.NAB`).
   - the original NABU network: a cycle is a folder of its `.pak` files
     (`000001.PAK`, `000002.PAK`, ...).  Keep each cycle in its own folder.
   - CP/M (Ishkur CP/M): a folder with `BOOT.NAB` (`NDSK_BOOT.nabu`),
     `CPM22.SYS`, `FONT.GRB` and the disk images `NDSK_A.IMG`,
     `NDSK_B.IMG`.  The disk images are the CP/M drives; changes are
     written to them.
3. Install `build/CORE21.PHX` with the Phoenix boot loader.
4. Power up with the card inserted.  The menu opens in the `NABU`
   folder: pick a program (`.NAB`), or a cycle (its `000001.PAK`, shown as
   "this folder's cycle"), and the NABU starts and loads it, the way it
   loaded from the cable network: the NABU logo and the self test (about 5
   seconds; after a reset the ROM skips it), then "PLEASE WAIT" while it
   loads at the network's speed (about 11K a second: 5 seconds for a 54K
   program).

The menu (F12, or SNES Select):

| Keys | |
|---|---|
| Up/Down, PgUp/PgDn, Home/End | move (pads: up/down, left/right = page) |
| Enter (fire 1) | run the program or the cycle (resets the NABU); open a folder |
| Backspace (fire 2) | up a folder |
| R | reset the NABU (it loads the same program again) |
| F5 | read the SD card again (after changing it) |
| Esc, F12, SNES Select | resume (at power-on: start the NABU) |

The NABU is held while the menu is open.

The NABU keyboard:

| PC | NABU |
|---|---|
| Enter | GO |
| Backspace, Delete | DEL |
| Arrows | the arrows |
| Page Up / Page Down | <\|\|\| / \|\|\|> |
| F1 / F2 | YES / NO |
| F3 | TV/NABU |
| F4 | SYM |
| F5, Pause | PAUSE |
| Ctrl, Caps Lock | Ctrl, Caps Lock |
| F12 | the menu |
| Ctrl+Alt+Del | reset the NABU |
| Reset button | back to the loader, as at power-on |

Joysticks: the NABU's two joysticks (Atari style, one button) are in the
DB9 ports: a ColecoVision controller's stick and left button, or an
Atari-style joystick.  The SNES pad is joystick 1 too (D-pad; B, A, Y or
X fire).

## Software

The software was sent over the cable network; nothing was sold on disk
or cartridge, so all of it comes as files for the network adapter
programs (the "Internet Adapter" of NabuNetwork.com, nabud), which the
core takes too:

| | Where | |
|---|---|---|
| NABU Network 1984 cycles 1 and 2 | `https://cloud.nabu.ca/cycle%201%20raw/000001.pak` (and so on, up to 0002FF; `cycle%202%20raw` for cycle 2); nabud's `pakslurp` script downloads them all | the original network's menu, games, educational programs |
| NABU arcade games bundle | NabuNetwork.com, Resources, Software downloads | Pac-Man, Galaxian, Q*bert, Nabutris, ... (`.nabu`) |
| Ishkur CP/M | the Internet Adapter software's `cpm` folder (NabuNetwork.com), or github.com/tergav17/IshkurCPM (`Output/Nabu_NDSK`) | CP/M 2.2 on 8MB network disk images |
| Homebrew | cloud.nabu.ca/HomeBrew | `.nabu` programs |

To check the core: the cycle 1 menu (the NABU network's own menu, with
its games), Pac-Man and Nabutris from the arcade bundle (graphics, sound,
joystick), and Ishkur CP/M (`DIR`, and copying a file with `PIP` to check
writing).

## What it is

| | |
|---|---|
| CPU | Z80 at 3.575MHz, interrupt mode 2 through the NABU's priority encoder |
| Memory | 64K RAM; the boot ROM (4K or 8K) over the bottom until port 00 bit 0 turns it off |
| Video | F18A (TMS9918A compatible, with the F18A's 80 columns and the rest), 640x480 |
| Sound | AY-3-8910 (its port A is the interrupt mask, port B the interrupt status) |
| Keyboard | the 8251 UART at 6992 baud: keys, joysticks, and the keyboard's 94 every 3.7 seconds (a key that isn't read is kept for 100ms before the next one replaces it) |
| HCCA | the network adapter's UART at 111,860 baud |
| Network adapter | the classic protocol (images in packets; the time, which counts from 00:00 at power-on), NHACP 0.1 (open, read and write files in the program's folder, by offset or block; files can't be made or made bigger) |
| Not there | the option cards (floppy and hard disk controllers, serial card), the printer, the analogue paddles, RetroNet's extensions (Cloud CP/M, the HomeBrew channel's listings), the TV/NABU video switch |

## How it works

- `rtl/nabu_phoenix.v`: the NABU: the Z80's bus, the memory map and the
  ports, the interrupts, the HCCA and keyboard UARTs (queues that the net
  CPU fills, emptied into the NABU at the real baud rates), the F18A and
  the AY, the SRAM, the SD card, and the net CPU.  The comment at the top
  has the maps and registers.
- `loader/`: the net CPU's program (C, cc65, Petit FatFs): the loader and
  menu (`main.c`), the network adapter (`adapter.c`) and the keyboard
  (`keys.c`).  It runs on its own 65C02 beside the Z80, as the network
  adapter box and the keyboard's own CPU do beside a real NABU.  A file is
  read and written by its sectors on the card, found when it is opened;
  for FAT32 that walk is in assembly (`fatrun.s`), because cc65's 32-bit
  arithmetic made opening CP/M's 8MB disk take seconds (and Ishkur gave
  up waiting).
- `rtl/nabu_osd.v`: the menu over the F18A's picture.
- `rtl/nabu_ps2.v`: PS/2 scan codes for the net CPU.
- `rtl/nabu_phoenix_top.vhd`: top level (the pins of `rtl/phoenix.ucf`).
- `sim/`: Verilator simulation with models of the SRAM, an SD card and a
  PS/2 keyboard, and a test program (`sim/tests/test.asm`).

## Building

```sh
cd nabu/build && make       # net CPU program, ISE build, CORE21.PHX
```

Resource use: 6,720 LUTs (73%), 27 RAMB16, 5 RAMB8.  Timing is met at
25MHz and 100MHz (the F18A) with map's cost table 2 (`MAP_SEED`; the
default misses the F18A's paths by 0.5ns).

## Simulation

```sh
cd nabu/sim
make                # GHDL turns the F18A and YM2149 into Verilog first
make sd.img         # a card with the ROM (NABU_ROM=file) and test media
                    # (from ../ext: see the Makefile)
make test           # loads the test program over the HCCA: keys,
                    # joystick and VDP interrupts, checked in the RAM
```

The testbench (`tb.cpp`) writes frames (`--ppm`, `ppm2png.py` converts
them), audio (`--wav`), the card after the run (`--sd-out`), the NABU's
RAM (`--ram`), types keys (`--keys ms:text`) and moves joystick 1
(`--stick ms:bits`), one every 60ms.  `--warm` puts the ROM's warm-start
marker (A5 5A at FFFE) in the RAM so the 4K ROM skips its self test (the
8K ROM needs a cold start).  `make OBJ=obj_tr TRACE=1` builds a second
simulator with traces (HCCA bytes both ways, the Z80's OUTs, interrupts;
`+pcfrom=us +pcto=us` every opcode fetch, `+netpc` the net CPU's PC).
The simulation runs about 250 times slower than the real thing (a CP/M
boot is half an hour).
