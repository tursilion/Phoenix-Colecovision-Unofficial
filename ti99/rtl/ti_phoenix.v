// TI-99/4A for the CollectorVision Phoenix.
//
// Everything runs from the 25MHz pixel clock, except the F18A video chip,
// which also takes the 100MHz clock.  The 9900 (tms9900.v) counts its
// time in 3MHz cycles and works ahead of it.
//
// The TI:
//   0000-1FFF  console ROM
//   2000-3FFF  RAM (AMS)
//   4000-5FFF  peripherals: the disk DSR (CRU 1100), the AMS's registers
//              (CRU 1E00)
//   5800-5FFF  the SID card's 6581, write-only: register n at 5800 + 2n.
//              It answers unless the last CRU access was at 1000 or above.
//   6000-7FFF  cartridge ROM; a write latches its address as the 8K bank
//              (a Gigacart: and 4 data bits, above it)
//   8000-83FF  the scratchpad, 256 bytes four times
//   8400       sound        8800, 8C00  VDP      9000, 9400  speech
//   9800, 9C00 GROM         A000-FFFF   RAM (AMS)
//
// There is no second CPU.  The 9900 itself runs the menu and the loader
// (loader/) in an overlay: another memory map, with its own ROM, RAM and
// ports, in which it runs without waits.  It enters it
//   - at reset (vector 0000),
//   - through its LOAD interrupt, when the menu is asked for.  The vector
//     is the overlay's, so R13-R15 go to the overlay's RAM and the TI's
//     memory isn't touched.  The next RTWP after a write to port 16 goes
//     back.
//   - the same way, when the disk DSR is called.  Its ROM is only entry
//     points that set CRU bit 1102; the loader (dsk.c) does the work.
//
// SRAM (512K), in 8K pages:
//   0-15   AMS, or 32 of its 4K pages (see there)
//                                  16  console ROM     17-19  console GROM
//   20-21  the overlay's RAM; its first 256 bytes are the TI's scratchpad
//   22-23  the speech ROM's first half; or UberGROM's RAM (15K) and flash
//          registers (22-23 end: 3C00)
//   24     UberGROM's EEPROM or a Gigacart's GROM; second half: the disk
//          DSR's ROM (4K) and buffers
//   25-29  cartridge GROM          30-61  cartridge ROM
//          or pages of both from the SD card (ti_pages.v)
//   60-61  with an UberGROM: the speech ROM's first half
//   62-63  the speech ROM's second half
//
// The overlay's map:
//   0000-6FFF  ROM (28K block RAM)
//   7000-77FF  on-screen display RAM (40x30 characters)
//   7800-7FFF  ports
//   8000-9FFF, A000-BFFF  two 8K windows into the SRAM (ports 08, 0A)
//   C000-FFFF  RAM (pages 20-21); FFFC-FFFF read as ROM 0004-0007
//
// The overlay's ports (words, at 7800).  The 9900 reads a word before it
// writes it, so a port whose read does something has no write.
//   00 W  SPI: send the low byte   R  the last two bytes received
//   02 R  the last two bytes received, and get two more
//   04 W  bit0 SD select, bit1 slow clock, bit2 forget the card was out
//      R  bit6 card present, bit5 the card has been out, bit4 a page of the
//         cartridge couldn't be read
//   06 W  SPI: send two bytes
//         (00-06 wait until the transfer before is done)
//   08, 0A W  the windows' pages
//   0C W  bit0 display on (sound off, keys to the menu), bit1 LED
//   0E R  frame counter (60Hz)
//   10 R  bit8 there is a PS/2 scan code, bits 7-0 the code (this takes it)
//   12 R  pad: 0 up, 1 down, 2 left, 3 right, 4 fire 1, 5 fire 2, 6 menu
//   14 R  why: bit0 the disk DSR, bit1 menu, bit2 power-on or reset button,
//         bit3 UberGROM's EEPROM was written, bit4 a command for its flash,
//         bit5 an AMS page isn't there
//      W  clear them
//   16 W  the next RTWP leaves
//   18 W  reset the TI, and leave
//   1A W  mask for the cartridge ROM's 8K bank
//   1C W  the cartridge: bit0 it has ROM, bit1 which comes from the card,
//         bit2 it is an UberGROM, bit3 a Gigacart, bit4 it has GROM in
//         pages 25-29, bit5 the card counts bytes
//   1E RW bit0 Overdrive
//   20, 22 W  where the ROM file starts on the card (high, low word)
//   24, 26 W  and an UberGROM's GROM file
//   28 W  the AMS: bit0 it is bigger than the SRAM, bit1 512K (else 1M)
//   40-5F RW an AMS register: R bit 13 the page is there, bits 12-8 its
//         frame, 7-0 the register; W the first two, in bits 5-0
//   60 W  what is in a frame: bits 12-8 the frame, 7-0 the page; it is
//         clean then.  R of the frame chosen with 62: bit15 it was written,
//         bit14 used, 7-0 the page
//   62 W  bits 4-0 choose a frame, bit8 forget that it was used
//   80-87 the VDP: 80 R data, 82 R status, 84 W data, 86 W address

