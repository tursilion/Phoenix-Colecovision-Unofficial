// Apple IIe (enhanced, 128K) for the CollectorVision Phoenix.
//
// Everything runs from the 25MHz pixel clock.
//
// Timing: the Apple runs 17030 CPU cycles (65 x 262, one Apple frame) in
// each 800x525 HDMI frame, from a fractional clock enable restarted at the
// same HDMI line every frame: 1.0137MHz, 0.7% slower than a real IIe, and
// locked to the picture.  The Apple's video counters (H, V) count with it,
// so the vertical blank flag and the "floating bus" (the video byte the
// IIe returns from unused addresses) match what is on the screen.  While
// a drive turns ("fast disk", F8) the CPU runs as fast as the memory
// allows instead; the disk turns with the CPU's cycles, the Mockingboard
// keeps real time.
// a2_video.v draws the picture from memory a line at a time.
//
// CPU: the 65C02 (wdc65c02 from the MiSTer Apple-II core) does one bus
// cycle per clock enable.  A cycle ends with cpu_ce, the address of the
// next one is valid the clock after (io_ce): its I/O effects happen then,
// and a memory access is queued for the SRAM.  The next cpu_ce comes when
// the data is there and the next Apple cycle is due.
//
// SRAM (512K):
//   00000-0FFFF  main RAM            10000-1FFFF  aux RAM
//   20000-23FFF  the IIe ROM ($C000-$FFFF; $C100-$CFFF is the internal ROM)
//   24000-240FF  the Disk II boot ROM ($C600)
//   28000-4AFFF  drive 1 image       4B000-6DFFF  drive 2 image
//   70000-7FFFF  the loader's RAM
//
// The loader (loader/, a 6502 program in a 20K block-RAM ROM) uses the same
// CPU in "overlay" mode, with its own memory map:
//   $0000-$7FFF  loader RAM (SRAM 70000-77FFF)
//   $8000-$9FFF  an 8K window into the SRAM (bank register)
//   $A000-$A7FF  on-screen display RAM (40x30 characters)
//   $A800-$A8FF  loader I/O (below)
//   $B000-$FFFF  loader ROM
// At power-on the CPU starts in the loader, which loads the ROMs and the
// disk images from the SD card and starts the Apple.  To open the disk
// menu (F12, SNES Select, ColecoVision *), or to write changed disk tracks
// back to the card (when the drive stops), the core gives the CPU an NMI:
// at the NMI vector fetch the map switches to the loader's, which shows
// its menu over the picture while the Apple is frozen.  The 65C02 has
// pushed the Apple's PC and P onto the Apple's stack; the core keeps a
// copy, and the loader puts them on its own stack and returns with RTI,
// after which the map switches back.  The Apple doesn't notice, apart
// from three bytes written just below its stack pointer.
//
// Loader I/O ($A800-$A8FF in overlay mode):
//  $A800 R  SPI received byte          W  SPI transfer byte
//  $A801 R  bit7 SPI/forward busy, bit6 card present, bit5 the card has
//           been out since $A817 was written
//        W  bit0 SD select, bit1 slow SPI clock, bit2 forward discards
//  $A802 W  forward count low; $A803 W high and start: that many SPI
//           bytes (sending $FF) go into the SRAM from the forward address
//  $A804-$C006 W  forward address (bits 7:0, 15:8, 18:16), increments
//  $A807 W  SRAM bank (8K) of the $8000 window
//  $A808 R  key (0 = none; reading takes it): ASCII, arrows $08 $15 $0B
//           $0A, F1-F12 $81-$8C, PgUp/PgDn $8D/$8E, Home/End $8F/$90
//  $A809 R  pad: bit0 up, 1 down, 2 left, 3 right, 4 fire 1, 5 fire 2,
//           6 menu button
//  $A80A R  why the loader was entered: bit0 menu, bit1 write back
//        W  bit0 display on, bit1 LED
//  $A80B-$C00D R  the Apple's P, PCL, PCH pushed by the NMI
//  $A80E W  return to the Apple at the next RTI
//  $A80F W  reset the Apple and run it (bit0: hold Open Apple, so the
//           ROM starts from scratch and boots drive 1)
//  $A810/$C011 W  character ROM address; $A812 W data (address increments)
//  $A813 W  drives: bit0/1 image in drive 1/2, bit2/3 write protected,
//           bit4/5 ProDOS sector order
//  $A814 W  drive (0/1) for $A815 and $A818-$A81C
//  $A815 W  forget the dirty tracks of that drive
//  $A816 R  bit0 a drive is turning
//  $A817 R  frame counter (60Hz)       W  clear "the card has been out"
//  $A818-$C01C R  dirty tracks 0-34 of that drive, bit 0 of $C018 = track 0

