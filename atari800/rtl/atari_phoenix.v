// Atari 800XL for the CollectorVision Phoenix.
//
// Everything runs from one 54MHz clock; the HDMI pixels are 27MHz.
//
// ANTIC, GTIA, POKEY and the PIA are Mark Watson's (watson/), the 6502 is the T65.
//
// Timing: a cycle of the Atari takes 30 or 31 clocks, so that one frame of ANTIC
// is exactly one HDMI frame and the two never drift:
//   NTSC  262 x 114 cycles in 858 x 525 pixels (59.94Hz): 1.7903MHz, 0.03% fast
//   PAL   312 x 114 cycles in 864 x 625 pixels (50.00Hz): 1.7784MHz, 0.28% fast
// ANTIC starts at the HDMI line HSTART, which puts its beam a few lines ahead of
// the HDMI's; a8_video.v has a ring of eight lines between them.
//
// A cycle, by its clock ph:
//   last    ANTIC's enable (it decides whether the cycle is its own)
//   0       whose cycle it is is known
//   1       the access to the SRAM begins; writes to the chips
//   7       the byte read goes into md
//   8       ANTIC or the CPU takes it, and the CPU goes on to its next cycle
//
// SRAM (512K):
//   00000-0FFFF  the Atari's RAM         10000-1FFFF  a 130XE's other 64K
//   20000-23FFF  XL OS (C000-FFFF)       24000-25FFF  BASIC
//   26000-260FF  the page D1xx (below)
//   28000-2BFFF  800 OS (from D800 on, at 29800)
//   2C000-2FFFF  the I/O processor's RAM
//   40000-7FFFF  the cartridge (up to 256K)
//
// The I/O processor is a second 6502 (loader/, C, in a 28K block RAM ROM).  At
// power-on it loads the ROMs; it shows the menu, during which the Atari stands
// still; and while the Atari runs it is its disk drives, with the sectors
// straight from and to the SD card.  The Atari reaches the drives in two ways:
//  - over the serial bus (SIO), as real ones, for programs with their own routines,
//  - through the page D1xx (the XL's space for parallel devices), much faster: when
//    the CPU fetches an instruction at SIOV (E459) in the OS ROM, it gets JMP $D100.
//    The code there (loader/stub.s) writes a number to $D1F0, and waits until bit
//    7 of $D1F0 is 0 again; meanwhile the I/O processor reads and writes the
//    Atari's memory.  $D1F1 then has its answer.
//
// The I/O processor's memory:
//   $0000-$3FFF  RAM (SRAM 2C000)
//   $6000-$7FFF  an 8K window into the SRAM (bank register)
//   $8000-$87FF  on-screen display RAM (40x30 characters)
//   $8800-$881F  I/O (below)
//   $9000-$FFFF  ROM
//
// I/O:
//  $8800 R  SPI received byte          W  SPI transfer byte
//  $8801 R  bit7 SPI/forward busy, bit6 card present, bit5 the card has been out
//        W  bit0 SD select, bit1 slow SPI clock, bit2 forward discards
//  $8802 W  forward count low; $8803 W high and start: SPI bytes into the SRAM
//  $8804-$8806 W  forward address (7:0, 15:8, 18:16), increments
//  $8807 W  SRAM bank (8K) of the window
//  $8808 R  scan code of the last key pressed (while the Atari stands still)
//  $8809 R  bit7 there is one (since the last read of this), bit0 E0
//  $880A R  pad: 0 up, 1 down, 2 left, 3 right, 4 fire 1, 5 fire 2, 6 menu
//        W  bit0 display on, bit1 LED
//  $880B W  bit0 run the Atari, bit1 its chips in reset, bit2 ANTIC's reset NMI (800)
//        R  bit0 it runs, bit1 the menu is wanted
//  $880C W  clear bit 1 if it is 1
//  $880D W  bit0 PAL, bit1 800, bit2 128K, both: a 5200, bit3 joysticks swapped, bit4 the Atari's
//           keyboard layout (5200: the sticks stay where they are), bit5 SIOV through D1xx, bit6 artifact colours,
//           bit7 BASIC in the 800's cartridge slot;  R the same
//  $880E R  counts HDMI lines (31.8 or 32us)
//        W  bit0 OPTION held down
//  $880F R  frame counter              W  clear "the card has been out"
//  $8810 W  cartridge: its kind (a8_cart.v)   $8811 W  its 8K banks, less one
//  $8812 W  bits 3:0 sel, bit4 inv
//  $8813 R  PORTB's memory bits
//  $8814 R  bit7 the Atari waits, bits 6:0 its number   W  the answer; it goes on
//  $8815 R  serial byte (takes it)     W  send one
//  $8816 R  bit0 a byte is there, bit1 don't send yet, bit2 error, bit3 COMMAND is
//           low, bit4 the bus isn't in reset
//        W  cycles per bit; clears the receiver