`timescale 1ns / 1ps

module ti_phoenix
  #( parameter LOADER_FILE = "ti_loader.hex"
   )
   ( input             clk           // 25MHz
   , input             clk100        // 100MHz, for the F18A
   , input             reset         // power-on / reset button: back to the menu

   // External SRAM.  The data bus tri-state is done at the top level.
   , output reg [18:0] sram_addr = 0
   , output reg  [7:0] sram_dout = 0
   , input       [7:0] sram_din
   , output reg        sram_doe = 0
   , output reg        sram_we_n = 1
   , output reg        sram_oe_n = 0

   // SD card SPI
   , output            sd_cs_n
   , output            sd_sclk
   , output            sd_mosi
   , input             sd_miso
   , input             sd_cd_n

   // PS/2 keyboard
   , input             ps2_clk
   , input             ps2_data

   // Joysticks, 1 = on: 0 up, 1 down, 2 left, 3 right, 4 fire (5: a second
   // button, for the menu); keypads: 0-9, 10 REDO, 11 BACK, 15 none
   , input       [5:0] joy1
   , input       [4:0] joy2
   , input       [3:0] pad1
   , input       [3:0] pad2
   , input             menu_btn

   // 640x480 video
   , output      [7:0] vid_r
   , output      [7:0] vid_g
   , output      [7:0] vid_b
   , output            vid_hsync_n
   , output            vid_vsync_n
   , output            vid_blank

   // Audio, signed
   , output reg [15:0] audio = 0

   , output            led
   );

// ---------------------------------------------------------------------------
// Reset and clocks

reg  [4:0] t_rst = 5'd31;         // reset counter
reg        t_reset = 1;
reg        ovl /*verilator public_flat*/ = 1;    // the overlay is on
reg        osd_on /*verilator public_flat*/ = 0;
reg        overdrive = 0;
wire       load_ack, rtwp_done;
wire       ov = ovl || load_ack;  // from LOAD's first access on

// The CPU loses a clock in every frame.  A status read just when the VDP
// sets its frame flag clears it unseen, as on a 9918A.  There the CPU and
// the VDP drift apart; here a loop that fits a whole number of times into a
// frame would miss the flag for ever.
wire       frame_tick;
reg        slip = 0;              // the bus still has to lose it

// 3MHz: 3 ticks in 25 clocks; 3.58MHz for the sound: every 7th (3.57)
reg  [4:0] c3 = 0;
reg        tick = 0;
reg  [2:0] c7 = 0;
reg        psg_en = 0;
always @(posedge clk) begin
  tick   <= c3 >= 5'd22;
  if (!frame_tick) c3 <= c3 >= 5'd22 ? c3 - 5'd22 : c3 + 5'd3;
  if (frame_tick) tick <= 0;
  c7     <= c7 == 3'd6 ? 3'd0 : c7 + 1'd1;
  psg_en <= c7 == 3'd6;
end

// ---------------------------------------------------------------------------
// 9900

wire        c_req, c_we;
wire [15:0] c_a, c_wd;
reg         c_ack;
reg  [15:0] c_rd;
wire [11:0] cru_a;
wire        cru_d, cru_stb, cru_rd;
wire        cru_q;
wire        int_req;
reg         why_call = 0, why_menu = 0, why_cold = 1, why_flash = 0, why_ams = 0;
reg         ee_dirty = 0;         // the EEPROM isn't saved yet
reg   [5:0] ee_t = 0;             // frames until that is done
reg   [6:0] hold = 0;             // READY held by a device, in 3MHz cycles
wire        sp_wait;              // READY held by the speech chip itself
wire        pg_wait /*verilator public_flat*/;              // a page is on its way from the card

// The console ROM and the scratchpad are 16 bits wide, the rest goes
// through the multiplexer
wire        fast16 = c_a[15:13] == 0 || c_a[15:10] == 6'b100000;

tms9900 cpu
  ( .clk(clk), .reset(t_reset), .tick(tick), .turbo(ov || overdrive), .freeze(c_req && (hold != 0 || pg_wait || sp_wait))
  , .mem_req(c_req), .mem_we(c_we), .mem_addr(c_a), .mem_wdata(c_wd), .mem_iaq()
  , .mem_ack(c_ack), .mem_rdata(c_rd), .slow(!fast16)
  , .cru_addr(cru_a), .cru_out(cru_d), .cru_stb(cru_stb), .cru_rd(cru_rd), .cru_in(cru_q)
  , .int_req(int_req && !ov), .load_req(!ov && (why_call || why_menu || why_flash || why_ams || (ee_dirty && ee_t == 0)))
  , .load_ack(load_ack), .rtwp_done(rtwp_done)
  );

// ---------------------------------------------------------------------------
// CRU: the 9901 (0000-0FFE), the disk DSR (1100), the AMS (1E00)

wire        vdp_int_n;
wire  [7:0] key_rows;
wire  [2:0] key_col;
wire        alpha_n;
wire        q9901;
reg   [7:0] joy_rows;
wire        cru_we = cru_stb && !ov;

ti_9901 t9901
  ( .clk(clk), .reset(t_reset), .tick(tick && !ov)
  , .bit_a(cru_a[4:0]), .we(cru_we && cru_a[11:9] == 0), .re(cru_rd && !ov && cru_a[11:9] == 0), .d(cru_d), .q(q9901)
  , .vdp_int_n(vdp_int_n), .rows(key_rows & joy_rows)
  , .col(key_col), .alpha_n(alpha_n), .int_req(int_req)
  );
assign cru_q = cru_a[11:9] != 0 || q9901;

reg         ams_regs = 0, ams_map = 0, dsk_on = 0;
wire        dsk_cru = cru_we && cru_a[11:7] == 5'b10001;             // 1100-11FE
always @(posedge clk) begin
  if (cru_we && cru_a[11:7] == 5'b11110) begin     // 1E00-1EFE
    if (cru_a[2:0] == 0) ams_regs <= cru_d;
    if (cru_a[2:0] == 1) ams_map <= cru_d;
  end
  if (dsk_cru && cru_a[6:0] == 0) dsk_on <= cru_d;
  if (t_reset) begin ams_regs <= 0; ams_map <= 0; dsk_on <= 0; end
end

// Keyboard
wire [7:0] kb_code, kb_last;
wire       kb_avail, kb_stb, key_od, key_menu;
reg        kb_pop = 0;
ti_ps2 ps2
  ( .clk(clk), .reset(reset), .ps2_clk(ps2_clk), .ps2_data(ps2_data)
  , .code(kb_code), .avail(kb_avail), .pop(kb_pop), .stb(kb_stb), .last(kb_last)
  );
ti_keys keys
  ( .clk(clk), .reset(reset), .stb(kb_stb), .code(kb_last), .menu(osd_on)
  , .col(key_col), .alpha_n(alpha_n), .rows(key_rows), .altf11(key_od), .altf12(key_menu)
  );

// Joysticks (columns 6, 7) and keypads
reg  [5:0] j1 = 0;
reg  [4:0] j2 = 0;
reg  [3:0] p1 = 15, p2 = 15;
reg  [1:0] menu_s = 0;
reg        menu_d = 0;

// A keypad's key in the matrix: {column, row}; REDO and BACK with FCTN
function [5:0] padkey(input [3:0] p);
  case (p)
  4'd1:    padkey = {3'd5, 3'd4};
  4'd2:    padkey = {3'd1, 3'd4};
  4'd3:    padkey = {3'd2, 3'd4};
  4'd4:    padkey = {3'd3, 3'd4};
  4'd5:    padkey = {3'd4, 3'd4};
  4'd6:    padkey = {3'd4, 3'd3};
  4'd7:    padkey = {3'd3, 3'd3};
  4'd8,
  4'd10:   padkey = {3'd2, 3'd3};
  4'd9,
  4'd11:   padkey = {3'd1, 3'd3};
  4'd0:    padkey = {3'd5, 3'd3};
  default: padkey = {3'd7, 3'd7};          // none
  endcase
endfunction
wire [5:0] k1 = padkey(p1), k2 = padkey(p2);
always @* begin
  joy_rows = 8'hFF;
  if (key_col == 6) joy_rows = ~{3'b000, j1[0], j1[1], j1[3], j1[2], j1[4] | j1[5]};
  if (key_col == 7) joy_rows = ~{3'b000, j2[0], j2[1], j2[3], j2[2], j2[4]};
  if (k1 != 6'o77 && key_col == k1[5:3]) joy_rows[k1[2:0]] = 0;
  if (k2 != 6'o77 && key_col == k2[5:3]) joy_rows[k2[2:0]] = 0;
  if (key_col == 0 && (p1[3:1] == 3'b101 || p2[3:1] == 3'b101)) joy_rows[4] = 0;
end

// ---------------------------------------------------------------------------
// The overlay's ROM, 28K

reg  [15:0] lrom [0:14335];
reg  [15:0] lrom_q;
initial $readmemh(LOADER_FILE, lrom);
wire [13:0] lrom_a = c_a[15] ? {12'd1, c_a[1]} : c_a[14:1];
always @(posedge clk)
  lrom_q <= lrom[lrom_a];

wire [15:0] osd_q;
wire        osd_we = c_req && c_we && ov && c_a[15:11] == 5'b01110 && c_ack;

// ---------------------------------------------------------------------------
// SD card SPI: one or two bytes at a time

reg        spi_sel = 0;
reg        spi_slow = 1;
reg        spi_busy = 0;
reg [15:0] spi_tx = 16'hFFFF, spi_rx = 16'hFFFF;
reg  [3:0] spi_bit = 0;
reg  [4:0] spi_div = 0;
reg        spi_sclk_r = 0;
reg        spi_go = 0, spi_two = 0;
reg [15:0] spi_txd = 16'hFFFF;
reg        led_r = 0;
reg        card_out = 1;
reg [18:0] cd_n = 0;               // the switch bounces: out is out for 20ms
reg  [1:0] cd_s = 2'b11;
wire       pg_sel, pg_go, pg_busy, pg_err;
wire [7:0] pg_txd;
assign sd_cs_n = !(spi_sel || pg_sel);
assign sd_sclk = spi_sclk_r;
assign sd_mosi = spi_tx[15];
assign led     = spi_sel | pg_sel | led_r;
wire   spi_tick = !spi_slow || spi_div == 5'd31;

always @(posedge clk) begin
  cd_s <= {cd_s[0], sd_cd_n};
  spi_div <= spi_tick ? 5'd0 : spi_div + 1'd1;
  if (pg_go) begin
    spi_tx     <= {pg_txd, 8'hFF};
    spi_busy   <= 1;
    spi_bit    <= 4'd7;
    spi_sclk_r <= 0;
    spi_div    <= 0;
  end else if (spi_go) begin
    spi_tx     <= spi_two ? spi_txd : {spi_txd[7:0], 8'hFF};
    spi_busy   <= 1;
    spi_bit    <= spi_two ? 4'd15 : 4'd7;
    spi_sclk_r <= 0;
    spi_div    <= 0;
  end else if (spi_busy && spi_tick) begin
    if (!spi_sclk_r) begin
      spi_sclk_r <= 1;
      spi_rx     <= {spi_rx[14:0], sd_miso};
    end else begin
      spi_sclk_r <= 0;
      spi_tx     <= {spi_tx[14:0], 1'b1};
      spi_bit    <= spi_bit - 1'd1;
      if (spi_bit == 0) spi_busy <= 0;
    end
  end
end

reg  [7:0] frames = 0;
always @(posedge clk)
  if (frame_tick) frames <= frames + 1'd1;

// ---------------------------------------------------------------------------
// Memory map

reg  [5:0] win0 = 0, win1 = 0;
reg  [5:0] cart_mode = 0;
wire       cart_rom  = cart_mode[0];
wire       cart_pgd  = cart_mode[1];
wire       uber      = cart_mode[2];
wire       giga      = cart_mode[3];
wire       cart_grom = cart_mode[4];
reg [15:0] cart_mask = 0, cart_bank = 0;
wire       pg_rom_ok, pg_grom_ok;
wire [5:0] pg_rom_slot, pg_grom_slot;
wire [5:0] cart_page = cart_pgd ? pg_rom_slot : 6'd30 + cart_bank[5:0];
reg [31:0] rom_at = 0, grom_at = 0;
wire       crom_wait = !ov && c_req && !c_we && c_a[15:13] == 3'd3 && cart_rom && cart_pgd && !pg_rom_ok;

// AMS registers.  With 512K or 1M (ams_big) the 128K of SRAM are frames for 32
// of the pages; the others are in a file on the SD card.  The CPU only gets
// to a page through a register, so when one is written the page is looked for
// in the frames' tags (32 clocks at most).  If it isn't there, LOAD calls the
// loader (ams_page in menu.c) before the next instruction.  Frames 2, 3 and
// A-F always hold the pages of those numbers, which are the memory while the
// mapper is off.
reg  [7:0] ams [0:15];
wire       ams_sel = ams_regs && c_a[15:13] == 3'b010;
reg        ams_we;
always @(posedge clk) if (ams_we) ams[c_a[4:1]] <= c_wd[15:8];
wire [3:0] ams_i = ams_sel || ov ? c_a[4:1] : c_a[15:12];
wire [7:0] ams_q = ams[ams_i];
reg        ams_big = 0, ams_512 = 0;
reg  [5:0] fr [0:15];             // a register's frame; bit 5: the page is there
reg        fr_we;
reg  [5:0] fr_d;
always @(posedge clk) if (fr_we) fr[c_a[4:1]] <= fr_d;
wire [5:0] fr_q = fr[ams_i];
reg  [7:0] atag [0:31];           // the frames' pages
reg        adirty [0:31], aused [0:31];
reg  [4:0] a_n = 0, a_sel = 0;    // the frame looked at; the one the loader chose
wire       a_look;
wire [4:0] a_i = a_look ? a_n : a_sel;
wire [7:0] atag_q = atag[a_i];
wire       a_hit = atag_q == {c_wd[15] & !ams_512, c_wd[14:8]};
wire       a_ram = c_a[4:1] == 2 || c_a[4:1] == 3 || c_a[4:1] >= 10;
reg        atag_we, adirty_we, aused_we;
always @(posedge clk) begin
  if (atag_we)   atag[c_wd[12:8]] <= c_wd[7:0];
  if (adirty_we) adirty[ov ? c_wd[12:8] : sram_addr[16:12]] <= !ov;
  if (aused_we)  aused[ov ? c_wd[4:0] : a_n] <= !ov;
end

localparam [2:0] D_SRAM = 0, D_NONE = 1, D_LROM = 2, D_OSD = 3, D_PORT = 4,
                 D_VDP = 5, D_GROM = 6, D_AMS = 7;
reg  [2:0] dev;
reg [18:0] ma;                    // SRAM address (even)
reg        mw;                    // it can be written
always @* begin
  ma  = {6'd20, 5'd0, c_a[7:1], 1'b0};             // scratchpad
  dev = D_NONE;
  mw  = 0;
  if (ov) begin
    if (c_a[15]) begin
      dev = D_SRAM;
      mw  = 1;
      ma  = {c_a[14] ? {5'd10, c_a[13]} : c_a[13] ? win1 : win0, c_a[12:1], 1'b0};
      if (c_a[14:2] == 13'h1FFF && !c_we) dev = D_LROM;
    end else if (c_a[14:12] != 3'b111) dev = D_LROM;
    else if (!c_a[11])                 dev = D_OSD;
    else                               dev = !c_a[7] ? D_PORT : c_a[2] == c_we ? D_VDP : D_NONE;
  end else
    case (c_a[15:13])
    3'd0: begin dev = D_SRAM; ma = {6'd16, c_a[12:1], 1'b0}; end
    3'd2:
      if (ams_sel) dev = D_AMS;
      else if (dsk_on && !c_a[12]) begin dev = D_SRAM; ma = {6'd24, 1'b1, c_a[11:1], 1'b0}; end
    3'd3: if (cart_rom) begin dev = D_SRAM; ma = {cart_page, c_a[12:1], 1'b0}; end
    3'd4:
      case (c_a[12:10])
      3'd0:       begin dev = D_SRAM; mw = 1; end
      3'd2, 3'd3: if (c_a[10] == c_we) dev = D_VDP;
      3'd6, 3'd7: if (c_a[10] == c_we) dev = D_GROM;
      default: ;
      endcase
    default: begin                                 // RAM
      dev = D_SRAM;
      mw  = 1;
      ma  = {2'b00, ams_map ? (ams_big ? fr_q[4:0] : ams_q[4:0]) : {1'b0, c_a[15:12]}, c_a[11:1], 1'b0};
    end
    endcase
end
wire snd_sel = !ov && c_we && c_a[15:10] == 6'b100001;

// The SID Master 99 ("SID Blaster").  It has no CRU bit or ROM of its own:
// it is there while the last CRU write was below 1000; reads don't count.
// While it isn't, the SID is held in reset (from the board's layout, rev. H6:
// U3 latches A3 with CRUCLK, for the decoder, the SID's RES and the LED).
// The board's latches write the last value to the SID until the next write,
// so that it is there again after the reset: sid_redo.
// In Overdrive a write waits until the chip has seen the one before it (it
// looks once a microsecond).
reg        sid_on = 0, sid_on1 = 0, sid_on2 = 0;
reg  [4:0] sid_la = 0;
reg  [7:0] sid_ld = 0;
wire       sid_redo = sid_on1 && !sid_on2;
wire       sid_sel = !ov && c_we && c_a[15:11] == 5'b01011 && sid_on;

// Speech: 9000 read, 9400 write
wire       sp_sel = !ov && c_a[15:11] == 5'b10010 && c_a[10] == c_we;
reg  [1:0] sid_n = 0;
reg  [4:0] sid_div = 0;           // 1MHz
wire       sid_tick = sid_div == 0;
wire       sid_we = c_req && sid_sel && c_ack;
always @(posedge clk) begin
  sid_div <= sid_div == 24 ? 5'd0 : sid_div + 1'd1;
  if (cru_we) sid_on <= !cru_a[11];
  sid_on1 <= sid_on;
  sid_on2 <= sid_on1;
  if (sid_we) begin sid_la <= c_a[5:1]; sid_ld <= c_wd[15:8]; end
  if (sid_we) sid_n <= 2;
  else if (sid_tick && sid_n != 0) sid_n <= sid_n - 1'd1;
end

// GROM: the address counter and the byte read ahead.  0000-5FFF is in SRAM
// pages 17-19, a cartridge's 6000-FFFF in 25-29.  A Gigacart has 256 bytes
// at 8000, over and over.  An UberGROM isn't read ahead: what answers
// depends on the base, which is in the address of the read.  It has its own
// address, u_a; the one that programs read back is the console GROMs' (one
// further, as they read ahead).
reg [15:0] g_a = 0, u_a = 0;
reg  [7:0] g_d = 0;
reg        g_2nd = 0;             // the second address byte is next
wire       g_hi    = g_a[15:13] >= 3;
wire       g_uber  = uber && u_a[15:13] >= 3;
wire       g_none  = g_hi && !(giga ? g_a[15:13] == 4 : cart_grom);
wire [18:0] g_addr = !g_hi ? {6'd17 + g_a[15:13], g_a[12:0]}
                   : giga  ? {6'd24, 5'd0, g_a[7:0]} : {6'd22 + g_a[15:13], g_a[12:0]};

// UberGROM (its firmware's rules).  EEPROM: 0 flags (1 use bases, 4 roll
// over), 1 their inverse, 2 + base * 16 + 8K slot: what is there, type and
// page; its inverse 8 further.  Base 15 F800-FFFF is always the EEPROM.
localparam [3:0] U_RAM = 0, U_GROM = 1, U_EE = 2, U_FLASH = 6, U_TIMER = 7, U_NONE = 15;
reg  [3:0] u_type = U_NONE, u_page = 0;
reg  [7:0] u_flags = 0, u_msb = 0;
reg  [8:0] u_ma = 0;
reg  [1:0] u_lock = 0;            // 3: the EEPROM can be written
reg [11:0] u_div = 0;
reg [15:0] u_timer = 0;           // 7812.5Hz
wire [3:0] u_base = c_a[5:2];
wire       u_top  = u_base == 15 && u_a[15:11] == 5'h1F;
wire       u_wait;                // for a GROM page
reg [18:0] u_addr;
reg        u_there;
always @* begin
  u_there = 0;
  u_addr  = {6'd24, 1'b0, u_a[11] && !u_top, u_a[10:0]};
  case (u_type)
  U_EE:    u_there = u_top || (u_page == 0 && !u_a[12]);
  U_RAM:   begin
    u_there = u_page == 0 || (u_page == 1 && u_a[12:10] != 7);
    u_addr  = {5'd11, u_page[0], u_a[12:0]};
  end
  U_FLASH: begin
    u_there = u_a[12:0] <= 13'h0104;
    u_addr  = {6'd23, 4'b1110, u_a[8:0]};
  end
  U_GROM:  begin
    u_there = u_page != 15;
    u_addr  = {pg_grom_slot, u_a[12:0]};
  end
  default: ;
  endcase
end

// How long the devices hold READY, measured on a 99/4A.  A GROM lets go at
// an edge of its own clock (6.7 cycles), so it varies with the program: a
// data read was 19 in one loop and 21 in TI-ACID's, 10 GROM clocks in both.
reg  [6:0] hold_n;
always @*
  if (snd_sel)              hold_n = 7'd28;
  else if (sp_sel)          hold_n = c_we ? 7'd64 : 7'd48;
  else if (dev == D_GROM)
    case ({c_we, c_a[1]})
    2'b00:   hold_n = 7'd21;
    2'b01:   hold_n = 7'd13;
    2'b10:   hold_n = 7'd22;
    default: hold_n = g_2nd ? 7'd21 : 7'd15;
    endcase
  else                      hold_n = 7'd0;

reg [15:0] port_q;
always @*
  if (c_a[6]) port_q = c_a[5] ? {adirty[a_i], aused[a_i], 6'd0, atag_q} : {2'd0, fr_q, ams_q};
  else case (c_a[4:1])
  4'h0, 4'h1: port_q = spi_rx;
  4'h2:    port_q = {9'd0, !cd_s[1], card_out, pg_err, 4'd0};
  4'h7:    port_q = {8'd0, frames};
  4'h8:    port_q = {7'd0, kb_avail, kb_code};
  4'h9:    port_q = {9'd0, menu_s[1], j1};
  4'hA:    port_q = {10'd0, why_ams, why_flash, ee_dirty, why_cold, why_menu, why_call};
  4'hF:    port_q = {15'd0, overdrive};
  default: port_q = 16'd0;
  endcase

// ---------------------------------------------------------------------------
// Key repeat in Overdrive.  TI BASIC and Extended BASIC count loops for it
// (GPL: INC @>830D at G@2A5F, INC @>8300 at G@6AB3, the same in every
// Extended BASIC seen).  As Classic99 does, the count is held back: the
// write is dropped unless the time of a loop at normal speed has gone by
// (2.28ms, and 2.6 in Extended BASIC).  The byte that the GROM has ready, the CEQ that follows (D6),
// tells these programs from others.

reg [12:0] rep_t = 0;
wire       rep_wr = overdrive && !ov && c_we && c_a[15:10] == 6'b100000 && g_d == 8'hD6
                 && ((g_a == 16'h2A62 && c_a[7:1] == 7'h06) || (g_a == 16'h6AB6 && c_a[7:1] == 7'h00));
wire       rep_drop = rep_wr && rep_t != 0;

// ---------------------------------------------------------------------------
// The bus

localparam [4:0] M_IDLE = 0, M_R1 = 1, M_R2 = 2, M_W1 = 3, M_W2 = 4, M_W3 = 5,
                 M_W4 = 6, M_W5 = 7, M_W6 = 8, M_Q = 9, M_VDP = 10, M_VDPE = 11,
                 M_G1 = 12, M_END = 13, M_B1 = 14, M_B2 = 15, M_B3 = 16, M_U = 17, M_SP = 18, M_S1 = 19, M_AM = 20;
reg  [4:0] m = M_IDLE;
reg        m_u = 0, m_pg = 0;     // writing a byte: back to M_U; it is the pager's
reg        m_sp = 0;              // a byte for the speech chip: back to M_SP
reg  [7:0] m_hi = 0;
reg [15:0] m_q = 0;
reg  [3:0] m_n = 0;
reg        leave = 0;             // the next RTWP leaves
reg        vdp_w_n = 1, vdp_r_n = 1;
wire [7:0] vdp_q;

// Sound writes wait here for the chip's clock
reg  [7:0] snd_d = 0;
reg  [2:0] snd_n = 0;             // its clocks left: 7-3 write, 2-1 recover

// The end of an access: the SRAM's second byte is taken as it comes
always @* begin
  c_ack = 0;
  c_rd  = m_q;
  case (m)
  M_R2:  begin c_ack = 1; c_rd = {m_hi, sram_din}; end
  M_Q:   begin c_ack = 1; c_rd = dev == D_LROM ? lrom_q : dev == D_OSD ? osd_q : m_q; end
  M_W6:  c_ack = 1;
  M_END: c_ack = hold == 0;
  default: ;
  endcase
end

// The cartridge's pages from the card
wire        pg_wr;
wire [18:0] pg_wa;
wire  [7:0] pg_wd;
reg         pg_err_d = 0;
assign u_wait  = m == M_U && m_n == 6 && u_type == U_GROM && u_there && !c_we && !pg_grom_ok;
assign pg_wait = crom_wait || u_wait;

// The speech chip.  Its ROM's bytes come before everything else (one every
// few milliseconds).
reg         sp_wr = 0, sp_rd = 0, sp_ack = 0;
reg   [7:0] sp_d = 0;
wire  [7:0] sp_q;
wire        sp_ready, sp_req;
wire [17:0] sp_a;
wire signed [7:0] sp_s /*verilator public_flat*/;
reg  [11:0] sp_div = 0;           // 8kHz
wire        sp_tick = sp_div == 0 && !osd_on;    // it stops while the menu is there
wire        sp_need = sp_req && !sp_ack;
wire [18:0] sp_at = {sp_a[14] ? 5'd31 : uber ? 5'd30 : 5'd11, sp_a[13:0]};
assign      sp_wait = m == M_SP && m_n[1] && !sp_ready;
always @(posedge clk) sp_div <= sp_div == 12'd3124 ? 12'd0 : sp_div + 1'd1;
tms5200 speech
  ( .clk(clk), .reset(t_reset), .tick(sp_tick)
  , .wr(sp_wr), .rd(sp_rd), .din(c_wd[15:8]), .dout(sp_q), .ready(sp_ready)
  , .rom_req(sp_req), .rom_addr(sp_a), .rom_ack(sp_ack), .rom_data(sp_d), .sample(sp_s)
  );
ti_pages pages
  ( .clk(clk), .on(cart_pgd || uber), .stop(ov), .busy(pg_busy), .card_out(card_out), .err(pg_err)
  , .from30(cart_grom), .to29(!cart_pgd), .to59(uber), .bytes(cart_mode[5])
  , .rom_at(rom_at), .grom_at(grom_at), .rom_mask(cart_mask)
  , .rom_on(cart_rom && cart_pgd), .rom_page(cart_bank), .rom_ok(pg_rom_ok), .rom_slot(pg_rom_slot)
  , .grom_need(m == M_U && m_n == 6 && u_type == U_GROM && u_there && !c_we), .grom_page(u_page)
  , .grom_ok(pg_grom_ok), .grom_slot(pg_grom_slot)
  , .sel(pg_sel), .go(pg_go), .txd(pg_txd), .rxd(spi_rx[7:0]), .spi_busy(spi_busy)
  , .wr(pg_wr), .wr_a(pg_wa), .wr_d(pg_wd), .wr_ack(m == M_B3 && m_pg)
  );

always @* ams_we = c_req && c_we && c_ack && dev == D_AMS;
assign a_look = m == M_AM;
wire   ams_wr = c_req && c_we && c_ack && dev == D_PORT && c_a[6];
always @* begin
  fr_we     = a_look || (ams_wr && !c_a[5]);
  fr_d      = a_look ? {a_hit, a_n} : c_wd[5:0];
  atag_we   = ams_wr && c_a[5] && !c_a[1];
  adirty_we = atag_we || (m == M_W1 && !ov && sram_addr[18:17] == 0);
  aused_we  = (a_look && a_hit) || (ams_wr && c_a[5] && c_a[1] && c_wd[8]);
end

always @(posedge clk) begin
  j1     <= joy1;
  j2     <= joy2;
  p1     <= pad1;
  p2     <= pad2;
  menu_s <= {menu_s[0], menu_btn};
  menu_d <= menu_s[1];
  kb_pop <= 0;
  spi_go <= 0;
  if (!cd_s[1])  cd_n <= 0;
  else if (cd_n != 19'h7FFFF) cd_n <= cd_n + 1'd1;
  else card_out <= 1;
  if (tick && hold != 0 && c_req) hold <= hold - 1'd1;
  if (psg_en && snd_n != 0) snd_n <= snd_n - 1'd1;
  if (tick && rep_t != 0) rep_t <= rep_t - 1'd1;
  if (frame_tick && ee_t != 0) ee_t <= ee_t - 1'd1;
  u_div <= u_div == 12'd3199 ? 12'd0 : u_div + 1'd1;
  if (u_div == 0) u_timer <= u_timer + 1'd1;
  pg_err_d <= pg_err;
  if (frame_tick) slip <= 1;
  sp_wr  <= 0;
  sp_rd  <= 0;
  sp_ack <= 0;

  t_reset <= t_rst != 0;
  if (t_rst != 0) t_rst <= t_rst - 1'd1;
  if (load_ack) ovl <= 1;
  if (rtwp_done && leave) begin ovl <= 0; leave <= 0; end

  case (m)
  M_IDLE:
    if (sp_need) begin
      sram_addr <= sp_at;
      m_sp <= 0;
      m <= M_S1;
    end else if (pg_wr) begin
      sram_addr <= pg_wa;
      sram_dout <= pg_wd;
      sram_oe_n <= 1;
      m_pg <= 1;
      m_u  <= 0;
      m <= M_B1;
    end else if (c_req && slip) slip <= 0;
    else if (c_req && !crom_wait) begin
      if (!overdrive && !ov) hold <= hold_n;
      m_n <= 0;
      m_q <= dev == D_PORT ? port_q : dev == D_AMS ? {ams_q, ams_q} : 16'd0;
      case (dev)
      D_SRAM: begin
        sram_addr <= ma;
        sram_dout <= c_wd[15:8];
        if (!c_we)   m <= M_R1;
        else if (mw && !rep_drop) begin
          if (rep_wr) rep_t <= g_a[14] ? 13'd7500 : 13'd6825;
          sram_oe_n <= 1;
          m <= M_W1;
        end
        else         m <= M_Q;
      end
      D_VDP:  begin
        vdp_w_n <= !c_we;
        vdp_r_n <= c_we;
        m <= M_VDP;
      end
      D_GROM: m <= M_G1;
      D_PORT:                              // SPI words wait for the last one
        if (c_a[6:3] == 0 && (spi_busy || spi_go || pg_busy)) m <= M_IDLE;
        else begin
          m <= M_Q;
          if (!c_we && c_a[6:1] == 1) begin
            spi_txd <= 16'hFFFF;
            spi_two <= 1;
            spi_go  <= 1;
          end
          // only a code that this read gives: one may come in this very clock
          if (!c_we && c_a[6:1] == 8 && kb_avail) kb_pop <= 1;
          if (c_we)
            case (c_a[6:1])
            6'h00: begin spi_txd <= c_wd; spi_two <= 0; spi_go <= 1; end
            6'h02: begin
              spi_sel  <= c_wd[0];
              spi_slow <= c_wd[1];
              if (c_wd[2]) card_out <= 0;
            end
            6'h03: begin spi_txd <= c_wd; spi_two <= 1; spi_go <= 1; end
            6'h04: win0 <= c_wd[5:0];
            6'h05: win1 <= c_wd[5:0];
            6'h06: begin osd_on <= c_wd[0]; led_r <= c_wd[1]; end
            6'h0A: begin why_call <= 0; why_menu <= 0; why_cold <= 0; why_flash <= 0; why_ams <= 0; ee_dirty <= 0; end
            6'h0B: leave <= 1;
            6'h0C: begin t_rst <= 5'd31; ovl <= 0; end
            6'h0D: cart_mask <= c_wd;
            6'h0E: cart_mode <= c_wd[5:0];
            6'h0F: overdrive <= c_wd[0];
            6'h10: rom_at[31:16]  <= c_wd;
            6'h11: rom_at[15:0]   <= c_wd;
            6'h12: grom_at[31:16] <= c_wd;
            6'h13: grom_at[15:0]  <= c_wd;
            6'h14: begin ams_big <= c_wd[0]; ams_512 <= c_wd[1]; end
            6'h31: a_sel <= c_wd[4:0];
            default: ;
            endcase
        end
      default:
        if (snd_sel) begin
          if (snd_n == 0) begin
            snd_d <= c_wd[15:8];
            snd_n <= 7;
            m <= M_END;
          end
        end else if (sp_sel) begin
          sp_wr <= c_we;
          sp_rd <= !c_we;
          m <= M_SP;
        end else if (dev == D_AMS && c_we && ams_big && a_ram) begin
          a_n <= 0;
          m   <= M_AM;
        end else if (!(sid_sel && sid_n != 0)) m <= M_Q;
      endcase
    end
  M_R1: begin m_hi <= sram_din; sram_addr[0] <= 1; m <= M_R2; end
  M_R2: m <= M_IDLE;
  M_W1: begin sram_doe <= 1; sram_we_n <= 0; m <= M_W2; end
  M_W2: begin sram_we_n <= 1; m <= M_W3; end
  M_W3: begin sram_addr[0] <= 1; sram_dout <= c_wd[7:0]; m <= M_W4; end
  M_W4: begin sram_we_n <= 0; m <= M_W5; end
  M_W5: begin sram_we_n <= 1; m <= M_W6; end
  M_W6: begin sram_doe <= 0; sram_oe_n <= 0; m <= M_IDLE; end
  M_Q:  m <= M_IDLE;
  M_VDP: begin                             // a 400ns strobe
    m_n <= m_n + 1'd1;
    if (m_n == 9) begin
      m_q     <= {vdp_q, 8'd0};
      vdp_w_n <= 1;
      vdp_r_n <= 1;
      m <= M_VDPE;
    end
  end
  M_VDPE: begin
    m_n <= m_n + 1'd1;
    if (m_n == 15) m <= M_END;
  end
  M_G1: begin
    m_n <= m_n + 1'd1;
    case (m_n)
    4'd0: begin
      m_q <= {c_a[1] ? g_a[15:8] : g_d, 8'd0};
      m_n <= 2;
      if (!(c_we && c_a[1])) g_2nd <= 0;
      if (c_a[1]) begin
        if (c_we) begin
          g_a   <= {g_a[7:0], c_wd[15:8]};
          u_a   <= {u_a[7:0], c_wd[15:8]};
          g_2nd <= !g_2nd;
        end else begin
          g_a[15:8] <= g_a[7:0];
          u_a[15:8] <= u_a[7:0];
        end
        if (!(c_we && g_2nd)) m <= M_END;  // else read ahead
      end else if (g_uber) begin
        m_n <= 0;
        m   <= M_U;
      end
    end
    4'd2: begin
      sram_addr <= g_addr;
      g_a[12:0] <= g_a[12:0] + 1'd1;
      if (!c_a[1]) u_a[12:0] <= u_a[12:0] + 1'd1;
    end
    4'd3: begin g_d <= g_none ? 8'd0 : sram_din; m <= M_END; end
    default: ;
    endcase
  end

  M_U: begin                               // UberGROM: a data access
    m_n <= m_n + 1'd1;
    m_q <= 16'd0;
    case (m_n)
    4'd0: sram_addr <= {6'd24, 13'd0};
    4'd1: begin u_flags <= sram_din; sram_addr[0] <= 1; end
    4'd2: if (sram_din != ~u_flags) u_flags <= 0;
    4'd3: begin
      u_ma <= 9'd2 + {1'b0, u_flags[0] ? u_base : 4'd0, 1'b0, u_a[15:13]};
      sram_addr <= {6'd24, 13'd2 + {5'd0, u_flags[0] ? u_base : 4'd0, 1'b0, u_a[15:13]}};
    end
    4'd4: begin {u_type, u_page} <= sram_din; sram_addr[8:0] <= u_ma + 9'd8; end
    4'd5:
      if (u_top) begin u_type <= U_EE; u_page <= 0; end
      else if (sram_din != ~{u_type, u_page}) u_type <= U_NONE;
    4'd6:
      if (u_wait) begin
        m_n <= 6;
        if (pg_wr) begin
          sram_addr <= pg_wa;
          sram_dout <= pg_wd;
          sram_oe_n <= 1;
          m_pg <= 1;
          m_u  <= 1;
          m <= M_B1;
        end
      end else begin
        sram_addr <= u_addr;
        sram_dout <= c_wd[15:8];
        if (c_we) begin
          m_n  <= 8;
          m_pg <= 0;
          m_u  <= 1;
          if (u_there && (u_type == U_RAM || u_type == U_FLASH || (u_type == U_EE && u_lock == 3 && !(u_top && &u_a[10:0])))) begin
            sram_oe_n <= 1;
            m <= M_B1;
            if (u_type == U_EE) begin ee_dirty <= 1; ee_t <= 6'd30; end
            if (u_type == U_FLASH && u_a[8:0] == 9'h102) why_flash <= 1;
          end
          if (u_type == U_EE && u_there) begin
            if (u_top && &u_a[10:0])
              case (u_lock)
              2'd0:    u_lock <= c_wd[15:8] == 8'h55 ? 2'd1 : 2'd0;
              2'd1:    u_lock <= c_wd[15:8] == 8'hAA ? 2'd2 : 2'd0;
              2'd2:    u_lock <= c_wd[15:8] == 8'h5A ? 2'd3 : 2'd0;
              default: u_lock <= c_wd[15:8] == 8'h5A ? 2'd3 : 2'd0;
              endcase
            else if (u_lock != 3) u_lock <= 0;
          end
        end
      end
    4'd7:
      if (u_type == U_TIMER && u_page == 0 && u_a[12:5] != 0) begin
        m_q[15:8] <= u_a[0] ? u_msb : u_timer[7:0];
        if (!u_a[0]) u_msb <= u_timer[15:8];
      end else if (u_there && !(u_type == U_FLASH && !u_a[8]))
        m_q[15:8] <= sram_din;
    default: begin
      m_q <= m_q;
      g_a[12:0] <= g_a[12:0] + 1'd1;
      if (u_flags[2] && !(&u_a)) u_a <= u_a + 1'd1;
      else                       u_a[12:0] <= u_a[12:0] + 1'd1;
      m <= M_END;
    end
    endcase
  end

  M_B1: begin sram_doe <= 1; sram_we_n <= 0; m <= M_B2; end
  M_B2: begin sram_we_n <= 1; m <= M_B3; end
  M_B3: begin sram_doe <= 0; sram_oe_n <= 0; m <= m_u ? M_U : M_IDLE; end
  M_AM: begin                              // is the AMS page there?
    a_n <= a_n + 1'd1;
    if (a_hit) m <= M_Q;
    else if (&a_n) begin why_ams <= 1; m <= M_Q; end
  end
  M_SP: begin                              // until the speech chip is ready
    if (!m_n[1]) m_n <= m_n + 1'd1;
    if (sp_need) begin
      sram_addr <= sp_at;
      m_sp <= 1;
      m <= M_S1;
    end else if (m_n[1] && sp_ready) begin
      m_q <= {sp_q, 8'd0};
      m   <= M_END;
    end
  end
  M_S1: begin
    sp_d   <= sp_a[17:15] == 0 ? sram_din : 8'd0;
    sp_ack <= 1;
    m <= m_sp ? M_SP : M_IDLE;
  end
  M_END: if (hold == 0) m <= M_IDLE;
  default: m <= M_IDLE;
  endcase

  // The cartridge's bank: the address of a write
  if (c_req && c_we && c_ack && !ov && c_a[15:13] == 3'd3)
    cart_bank <= {giga ? c_wd[11:8] : 4'd0, c_a[12:1]} & cart_mask;

  if (dsk_cru && cru_a[6:0] == 1 && cru_d) why_call <= 1;

  if (!ov) begin
    if (key_menu || (menu_s[1] && !menu_d)) why_menu <= 1;
    if (key_od) overdrive <= !overdrive;
    if (pg_err && !pg_err_d) why_menu <= 1;
  end

  if (t_reset) begin
    m         <= M_IDLE;
    hold      <= 0;
    leave     <= 0;
    vdp_w_n   <= 1;
    vdp_r_n   <= 1;
    sram_we_n <= 1;
    sram_doe  <= 0;
    sram_oe_n <= 0;
    cart_bank <= 0;
    g_2nd     <= 0;
    why_call  <= 0;
    why_menu  <= 0;
    why_flash <= 0;
    why_ams   <= 0;
    u_lock    <= 0;
  end
  if (reset) begin
    t_rst     <= 5'd31;
    t_reset   <= 1;
    ovl       <= 1;
    why_cold  <= 1;
    osd_on    <= 0;
    overdrive <= 0;
    spi_sel   <= 0;
    led_r     <= 0;
  end
end

// ---------------------------------------------------------------------------
// F18A

wire [3:0] f_r, f_g, f_b;
wire       f_hs, f_vs, f_blank;

f18a_core f18a
  ( .clk_100m0_i(clk100)
  , .clk_25m0_i(clk)
  , .reset_n_i(!t_reset)
  , .mode_i(c_a[1])
  , .csw_n_i(vdp_w_n)
  , .csr_n_i(vdp_r_n)
  , .int_n_o(vdp_int_n)
  , .cd_i(c_wd[15:8])
  , .cd_o(vdp_q)
  , .blank_o(f_blank)
  , .hsync_o(f_hs)
  , .vsync_o(f_vs)
  , .red_o(f_r)
  , .grn_o(f_g)
  , .blu_o(f_b)
  , .sprite_max_i(1'b1)
  , .scanlines_i(1'b0)
  , .spi_clk_o()
  , .spi_cs_o()
  , .spi_mosi_o()
  , .spi_miso_i(1'b0)
  );

// ---------------------------------------------------------------------------
// Sound.  The console mutes the chip after a reset; the overlay's silence
// is made here.

wire [13:0] psg_pcm;
wire        psg_we_n = snd_n < 3;
ti_sound psg
  ( .clk_i(clk)
  , .en_clk_psg_i(psg_en)
  , .wr_n_i(psg_we_n)
  , .data_i(snd_d)
  , .pcm14s_o(psg_pcm)
  );

wire signed [15:0] sid_pcm;
ti_sid sid
  ( .clk(clk), .reset(t_reset || !sid_on1), .tick(sid_tick), .we(sid_we || sid_redo)
  , .a(sid_redo ? sid_la : c_a[5:1]), .di(sid_redo ? sid_ld : c_wd[15:8]), .pcm(sid_pcm) );

// A SID voice is as loud as a tone of the sound chip
// Speech: straight lines between the 8kHz samples, 64 steps
reg  signed  [7:0] sp_s1 = 0;     // where the line goes
reg  signed  [8:0] sp_dy = 0;
reg  signed [14:0] sp_y = 0;      // 64 times
reg          [5:0] sp_t = 0;      // 48 clocks a step, 53 idle at the end
reg          [6:0] sp_i = 0;
always @(posedge clk)
  if (sp_div == 0) begin
    sp_s1 <= sp_s;
    sp_dy <= $signed({sp_s[7], sp_s}) - $signed({sp_s1[7], sp_s1});
    sp_t  <= 0;
    sp_i  <= 0;
  end else if (!sp_i[6]) begin
    sp_t <= sp_t == 47 ? 6'd0 : sp_t + 1'd1;
    if (sp_t == 47) begin sp_y <= sp_y + sp_dy; sp_i <= sp_i + 1'd1; end
  end

wire signed [17:0] mixed = $signed({psg_pcm, 2'b00}) + sid_pcm + $signed({sp_y, 1'b0});
always @(posedge clk)
  audio <= osd_on ? 16'd0 : mixed[17:15] != {3{mixed[17]}} ? {mixed[17], {15{~mixed[17]}}} : mixed[15:0];

// ---------------------------------------------------------------------------
// Video out: the F18A's picture, the menu over it

ti_osd osd
  ( .clk(clk)
  , .in_r(f_r), .in_g(f_g), .in_b(f_b)
  , .in_hsync_n(f_hs), .in_vsync_n(f_vs), .in_blank(f_blank)
  , .osd_on(osd_on), .osd_we(osd_we), .osd_addr(c_a[10:1]), .osd_wdata(c_wd), .osd_rdata(osd_q)
  , .vid_r(vid_r), .vid_g(vid_g), .vid_b(vid_b)
  , .vid_hsync_n(vid_hsync_n), .vid_vsync_n(vid_vsync_n), .vid_blank(vid_blank)
  , .frame(frame_tick)
  );

endmodule