`timescale 1ns / 1ps

module a2_phoenix
  #( parameter LOADER_FILE = "a2_loader.hex"
   )
   ( input             clk           // 25MHz
   , input             reset         // power-on / reset button: back to the loader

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

   // Joystick: 0 up, 1 down, 2 left, 3 right, 4 fire 1, 5 fire 2 (1 = pressed)
   , input       [5:0] joy
   , input             menu_btn

   // 640x480 video
   , output      [7:0] vid_r
   , output      [7:0] vid_g
   , output      [7:0] vid_b
   , output            vid_hsync_n
   , output            vid_vsync_n
   , output            vid_blank

   // Audio, signed
   , output reg [15:0] audio_l = 0
   , output reg [15:0] audio_r = 0

   , output            led
   );

// ---------------------------------------------------------------------------
// HDMI timing: 800 x 525

reg  [9:0] hx = 0, hy = 0;
always @(posedge clk) begin
  if (hx == 10'd799) begin
    hx <= 0;
    hy <= (hy == 10'd524) ? 10'd0 : hy + 1'd1;
  end else
    hx <= hx + 1'd1;
end

wire hsync_n = !(hx >= 10'd656 && hx < 10'd752);
wire vsync_n = !(hy == 10'd490 || hy == 10'd491);
wire blank   = hx >= 10'd640 || hy >= 10'd480;

reg  [7:0] frames = 0;
always @(posedge clk)
  if (hx == 0 && hy == 0) frames <= frames + 1'd1;
wire flash = frames[4];

// ---------------------------------------------------------------------------
// Apple clock: 17030 cycles per HDMI frame.  The frame (V = $FA) starts at
// HDMI line 35, so Apple line y (V = $100 + y) is read by the Apple's beam
// at about HDMI line 48 + 2y, where a2_video shows it.

localparam [18:0] CE_NUM = 19'd17030;
localparam [18:0] CE_DEN = 19'd420000;

reg  [18:0] ce_acc = 0;
reg         a_cyc = 0;            // an Apple cycle is due
wire [19:0] ce_sum = ce_acc + CE_NUM;
wire        frame_start = (hx == 10'd0 && hy == 10'd35);

reg  [6:0]  vH = 0;
reg  [8:0]  vV = 9'h0FA;

always @(posedge clk) begin
  a_cyc <= 0;
  if (frame_start) begin
    ce_acc <= 0;
    vH     <= 0;
    vV     <= 9'h0FA;
  end else if (ce_sum >= CE_DEN) begin
    ce_acc <= ce_sum - CE_DEN;
    a_cyc  <= 1;
    if (!vH[6])
      vH <= 7'h40;
    else begin
      vH <= vH + 1'd1;
      if (vH == 7'h7F)
        vV <= (vV == 9'h1FF) ? 9'h0FA : vV + 1'd1;
    end
  end else
    ce_acc <= ce_sum[18:0];
end

wire vbl = vV[6] & vV[7];

// ---------------------------------------------------------------------------
// CPU

wire [15:0] A;
wire  [7:0] cpu_dout;
wire        cpu_we;
wire        cpu_sync, vector_pull, int_seq, rti_done, in_wai, in_stp;
reg   [7:0] cpu_din = 0;
reg         cpu_ce = 0;
reg         io_ce = 0;
reg         cyc_done = 1;
reg         tick_pend = 0;

reg         overlay = 1;
reg   [4:0] a2_rst = 5'd31;       // Apple reset counter
wire        a2_reset = a2_rst != 0;
wire        cpu_reset = reset | a2_reset;

reg         nmi_req = 0;
wire        mb_irq;

wdc65c02 #(.WDC_MODE(1'b1)) cpu
  ( .clk(clk)
  , .ce(cpu_ce)
  , .ce_n(1'b0)
  , .reset(cpu_reset)
  , .stall(1'b0)
  , .irq_n(!(mb_irq && !overlay))
  , .nmi_n(!(nmi_req && !overlay))
  , .rdy(1'b1)
  , .stp_nop(1'b1)
  , .addr(A)
  , .dout(cpu_dout)
  , .din(cpu_din)
  , .we(cpu_we)
  , .sync(cpu_sync)
  , .vector_pull(vector_pull)
  , .int_seq(int_seq)
  , .rti_done(rti_done)
  , .in_wai(in_wai)
  , .in_stp(in_stp)
  , .ss_addr(10'd0)
  , .ss_wdata(64'd0)
  , .ss_wren(1'b0)
  , .ss_rdata()
  );

// One Apple cycle for the peripherals that count CPU cycles (disk,
// paddles), and one cycle of real time (Mockingboard)
wire a_tick  = cpu_ce && !overlay;
wire rt_tick = a_cyc && !overlay;

// Fast disk: while a drive turns, the Apple runs as fast as the memory
// allows (about 5x); the disk turns faster with it, so programs see the
// usual timing.  F8 switches it off and on.
reg  fast_disk = 1;
wire dsk_spin;
wire turbo = fast_disk && dsk_spin && !overlay;

// The map of this cycle: the loader's from the NMI vector fetch on
wire ovl_enter = vector_pull && A == 16'hFFFA && !overlay;
wire ovl_dec   = overlay || ovl_enter;

reg  [7:0] sram_q = 0;            // SRAM read data (with the client's ack)
reg        fwd_running = 0;
reg        dsk_spin_d = 0;

// ---------------------------------------------------------------------------
// The IIe's switches and address decoding (after the MiSTer apple2.v)

reg  [7:0] sw = 0;              // $C050-$C05F
wire TEXT_MODE  = sw[0];
wire MIXED_MODE = sw[1];
wire PAGE2      = sw[2];
wire HIRES_MODE = sw[3];
wire AN3        = sw[7];

reg  RAMRD = 0, RAMWRT = 0, CXROM = 0, STORE80 = 0, C3ROM = 0, C8ROM = 0;
reg  ALTZP = 0, ALTCHAR = 0, COL80 = 0;
reg  HRAM_READ = 0, HRAM_PRE_WR = 0, HRAM_WR_N = 0, HRAM_BANK1 = 0;

wire Dxxx = A[15:12] == 4'hD;
wire HRAM_READ_EN  = HRAM_READ & A[15] & A[14] & (A[13] | A[12]);
wire HRAM_WRITE_EN = ~HRAM_WR_N & A[15] & A[14] & (A[13] | A[12]);

reg  RAM_SELECT, KEYBOARD_SELECT, C01X_SELECT, TAPE_OUT, SPEAKER_SELECT;
reg  STB, SOFTSWITCH_SELECT, GAMEPORT_SELECT, PDL_STROBE, HRAM_CONTROL;
reg  ROM_SELECT, IO_STROBE;
reg  [7:0] ioselect, devselect;

always @* begin
  ROM_SELECT = 0; RAM_SELECT = 0; KEYBOARD_SELECT = 0; C01X_SELECT = 0;
  TAPE_OUT = 0; SPEAKER_SELECT = 0; SOFTSWITCH_SELECT = 0; GAMEPORT_SELECT = 0;
  PDL_STROBE = 0; STB = 0; HRAM_CONTROL = 0; IO_STROBE = 0;
  ioselect = 8'd0; devselect = 8'd0;
  if (A[15:14] != 2'b11)
    RAM_SELECT = 1;
  else if (A[13:12] != 2'b00)
    ROM_SELECT = 1;                                  // D000-FFFF
  else if (A[11:8] == 4'h0) begin                    // C000-C0FF
    case (A[7:4])
    4'h0: KEYBOARD_SELECT = 1;
    4'h1: C01X_SELECT = 1;
    4'h2: TAPE_OUT = 1;
    4'h3: SPEAKER_SELECT = 1;
    4'h4: STB = 1;
    4'h5: SOFTSWITCH_SELECT = 1;
    4'h6: GAMEPORT_SELECT = 1;
    4'h7: PDL_STROBE = 1;
    4'h8: HRAM_CONTROL = 1;
    default: devselect[A[6:4]] = 1;
    endcase
  end else if (A[11] == 1'b0) begin                  // C100-C7FF
    if (CXROM || (A[10:8] == 3'd3 && !C3ROM))
      ROM_SELECT = 1;
    else
      ioselect[A[10:8]] = 1;
  end else begin                                     // C800-CFFF
    if (CXROM || C8ROM)
      ROM_SELECT = 1;
    else
      IO_STROBE = 1;
  end
end

reg aux;
always @* begin
  if (A[15:9] == 7'b0000000 || A[15:14] == 2'b11)    // pages 00, 01, C0-FF
    aux = ALTZP;
  else if (A[15:10] == 6'b000001)                    // 04-07
    aux = (STORE80 & PAGE2) | (~STORE80 & ((RAMRD & ~cpu_we) | (RAMWRT & cpu_we)));
  else if (A[15:13] == 3'b001)                       // 20-3F
    aux = (STORE80 & PAGE2 & HIRES_MODE) | ((~STORE80 | ~HIRES_MODE) & ((RAMRD & ~cpu_we) | (RAMWRT & cpu_we)));
  else
    aux = (RAMRD & ~cpu_we) | (RAMWRT & cpu_we);
end

wire [15:0] ram_a = {A[15:13], A[12] & ~(HRAM_BANK1 & Dxxx), A[11:0]};

// ---------------------------------------------------------------------------
// Keyboard, game port, speaker

wire [7:0] kb_key;
wire       kb_stb, kb_akd, kb_oa, kb_ca, kb_ctrl, kb_alt;

a2_keyboard keyboard
  ( .clk(clk), .reset(reset), .ps2_clk(ps2_clk), .ps2_data(ps2_data)
  , .key(kb_key), .key_stb(kb_stb), .akd(kb_akd)
  , .open_apple(kb_oa), .closed_apple(kb_ca), .ctrl(kb_ctrl), .alt(kb_alt)
  );

reg  [6:0] K = 0;                 // keyboard latch
reg        kstrobe = 0;
reg  [7:0] lkey = 0;              // the loader's key
reg  [1:0] monitor = 0;
reg        oa_hold = 0;           // hold Open Apple over a reset (cold start)
reg [22:0] oa_cnt = 0;

reg        menu_d = 0;
reg        menu_req = 0;
reg        flush_req = 0;
reg  [1:0] reason = 0;

// After a reset from the keyboard the Alt keys (the Apple keys) are still
// down; the ROM would take Open Apple as "restart" and Closed Apple as
// "self test", so they are ignored for half a second.
reg [23:0] ap_mask = 0;
wire pb0 = (kb_oa & ap_mask == 0) | joy[4] | oa_hold;
wire pb1 = (kb_ca & ap_mask == 0) | joy[5];

// Paddles: the digital joystick at the ends and the middle
reg [11:0] pdl0 = 0, pdl1 = 0;
wire [7:0] pdl0_v = joy[2] ? 8'd0 : joy[3] ? 8'd255 : 8'd127;
wire [7:0] pdl1_v = joy[0] ? 8'd0 : joy[1] ? 8'd255 : 8'd127;

reg        speaker = 0;

// ---------------------------------------------------------------------------
// Floating bus: the video byte at the Apple's beam, read once a cycle

wire       gr  = ~(TEXT_MODE | (vV[5] & vV[7] & MIXED_MODE));
wire       hir = HIRES_MODE & gr;
wire       hbl = ~(vH[5] | (vH[3] & vH[4]));
wire       pg2 = PAGE2 & ~STORE80;
wire [3:0] fsum = {~vH[5], vV[6], vH[4], vH[3]} + {vV[7], ~vH[5], vV[7], 1'b1} + {3'b000, vV[6]};
wire [15:0] fb_va = hir ? {1'b0, pg2, ~pg2, vV[2:0], vV[5:3], fsum, vH[2:0]}
                        : {3'b000, 2'b00, hbl, pg2, ~pg2, vV[5:3], fsum, vH[2:0]};
reg        fb_req = 0;
reg [15:0] fb_addr = 0;
reg  [7:0] vdl = 0;

// ---------------------------------------------------------------------------
// Peripherals

wire [7:0] dsk_rd, mb_rd;
wire [34:0] dirty0, dirty1;
wire       dsk_drive;
reg  [5:0] dsk_cfg = 0;
reg        dsel = 0;
reg        dclr0 = 0, dclr1 = 0;
wire       dsk_req, dsk_we;
wire [18:0] dsk_addr;
wire [7:0] dsk_wd;
reg        dsk_ack = 0;

wire io_apple = io_ce && !ovl_dec && !cpu_reset;

a2_disk disk
  ( .clk(clk), .reset(cpu_reset), .tick(a_tick)
  , .io_stb(io_apple && devselect[6]), .io_a(A[3:0]), .io_we(cpu_we), .io_wd(cpu_dout), .io_rd(dsk_rd)
  , .loaded(dsk_cfg[1:0]), .wprot(dsk_cfg[3:2]), .po_order(dsk_cfg[5:4])
  , .dirty0(dirty0), .dirty1(dirty1), .clr0(dclr0), .clr1(dclr1)
  , .spinning(dsk_spin), .drive(dsk_drive)
  , .d_req(dsk_req), .d_addr(dsk_addr), .d_we(dsk_we), .d_wd(dsk_wd), .d_ack(dsk_ack), .d_rd(sram_q)
  );

wire [9:0] mb_l, mb_r;
mockingboard mb
  ( .clk(clk), .reset(cpu_reset), .tick(rt_tick)
  , .cs(io_apple && ioselect[4]), .we(cpu_we), .a(A[7:0]), .wd(cpu_dout), .rd(mb_rd)
  , .irq(mb_irq), .left(mb_l), .right(mb_r)
  );

// ---------------------------------------------------------------------------
// Video

reg        osd_on = 0;
wire       vid_req;
wire [18:0] vid_addr;
reg        vid_ack = 0;
wire [7:0] osd_q;
reg        cr_we = 0;
reg [10:0] cr_addr = 0;
reg  [7:0] cr_data = 0;
wire       osd_we = io_ce && ovl_dec && A[15:11] == 5'b10100 && cpu_we;

a2_video video
  ( .clk(clk), .hx(hx), .hy(hy)
  , .hsync_n_in(hsync_n), .vsync_n_in(vsync_n), .blank_in(blank)
  , .text_mode(TEXT_MODE), .mixed_mode(MIXED_MODE), .page2(PAGE2), .hires_mode(HIRES_MODE)
  , .col80(COL80), .store80(STORE80), .an3(AN3), .altchar(ALTCHAR), .flash(flash)
  , .monitor(monitor)
  , .m_req(vid_req), .m_addr(vid_addr), .m_ack(vid_ack), .m_data(sram_q)
  , .cr_we(cr_we), .cr_addr(cr_addr), .cr_data(cr_data)
  , .osd_on(osd_on), .osd_we(osd_we), .osd_addr(A[10:0]), .osd_wdata(cpu_dout), .osd_rdata(osd_q)
  , .vid_r(vid_r), .vid_g(vid_g), .vid_b(vid_b)
  , .vid_hsync_n(vid_hsync_n), .vid_vsync_n(vid_vsync_n), .vid_blank(vid_blank)
  );

// ---------------------------------------------------------------------------
// Loader ROM, 20K at $B000

reg  [7:0] lrom [0:20479];
reg  [7:0] lrom_q;
initial $readmemh(LOADER_FILE, lrom);
wire [14:0] lrom_a = A[14:0] - 15'h3000;           // $B000-$FFFF -> 0-4FFF
always @(posedge clk)
  lrom_q <= lrom[lrom_a];

// ---------------------------------------------------------------------------
// SD card SPI and the forward engine

reg        spi_sel = 0;
reg        spi_slow = 1;
reg        spi_busy = 0;
reg  [7:0] spi_tx = 8'hFF, spi_rx = 8'hFF;
reg  [7:0] spi_txd = 8'hFF;
reg  [2:0] spi_bit = 0;
reg  [5:0] spi_div = 0;
reg        spi_sclk_r = 0;
reg        spi_start = 0;
reg [15:0] fwd_count = 0;
reg  [7:0] fwd_lo = 0;
reg        fwd_discard = 0;
reg        fwd_wait = 0;          // a forward transfer is running
reg [18:0] fwd_addr = 0;
reg        w_req = 0;
reg  [7:0] w_data = 0;
reg        w_ack = 0;
reg        led_r = 0;
reg        card_out = 1;
reg  [1:0] cd_s = 2'b11;
always @(posedge clk) begin
  cd_s <= {cd_s[0], sd_cd_n};
end

assign sd_cs_n = !spi_sel;
assign sd_sclk = spi_sclk_r;
assign sd_mosi = spi_tx[7];
// Disk activity: the SD card, a drive that turns with a disk in it (without one the
// ROM would leave it on for ever), and changes that aren't on the card yet
reg        disk_act = 0;
always @(posedge clk)
  disk_act <= (dsk_spin && dsk_cfg[dsk_drive] && !overlay) ||
              (dirty0 != 35'd0 && dsk_cfg[0] && !dsk_cfg[2]) || (dirty1 != 35'd0 && dsk_cfg[1] && !dsk_cfg[3]);
assign led     = spi_sel | led_r | disk_act;

wire spi_tick = spi_slow ? (spi_div == 6'd31) : 1'b1;

always @(posedge clk) begin
  spi_div <= spi_tick ? 6'd0 : spi_div + 1'd1;
  if (spi_start) begin
    spi_tx     <= spi_txd;
    spi_busy   <= 1;
    spi_bit    <= 0;
    spi_sclk_r <= 0;
    spi_div    <= 0;
  end else if (spi_busy && spi_tick) begin
    if (!spi_sclk_r) begin
      spi_sclk_r <= 1;
      spi_rx     <= {spi_rx[6:0], sd_miso};
    end else begin
      spi_sclk_r <= 0;
      spi_tx     <= {spi_tx[6:0], 1'b1};
      spi_bit    <= spi_bit + 1'd1;
      if (spi_bit == 3'd7)
        spi_busy <= 0;
    end
  end
end

// ---------------------------------------------------------------------------
// SRAM: one access at a time.  A read puts the address out and takes the
// data at the next clock; a write takes four clocks (bus turn-around, WE
// low, WE high, release).

localparam C_CPU = 3'd0, C_VID = 3'd1, C_FB = 3'd2, C_DSK = 3'd3, C_FWD = 3'd4;
localparam S_IDLE = 3'd0, S_RD = 3'd1, S_W1 = 3'd2, S_W2 = 3'd3, S_W3 = 3'd4;

reg  [2:0] s_state = S_IDLE;
reg  [2:0] s_who = 0;
reg        c_req = 0, c_we = 0;
reg [18:0] c_addr = 0;
reg  [7:0] c_wd = 0;
reg        c_ack = 0, fb_ack = 0;

always @(posedge clk) begin
  c_ack   <= 0;
  vid_ack <= 0;
  fb_ack  <= 0;
  dsk_ack <= 0;
  w_ack   <= 0;
  case (s_state)
  S_IDLE: begin
    if (c_req && !c_ack) begin
      s_who <= C_CPU; sram_addr <= c_addr; sram_dout <= c_wd;
      if (c_we) begin sram_oe_n <= 1; s_state <= S_W1; end else s_state <= S_RD;
    end else if (vid_req && !vid_ack) begin
      s_who <= C_VID; sram_addr <= vid_addr; s_state <= S_RD;
    end else if (fb_req && !fb_ack) begin
      s_who <= C_FB; sram_addr <= {3'b000, fb_addr}; s_state <= S_RD;
    end else if (dsk_req && !dsk_ack) begin
      s_who <= C_DSK; sram_addr <= dsk_addr; sram_dout <= dsk_wd;
      if (dsk_we) begin sram_oe_n <= 1; s_state <= S_W1; end else s_state <= S_RD;
    end else if (w_req && !w_ack) begin
      s_who <= C_FWD; sram_addr <= fwd_addr; sram_dout <= w_data;
      sram_oe_n <= 1; s_state <= S_W1;
    end
  end
  S_RD: begin
    sram_q  <= sram_din;
    s_state <= S_IDLE;
    case (s_who)
    C_CPU: c_ack <= 1;
    C_VID: vid_ack <= 1;
    C_FB:  fb_ack <= 1;
    default: dsk_ack <= 1;
    endcase
  end
  S_W1: begin
    sram_doe  <= 1;
    sram_we_n <= 0;
    s_state   <= S_W2;
  end
  S_W2: begin
    sram_we_n <= 1;
    s_state   <= S_W3;
  end
  default: begin                  // S_W3
    sram_doe  <= 0;
    sram_oe_n <= 0;
    s_state   <= S_IDLE;
    case (s_who)
    C_CPU: c_ack <= 1;
    C_DSK: dsk_ack <= 1;
    default: w_ack <= 1;
    endcase
  end
  endcase
end

// ---------------------------------------------------------------------------
// CPU cycles, I/O and the loader's registers

reg  [7:0] push0 = 0, push1 = 0, push2 = 0;   // the last three writes
reg        exit_armed = 0;
reg        bram_pend = 0;
reg        bram_osd = 0;

// Apple I/O read data
reg [7:0] SF_D;
always @* begin
  case (A[3:0])
  4'h0: SF_D = kb_akd;
  4'h1: SF_D = ~HRAM_BANK1;
  4'h2: SF_D = HRAM_READ;
  4'h3: SF_D = RAMRD;
  4'h4: SF_D = RAMWRT;
  4'h5: SF_D = CXROM;
  4'h6: SF_D = ALTZP;
  4'h7: SF_D = C3ROM;
  4'h8: SF_D = STORE80;
  4'h9: SF_D = ~vbl;
  4'hA: SF_D = TEXT_MODE;
  4'hB: SF_D = MIXED_MODE;
  4'hC: SF_D = PAGE2;
  4'hD: SF_D = HIRES_MODE;
  4'hE: SF_D = ALTCHAR;
  default: SF_D = COL80;
  endcase
end

reg gp_bit;
always @* begin
  case (A[2:0])
  3'd0: gp_bit = 1'b0;                  // cassette in
  3'd1: gp_bit = pb0;
  3'd2: gp_bit = pb1;
  3'd3: gp_bit = 1'b0;
  3'd4: gp_bit = pdl0 != 12'd0;
  3'd5: gp_bit = pdl1 != 12'd0;
  default: gp_bit = 1'b0;
  endcase
end

wire [7:0] apple_io =
  KEYBOARD_SELECT ? {kstrobe, K} :
  C01X_SELECT     ? {SF_D[0], K} :
  GAMEPORT_SELECT ? {gp_bit, vdl[6:0]} :
  devselect[6]    ? dsk_rd :
  ioselect[4]     ? mb_rd :
  vdl;                                  // floating bus

wire [7:0] dirty_byte =
  (A[2:0] == 3'd0) ? (dsel ? dirty1[7:0]   : dirty0[7:0]) :
  (A[2:0] == 3'd1) ? (dsel ? dirty1[15:8]  : dirty0[15:8]) :
  (A[2:0] == 3'd2) ? (dsel ? dirty1[23:16] : dirty0[23:16]) :
  (A[2:0] == 3'd3) ? (dsel ? dirty1[31:24] : dirty0[31:24]) :
                     (dsel ? {5'd0, dirty1[34:32]} : {5'd0, dirty0[34:32]});

wire [7:0] pad = {1'b0, menu_btn, joy};

wire [7:0] loader_io =
  (A[7:0] == 8'h00) ? spi_rx :
  (A[7:0] == 8'h01) ? {spi_busy | fwd_wait | w_req, !sd_cd_n, card_out, 5'd0} :
  (A[7:0] == 8'h08) ? lkey :
  (A[7:0] == 8'h09) ? pad :
  (A[7:0] == 8'h0A) ? {6'd0, reason} :
  (A[7:0] == 8'h0B) ? push0 :
  (A[7:0] == 8'h0C) ? push1 :
  (A[7:0] == 8'h0D) ? push2 :
  (A[7:0] == 8'h16) ? {7'd0, dsk_spin} :
  (A[7:0] == 8'h17) ? frames :
  (A[7:3] == 5'b00011) ? dirty_byte :
  8'hFF;

// SRAM address of an Apple memory access, if it is one
reg        a_mem;
reg [18:0] a_maddr;
always @* begin
  a_mem   = 0;
  a_maddr = {2'b00, aux, ram_a};
  if (cpu_we) begin
    if (RAM_SELECT || HRAM_WRITE_EN) a_mem = 1;
  end else if (RAM_SELECT || HRAM_READ_EN)
    a_mem = 1;
  else if (ROM_SELECT) begin
    a_mem   = 1;
    a_maddr = {5'b01000, A[13:0]};
  end else if (ioselect[6]) begin
    a_mem   = 1;
    a_maddr = {11'b01001000000, A[7:0]};
  end
end

// Loader map
reg        o_mem;
reg [18:0] o_maddr;
reg  [5:0] bank = 0;
always @* begin
  o_mem   = !A[15] || A[15:13] == 3'b100;
  o_maddr = !A[15] ? {4'b1110, A[14:0]} : {bank, A[12:0]};
end

always @(posedge clk) begin
  cpu_ce    <= 0;
  io_ce     <= cpu_ce;
  spi_start <= 0;
  if (cr_we) cr_addr <= cr_addr + 1'd1;
  cr_we     <= 0;
  dclr0     <= 0;
  dclr1     <= 0;
  fb_req    <= fb_req && !fb_ack;
  w_req     <= w_req && !w_ack;
  if (fb_ack) vdl <= sram_q;
  if (cd_s[1]) card_out <= 1;

  if (a_cyc) begin
    tick_pend <= 1;
    fb_req    <= 1;
    fb_addr   <= fb_va;
  end

  // End the cycle when its data is there (and, in the Apple, when the
  // next Apple cycle is due)
  if (cyc_done && !cpu_ce && !io_ce && (overlay || turbo || tick_pend)) begin
    cpu_ce    <= 1;
    cyc_done  <= 0;
    tick_pend <= 0;
  end

  if (c_ack) begin
    c_req    <= 0;
    cpu_din  <= sram_q;
    cyc_done <= 1;
  end

  if (bram_pend) begin
    bram_pend <= 0;
    cpu_din   <= bram_osd ? osd_q : lrom_q;
    cyc_done  <= 1;
  end

  // Leaving the loader: after the RTI
  if (cpu_ce && exit_armed && rti_done) begin
    overlay    <= 0;
    exit_armed <= 0;
    osd_on     <= 0;
  end

  if (a2_rst != 0) a2_rst <= a2_rst - 1'd1;

  // Paddle timers
  if (a_tick) begin
    if (pdl0 != 0) pdl0 <= pdl0 - 1'd1;
    if (pdl1 != 0) pdl1 <= pdl1 - 1'd1;
  end

  // Open Apple held after a restart (about a third of a second)
  if (ap_mask != 0) ap_mask <= ap_mask - 1'd1;
  if (oa_cnt != 0) oa_cnt <= oa_cnt - 1'd1;
  else oa_hold <= 0;

  // Keys
  if (kb_stb) begin
    if (overlay)
      lkey <= kb_key;
    else if (kb_key == 8'h8C)               // F12: disk menu
      menu_req <= 1;
    else if (kb_key == 8'h89)               // F9: monitor
      monitor <= monitor + 1'd1;
    else if (kb_key == 8'h88)               // F8: fast disk
      fast_disk <= !fast_disk;
    else if (kb_key == 8'h91 || kb_key == 8'h92) begin
      a2_rst  <= 5'd31;                     // Ctrl+Reset
      ap_mask <= 24'd12500000;
      if (kb_key == 8'h92) begin            // and restart
        oa_hold <= 1;
        oa_cnt  <= 23'd8000000;
      end
    end else if (!kb_key[7]) begin
      K       <= kb_key[6:0];
      kstrobe <= 1;
    end
  end
  menu_d <= menu_btn;
  if (menu_btn && !menu_d && !overlay)
    menu_req <= 1;

  // Write back when the drive stops with changed tracks
  if (dsk_spin_d && !dsk_spin && (|dirty0 || |dirty1))
    flush_req <= 1;

  if (!overlay && (menu_req || flush_req))
    nmi_req <= 1;

  // The cycle's access
  if (io_ce) begin
    if (cpu_reset) begin
      cyc_done <= 1;
    end else if (ovl_dec) begin
      // ---------------- loader map ----------------
      if (ovl_enter) begin
        overlay  <= 1;
        nmi_req  <= 0;
        reason   <= {flush_req, menu_req};
        menu_req <= 0;
        flush_req <= 0;
      end
      if (o_mem) begin
        c_req  <= 1;
        c_we   <= cpu_we;
        c_addr <= o_maddr;
        c_wd   <= cpu_dout;
      end else if (A[15:12] >= 4'hB || A[15:11] == 5'b10100) begin
        bram_pend <= 1;
        bram_osd  <= A[15:12] == 4'hA;
      end else begin
        cyc_done <= 1;
        cpu_din  <= (A[15:8] == 8'hA8) ? loader_io : 8'hFF;
        if (A[15:8] == 8'hA8) begin
          if (cpu_we)
            case (A[7:0])
            8'h00: begin spi_txd <= cpu_dout; spi_start <= 1; end
            8'h01: begin spi_sel <= cpu_dout[0]; spi_slow <= cpu_dout[1]; fwd_discard <= cpu_dout[2]; end
            8'h02: fwd_lo <= cpu_dout;
            8'h03: begin fwd_count <= {cpu_dout, fwd_lo}; fwd_wait <= ({cpu_dout, fwd_lo} != 16'd0); end
            8'h04: fwd_addr[7:0]   <= cpu_dout;
            8'h05: fwd_addr[15:8]  <= cpu_dout;
            8'h06: fwd_addr[18:16] <= cpu_dout[2:0];
            8'h07: bank <= cpu_dout[5:0];
            8'h0A: begin osd_on <= cpu_dout[0]; led_r <= cpu_dout[1]; end
            8'h0E: exit_armed <= 1;
            8'h0F: begin
              a2_rst  <= 5'd31;
              overlay <= 0;
              osd_on  <= 0;
              kstrobe <= 0;
              if (cpu_dout[0]) begin
                oa_hold <= 1;
                oa_cnt  <= 23'd8000000;
              end
            end
            8'h10: cr_addr[7:0]  <= cpu_dout;
            8'h11: cr_addr[10:8] <= cpu_dout[2:0];
            8'h12: begin cr_we <= 1; cr_data <= cpu_dout; end
            8'h13: dsk_cfg <= cpu_dout[5:0];
            8'h14: dsel <= cpu_dout[0];
            8'h15: if (dsel) dclr1 <= 1; else dclr0 <= 1;
            8'h17: card_out <= 0;
            default: ;
            endcase
          else if (A[7:0] == 8'h08)
            lkey <= 0;
        end
      end
    end else begin
      // ---------------- the Apple ----------------
      if (cpu_we) begin
        push2 <= push1;
        push1 <= push0;
        push0 <= cpu_dout;
      end
      if (a_mem) begin
        c_req  <= 1;
        c_we   <= cpu_we;
        c_addr <= a_maddr;
        c_wd   <= cpu_dout;
      end else begin
        cyc_done <= 1;
        cpu_din  <= apple_io;
      end

      // Switches
      if (A[15:8] == 8'hC3 && !C3ROM) C8ROM <= 1;
      else if (A == 16'hCFFF)         C8ROM <= 0;

      if (KEYBOARD_SELECT && cpu_we)
        case (A[3:1])
        3'd0: STORE80 <= A[0];
        3'd1: RAMRD   <= A[0];
        3'd2: RAMWRT  <= A[0];
        3'd3: CXROM   <= A[0];
        3'd4: ALTZP   <= A[0];
        3'd5: C3ROM   <= A[0];
        3'd6: COL80   <= A[0];
        3'd7: ALTCHAR <= A[0];
        endcase
      if (C01X_SELECT && (cpu_we || A[3:0] == 4'h0))
        kstrobe <= 0;
      if (SPEAKER_SELECT)
        speaker <= !speaker;
      if (SOFTSWITCH_SELECT)
        sw[A[3:1]] <= A[0];
      if (PDL_STROBE) begin
        pdl0 <= {pdl0_v, 3'b000} + {pdl0_v, 1'b0} + pdl0_v;   // x 11 cycles
        pdl1 <= {pdl1_v, 3'b000} + {pdl1_v, 1'b0} + pdl1_v;
      end
      if (HRAM_CONTROL) begin
        HRAM_BANK1  <= A[3];
        HRAM_PRE_WR <= A[0] & ~cpu_we;
        if (HRAM_PRE_WR & ~cpu_we & A[0]) HRAM_WR_N <= 0;
        else if (!A[0])                   HRAM_WR_N <= 1;
        HRAM_READ <= ~(A[0] ^ A[1]);
      end
    end
  end

  // Forward engine: SD bytes into the SRAM.  The next byte's transfer
  // starts as soon as the last one's write is queued.
  if (fwd_wait && !spi_busy && !spi_start) begin
    if (!fwd_running) begin
      spi_txd     <= 8'hFF;
      spi_start   <= 1;
      fwd_running <= 1;
    end else if (!w_req || fwd_discard) begin
      // the byte of the last transfer is in spi_rx
      if (!fwd_discard) begin
        w_req  <= 1;
        w_data <= spi_rx;
      end
      fwd_count <= fwd_count - 1'd1;
      if (fwd_count == 16'd1) begin
        fwd_wait    <= 0;
        fwd_running <= 0;
      end else begin
        spi_txd   <= 8'hFF;
        spi_start <= 1;
      end
    end
  end
  if (w_ack) fwd_addr <= fwd_addr + 1'd1;

  // Apple reset: the IIe's switches
  if (a2_reset || reset) begin
    sw <= 0;
    STORE80 <= 0; RAMRD <= 0; RAMWRT <= 0; CXROM <= 0; ALTZP <= 0;
    C3ROM <= 0; C8ROM <= 0; COL80 <= 0; ALTCHAR <= 0;
    HRAM_READ <= 0; HRAM_PRE_WR <= 0; HRAM_WR_N <= 0; HRAM_BANK1 <= 0;
    c_req <= 0;
    bram_pend <= 0;
    cyc_done <= 1;
  end
  if (reset) begin
    overlay    <= 1;
    exit_armed <= 0;
    osd_on     <= 0;
    nmi_req    <= 0;
    menu_req   <= 0;
    flush_req  <= 0;
    a2_rst     <= 5'd31;
    dsk_cfg    <= 0;
    fwd_wait   <= 0;
    fwd_running <= 0;
    spi_sel    <= 0;
  end
end

always @(posedge clk)
  dsk_spin_d <= dsk_spin;

`ifdef A2_TRACE
reg [31:0] tr_clk = 0;
always @(posedge clk)
  if (io_ce && ovl_enter) $display("%0d ms NMI menu %b flush %b", tr_clk / 25000, menu_req, flush_req);