`timescale 1ns / 1ps

module atari_phoenix
   ( input             clk           // 54MHz
   , input             reset         // power-on / reset button

   , output reg [18:0] sram_addr = 0
   , output reg  [7:0] sram_dout = 0
   , input       [7:0] sram_din
   , output reg        sram_doe = 0
   , output reg        sram_we_n = 1
   , output reg        sram_oe_n = 0

   , output            sd_cs_n
   , output            sd_sclk
   , output            sd_mosi
   , input             sd_miso
   , input             sd_cd_n

   , input             ps2_clk
   , input             ps2_data

   // 0 up, 1 down, 2 left, 3 right, 4 fire 1, 5 fire 2 (1 = pressed)
   , input       [5:0] joy_a         // joystick port 1 (2 when swapped)
   , input       [5:0] joy_b         // joystick port 2
   , input       [2:0] pad_con       // START, SELECT, OPTION
   , input       [3:0] key_a, key_b  // ColecoVision keypads, pins 4..1, F = none
   , input             menu_btn

   , output            pal_o
   , output      [7:0] vid_r, vid_g, vid_b
   , output            vid_hsync_n, vid_vsync_n, vid_blank

   , output reg [15:0] audio = 0     // signed
   , output            led           // the SD card is at work
   );

// ---------------------------------------------------------------------------
// HDMI timing

reg   [7:0] cfg = 0;
wire        pal     = cfg[0];
wire        is52    = cfg[1] && cfg[2];
wire        is800   = cfg[1] && !cfg[2];
wire        m128    = cfg[2] && !cfg[1];
wire        trap_en = cfg[5] && !is52;
reg         swap = 0;
assign      pal_o = pal;
reg         px = 0;
reg  [10:0] hx = 0, hy = 0;
wire [10:0] HTOT = pal ? 11'd863 : 11'd857;
wire [10:0] VTOT = pal ? 11'd624 : 11'd524;
wire [10:0] HSTART = pal ? 11'd25 : 11'd502;
reg   [7:0] lines = 0;
always @(posedge clk) begin
  px <= ~px;
  if (px) begin
    if (hx >= HTOT) begin
      hx    <= 0;
      hy    <= (hy >= VTOT) ? 11'd0 : hy + 1'd1;
      lines <= lines + 1'd1;
    end else
      hx <= hx + 1'd1;
  end
end
// 480p: 16 + 62 + 60, 9 + 6 + 30; 576p: 12 + 64 + 68, 5 + 5 + 39
wire hs_n = !(pal ? (hx >= 11'd732 && hx < 11'd796) : (hx >= 11'd736 && hx < 11'd798));
wire vs_n = !(pal ? (hy >= 11'd581 && hy < 11'd586) : (hy >= 11'd489 && hy < 11'd495));
wire blk  = hx >= 11'd720 || hy >= (pal ? 11'd576 : 11'd480);
reg  frame_start = 0;
always @(posedge clk) frame_start <= px && hx == 11'd0 && hy == HSTART;

reg [7:0] frames = 0;
always @(posedge clk) if (frame_start) frames <= frames + 1'd1;

// ---------------------------------------------------------------------------
// The Atari's cycles.  It stops only in the first cycle of an HDMI frame, and goes
// on at the same place of a later one.

reg         want_run = 0, chip_rst = 1, rnmi = 0;
reg         running = 0;
reg   [5:0] fs_cnt = 6'd63, fs_at = 0;
reg   [4:0] ph = 5'd29;
reg         long = 0;                // this cycle has 31 clocks
reg  [11:0] acc = 0;
wire [11:0] NUM = pal ? 12'd90 : 12'd405;
wire [11:0] DEN = pal ? 12'd247 : 12'd2489;
wire [12:0] asum = acc + NUM;
wire        last = ph == (long ? 5'd30 : 5'd29);
wire        en_early /*verilator public_flat_rd*/ = running && last;
wire        rst_n /*verilator public_flat_rd*/ = !chip_rst;

always @(posedge clk) begin
  fs_cnt <= frame_start ? 6'd0 : (fs_cnt == 6'd63) ? 6'd63 : fs_cnt + 1'd1;
  if (running) begin
    ph <= last ? 5'd0 : ph + 1'd1;
    if (last) begin
      long <= asum >= DEN;
      acc  <= (asum >= DEN) ? asum - DEN : asum[11:0];
    end
    if (!want_run && ph == 5'd20 && fs_cnt != 6'd63) begin
      running <= 0;
      fs_at   <= fs_cnt;
    end
  end else if (want_run && !chip_rst && fs_cnt == fs_at)
    running <= 1;
  if (chip_rst) begin
    running <= 0; ph <= 5'd29; long <= 0; acc <= 0; fs_at <= 0;
  end
end

// ---------------------------------------------------------------------------
// SRAM: one access at a time.  A read takes three clocks, a write four.  The
// others may not begin when the Atari is about to.

localparam C_ATR = 2'd0, C_MCU = 2'd1, C_FWD = 2'd2;
localparam S_IDLE = 3'd0, S_R1 = 3'd1, S_R2 = 3'd2, S_W1 = 3'd3, S_W2 = 3'd4, S_W3 = 3'd5;
reg  [2:0] s_state = S_IDLE;
reg  [1:0] s_who = 0;
reg  [7:0] sram_q = 0, a_q = 8'hFF;
reg  [2:0] ack = 0;
reg        a_req = 0, a_w = 0;
reg [18:0] a_a = 0;
reg  [7:0] a_d = 0;
reg        d_req = 0, d_w = 0;
reg [18:0] d_a = 0;
reg  [7:0] d_d = 0;
reg        w_req = 0;
reg [18:0] w_a = 0;
reg  [7:0] w_d = 0;
wire       others = !running || (ph >= 5'd2 && ph < 5'd25);

always @(posedge clk) begin
  ack <= 0;
  case (s_state)
  S_IDLE:
    if (a_req && !ack[C_ATR]) begin
      s_who <= C_ATR; sram_addr <= a_a; sram_dout <= a_d; s_state <= a_w ? S_W1 : S_R1; sram_oe_n <= a_w;
    end else if (d_req && !ack[C_MCU] && others) begin
      s_who <= C_MCU; sram_addr <= d_a; sram_dout <= d_d; s_state <= d_w ? S_W1 : S_R1; sram_oe_n <= d_w;
    end else if (w_req && !ack[C_FWD] && others) begin
      s_who <= C_FWD; sram_addr <= w_a; sram_dout <= w_d; s_state <= S_W1; sram_oe_n <= 1;
    end
  S_R1: s_state <= S_R2;
  S_R2: begin
    sram_q     <= sram_din;
    if (s_who == C_ATR) a_q <= sram_din;
    ack[s_who] <= 1;
    s_state    <= S_IDLE;
  end
  S_W1: begin sram_doe <= 1; sram_we_n <= 0; s_state <= S_W2; end
  S_W2: begin sram_we_n <= 1; s_state <= S_W3; end
  default: begin
    sram_doe   <= 0;
    sram_oe_n  <= 0;
    ack[s_who] <= 1;
    s_state    <= S_IDLE;
  end
  endcase
end

// ---------------------------------------------------------------------------
// The bus

wire [15:0] cpu_a /*verilator public_flat_rd*/;
wire  [7:0] cpu_do /*verilator public_flat_rd*/;
wire        cpu_rw /*verilator public_flat_rd*/;
wire        cpu_sync /*verilator public_flat_rd*/;
wire        dma, refresh, antic_rdy, antic_nmi_n;
wire [15:0] antic_a;
wire  [7:0] portb;
reg   [7:0] md /*verilator public_flat_rd*/ = 8'hFF;             // the byte of this cycle

wire        cpu_cyc = !dma && !refresh;
wire [15:0] A   = dma ? antic_a : cpu_a;
wire        we  = cpu_cyc && !cpu_rw;
wire        cpu_ce /*verilator public_flat_rd*/ = running && ph == 5'd8 && cpu_cyc;
wire        t_wr = running && ph == 5'd1 && we;                  // writes to the chips
wire        t_md = running && ph == 5'd8;

// Decoding
wire [7:0]  pb    = cfg[1] ? 8'hFF : portb;
wire        os_on = pb[0];
wire        ext   = m128 && !(dma ? pb[5] : pb[4]);
wire        rd4, rd5, c_float;
wire [17:0] c_a;
wire  [7:0] c_d5;
wire        bas   = is800 ? cfg[7] : !pb[1];
reg         s_mem, s_wr, s_io;
reg  [18:0] m_a;
always @* begin
  s_mem = 1; s_wr = 1; s_io = 0;
  m_a = {3'b000, A};
  case (A[15:13])
  3'b010, 3'b011: begin                                          // 4000-7FFF
    if (ext) m_a = {3'b001, pb[3:2], A[13:0]};
    if (A[15:11] == 5'b01010 && !is800 && !pb[7] && os_on) begin  // the self test
      m_a = {8'b01000_010, A[10:0]}; s_wr = 0;
    end
  end
  3'b100: if (rd4) begin m_a = {1'b1, c_a}; s_mem = !c_float; s_wr = 0; end
  3'b101:
    if (rd5) begin m_a = {1'b1, c_a}; s_mem = !c_float; s_wr = 0; end
    else if (bas) begin m_a = {6'b010010, A[12:0]}; s_wr = 0; end
  3'b110, 3'b111:
    if (A[15:11] == 5'b11010) begin                              // D000-D7FF
      s_io  = 1;
      s_mem = A[10:8] == 3'd1 && A[7:4] != 4'hF;                 // the page D1xx
      s_wr  = 0;
      m_a   = {11'b010_0110_0000, A[7:0]};
    end else if (os_on) begin
      m_a = {is800 ? 5'b01010 : 5'b01000, A[13:0]}; s_wr = 0;
      if (is800 && A[13:12] == 2'b00) s_mem = 0;                 // C000: nothing in an 800
    end
  default: ;
  endcase
  // A 5200: 16K of RAM, the cartridge at 4000, chips at C000, D400 and E800, 2K of ROM
  if (is52) begin
    s_io = 0; s_wr = A[15:14] == 2'b00; s_mem = 1;
    m_a  = {3'b000, A};
    case (A[15:14])
    2'b00: ;
    2'b01, 2'b10: begin m_a = {1'b1, c_a}; s_mem = !c_float; end
    default: begin
      m_a = {8'b01010_000, A[10:0]};
      if (A[13:12] != 2'b11) begin s_mem = 0; s_io = 1; end
    end
    endcase
  end
end
// The chips, by the page D0-D7 that they have in a computer
wire sel_gtia  = is52 ? A[15:12] == 4'hC : A[15:8] == 8'hD0;
wire sel_pokey = is52 ? A[15:11] == 5'b11101 : A[15:8] == 8'hD2;
wire sel_pia   = !is52 && A[15:8] == 8'hD3;
wire sel_antic = A[15:8] == 8'hD4;

always @(posedge clk) begin
  if (ack[C_ATR]) a_req <= 0;
  if (running && ph == 5'd1 && (dma || cpu_cyc) && s_mem && (!we || s_wr)) begin
    a_req <= 1;
    a_w   <= we;
    a_a   <= m_a;
    a_d   <= cpu_do;
  end
  if (reset) a_req <= 0;
end

// The way into D1xx
reg        jt = 0;
wire       jt_fetch = trap_en && cpu_cyc && cpu_sync && cpu_a == 16'hE459 && os_on;
always @(posedge clk) begin
  if (cpu_ce && antic_rdy) begin
    if (jt_fetch) jt <= 1;
    else if (cpu_a == 16'hE45B || cpu_sync) jt <= 0;
  end
  if (chip_rst) jt <= 0;
end

reg        trq = 0;                  // the Atari waits for the I/O processor
reg  [6:0] trq_n = 0;
reg  [7:0] trq_a = 0;
wire [7:0] gtia_do, pokey_do, pia_do, antic_do;
always @(posedge clk)
  if (ph == 5'd7 && running)
    if (cpu_cyc && jt_fetch) md <= 8'h4C;
    else if (cpu_cyc && jt && cpu_a == 16'hE45A) md <= 8'h00;
    else if (cpu_cyc && jt && cpu_a == 16'hE45B) md <= 8'hD1;
    else if (we) md <= cpu_do;
    else if (s_mem) md <= a_q;
    else if (s_io && is52) md <= sel_gtia ? gtia_do : sel_pokey ? pokey_do : sel_antic ? antic_do : 8'h00;
    else if (s_io)
      case (A[10:8])
      3'd0: md <= gtia_do;
      3'd1: md <= (A[3:0] == 4'd0) ? {trq, 7'd0} : (A[3:0] == 4'd1) ? trq_a : 8'hFF;
      3'd2: md <= pokey_do;
      3'd3: md <= pia_do;
      3'd4: md <= antic_do;
      3'd5: md <= c_d5;
      default: md <= 8'hFF;
      endcase
    else md <= 8'hFF;

// ---------------------------------------------------------------------------
// The CPU.  An NMI of ANTIC's lasts two cycles, which may both be ANTIC's own, so
// it is kept until the CPU has seen it.  In reset ANTIC holds its NMI output low;
// that is no NMI, so nmi_d follows it there.  (An NMI at a start hangs the XL's OS,
// whose vectors aren't set yet.)

wire pokey_irq_n, pia_irqa_n, pia_irqb_n;
reg  nmi_d = 0, nmi_p = 0;
always @(posedge clk) begin
  nmi_d <= antic_nmi_n;
  if (nmi_d && !antic_nmi_n) nmi_p <= 1;
  else if (cpu_ce && antic_nmi_n) nmi_p <= 0;
  if (chip_rst) begin nmi_d <= 0; nmi_p <= 0; end
end

a8_t65 cpu
  ( .Res_n(rst_n), .Enable(cpu_ce), .Clk(clk), .Rdy(antic_rdy)
  , .IRQ_n(pokey_irq_n && pia_irqa_n && pia_irqb_n), .NMI_n(antic_nmi_n && !nmi_p)
  , .R_W_n(cpu_rw), .Sync(cpu_sync), .A(cpu_a), .DI(md), .DO(cpu_do)
  );

// ---------------------------------------------------------------------------
// ANTIC and GTIA

wire [2:0] an;
wire       cc1, cc2, playfield;
wire [8:0] vcount;
wire [7:0] hpos, colour;
wire [3:0] con_o;
wire       k_start, k_select, k_option;
reg        opt_hold = 0;
wire [5:0] joy1 = swap ? joy_b : joy_a;
wire [5:0] joy2 = swap ? joy_a : joy_b;

antic antic
  ( .CLK(clk), .RESET_N(rst_n), .RNMI_N(!rnmi), .ANTIC_ENABLE_179(en_early), .PAL(pal), .lightpen(1'b1)
  , .ADDR(A[3:0]), .CPU_DATA_IN(cpu_do), .WR_EN(t_wr && sel_antic), .DATA_OUT(antic_do)
  , .MEMORY_READY_ANTIC(t_md && dma), .MEMORY_READY_CPU(cpu_ce), .MEMORY_DATA_IN(md)
  , .NMI_N_OUT(antic_nmi_n), .ANTIC_READY(antic_rdy)
  , .AN(an), .COLOUR_CLOCK_OUT(cc1), .HIGHRES_COLOUR_CLOCK_OUT(cc2), .VBXE_COLOUR_CLOCK_OUT(), .HBLANK()
  , .dma_fetch_out(dma), .dma_address_out(antic_a), .refresh_out(refresh)
  , .next_cycle_type(), .turbo_out(), .vblank_out(), .shift_out(), .dma_clock_out(), .hcount_out()
  , .vcount_out(vcount), .ANTIC_DMA_ENABLED(playfield)
  );

gtia gtia
  ( .CLK(clk), .RESET_N(rst_n), .ADDR(A[4:0]), .CPU_DATA_IN(cpu_do), .WR_EN(t_wr && sel_gtia)
  , .MEMORY_DATA_IN(md), .ANTIC_FETCH(dma), .CPU_ENABLE_ORIGINAL(t_md), .ENABLE_179(en_early)
  , .PAL(pal), .CLIP_SIDES(1'b0), .GTIA_XCOLOR(1'b0)
  , .COLOUR_CLOCK(cc1), .COLOUR_CLOCK_HIGHRES(cc2), .AN(an)
  , .VBXE_XCOLOR(1'b0), .COLOUR_CLOCK_VBXE(1'b0), .GTIA_HIGHRES_OUT(), .GTIA_HIGHRES_IN(1'b0)
  , .GTIA_ACTIVE_HR_OUT(), .GTIA_ACTIVE_HR_IN(2'b00), .GTIA_PRIOR(), .GTIA_PRIOR_RAW(), .GTIA_PRIOR_IN(10'd0)
  , .GTIA_VSYNC(), .GTIA_HPOS(hpos), .GTIA_PF0_OUT(), .GTIA_PF1_OUT(), .GTIA_PF2_OUT(), .GTIA_PF3_OUT()
  , .GTIA_PF0_IN(8'd0), .GTIA_PF1_IN(8'd0), .GTIA_PF2_IN(8'd0), .VBXE_PF_PALETTE(2'b00), .VBXE_OV_PALETTE(2'b00)
  , .VBXE_OV_PIXEL(8'd0), .VBXE_OV_PIXEL_ACTIVE(1'b0), .ANTIC_DMA_ENABLED(playfield)
  , .CONSOL_IN(is52 ? 4'b1000 : {1'b0, k_option | pad_con[2] | opt_hold, k_select | pad_con[1], k_start | pad_con[0]}), .CONSOL_OUT(con_o)
  // an XL's fourth trigger input says whether there is a cartridge
  , .TRIG({cfg[1] | rd5, 1'b1, !joy2[4], !joy1[4]})
  , .DATA_OUT(gtia_do), .COLOUR_out(colour), .PALETTE_out(), .VSYNC(), .HSYNC(), .CSYNC(), .BLANK(), .BURST()
  , .START_OF_FIELD(), .ODD_LINE(), .interlace_field(), .interlace(), .interlace_enable(1'b0), .HBLANK(), .VBLANK()
  );

// Into the picture's lines, a clock after GTIA makes the colour.  XOFF: where the
// 360 pixels shown begin.
localparam [9:0] XOFF = 10'd78;
reg        w_ce = 0;
reg  [9:0] w_x = 0;
reg  [2:0] w_y = 0;
always @(posedge clk) begin
  w_ce <= cc2 && running;
  if (cc2) w_x <= {1'b0, hpos, 1'b0} - (cc1 ? 10'd0 : 10'd1) - XOFF;
  if (hpos == 8'h10) w_y <= vcount[2:0];
end

// ---------------------------------------------------------------------------
// POKEY, PIA

// A 5200's controllers.  GTIA's console outputs choose whose keypad (and upper fire
// button) is on POKEY's keyboard lines, and bit 2 lets the sticks work.
wire        pot_dump;
wire  [5:0] kscan;
wire  [3:0] pots;
wire [15:0] kpad;
// A ColecoVision keypad has no START, PAUSE and RESET.  Its * is not sent but changes
// between the keys as they are and (alt) 1 2 3 = START PAUSE RESET, 0 = *.
function [15:0] cvkey(input [3:0] k, input alt);
  case (k)
  4'b1010: cvkey = 16'h0002;                     // #
  4'b1100: cvkey = alt ? 16'h0008 : 16'h0004;    // 0
  4'b0111: cvkey = alt ? 16'h1000 : 16'h8000;    // 1
  4'b1011: cvkey = alt ? 16'h0100 : 16'h4000;
  4'b0110: cvkey = alt ? 16'h0010 : 16'h2000;
  4'b1000: cvkey = 16'h0800;                     // 4
  4'b1001: cvkey = 16'h0400;
  4'b1110: cvkey = 16'h0200;
  4'b0011: cvkey = 16'h0080;                     // 7
  4'b0001: cvkey = 16'h0040;
  4'b1101: cvkey = 16'h0020;
  default: cvkey = 16'h0000;
  endcase
endfunction
// Looked at once a frame, which hides the contacts' bouncing.  One change for a press,
// none in the menu; each controller has its own; as they are after every start.
reg  [1:0] alt = 0, star = 0;
wire [1:0] star_now = {key_b == 4'b0101, key_a == 4'b0101};
always @(posedge clk) begin
  if (frame_start) begin
    star <= star_now;
    if (running) alt <= alt ^ (star_now & ~star);
  end
  if (chip_rst) alt <= 0;
end
wire [15:0] kpa = cvkey(key_a, alt[0]);
wire [15:0] kpb = cvkey(key_b, alt[1]);
wire [15:0] kp1 = kpad | (swap ? kpb : kpa) | {3'd0, pad_con[0], 3'd0, pad_con[1], 3'd0, pad_con[2], 4'd0};
wire [15:0] kp2 = swap ? kpa : kpb;
wire [15:0] kps = con_o[1] ? 16'd0 : con_o[0] ? kp2 : kp1;
wire        top = !con_o[1] && (con_o[0] ? joy2[5] : joy1[5]);
wire  [1:0] kresp52 = {!top, !kps[~kscan[4:1]]};
a8_sticks sticks52
  ( .clk(clk), .reset(chip_rst), .tick(frame_start && running), .en(en_early), .hold(cfg[4])
  , .joy1(joy1[3:0]), .joy2(joy2[3:0]), .dump(pot_dump || !con_o[2]), .pots(pots) );

wire [1:0] kresp;
wire [3:0] ch0, ch1, ch2, ch3;
wire       sio_txd, sio_rxd;
pokey pokey
  ( .CLK(clk), .RESET_N(rst_n), .ENABLE_179(en_early), .ADDR(A[3:0]), .DATA_IN(cpu_do)
  , .WR_EN(t_wr && sel_pokey), .DATA_OUT(pokey_do), .IRQ_N_OUT(pokey_irq_n)
  , .keyboard_scan_enable(1'b0), .keyboard_scan(kscan), .keyboard_scan_update(), .keyboard_response(is52 ? kresp52 : kresp)
  , .POT_IN({4'd0, pots & {4{is52}}}), .POT_RESET(pot_dump)
  , .CHANNEL_0_OUT(ch0), .CHANNEL_1_OUT(ch1), .CHANNEL_2_OUT(ch2), .CHANNEL_3_OUT(ch3)
  , .SIO_IN1(sio_rxd), .SIO_OUT1(sio_txd), .SIO_OUT2(), .SIO_OUT3()
  , .SIO_CLOCKIN_IN(1'b1), .SIO_CLOCKIN_OUT(), .SIO_CLOCKIN_OE(), .SIO_CLOCKOUT()
  );

wire [7:0] pa_o, pa_dir, pb_dir;
wire       ca2_o, ca2_dir, cb2_o, cb2_dir;
wire       sio_cmd_n = cb2_o | !cb2_dir;
wire [7:0] sticks = ~{joy2[3:0], joy1[3:0]};
pia pia
  ( .CLK(clk), .RESET_N(rst_n), .ADDR(A[1:0]), .CPU_DATA_IN(cpu_do)
  , .EN(running && ph == 5'd7 && cpu_cyc && antic_rdy && cpu_rw && sel_pia), .WR_EN(t_wr && sel_pia), .ENABLE_ORIG(t_md)
  , .CA1(1'b1), .CB1(1'b1), .CA2_DIR_OUT(ca2_dir), .CA2_OUT(ca2_o), .CA2_IN(ca2_o | !ca2_dir)
  , .CB2_DIR_OUT(cb2_dir), .CB2_OUT(cb2_o), .CB2_IN(cb2_o | !cb2_dir)
  , .PORTA_DIR_OUT(pa_dir), .PORTA_OUT(pa_o), .PORTA_IN((pa_o | ~pa_dir) & sticks)
  , .PORTB_DIR_OUT(pb_dir), .PORTB_OUT(portb), .PORTB_IN(portb)
  , .DATA_OUT(pia_do), .IRQA_N(pia_irqa_n), .IRQB_N(pia_irqb_n)
  );

// ---------------------------------------------------------------------------
// Cartridge

reg [3:0] c_kind = 0, c_sel = 0;
reg       c_inv = 0;
reg [4:0] c_mask = 0;
a8_cart cart
  ( .clk(clk), .reset(chip_rst), .is52(is52), .kind(c_kind), .mask(c_mask), .sel(c_sel), .inv(c_inv)
  , .step(cpu_ce && (antic_rdy || !cpu_rw)), .we(we), .a(A), .d(cpu_do)
  , .rd4(rd4), .rd5(rd5), .ca(c_a), .floats(c_float), .d5q(c_d5) );

// ---------------------------------------------------------------------------
// Keyboard

wire       k_menu, k_swap, kev;
wire [7:0] kev_code;
wire [1:0] kev_flags;
a8_keys keys
  ( .clk(clk), .reset(reset), .ps2_clk(ps2_clk), .ps2_data(ps2_data), .hold(!want_run)
  , .atari_keys(cfg[4] && !is52), .space((joy_a[5] | joy_b[5]) && want_run)
  , .scan(kscan), .resp(kresp), .start(k_start), .select(k_select), .option(k_option), .keypad(kpad)
  , .k_menu(k_menu), .k_swap(k_swap)
  , .ev(kev), .ev_code(kev_code), .ev_flags(kev_flags) );

// ---------------------------------------------------------------------------
// The I/O processor.  Its CPU does a cycle when the last one's data is there; nine
// clocks from cycle to cycle, or more when the SRAM is busy.

wire [15:0] dA /*verilator public_flat_rd*/;
wire  [7:0] dDO;
wire        d_rw, d_sync;
wire        d_we = !d_rw;
reg   [7:0] d_di = 0;
reg         d_ce = 0;
reg   [3:0] d_st = 0;                // clocks since d_ce
reg         d_done = 0;
reg   [5:0] drst = 6'd63;

a8_t65 mcu
  ( .Res_n(drst == 0), .Enable(d_ce), .Clk(clk), .Rdy(1'b1), .IRQ_n(1'b1), .NMI_n(1'b1)
  , .R_W_n(d_rw), .Sync(d_sync), .A(dA), .DI(d_di), .DO(dDO) );

wire o_ram = dA[15:14] == 2'b00;
wire o_win = dA[15:13] == 3'b011;
wire o_osd = dA[15:11] == 5'b10000;
wire o_io  = dA[15:11] == 5'b10001;
wire o_mem = o_ram || o_win;
wire d_acc = d_st == 4'd4 && drst == 0;
wire io_w  = d_acc && o_io && d_we;
wire io_r  = d_acc && o_io && !d_we;
reg  [5:0] bank = 0;

reg [7:0] lrom [0:28671];
reg [7:0] lrom_q = 0;
initial $readmemh("a8_loader.hex", lrom);
wire [14:0] lrom_a = dA[14:0] - 15'h1000;
always @(posedge clk) lrom_q <= lrom[lrom_a];

wire [7:0] osd_q;
reg  [7:0] io_q = 0;
always @(posedge clk) begin
  d_ce <= 0;
  if (d_st != 4'd15) d_st <= d_st + 1'd1;
  if (ack[C_MCU]) begin
    d_req  <= 0;
    d_done <= 1;
    if (!d_w) d_di <= sram_q;
  end
  if (d_acc) begin
    if (o_mem) begin
      d_req <= 1;
      d_w   <= d_we;
      d_a   <= o_ram ? {5'b01011, dA[13:0]} : {bank, dA[12:0]};
      d_d   <= dDO;
    end else
      d_done <= 1;
  end
  if (d_st == 4'd6 && !o_mem) d_di <= o_osd ? osd_q : o_io ? io_q : dA[15] ? lrom_q : 8'hFF;
  if (d_done && d_st >= 4'd8 && !d_ce) begin
    d_ce   <= 1;
    d_st   <= 0;
    d_done <= 0;
  end
  if (drst != 0) begin
    drst <= drst - 1'd1; d_done <= 1; d_ce <= 0; d_st <= 4'd8; d_req <= 0;
  end
  if (reset) drst <= 6'd63;
end

// Serial bus
reg  [7:0] u_div = 8'd94;
wire [7:0] u_rx;
wire       u_rxv, u_err, u_busy;
a8_uart uart
  ( .clk(clk), .reset(!rst_n), .tick(en_early), .div(u_div), .rxd(sio_txd), .txd(sio_rxd)
  , .tx_we(io_w && dA[4:0] == 5'h15), .tx_d(dDO), .tx_busy(u_busy)
  , .rx_d(u_rx), .rx_v(u_rxv), .rx_err(u_err), .rx_rd(io_r && dA[4:0] == 5'h15), .clr(io_w && dA[4:0] == 5'h16) );

// Its registers
reg        osd_on = 0, led_r = 0, menu_d = 0;
reg        rq_menu = 0;
reg  [7:0] lkey = 0;
reg        lkeyv = 0, lkeye = 0;
reg        card_out = 1;
reg  [1:0] cd_s = 2'b11;
always @(posedge clk) begin
  cd_s   <= {cd_s[0], sd_cd_n};
  menu_d <= menu_btn;
  if (cd_s[1]) card_out <= 1;
  if (want_run) begin
    if (k_menu || (menu_btn && !menu_d)) rq_menu <= 1;
    if (k_swap) swap <= !swap;
    lkeyv <= 0;
  end
  if (io_r && dA[4:0] == 5'h09) lkeyv <= 0;
  if (kev && !want_run && !kev_flags[1]) begin lkey <= kev_code; lkeyv <= 1; lkeye <= kev_flags[0]; end
  if (t_wr && A == 16'hD1F0) begin trq <= 1; trq_n <= cpu_do[6:0]; end

  if (io_w)
    case (dA[4:0])
    5'h0A: {led_r, osd_on} <= dDO[1:0];
    5'h0B: {rnmi, chip_rst, want_run} <= dDO[2:0];
    5'h0C: if (dDO[1]) rq_menu <= 0;
    5'h0D: begin cfg <= dDO; swap <= dDO[3]; end
    5'h0E: opt_hold <= dDO[0];
    5'h0F: card_out <= 0;
    5'h10: c_kind <= dDO[3:0];
    5'h11: c_mask <= dDO[4:0];
    5'h12: {c_inv, c_sel} <= dDO[4:0];
    5'h14: begin trq_a <= dDO; trq <= 0; end
    5'h16: u_div <= dDO;
    default: ;
    endcase
  if (chip_rst) trq <= 0;
  if (reset) begin
    want_run <= 0; chip_rst <= 1; rnmi <= 0; osd_on <= 0; led_r <= 0; cfg <= 0; swap <= 0; opt_hold <= 0;
    c_kind <= 0; rq_menu <= 0; lkeyv <= 0; u_div <= 8'd94;
  end
end

wire       spi_any;
reg  [7:0] spi_rx = 8'hFF;
always @(posedge clk)
  if (d_acc)
    case (dA[4:0])
    5'h00: io_q <= spi_rx;
    5'h01: io_q <= {spi_any, !cd_s[1], card_out, 5'd0};
    5'h08: io_q <= lkey;
    5'h09: io_q <= {lkeyv, 6'd0, lkeye};
    5'h0A: io_q <= {1'b0, menu_btn, joy_a | joy_b};
    5'h0B: io_q <= {6'd0, rq_menu, running};
    5'h0D: io_q <= {cfg[7:4], swap, cfg[2:0]};
    5'h0E: io_q <= lines;
    5'h0F: io_q <= frames;
    5'h13: io_q <= pb;
    5'h14: io_q <= {trq, trq_n};
    5'h15: io_q <= u_rx;
    5'h16: io_q <= {3'd0, rst_n, !sio_cmd_n, u_err, u_busy, u_rxv};
    default: io_q <= 8'hFF;
    endcase

// ---------------------------------------------------------------------------
// SD card SPI (13.5MHz) and the forward engine

reg        spi_sel = 0, spi_slow = 1, spi_busy = 0, spi_sclk_r = 0, spi_start = 0;
reg  [7:0] spi_tx = 8'hFF, spi_txd = 8'hFF;
reg  [2:0] spi_bit = 0;
reg  [6:0] spi_div = 0;
reg [15:0] fwd_count = 0;
reg  [7:0] fwd_lo = 0;
reg        fwd_discard = 0, fwd_wait = 0, fwd_running = 0;

assign sd_cs_n = !spi_sel;
assign sd_sclk = spi_sclk_r;
assign sd_mosi = spi_tx[7];
assign led     = spi_sel | led_r;
assign spi_any = spi_busy | spi_start | fwd_wait | w_req;
wire spi_tick = spi_div == (spi_slow ? 7'd69 : 7'd1);

always @(posedge clk) begin
  spi_start <= 0;
  spi_div   <= spi_tick ? 7'd0 : spi_div + 1'd1;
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
      if (spi_bit == 3'd7) spi_busy <= 0;
    end
  end

  if (ack[C_FWD]) begin
    w_req <= 0;
    w_a   <= w_a + 1'd1;
  end
  if (fwd_wait && !spi_busy && !spi_start) begin
    if (!fwd_running) begin
      spi_txd     <= 8'hFF;
      spi_start   <= 1;
      fwd_running <= 1;
    end else if (!w_req || fwd_discard) begin
      if (!fwd_discard) begin
        w_req <= 1;
        w_d   <= spi_rx;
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

  if (io_w)
    case (dA[4:0])
    5'h00: begin spi_txd <= dDO; spi_start <= 1; end
    5'h01: {fwd_discard, spi_slow, spi_sel} <= dDO[2:0];
    5'h02: fwd_lo <= dDO;
    5'h03: begin fwd_count <= {dDO, fwd_lo}; fwd_wait <= {dDO, fwd_lo} != 16'd0; end
    5'h04: w_a[7:0]   <= dDO;
    5'h05: w_a[15:8]  <= dDO;
    5'h06: w_a[18:16] <= dDO[2:0];
    5'h07: bank       <= dDO[5:0];
    default: ;
    endcase
  if (reset) begin
    spi_sel <= 0; fwd_wait <= 0; fwd_running <= 0; w_req <= 0;
  end
end

// ---------------------------------------------------------------------------
// Picture and sound

a8_video video
  ( .clk(clk), .px(px), .pal(pal), .artifact(cfg[6]), .hx(hx), .hy(hy), .hsync_n_in(hs_n), .vsync_n_in(vs_n), .blank_in(blk)
  , .w_ce(w_ce && !w_x[9]), .w_x(w_x[8:0]), .w_y(w_y), .w_c(colour)
  , .osd_on(osd_on), .osd_we(d_acc && o_osd && d_we), .osd_a(dA[10:0]), .osd_d(dDO), .osd_q(osd_q)
  , .r(vid_r), .g(vid_g), .b(vid_b), .hsync_n(vid_hsync_n), .vsync_n(vid_vsync_n), .blank(vid_blank) );

// POKEY's four channels share one output, which isn't linear (a8_volume.hex, from
// Mark Watson's PokeyMax); GTIA's speaker (the key click) is added.  Then two
// low-pass stages at about 17kHz, and the DC is taken out.
reg [15:0] vol [0:63];
initial $readmemh("a8_volume.hex", vol);
reg  [5:0] csum = 0;
reg [15:0] cvol = 0;
always @(posedge clk) begin
  csum <= {2'b00, ch0} + {2'b00, ch1} + {2'b00, ch2} + {2'b00, ch3};
  cvol <= running ? vol[csum] : cvol;
end
wire signed [16:0] mix = {2'b00, cvol[15:1]} + (con_o[3] && !is52 ? 17'd6000 : 17'd0);

reg         [5:0] adiv = 0;
reg signed [23:0] l1 = 0, l2 = 0;
reg signed [35:0] ldc = 0;
wire signed [23:0] ax = {{7{mix[16]}}, mix};
wire signed [23:0] ay = l2 - ldc[35:12];
always @(posedge clk) begin
  adiv <= adiv + 1'd1;
  if (adiv == 0) begin
    l1  <= l1 + ((ax - l1) >>> 3);
    l2  <= l2 + ((l1 - l2) >>> 3);
    ldc <= ldc + $signed({{12{l2[23]}}, l2}) - (ldc >>> 12);
    audio <= (ay > 24'sd32767) ? 16'h7FFF : (ay < -24'sd32768) ? 16'h8000 : ay[15:0];
  end
end

endmodule
