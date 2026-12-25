# Phoenix NABU PC core

A NABU Personal Computer for the CollectorVision Phoenix: the Z80 at
3.58MHz with 64K of RAM and the boot ROM, the F18A video chip from the
ColecoVision core (a TMS9918A, plus its enhanced modes), the AY-3-8910,
the NABU keyboard on PS/2, the two joysticks in the DB9 ports or on the
SNES pad, the NABU network adapter, answering the NABU from the SD card
(the original NABU network's cycles, homebrew programs, and NHACP storage
for CP/M), and the floppy disk controller card with two drives, whose
disks are image files on the SD card.

Status: works on the real hardware.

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

1. Copy the NABU's boot ROM to the SD card (FAT16 or FAT32), in a folder `NABU`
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
     written to them.  Use clusters of 4K or more, so that the 8MB images
     open quickly.
   - floppy disks: images with the extension `.DSK` or `.IMG` (see
     [Floppy disks](#floppy-disks)).
3. Install `build/CORE21.PHX` with the Phoenix boot loader.
4. Power up with the card inserted.  The menu opens in the `NABU`
   folder: pick a program (`.NAB`), or a cycle (its `000001.PAK`, shown as
   "this folder's cycle"), and the NABU starts and loads it, the way it
   loaded from the cable network: the NABU logo and the self test (about 5
   seconds; after a reset the ROM skips it), then "PLEASE WAIT" while it
   loads at the network's speed (about 10K a second: 5 seconds for a 54K
   program).

The menu (F12, or SNES Select):

| Keys | |
|---|---|
| Up/Down, PgUp/PgDn, Home/End | move (pads: up/down, left/right = page) |
| Enter (fire 1) | run the program or the cycle (resets the NABU); open a folder; put the disk in the selected drive (the menu stays open) |
| 1, 2 / Tab | which drive |
| 0 or Delete | eject its disk |
| B | boot the disk in drive 1; with the cursor on a disk, put that in drive 1 first |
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

The RGB LED blinks off and on while the SD card is in use (programs, disks, the
menu); it is steady yellow otherwise.

## Floppy disks

The core has the NABU's floppy disk controller card (a WD2797, at ports
C0-CF) and two drives.  A disk is a raw image, the sectors in order (1024
bytes each, 5 on a track, side 0 then side 1 of each cylinder), the format
MAME, the FlashFloppy settings and the CP/M images of the NABU use:

| Size | |
|---|---|
| 200K (204,800 bytes) | 40 cylinders, one side |
| 400K (409,600 bytes) | 40 cylinders, two sides |
| 800K (819,200 bytes) | 80 cylinders, two sides |

The menu lists `.DSK` and `.IMG` files of exactly these sizes.  Rename the
images to 8.3 names (`NABU_CPM22_BOOT.d8.img` to `CPM400.DSK`).

- To put a disk in a drive: F12, 1 or 2 for the drive, Enter on the image,
  and Esc to go on.  This works at any time, also while CP/M runs; as on
  the real machine, press Ctrl+C at CP/M's prompt after a change, or it
  treats the new disk as read-only.
- To boot a disk: B in the menu.  The core sends the NABU a small program
  that starts the disk, so this works with the 4K ROM, which can't start
  disks by itself.  The 8K ROM's own floppy boot is there too.
- What the NABU writes goes to the image at once.  A file with the
  read-only attribute is a write-protected disk.
- Formatting a track (Write Track) fills its sectors with E5; the format is
  always the image's.  Single density disks aren't supported.

The software was sent over the cable network; nothing was sold on disk
or cartridge, so all of it comes as files for the network adapter
programs (the "Internet Adapter" of NabuNetwork.com, nabud), which the
core takes too:

