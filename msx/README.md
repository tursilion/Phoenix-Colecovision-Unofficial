# Phoenix MSX core

An MSX home computer for the CollectorVision Phoenix: an MSX1 with 64K of
RAM, two cartridge slots, two disk drives and a cassette recorder (disks and
tapes are image files on the SD card), and the F18A video chip from the
ColecoVision core in place of the TMS9918A.

Status: works on the real hardware.

## Which MSX

MSX is a standard, not one machine; about 20 companies made compatible ones.  The
core is the plain MSX1 of the standard, the configuration most software
expects:

| | |
|---|---|
| CPU | Z80A at 3.579545MHz, one wait state in every opcode fetch |
| RAM | 64K, slot 3 (no slot is expanded) |
| Slot 0 | BIOS and BASIC, 32K |
| Slots 1 and 2 | cartridges: plain, ASCII 8K, ASCII 16K, Konami, Konami SCC; up to 368K for both together |
| Disk interface | in slot 2, when a disk is in a drive and slot 2 has no cartridge; with neither, slot 2 has an SCC (sound only) |
| Video | F18A (the TMS9918A's 60Hz modes; the F18A's own modes work too) |
| Sound | AY-3-8910, Konami SCC (one, for both slots), key click |
| Timing | 60Hz, as the Japanese and American machines |

Why not something else: 64K runs all MSX1 software (8K to 32K machines were
common, but disks need 64K); the disk interface is where it was with real MSX1s,
in a cartridge; no expanded slots, because some games don't work with them.
MSX2 needs another video chip (V9938, with 128K of its own video RAM), and
the F18A is not one; MSX2 software doesn't run.

## Using it

1. Copy the MSX's ROMs to the SD card (FAT16 or FAT32), in a folder `MSX` or
   in the root.  They are not included:
   - `MSX.ROM`: the 32K BIOS and BASIC of an MSX1 (the file fMSX and other
     emulators call `MSX.ROM`).  An MSX2's is refused.
   - `DISK.ROM`: the 16K disk ROM (MSX-DOS 1), for the drives.  It must be one with
     Microsoft's usual layout: fMSX's `DISK.ROM` and Philips', Panasonic's and
     National's work.  Its floppy driver is replaced in memory.  The
     menu tells when a ROM isn't supported (Microsol's isn't).
   - or, without them, C-BIOS, a free BIOS (cbios.sourceforge.net):
     `cbios_main_msx1.rom` as `CBIOS.ROM` and `cbios_logo_msx1.rom` as
     `CBLOGO.ROM`.  It only runs cartridges: no BASIC, disks or tapes.
     It is used when there is no `MSX.ROM`.
2. Copy software to `MSX` (any folders inside it), with 8.3 names:
   - cartridges: `.ROM` (or `.MX1`), up to 368K,
   - disks: `.DSK`, raw 360K or 720K images,
   - tapes: `.CAS`.
3. Install `build/CORE22.PHX` with the Phoenix boot loader.
4. Power up with the card inserted.  The menu opens in the `MSX` folder.
   For a cartridge: R on the file.  For a disk or a tape: Enter on the file,
   then Esc.

The menu (F12, or SNES Select):

| Keys | |
|---|---|
| Up/Down, PgUp/PgDn, Home/End | move (pads: up/down, left/right = page) |
| Enter (trigger A) | open a folder; put the file in the selected slot, drive or tape recorder, or in the first of its kind (the menu stays open) |
| R | the same, and reset the MSX |
| 1-5 / Tab (trigger B) | select slot 1, slot 2, drive A, drive B, the tape |
| 0 or Delete | take out what is in the selected one |
| M | the selected cartridge's kind of bank switching, when the core guessed wrong |
| W | rewind the tape |
| Backspace | up a folder |
| F5 | read the SD card again (after changing it) |
| Esc, F12, SNES Select | resume (at power-on: start the MSX) |

The MSX is held while the menu is open.  After a cartridge is changed, it is
reset when the menu closes.  When a disk is put in while there was none at
the last reset, reset the MSX: it looks for a disk interface only then.

The keyboard is the international (US-like) one:

