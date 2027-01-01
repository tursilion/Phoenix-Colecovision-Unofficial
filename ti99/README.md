# TI-99/4A core for the CollectorVision Phoenix

CORE26.PHX. State: complete, tested on hardware.

- TMS9900 at 3MHz (our own, `rtl/tms9900.v`), cycle counts and the 8-bit
  bus's wait states as on the console; sound chip and GROM hold the CPU as
  long as measured on a real one. **Overdrive** runs the CPU as fast as the
  memory allows, without these holds; video, sound and timers keep their speed.
- F18A video, SN76489 sound
- 128K, 512K or 1M of AMS memory (also the 32K expansion)
- Speech synthesizer
- SID Master 99 ("SID Blaster") card with a 6581
- Three disk drives, images up to 400K
- Two joysticks, PS/2 keyboard

## SD card
FAT16 or FAT32. The console's own ROMs are not included; put them in a
folder `TI99` (or the root):

| File | |
|---|---|
| `994AROM.BIN` | console ROM, 8K |
| `994AGROM.BIN` | console GROM, 24K |
| `SPCHROM.BIN` | the speech synthesizer's ROM, 32K, if wanted. Without it programs can still speak their own words, but the built-in ones aren't there, and Extended BASIC hangs in `CALL SAY` |
| `AMSPAGE.DAT` | only for an AMS of 512K or 1M, see below |

Cartridges are `.BIN` files anywhere on the card. The letter before `.BIN`
says what is in it, and files with the same name are one cartridge:

| Letter | |
|---|---|
| `C` | ROM at >6000; over 8K: banks, as `8` |
| `D` | second ROM bank |
| `G` | GROM from >6000, up to 40K; over 40K, or with an `E` file, an UberGROM's 128K flash |
| `E` | an UberGROM's EEPROM, 4K |
| `8` | banked ROM up to 32M ("non-inverted": writing to >6000 selects the first bank, >6002 the second...); over 32M: a Gigacart, up to 512M |
| other | a ROM alone, as `8` |