| | Where | |
|---|---|---|
| NABU Network 1984 cycles 1 and 2 | `https://cloud.nabu.ca/cycle%201%20raw/000001.pak` (and so on, up to 0002FF; `cycle%202%20raw` for cycle 2); nabud's `pakslurp` script downloads them all | the original network's menu, games, educational programs |
| NABU arcade games bundle | NabuNetwork.com, Resources, Software downloads | Pac-Man, Galaxian, Q*bert, Nabutris, ... (`.nabu`) |
| Ishkur CP/M | the Internet Adapter software's `cpm` folder (NabuNetwork.com), or github.com/tergav17/IshkurCPM (`Output/Nabu_NDSK`) | CP/M 2.2 on 8MB network disk images |
| CP/M 2.2 on floppies | github.com/labomb/NABU_PC_CPM_2.2 (`images`; the ones with `80` in their names use the F18A's 80 columns) | bootable 200K, 400K and 800K disks |
| Ishkur CP/M on floppies | github.com/tergav17/IshkurCPM at commit `9762e0d` (July 4, 2023; see below): `Output/Nabu_FDC` (a bootable 200K disk); in `Output/Nabu_NDSK`, the `HYBRID` files have the network disks as A: and B: and the floppies as C: and D: | |
| Homebrew | cloud.nabu.ca/HomeBrew | `.nabu` programs |

The later floppy and hybrid versions of Ishkur (up to at least September
2024) crash: their floppy driver's directory checksums are at the same
address as the interrupt vectors (`nf_csva` and `intvec` in the listings,
FF00).  The version without floppies doesn't have the problem.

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
| Floppy disks | the floppy controller card (WD2797) in the first option slot, two drives; faster than real ones (no seek or rotation times) |
| Not there | the hard disk and serial option cards, the printer, the analogue paddles, RetroNet's extensions (Cloud CP/M, the HomeBrew channel's listings), the TV/NABU video switch |

## How it works

- `rtl/nabu_phoenix.v`: the NABU: the Z80's bus, the memory map and the
  ports, the interrupts, the HCCA and keyboard UARTs (queues that the net
  CPU fills, emptied into the NABU at the real baud rates), the floppy
  controller's registers and data transfers, the F18A and
  the AY, the SRAM, the SD card, and the net CPU.  The comment at the top
  has the maps and registers.
- `loader/`: the net CPU's program (C, cc65, Petit FatFs): the loader and
  menu (`main.c`), the network adapter (`adapter.c`), the floppy
  controller's commands (`fdc.c`, with the boot program `fdboot.asm`) and
  the keyboard (`keys.c`).  It runs on its own 65C02 beside the Z80, as the network
  adapter box and the keyboard's own CPU do beside a real NABU.  To save
  room, that 65C02 is built without decimal mode, RMB, SMB, BBR, BBS, WAI
  and STP (`TRIM`), which cc65 doesn't use; don't use them in assembly
  code (the simulator reports it).  A file is
  read and written by its sectors on the card, found when it is opened
  (it may be in 16 pieces at most); that walk through the FAT (FAT16 or
  FAT32) is in assembly (`fatrun.s`), because cc65's 32-bit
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

The core uses 6,790 LUTs (74%), 91% of the slices, 27 of the 32 RAMB16
and 6 RAMB8.  Timing is met at 25MHz and 100MHz (the F18A, with 0.4ns to
spare) with map's `-logic_opt` and cost table 3 (`MAP_SEED`).  With this
few slices free, a bit more logic can make the F18A's paths miss.

## Simulation

```sh
cd nabu/sim
make                # GHDL turns the F18A and YM2149 into Verilog first
make sd.img         # a card with the ROM (NABU_ROM=file) and test media
                    # (from ../ext: see the Makefile)
make test           # loads the test program over the HCCA: keys,
                    # joystick and VDP interrupts, checked in the RAM
make fdctest        # the floppy controller's commands, on a FAT16 card
                    # (FAT=fat32: on FAT32) that is slow to write, checked
                    # in the RAM and on the card
make sd16.img       # as sd.img, on FAT16
```

The testbench (`tb.cpp`) writes frames (`--ppm`, `ppm2png.py` converts
them), audio (`--wav`), the card after the run (`--sd-out`), the NABU's
RAM (`--ram`), types keys (`--keys ms:text`) and moves joystick 1
(`--stick ms:bits`), one every 60ms.  `SDSLOW=first,later,late` in
the environment makes the card busy for that many ms after its first and
its later writes (`late`: bytes before it says so).  `--warm` puts the ROM's warm-start
marker (A5 5A at FFFE) in the RAM so the 4K ROM skips its self test (the
8K ROM needs a cold start).  `make OBJ=obj_tr TRACE=1` builds a second
simulator with traces (HCCA bytes both ways, the Z80's OUTs, interrupts;
`+pcfrom=us +pcto=us` every opcode fetch, `+netpc` the net CPU's PC).
The simulation runs about 250 times slower than the real thing (a CP/M
boot is half an hour).