| PC | MSX |
|---|---|
| Left Alt / Right Alt | GRAPH / CODE |
| F1-F5 | F1-F5 (F6-F10 with Shift) |
| F7 or End | SELECT |
| F8 or Page Up | STOP (Ctrl+STOP breaks a BASIC program) |
| F9 | the dead key (accents) |
| F10 | the numeric pad's comma |
| Insert, Delete, Home, Esc, Tab, Caps Lock | the same |
| F12 | the menu |
| Ctrl+Alt+Del | reset the MSX |
| Reset button | back to the loader, as at power-on |

Joysticks: a ColecoVision controller (stick, left button trigger A, right
button trigger B, `*` SPACE, `#` F1) in either DB9 port.  The SNES pad is
joystick 1 too: B trigger A, A trigger B, Start SPACE, X F1, Y RETURN, Select
the menu.

### Disks

- Writing goes to the image at once.  An image with the read-only attribute
  is write protected.
- With a disk in at reset, MSX-DOS starts if `MSXDOS.SYS` and `COMMAND.COM` are on
  it, otherwise Disk BASIC.  At `Enter date` press Enter.
- `CALL FORMAT` (or `FORMAT` in MSX-DOS) formats the image, and writes only
  its FATs and directory.  For a new disk, copy any 737,280 (or 368,640) byte
  file to the card as `.DSK`.
- There is no floppy controller chip: software that drives one directly
  (copy-protected disks) doesn't work.
- Konami SCC games that were converted to the ASCII 8K mapper (some copies of
  Salamander) play their SCC music on an SCC in slot 2, which is there only
  with no disks in.
- Some cartridge games don't start with a disk interface present, as on the
  real machines: take the disks out, or hold Shift during the reset.

### Tapes

In BASIC, `RUN"CAS:"`, `BLOAD"CAS:",R` or `CLOAD` and `RUN`, whichever the
program needs.  Tapes can only be read, through the BIOS: games with their own
fast loaders don't work.

The RGB LED blinks off and on while the SD card is in use (disks, tapes, the
menu); it is steady yellow otherwise.

### Software to try

- C-BIOS (cbios.sourceforge.net) and the free homebrew of the MSXdev contests
  (msxdev.org): cartridges.
- Penguin Platformer (github.com/albs-br/penguin-platformer): a 288K ASCII16 cartridge.

## How it works

`rtl/msx_phoenix.v` describes the memory map, the slots and the overlay.  The
Z80 itself runs the menu and the SD card (`loader/`, C with SDCC): at reset, and
through an NMI from the menu key or from an `OUT (2Fh),A` that the loader puts
in the disk ROM's driver and the BIOS's tape routines, it switches to its own ROM, RAM
and ports; the MSX's memory and stack stay as they are.

Based on:
- the F18A (`../rtl/f18a`, Matthew Hagerty) and the YM2149 / AY-3-8910
  (`../rtl/audio`, Matthew Hagerty) of the ColecoVision core,
- tv80 (`rtl/tv80`, Guy Hutchison, MIT licence; with an output added that
  marks the NMI's cycles), Petit FatFs, and parts of the NABU core.

The mappers, the SCC and the disk driver interface follow openMSX's sources,
the MSX Technical Data Book and the MSX2 Technical Handbook; no code of theirs
is in the core.  The core is GPLv3 (`LICENSE`).

## Building

- `make -C loader` (SDCC 4.2, pasmo): the loader, `rtl/msx_loader.hex`.
- `make -C build` (ISE 14.7, in Docker): `build/CORE22.PHX`.  5,855 LUTs (64%),
  26 of the 32 block RAMs.
- `make -C sim test MSX_ROMS=folder CBIOS=folder` (Verilator): the tests in
  `sim/tests/run.py`.  A test cartridge of every kind (bank switching, RAM,
  VRAM, PSG, SCC, keyboard, joystick, the Z80's speed), BASIC, sound, tape,
  formatting on a slow card, two drives, starting a DOS disk, and the menu.
  They use a simple model of the video chip; `make -C sim` builds the
  simulator with the real F18A, for pictures.