Inverted ROMs (`3`, `9`) are not supported. One with another name (such as
TurboForth's `TurboForth32k.bin`) can't be told apart and doesn't start.

ROMs over 256K (over 128K with an UberGROM) and an UberGROM's GROM stay on the card and are read as they
are needed, 8K at a time, and the next 8K in advance:

- When a program jumps to 8K that isn't in memory, it stops for about 6ms.
  Reading on from one 8K to the next needs no wait.
- Such a file must be in one piece on the card. The menu says so if it isn't:
  copy it again, best to an empty card.
- The card must stay in. If it is taken out, the menu comes up when the next
  part is needed; put the card back and use `[Reset]`.

**UberGROM:** 120K GROM in 16 bases, 15K RAM, the EEPROM, the flash
controller and the timer. GPIO, ADC and UART aren't connected, and there is no
recovery program. The file `E` holds the map of the GROM: without it there is
no GROM (a file of nothing but >FF gets the firmware's default). What programs
write to the EEPROM is in the file half a second after the last write; flash
commands change the `G` file at once.

**Gigacart:** the bank is 12 address bits (the low ones) and the low 4 data
bits of a write to >6000. The real board has 2 of the data bits, for 128M;
the others only count in a bigger file. If the file is exactly 128M, 256M or
512M, its last 256 bytes are GROM at >8000. The flash chip can't be
programmed. The menu looks at the whole file's place on the card before it
loads it: with 4K clusters that takes a few seconds for 512M, with 32K less
than one.

## Speech
The synthesizer's chip, a TMS5200, at >9000 and >9400. It holds the CPU as
long as measured on a real one; in Overdrive only when it has to (a full
buffer, a byte from its ROM). It stops while the menu is open and goes on
after it.

## SID
The SID Master 99 card's chip, a 6581 at 1MHz. Register n is at >5800 + 2n
(write-only, in the word's high byte; it repeats every 64 bytes up to >5FFF).
The card has no CRU bit: it is there while the last CRU write was below
>1000. Another card's CRU bits, such as a disk access, turn it off, and that
resets the SID: it is silent and its registers are cleared. The next CRU
write to the keyboard or the 9901 turns it on again, and the last value
written to the SID is then written again, as the card's latches do. CRU reads
(TB, STCR) change nothing. This is from the layout of the board (rev. H6); its
own console reset line isn't connected, but the TI's search for cards resets
the SID at every start. The filter curve and the combined
waveforms are approximations, as in the C64 core.

## AMS memory
`[AMS memory]` in the menu chooses 128K, 512K or 1M; it changes at the next
start or `[Reset]`, which then clears the memory. The choice stays over the
reset button, not over power-off.

- 128K is all in the board's memory: nothing to wait for, no file.
- 512K and 1M need `AMSPAGE.DAT`, 1M (512K is enough for 512K), in one piece,
  not read-only: `tools/ti99_amspage.py` makes it. 32 pages of 4K are in the
  board's memory, the others in the file. A program finds a page missing only
  when it writes a mapping register; the TI stops there while it is read. A
  page that was never written needs no reading.
- A page that has to make room is usually saved ahead of time, while the
  program goes on.
- Video and sound go on meanwhile, but interrupts are late.
- The card must stay in. If a page is wanted while it is out, the menu comes
  up: put it back, then ESC.

## Disks
Disk images are `.DSK` files, plain sector dumps (as Classic99's; not PC99's
track dumps) of up to 400K.

- The drives are empty at power-on. A disk stays in until `0`, or power-off;
  also over the reset button and when the SD card was out, if the file is
  still there. In the menu,
  `1`-`3` choose the drive (`>` marks it) and ENTER on an image puts it in;
  `0` takes the drive's disk out. The TI goes on with ESC.
- Everything is written to the card before the call returns. The light blinks
  during card access; when it is steady it's safe to switch off.
- An image whose file is read-only is a write-protected disk.
- An image must be in one drive only. If it is in more than 24 pieces on the
  card, copy it again.
- A new disk: `tools/ti99_mkdsk.py NEW.DSK 1600` (400K; 360 sectors are 90K),
  or format any image of the size wanted. An image's size never changes, so
  formatting it for more sectors gives as many as fit.

The disk DSR (CRU 1100) works with files and sectors, there is no TI disk
controller chip: programs that talk to one directly don't work (copy-protected
disks, some disk copiers). It behaves as TI's DSR does for everything else: `DSKn.`,
`DSK.name.`, catalogs, all file types, `CALL FILES`, and subprograms >10->16. It
reserves the same VDP memory, though it doesn't use it.

When a disk is full, TI's DSR sometimes gives up with a sector or two still
free; ours uses them all. As with TI's, a SAVE that didn't fit leaves an
incomplete file, to be deleted.

## Controls
- **Alt-F12** (or Select on a SNES pad): the menu. The TI stops meanwhile.
  ESC goes on where it was. ENTER on a cartridge only loads it, so that you
  can put disks in as well; then `[Reset]` starts it (at power-on, ESC or
  `[Start]`).
  `[Reset]` also puts the F18A's first 16 colours back to the 9918A's: its own
  reset leaves the palette as a program set it.
  TAB jumps between the actions at the top and the files, and back to where it was.
- **Alt-F11**: Overdrive on and off. Keys repeat at the normal rate in it in
  TI BASIC and Extended BASIC; programs that count loops themselves are fast.
- The reset button starts the core again, without a cartridge.
- Keyboard: as with Tursi's PS/2 keyboard adapter. Alt is FCTN; F1-F9,
  arrows, Delete and so on are what they are there. QUIT (FCTN-=) is
  **Ctrl-Alt-=**, so that it isn't hit by accident. Caps Lock is on at
  the start and is ALPHA LOCK (it doesn't disturb the joysticks). Not
  there: the lock keys' lights.
- ColecoVision controllers: joysticks 1 and 2, either button is fire; the
  keypad types digits, `*` is REDO, `#` is BACK
- SNES pad: joystick 1, A or B fire; Start `1`, Y `2`, X `3`, L BACK, R REDO

## Building
`make` in `build/` (ISE 14.7, see its Makefile). The loader needs
[tms9900-gcc](https://github.com/mburkley/tms9900-gcc), gcc patch 1.35.
`loader/lib.s` replaces that compiler's 32-bit right shift, which is wrong
for counts below 16 in older builds of it. The Makefile also checks for a bug
that loses a function's return address.

Tests: `sim/cpu` (the 9900 against Classic99's), `sim/speech`, `sim/keys`
(the keyboard against the adapter's C code), `sim/core` (the whole core), `sim/9901`,
`sim/cart` (a test cartridge, `TITEST8.BIN`, also for the real board),
`sim/pages` (the pages from the card alone, with card errors), `sim/pagecart`
(test cartridges for them, also for the real board: ROM only, UberGROM and
Gigacart),
`sim/sid` (the SID against the C64 core's, sample by sample), `sim/sidcart`
(a test cartridge for it, `TISID8.BIN`, for the ears),
`sim/amscart` (a test cartridge for the AMS, `TIAMS8.BIN`: its size, then random
pages for ever),
`sim/f18a` (sprites per line, sprite number in the status, display off), `sim/dsr` (the disk DSR against TI's own, with
random calls).

## Credits
- Keyboard tables and behaviour: PS/2 keyboard adapter by Mike Brent
  (Tursi, harmlesslion.com), used with permission
- UberGROM and Gigacart: by Mike Brent; written after their sources
- SID Master 99: card by Marc Hull and Jim Fetzner; the addresses were checked
  against MAME's description of it by Michael Zapf and the board's layout
- F18A and SN76489: Matthew Hagerty