always @(posedge clk)
  if (io_ce && overlay && cpu_we && A == 16'hA80E) $display("%0d ms loader returns", tr_clk / 25000);
always @(posedge clk)
  if (dsk_spin != dsk_spin_d) $display("%0d ms disk %s dirty %h %h", tr_clk / 25000, dsk_spin ? "on" : "off", dirty0, dirty1);
always @(posedge clk) tr_clk <= tr_clk + 1;
always @(posedge clk)
  if (kb_stb) $display("%0d ms KEY %h ovl %b", tr_clk / 25000, kb_key, overlay);
always @(posedge clk)
  if (io_ce && !ovl_dec && C01X_SELECT && A[3:0] == 4'h0 && kstrobe) $display("%0d ms READ KEY %h", tr_clk / 25000, K);
integer tr_n = 0;
reg [15:0] tr_lastpc = 0;
always @(posedge clk) begin
  if (io_ce && cpu_sync) tr_lastpc <= A;
  if (io_apple && devselect[6] && tr_n < 0 && tr_lastpc[15:12] == 4'h0) begin
    tr_n = tr_n + 1;
    $display("DSK %h %s %h -> %h", tr_lastpc, cpu_we ? "W" : "R", A[3:0], cpu_we ? cpu_dout : dsk_rd);
  end
end
`endif

// ---------------------------------------------------------------------------
// Audio: speaker and Mockingboard, low-pass filtered (two one-pole stages
// at about 8kHz, updated at 781kHz) and DC blocked

reg  [4:0] adiv = 0;
reg signed [23:0] l1 = 0, l2 = 0, r1 = 0, r2 = 0;
reg signed [35:0] ldc = 0, rdc = 0;   // 12 fraction bits
wire signed [23:0] spk = speaker ? 24'sd4000 : -24'sd4000;
// Mockingboard: a chip's three channels at full volume are 765 x 64
wire signed [23:0] xl = spk + $signed({8'd0, mb_l, 6'd0});
wire signed [23:0] xr = spk + $signed({8'd0, mb_r, 6'd0});
wire signed [23:0] yl = l2 - ldc[35:12];
wire signed [23:0] yr = r2 - rdc[35:12];

function [15:0] clip(input signed [23:0] v);
  clip = (v > 24'sd32767) ? 16'h7FFF : (v < -24'sd32768) ? 16'h8000 : v[15:0];
endfunction

always @(posedge clk) begin
  adiv <= adiv + 1'd1;
  if (adiv == 0) begin
    l1  <= l1 + ((xl - l1) >>> 4);
    l2  <= l2 + ((l1 - l2) >>> 4);
    r1  <= r1 + ((xr - r1) >>> 4);
    r2  <= r2 + ((r1 - r2) >>> 4);
    // ($signed: a concatenation is unsigned, which would make >>> logical)
    ldc <= ldc + $signed({{12{l2[23]}}, l2}) - (ldc >>> 12);
    rdc <= rdc + $signed({{12{r2[23]}}, r2}) - (rdc >>> 12);
    audio_l <= clip(yl);
    audio_r <= clip(yr);
  end
end

endmodule
