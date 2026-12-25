# Phoenix PC/XT core

An IBM PC/XT-class computer for the CollectorVision Phoenix: an 80186
(Next186) CPU, 448K of RAM, MCGA-style video (CGA modes plus 320x200 in
256 colours) over HDMI, an Adlib (OPL2) and the PC speaker, a PS/2
keyboard, and the SD card as the hard disk.

Status: works on hardware: FreeDOS and MS-DOS 6.22 (installed from floppy
images), QBASIC/EDIT, TOPBENCH, mode 13h games, Adlib, the floppy menu and
the speed keys.

Based on:
- [Next186](https://opencores.org/projects/next186_soc_pc) by Nicolae
  Dumitrache (CPU, cache, PIC, PIT, 8042, BIOS; LGPL)
- the ZX-Uno port [next186lite_graphics_gremlin](https://github.com/spark2k06/next186lite_graphics_gremlin)
  by DistWave and @spark2k06 (512K SRAM version, CGA BIOS routines from
  Sergey Kiselev's Micro8088 BIOS; GPLv3)
- [JTOPL](https://github.com/jotego/jtopl) by Jose Tejada (OPL2; GPLv3)

The core as a whole is GPLv3 (`LICENSE`).

## Using it

1. Put a hard disk image (`*.IMG` or `*.IMA`) in the root folder of a
   FAT16 or FAT32 SD card. It must not be fragmented: copy it to a freshly
   formatted card. With several, the BIOS lists them and you pick one by
   number. With none, the whole SD card is the hard disk (handy with
   FreeDOS, which reads FAT32).
   Files of a floppy size (160K, 180K, 320K, 360K, 720K, 1.2M, 1.44M, 1.68M,
   2.88M) are floppy images for drive A: instead (up to 35).
2. Install the core file (`build/CORE18.PHX`) with the Phoenix boot loader.
3. Power up with the card inserted. If there are floppy images, the BIOS
   lists them: press an image's key (1-9, A-Z) to put it in drive A: and
   boot from it, or Enter (or wait 5 seconds) to boot from the hard disk
   with drive A: empty. Space stops the 5-second timer.

Changing floppies: Ctrl+Alt+F12, Select on the SNES pad or * on the
ColecoVision keypad. In the text modes a menu lists the images (key = put
it in, 0 = eject, F5 = read the SD card again, Esc = cancel); in the
graphics modes it puts in the next image (one beep; two beeps = drive
empty). F5 lets you add images without rebooting: take the card out, copy
the image to it, put it back, F5. The disk in the drive stays in if its
file is still there. Don't change or move the hard disk image file while
the PC runs. It is an NMI, so it works in
programs that have their own keyboard handler. DOS notices the change at
its next access to A: (the change line).

Images from DOSBox, 86Box and others work: the BIOS takes the disk
geometry (heads, sectors per track) from the image's own boot sector, and
also has the INT 13h extensions (LBA). An image is a raw hard disk: an MBR,
a partition and its boot sector. `sim/mkhdd.py hdd` makes a FreeDOS one.

| Keys | |
|---|---|
| Ctrl+Alt+Keypad - / + | CPU speed: 25MHz, 1/3, 1/9, 1/36 (about an IBM XT) |
| Ctrl+Alt+F12 | change floppy |
| Ctrl+Alt+Del | warm reboot |
| Ctrl+Alt+Backspace | reset the whole machine |
| Reset button | reset the whole machine |

The SNES pad and a ColecoVision controller in port 1 type the numeric
keypad arrows (8/2/4/6), Enter (fire 1: SNES A/X, left fire) and Space
(fire 2: SNES B/Y, right fire). SNES Select or ColecoVision * changes the
floppy.

The RGB LED blinks off and on while the SD card is in use (hard disk, floppies,
the menu); it is steady yellow otherwise.

## What it is

| | |
|---|---|
| CPU | Next186 (80186 instruction set) at 25MHz, 2K write-back cache; much faster than an XT at full speed |
| RAM | 448K conventional (INT 12h), no EMS or extended memory |
| Video | MCGA: CGA text 40/80 columns, CGA 320x200x4 and 640x200x2, MCGA 320x200x256 (13h) and 640x480x2 (11h), 256-colour DAC; 3D8h bit 6 gives Tandy-style 320x200x16. Output 640x480 at 60Hz, 200-line modes doubled. INT 10h AX=1A00h reports MCGA, so games choose MCGA/VGA 256 colours or CGA, never EGA. |
| Sound | Adlib at 388h, PC speaker |
| Disk | INT 13h hard disk 80h on the SD card (an image file or the whole card), floppy drive A: (image files, with change line) |
| Not there | floppy controller hardware (copy-protected booters that program it won't run), EGA/VGA planar modes (0Dh, 10h, 12h, mode X), mouse, serial/parallel ports, game port, real-time clock |

Why MCGA and not VGA: VGA's planar modes need 256K of video memory, and
the SRAM (512K) also holds the PC's RAM. The video window takes 64K of it,
which leaves 448K for DOS. The block RAM (32 x 2K) is too small for video
memory.

## Layout

- `rtl/pcxt_phoenix_top.vhd`: top level (same ports as `rtl/phoenix_top`,
  uses `rtl/phoenix.ucf`): PLL, reset, pads, HDMI.
- `rtl/pcxt_phoenix.v`: the PC: CPU, memory map, I/O ports, SD port,
  throttle, audio mix and filter. The memory map and port list are at the
  top of the file.
- `rtl/pcxt_mem.v`: 100MHz SRAM controller with three clients: cache line
  fills/write-backs, uncached CPU accesses to the video window, and video
  line fetches.
- `rtl/pcxt_cache.v`: the Next186 cache (8 lines of 256 bytes) with a new
  memory interface.
- `rtl/pcxt_video.v`: CRTC/CGA/MCGA registers, DAC, and the line-buffered
  HDMI renderer.
- `rtl/next186/`, `unit186.v`, `PIC_8259.v`, `timer8253.v`, `KB_8042.v`:
  from Next186 / the ZX-Uno port (the 8042 is changed for one PS/2 port and
  the speed keys). `rtl/jtopl2/`: JTOPL.
- `rtl/gen_tables.py`: the 8x8 font and the default palette (`*.hex`).
- `bios/`: the BIOS. `bios.asm` is the ZX-Uno Next186 BIOS with the changes
  recorded in `patch_bios.py`; `pcxt_ext.inc` (FAT image finder, disk
  geometry, MCGA INT 10h) and `pcxt_fd.inc` (floppy drive A:, menus) are
  new. 32K at F000:8000. Built with JWasm (`tools/jwasm-src`).
- `build/`: ISE build (`make`), core file `CORE18.PHX`.
- `sim/`: Verilator simulation with an SD card and PS/2 keyboard model.

Third-party sources used for reference (the Next186 repositories, FreeDOS)
are fetched into `ext/`, which is not in git.

## Building

```sh
make -C tools/jwasm-src -f GccUnix.mak     # once: the assembler
cd pcxt/build && make                      # BIOS, ISE build, CORE18.PHX
```

Resource use: about 6,500 LUTs (71%), 2,030 of 2,278 slices, 18 RAMB16 +
5 RAMB8. Timing is met at 25MHz and 100MHz.

## Simulation

```sh
cd pcxt/sim
make images     # fetches FreeDOS, makes dos.img and SD card images
make boot       # 8 simulated seconds: BIOS, FreeDOS, prompt (~4 minutes)
make test13     # TEST13.COM: MCGA mode 13h and an Adlib note
make floppy     # boots FREEDOS.IMA from the floppy menu
make speedtest  # SPEED.COM: loop counts at the four CPU speeds
make vidrw      # VIDRW.COM: reads back video memory with byte, word and
                # odd-address accesses, counts wrong bytes (all 0)
make card       # out/card: PCXT.IMG (FreeDOS hard disk with TEST13, ADLIB,
                # SPEED, VIDRW and TOPBENCH) and FREEDOS.IMA, for a real SD card
```

The testbench writes frames (`out/*.ppm`, `ppm2png.py` converts them), the
text screen (`--text`), audio (`--wav`), and types keys (`--keys ms:text`).
`make DEBUG=1` (after `make clean`) adds `--trace-io` and `--trace-mem`, at
a sixth of the speed.

## Things to know

- The CPU starts at full speed (TOPBENCH score about 36). Old games that
  time themselves with delay loops run too fast; slow down with
  Ctrl+Alt+Keypad -. The slowest level (1/36) is meant to be about an IBM
  XT. SPEED.COM shows the loop rate at each level.
- CPU accesses to video memory are uncached and slower (about 0.4us a word),
  roughly like a real ISA video card.
- Writes to the hard disk go straight to the image file on the SD card.
