# Phoenix Coleco ADAM core

A Coleco ADAM for the CollectorVision Phoenix: the Z80 at 3.58MHz, 64K
of RAM and the 64K memory expander, SmartWRITER, EOS and OS-7, the F18A
video chip from the ColecoVision core (a TMS9918A, plus its enhanced
modes), the SN76489, two disk drives and two data pack drives on AdamNet,
the ADAM keyboard on PS/2, the controllers in the DB9 ports or on the
SNES pad, and ColecoVision cartridges from the SD card or the cartridge
port.

Status: tried on hardware (the first build: the media and the menu
work).  The menu that stays open and the cartridge port are new and
have only been simulated.  In simulation it also boots SmartBASIC (disk and
data pack), CP/M 2.2, Donkey Kong Junior and Buck Rogers, and runs a
cartridge from the cartridge port.

Based on:
- the F18A (`../rtl/f18a`, Matthew Hagerty) and the SN76489
  (`../rtl/audio`) of the ColecoVision core,
- tv80 (`rtl/tv80`, Guy Hutchison, MIT licence, with the R register fix
  of the MiSTer ColecoAdam core), the 65C02 (`rtl/wdc65c02`, Jamie Blanks,
  from the MiSTer Apple-II core), Petit FatFs and the SD loader of the NES
  and Apple IIe cores.

AdamNet, the memory map and the rest are new.  The MiSTer ColecoAdam core
(alanswx, Frank Bruno) and its notes were the reference for how EOS and
the disk images behave; none of its AdamNet code is used (it comes from
ColEm, whose licence doesn't allow it).  The core is GPLv3 (`LICENSE`).

## Using it

1. Copy the ADAM's ROMs to the SD card (FAT16 or FAT32), in a folder
   `ADAM` or in the root.  They are Coleco's and not included:
   - `WRITER.ROM`: SmartWRITER, 32K,
   - `EOS.ROM`: EOS, 8K (if your copy is 16K, use its first 8K),
   - `COLECO.ROM`: the ColecoVision BIOS (OS-7), 8K.
2. Copy software there too, in any folders: `.DSK` disk images (160K,
   and the bigger 320K / 720K / 1.44M ones), `.DDP` data pack images
   (256K), `.COL` / `.ROM` / `.BIN` cartridges (up to 32K).  Names must be
   8.3 (`DKJR.DSK`, not `Donkey Kong Junior.dsk`).  A real cartridge can go
   in the Phoenix's cartridge port instead (with the power off).
3. Install `build/CORE20.PHX` with the Phoenix boot loader.
4. Power up with the card inserted.  The media menu opens in the `ADAM`
   folder (or the root): put disks and data packs in the drives, then
   pick [Start the ADAM] (or press Esc): it boots from the drives, or
   starts SmartWRITER if there is nothing to boot.  [Cartridge reset]
   starts the cartridge.

The media menu (F12, or SNES Select) stays open until you pick what to
do.  The list starts with the actions, then the folder:

| | |
|---|---|
| [Resume] | back to the ADAM as it was (at power-on: [Start the ADAM]) |
| [Computer reset] | the ADAM's computer reset switch: boots from the drives, or SmartWRITER |
| [Cartridge reset] | the cartridge reset switch: OS-7 and the cartridge (shown when there is one) |

| Keys | |
|---|---|
| Up/Down, PgUp/PgDn, Home/End | move (pads: up/down, left/right = page) |
| Enter (fire 1) | do the action; open a folder; put the file in its drive (the menu stays open) |
| 1-5 / Tab (fire 2) | which drive: 1, 2 the disk drives, 3, 4 the data pack drives, 5 the cartridge |
| 0 or Delete | eject |
| Backspace | up a folder (also the `..` entry) |
| R | put the file in its drive and reset the ADAM, so it boots from it (a cartridge: cartridge reset) |
| C / G | computer reset / cartridge reset |
| F5 | read the SD card again (after changing it) |
| Esc, F12, SNES Select | resume (at power-on: start the ADAM) |

A disk or data pack goes in the selected drive if it is of that kind,
otherwise in drive 1 of its kind.  The ADAM is held while the menu is
open.

The cartridge: a cartridge file loaded from the card is the ADAM's
cartridge; without one, the cartridge in the cartridge port is (the menu
shows "(the cartridge port)" when it finds one there; it looks for the
ColecoVision header, AA 55 or 55 AA).  Ejecting the file (5, then 0) goes
back to the port's.  Bank-switched cartridges (MegaCarts) work from the
port, not from the card.

Disk and data pack images stay on the card: each block is read from, and
written to, the image file when the ADAM asks for it, so changes are saved
at once.  A read-only file can be read but the writes are lost.  Don't take
the card out while a drive is in use; after it was out, the core finds the
files again by name.

| Keys | |
|---|---|
| F1-F6 | smart keys I-VI |
| F7 | UNDO |
| F8 | WILD CARD |
| F9, Print Screen | PRINT |
| Insert, Delete | INSERT, DELETE |
| Home | HOME |
| End | CLEAR |
| Page Up | MOVE/COPY |
| Page Down | STORE/GET |
| Arrows, Backspace, Tab, Esc, Enter | the ADAM's |
| Caps Lock | LOCK |
| Ctrl+Alt+Del | the computer reset switch |
| F12 | the media menu |
| Reset button | back to the loader, as at power-on |

Controllers: the ColecoVision controllers in the DB9 ports work as they do
on an ADAM (stick, buttons and keypad).  The SNES pad is controller 1, as
in the ColecoVision core: D-pad, B left button, A right button, L + Y X B
A Select Start keypad 1-6, R + the same keypad 7, 8, 9, 0, *, #.

The RGB LED blinks off and on while the SD card is in use (disks, data packs,
the menu); it is steady yellow otherwise.

## What it is

| | |
|---|---|
| CPU | Z80 at 3.575MHz, with the ADAM's wait state in every opcode fetch |
| Memory | 64K RAM, the 64K memory expander (256K: four banks through port 42h, as the third-party expanders), SmartWRITER + EOS, OS-7, a 32K cartridge, the ADAM's memory map (port 7Fh) |
| Video | F18A (TMS9918A compatible, with the F18A's 80 columns, extra colours and the rest), 640x480 |
| Sound | SN76489 |
| AdamNet | keyboard, disk drives 1 and 2, data pack drives 1 and 2, printer (accepted and thrown away) |
| Controllers | two ColecoVision controllers; the SNES pad as controller 1 |
| Cartridge | a 32K cartridge from the SD card, or the cartridge port (as on the ColecoVision core: the Z80's bus and the four chip selects; reads wait about 480ns) |
| Not there | the Super Game Module (its AY and RAM), the Super Action / roller controller spinners, disk drives 3 and 4, serial / parallel interfaces, modem, FujiNet, MegaCarts from the card |

## Software to try

[AdamArchive.org](https://adamarchive.org/archive.php) has most of the
ADAM's software.  To check the core:

| | Where (AdamArchive) | What it tests |
|---|---|---|
| SmartWRITER | built in (Esc at the first menu) | the keyboard, the screen; type, use the smart keys and store a file on a blank disk |
| SmartBASIC v1.0 (`.dsk` and `.ddp`) | Adam/EOS/Programming | booting from disk and from data pack, EOS files: `CATALOG`, `SAVE`, `LOAD` |
| CP/M 2.2 & Assembler (Coleco) | Adam/CPM & TDOS | CP/M's own disk driver; `DIR`, and copying a file with `PIP` |
| Donkey Kong / Donkey Kong Junior Super Game | Adam/EOS/Games | the Super Games: graphics, sound, controllers, disk loading during play |
| Buck Rogers Super Game (`.ddp`) | Adam/EOS/Games | a data pack Super Game; it saves its high scores to the tape |
| Dragon's Lair (`.ddp`) | Adam/EOS/Games | heavy data pack streaming |
| Blank 160K disk and 256K data pack | Adam/Blank Media | something to store files on |
| CP/M 3.0 (F18A 80 columns) | Adam/CP-M 3.0 (f18a) | the F18A's 80-column mode |

ColecoVision cartridges run too (cartridge reset, G in the menu).  For
the ColecoVision itself the ColecoVision core is the better choice; it has
the Super Game Module.

## How it works

- `rtl/adam_phoenix.v`: the ADAM: clocks, the Z80's bus, the memory map,
  ports, controllers, the F18A and the SN76489, the SRAM, the SD card, and
  the net CPU.  The comment at the top has the memory maps and registers.
- `loader/`: the net CPU's program (C, cc65, Petit FatFs): the loader and
  menu (`main.c`), AdamNet (`net.c`: the master 6801's side of the PCB and
  DCBs in the Z80's RAM) and the keyboard (`keys.c`).  It runs on its own
  65C02, beside the Z80, as the master 6801 does on an ADAM: it reads and
  writes the ADAM's memory through a window into the SRAM.
- `rtl/adam_osd.v`: the menu over the F18A's picture.
- `rtl/adam_ps2.v`: PS/2 scan codes for the net CPU.
- `rtl/adam_phoenix_top.vhd`: top level (the pins of `rtl/phoenix.ucf`).
- `sim/`: Verilator simulation with models of the SRAM, an SD card and a
  PS/2 keyboard, and a test disk (`sim/tests/boot.asm`).

## Building

```sh
cd adam/build && make       # net CPU program, ISE build, CORE20.PHX
```

Resource use: 6,438 LUTs (70%), 23 RAMB16 + 4 RAMB8, 5 DSP48.  Timing is
met at 25MHz and 100MHz (the F18A) with map's cost table 3 (`MAP_SEED`
in the Makefile; the default placement misses the F18A's paths by
0.8ns).

## Simulation

```sh
cd adam/sim
make                # GHDL turns the F18A and SN76489 into Verilog first
make roms sd.img    # the ADAM's ROMs (from the MiSTer core, for the
                    # simulation only) and a card with the test disk
make test           # boots the test disk: block read, block write
                    # (checked in the card image), keys
```

The testbench (`tb.cpp`) writes frames (`--ppm`, `ppm2png.py` converts
them), audio (`--wav`), the card after the run (`--sd-out`), the ADAM's
RAM (`--ram`), puts a cartridge in the cartridge port (`--cart-port
file`; `tests/cart.asm` is one), and types keys (`--keys ms:text`).  `make OBJ=obj_tr
TRACE=1` builds a second simulator with traces.  The simulation runs
about 90 times slower than the real thing.
