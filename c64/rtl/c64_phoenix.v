// Commodore 64 with a 1541 disk drive for the CollectorVision Phoenix.
//
// Everything runs from one 54MHz clock; the HDMI pixels are 27MHz.
//
// Timing: the VIC-II (VIC-II Kawari) works in ticks, 32 to a C64 cycle (4 to a
// pixel).  A fractional clock enable makes one VIC-II frame's ticks in exactly
// one HDMI frame, so the two never drift:
//   NTSC  263 x 65 cycles in 858 x 525 pixels (59.94Hz): 1.0247MHz, 0.2% fast
//   PAL   312 x 63 cycles in 864 x 625 pixels (50.00Hz): 0.9828MHz, 0.25% slow
// The VIC-II starts at the HDMI line HSTART, which puts its beam a few lines
// ahead of the HDMI's; c64_video.v has a ring of eight lines between them.
// phi low is the VIC-II's half of a cycle, phi high the CPU's.  The CPU, the
// CIAs, the SID and the REU step at cpu_tick, the end of phi high.
//
// The 1541 is a whole one: its own 6502, two 6522s, and the disk mechanism
// (c64_gcr.v), at exactly 1MHz.
//
// SRAM (512K):
//   00000-0FFFF  the C64's RAM
//   10000-11FFF  BASIC        12000-13FFF  KERNAL       14000-14FFF  characters
//   18000-1BFFF  1541 ROM (its $C000-$FFFF)
//   1C000-1C7FF  the 1541's RAM
//   1D000-1FFFF  the loader's RAM
//   20000-4FFFF  the disk image (.D64, up to 40 tracks)
//   50000-7FFFF  the cartridge (up to 192K; bigger ones start at 20000, without
//                a disk), or the REU's 128K at 60000
//
// The loader (loader/, C, in a 24K block-RAM ROM) runs on the 1541's CPU, in
// "overlay" mode with its own memory map:
//   $0000-$2FFF  loader RAM (SRAM 1D000-1FFFF)
//   $6000-$7FFF  an 8K window into the SRAM (bank register)
//   $8000-$87FF  on-screen display RAM (40x30 characters)
//   $8800-$881F  loader I/O (below)
//   $A000-$FFFF  loader ROM
// At power-on that CPU starts in the loader, which loads the ROMs and starts
// the machine.  For the menu (F12), to write changed tracks to the card, or when
// a time the loader asked for is over, the core stops the C64 and the drive at
// the start of a frame, and gives the drive's CPU an NMI (which a 1541 never
// uses).  At the NMI's vector fetch the map changes to the loader's; it changes
// back after the loader's RTI, and at the next start of a frame both go on.
// The NMI's three bytes stay on the drive's stack, below its stack pointer.
//
// Loader I/O:
//  $8800 R  SPI received byte          W  SPI transfer byte
//  $8801 R  bit7 SPI/forward busy, bit6 card present, bit5 the card has been out
//        W  bit0 SD select, bit1 slow SPI clock, bit2 forward discards
//  $8802 W  forward count low; $8803 W high and start: SPI bytes into the SRAM
//  $8804-$8806 W  forward address (7:0, 15:8, 18:16), increments
//  $8807 W  SRAM bank (8K) of the window
//  $8808 R  scan code of the last key pressed
//  $8809 R  bit7 there is one (since the last read of this), bit0 E0
//  $880A R  pad: 0 up, 1 down, 2 left, 3 right, 4 fire 1, 5 fire 2, 6 menu
//        W  bit0 display on, bit1 LED
//  $880B R  why: bit0 menu, bit1 changed tracks, bit2 the time is over
//  $880C W  go back at the next RTI
//  $880D W  bit0 PAL, bit1 8580 SID, bit2 REU, bit3 joysticks swapped,
//        bit4 the keyboard has the C64's layout, not a PC's symbols; R the same
//  $880E W  reset the C64 and the drive, and start them
//  $880F R  frame counter              W  clear "the card has been out"
//  $8810 W  cartridge: bit0 EXROM low, bit1 GAME low, bits 4:2 its kind
//  $8811 W  the cartridge's first SRAM bank (8K)
//  $8812 W  mask of its bank number
//  $8813 W  disk: bit0 in, bit1 write protected (and the drive sees a change)
//  $8814/$8815 W  the disk's ID
//  $8816 W  forget the changed tracks  R  bit0 the motor is on
//  $8817 W  frames until the loader wants to be called again (0 = no)
//  $8818-$881C R  changed tracks 1-40, bit 0 of $8818 = track 1

`timescale 1ns / 1ps

module c64_phoenix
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
   , input       [5:0] joy_a         // control port 2 (1 when swapped)
   , input       [5:0] joy_b         // control port 1
   , input             menu_btn

   , output            pal_o
   , output      [7:0] vid_r, vid_g, vid_b
   , output            vid_hsync_n, vid_vsync_n, vid_blank

   , output reg [15:0] audio = 0     // signed
   , output            led
   , output reg        blink = 0     // disk activity: the RGB LED off
   );

// ---------------------------------------------------------------------------
// HDMI timing

reg         pal = 0;
assign      pal_o = pal;
reg         px = 0;
reg  [10:0] hx = 0, hy = 0;
wire [10:0] HTOT = pal ? 11'd863 : 11'd857;
wire [10:0] VTOT = pal ? 11'd624 : 11'd524;
wire [10:0] HSTART = pal ? 11'd606 : 11'd458;
always @(posedge clk) begin
  px <= ~px;
  if (px) begin
    if (hx >= HTOT) begin
      hx <= 0;
      hy <= (hy >= VTOT) ? 11'd0 : hy + 1'd1;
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
// Running, stopping, and the loader

reg        run = 0;                  // the C64 and the drive run in real time
reg        overlay = 1;              // the drive's CPU is the loader's
reg        nmi_req = 0;
reg        resume = 0;
reg        vic_rst = 1;
reg  [5:0] crst = 6'd63;             // C64 reset, in cycles
reg  [5:0] drst = 6'd63;             // drive reset, in clocks
reg        menu_req = 0, flush_req = 0, wake_req = 0;
reg  [2:0] reason = 0;
reg  [7:0] wake = 0;
wire       c64_reset /*verilator public_flat_rd*/ = crst != 0;
wire       drv_reset = drst != 0;

// VIC-II ticks
reg        ena = 0;
reg [11:0] acc = 0;
wire [11:0] NUM = pal ? 12'd364 : 12'd2104;
wire [11:0] DEN = pal ? 12'd625 : 12'd3465;
wire [12:0] asum = acc + NUM;
always @(posedge clk) begin
  ena <= 0;
  if (!run)
    acc <= 0;                        // (a frame's ticks end with it exactly)
  else if (asum >= DEN) begin
    acc <= asum - DEN;
    ena <= 1;
  end else
    acc <= asum[11:0];
end

// ---------------------------------------------------------------------------
// SRAM: one access at a time.  A read takes three clocks, a write four.

localparam C_VIC = 3'd0, C_CPU = 3'd1, C_DRV = 3'd2, C_GCR = 3'd3, C_REU = 3'd4, C_FWD = 3'd5;
localparam S_IDLE = 3'd0, S_R1 = 3'd1, S_R2 = 3'd2, S_W1 = 3'd3, S_W2 = 3'd4, S_W3 = 3'd5;
reg  [2:0] s_state = S_IDLE, s_who = 0;
reg  [7:0] sram_q = 0;
reg  [5:0] req = 0;                  // of VIC, CPU, DRV; the others keep their own
reg  [5:0] ack = 0;
reg [18:0] v_a = 0, c_a = 0, d_a = 0;
reg        c_w = 0, d_w = 0;
reg  [7:0] c_d = 0, d_d = 0;
wire       g_req, g_we, r_req, r_we;
wire [17:0] g_a;
wire [16:0] r_a;
wire  [7:0] g_d, r_d;
reg        w_req = 0;
reg [18:0] w_a = 0;
reg  [7:0] w_d = 0;
wire [5:0] want = {w_req, r_req, g_req, req[2:0]} & ~ack;

always @(posedge clk) begin
  ack <= 0;
  case (s_state)
  S_IDLE: begin
    s_state <= S_IDLE;
    if (want[C_VIC]) begin
      s_who <= C_VIC; sram_addr <= v_a; s_state <= S_R1;
    end else if (want[C_CPU]) begin
      s_who <= C_CPU; sram_addr <= c_a; sram_dout <= c_d; s_state <= c_w ? S_W1 : S_R1; sram_oe_n <= c_w;
    end else if (want[C_DRV]) begin
      s_who <= C_DRV; sram_addr <= d_a; sram_dout <= d_d; s_state <= d_w ? S_W1 : S_R1; sram_oe_n <= d_w;
    end else if (want[C_GCR]) begin
      s_who <= C_GCR; sram_addr <= {1'b0, g_a} + 19'h20000; sram_dout <= g_d;
      s_state <= g_we ? S_W1 : S_R1; sram_oe_n <= g_we;
    end else if (want[C_REU]) begin
      s_who <= C_REU; sram_addr <= {2'b11, r_a}; sram_dout <= r_d; s_state <= r_we ? S_W1 : S_R1; sram_oe_n <= r_we;
    end else if (want[C_FWD]) begin
      s_who <= C_FWD; sram_addr <= w_a; sram_dout <= w_d; s_state <= S_W1; sram_oe_n <= 1;
    end
  end
  S_R1: s_state <= S_R2;
  S_R2: begin
    sram_q     <= sram_din;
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
// The C64

// (from further down)
wire        c1b_pin4, k_restore, k_menu, k_swap, k_reset;
wire [15:0] dA /*verilator public_flat_rd*/;                      // the drive's CPU
wire  [7:0] drv_do;
wire        drv_we, drv_acc_mem, lio_w, lio_r, d_real;
wire [18:0] drv_ma;
wire        phi, aec, ba;
wire [15:0] phase;
wire [13:0] va;
wire  [5:0] va_rom;
wire  [7:0] vic_do;
wire        vic_irq;
wire  [9:0] vx;
wire  [8:0] vy;
wire        vpx;
wire  [3:0] vcol;
reg   [7:0] vic_q = 8'hFF;           // the VIC-II's last byte
reg   [7:0] vic_low = 8'hFF;         // and of its own half: the floating bus

wire slot     = ena && phi && phase[2];
wire cia_phi  = ena && phi && phase[8];
wire cpu_tick /*verilator public_flat_rd*/ = ena && !phi && phase[0];
reg  slot1 = 0, slot2 = 0;
always @(posedge clk) begin slot1 <= slot; slot2 <= slot1; end

// CPU: a 6510 is a 6502 with a port at 0 and 1
wire [15:0] cpu_af /*verilator public_flat_rd*/;
wire  [7:0] cpu_do /*verilator public_flat_rd*/;
wire        cpu_rw /*verilator public_flat_rd*/;
wire        irq_n, nmi_n;
wire        reu_dma, reu_act, reu_we;
wire [15:0] reu_a;
wire  [7:0] reu_do, reu_rd;
wire        reu_irq;
wire  [7:0] bus_rd /*verilator public_flat_rd*/;
reg         reu_on = 0;

c64_t65 cpu
  ( .Res_n(!c64_reset), .Enable(cpu_tick), .Clk(clk)
  , .Rdy(ba && !reu_dma), .IRQ_n(irq_n), .NMI_n(nmi_n), .SO_n(1'b1)
  , .R_W_n(cpu_rw), .Sync()
  , .A(cpu_af), .DI(bus_rd), .DO(cpu_do)
  );

wire [15:0] A      = reu_act ? reu_a : cpu_af[15:0];
wire        bus_we = reu_act ? reu_we : (!cpu_rw && !reu_dma);
wire  [7:0] bus_d  = reu_act ? reu_do : cpu_do;
wire        bus_ok = aec && (reu_act || !reu_dma) && !c64_reset;

reg [7:0] pddr = 0, pdat = 0;
wire [7:0] pin = {2'b00, 1'b0, 1'b1, 1'b0, 3'b111};     // (no cassette)
wire [7:0] port = (pdat & pddr) | (pin & ~pddr);
wire loram = port[0], hiram = port[1], charen = port[2];

// Cartridge
reg        exrom = 0, game = 0;      // 1 = the line is low
reg  [2:0] ckind = 0;
reg  [5:0] cbase = 0, cmask = 0, cbank = 0;
reg        coff = 0;                 // switched off by the program
reg  [8:0] epyx = 0;
wire       ex_low = exrom && !coff && !(ckind == 3'd6 && epyx == 0);
wire       gm_low = game && !coff;
wire       ultimax = gm_low && !ex_low;

// The PLA
reg s_ram, s_basic, s_kernal, s_char, s_roml, s_romh, s_io;
always @* begin
  s_ram = 0; s_basic = 0; s_kernal = 0; s_char = 0; s_roml = 0; s_romh = 0; s_io = 0;
  if (ultimax)
    case (A[15:12])
    4'h0: s_ram = 1;
    4'h8, 4'h9: s_roml = 1;
    4'hD: s_io = 1;
    4'hE, 4'hF: s_romh = 1;
    default: ;
    endcase
  else begin
    case (A[15:12])
    4'h8, 4'h9: s_roml = ex_low && loram && hiram;
    4'hA, 4'hB: begin
      s_romh  = ex_low && gm_low && hiram;
      s_basic = !gm_low && loram && hiram;
    end
    4'hD: begin
      s_io   = charen && (loram || hiram) ;
      s_char = !charen && (hiram || (loram && !gm_low));
    end
    4'hE, 4'hF: s_kernal = hiram;
    default: ;
    endcase
    // writes go to the RAM under a ROM
    s_ram = !s_io && (bus_we || !(s_roml || s_romh || s_basic || s_kernal || s_char));
  end
end

wire io_vic  = s_io && A[11:10] == 2'b00;
wire io_sid  = s_io && A[11:10] == 2'b01;
wire io_col  = s_io && A[11:10] == 2'b10;
wire io_cia1 = s_io && A[11:8] == 4'hC;
wire io_cia2 = s_io && A[11:8] == 4'hD;
wire io_1    = s_io && A[11:8] == 4'hE;
wire io_2    = s_io && A[11:8] == 4'hF;
wire a_port  = A[15:1] == 15'd0 && !reu_act;

// ROMH: the second 8K of a 16K cartridge, the same bank for Ocean's
wire [5:0] hbank = (ckind == 3'd1) ? cbank : cbank | 6'd1;
reg  [18:0] m_a;
always @* begin
  m_a = {3'b000, A};
  if (!s_ram) begin
    if (s_basic)       m_a = {6'b001000, A[12:0]};
    else if (s_kernal) m_a = {6'b001001, A[12:0]};
    else if (s_char)   m_a = {7'b0010100, A[11:0]};
    else if (s_roml)   m_a = {cbase + cbank, A[12:0]};
    else if (s_romh)   m_a = {cbase + hbank, A[12:0]};
    else               m_a = {cbase, 5'b11111, A[7:0]};  // Epyx: its last page in I/O 2
  end
end
wire epyx_io2 = io_2 && ckind == 3'd6;
wire m_sel = s_ram || (!bus_we && (s_basic || s_kernal || s_char || s_roml || s_romh || epyx_io2));

// Colour RAM: the CPU's port and the VIC-II's
reg [3:0] colram [0:1023];
reg [3:0] col_q = 0, col_vq = 0;
always @(posedge clk) begin
  if (cpu_tick && bus_ok && io_col && bus_we) colram[A[9:0]] <= bus_d[3:0];
  col_q <= colram[A[9:0]];
end
always @(posedge clk) col_vq <= colram[va[9:0]];

// VIC-II.  Its bank comes from CIA 2; it sees the character ROM at $1000 in
// banks 0 and 2.
wire  [7:0] cia1_do, cia2_do, sid_do;
wire  [7:0] c1a_o, c1b_o, c2a_o, c2b_o;
wire  [1:0] vbank = c2a_o[1:0];
reg   [7:0] bus_q = 8'hFF;           // what the CPU reads from the SRAM
wire        v_char = vbank[0] && va[13:12] == 2'b01 && !ultimax;
wire        v_romh = ultimax && va[13:12] == 2'b11;
wire        v_rom  = va_rom[5:4] == 2'b01 && vbank[0] && !ultimax;

// (In the simulation its clock stops when it has no tick, for speed; all of it
// is under ena anyway.)
wire vic_clk;
`ifdef SIM_GATE
reg vic_on = 1;
always @(negedge clk) vic_on <= ena || vic_rst;
assign vic_clk = clk & vic_on;
`else
assign vic_clk = clk;
`endif

vicii vic
  ( .clk_dot4x(vic_clk), .ena(ena || vic_rst), .rst(vic_rst), .chip({1'b0, pal})
  , .clk_phi(phi), .phase(phase), .va(va), .va_rom_hi(va_rom)
  , .adi(A[5:0]), .dbo(vic_do)
  , .dbi(aec ? {bus_we ? bus_d[3:0] : bus_q[3:0], bus_d} : {col_vq, vic_q})
  , .ce(!(bus_ok && io_vic)), .rw(!bus_we), .irq(vic_irq), .lp(c1b_pin4)
  , .aec(aec), .ba_d2(ba), .x(vx), .y(vy), .pixel_ce(vpx), .pixel(vcol)
  );

reg       vwait = 0;
always @(posedge clk) begin
  if (ack[C_VIC]) begin
    req[C_VIC] <= 0;
    vic_q <= sram_q;
    if (!phi) vic_low <= sram_q;
  end
  if (ack[C_CPU]) begin
    req[C_CPU] <= 0;
    if (!c_w) bus_q <= sram_q;
  end
  // The VIC-II's access: RAM after the column address, ROMs after the 6569's
  // late change
  if (ena && phase[6] && !aec) begin
    if (v_char || v_romh) vwait <= 1;
    else begin
      req[C_VIC] <= 1;
      v_a        <= {3'b000, ~vbank, va};
    end
  end
  if (ena && phase[10] && !aec && (vwait || v_rom)) begin
    vwait      <= 0;
    req[C_VIC] <= 1;
    v_a        <= v_romh ? {cbase + hbank, 1'b1, va[11:0]} :
                  v_rom  ? {7'b0010100, va_rom[3:0], va[7:0]} : {3'b000, ~vbank, va};
  end
  // The CPU's
  if (slot2 && bus_ok) begin
    if (m_sel) begin
      req[C_CPU] <= 1;
      c_w        <= bus_we;
      c_a        <= m_a;
      c_d        <= bus_d;
    end else
      bus_q <= vic_low;              // nothing there: the VIC-II's last byte
  end
  if (drv_acc_mem) begin
    req[C_DRV] <= 1;
    d_w        <= drv_we;
    d_a        <= drv_ma;
    d_d        <= drv_do;
  end
  if (ack[C_DRV]) req[C_DRV] <= 0;
  if (reset) begin req <= 0; vwait <= 0; end
end

wire wr = cpu_tick && bus_ok && bus_we;
always @(posedge clk) begin
  if (cpu_tick) begin
    if (crst != 0) crst <= crst - 1'd1;
    if (wr && a_port) begin
      if (A[0]) pdat <= bus_d; else pddr <= bus_d;
    end
    // Cartridge registers
    if (bus_ok && io_1)
      case (ckind)
      3'd1: if (bus_we) cbank <= bus_d[5:0] & cmask;                    // Ocean
      3'd2: if (bus_we) begin cbank <= bus_d[5:0] & cmask; coff <= bus_d[7]; end   // Magic Desk
      3'd3: cbank <= bus_we ? A[5:0] & cmask : 6'd0;                    // C64GS, System 3
      3'd4: if (!bus_we) cbank <= A[5:0] & cmask;                       // Dinamic
      3'd5: if (bus_we) begin                                           // Fun Play
        cbank <= {bus_d[0], bus_d[5:3]} & cmask;
        coff  <= bus_d == 8'h86;
      end
      default: ;
      endcase
    if (bus_ok && io_2 && bus_we && ckind == 3'd7) begin                // Super Games, 16K banks
      cbank <= {bus_d[1:0], 1'b0} & cmask;
      coff  <= bus_d[2];
    end
    if (bus_ok && (s_roml || io_1)) epyx <= 9'd511;                     // Epyx: a capacitor
    else if (epyx != 0) epyx <= epyx - 1'd1;
  end
  if (c64_reset) begin
    pddr <= 0; pdat <= 0; cbank <= 0; coff <= 0; epyx <= 9'd511;
  end
  if (reset || (lio_w && dA[4:0] == 5'h0E)) crst <= 6'd63;
  if (k_reset && run) crst <= 6'd63;
end

assign bus_rd =
  a_port  ? (A[0] ? port : pddr) :
  io_vic  ? vic_do :
  io_sid  ? sid_do :
  io_col  ? {vic_low[7:4], col_q} :
  io_cia1 ? cia1_do :
  io_cia2 ? cia2_do :
  (io_2 && reu_on) ? reu_rd :
  bus_q;

// ---------------------------------------------------------------------------
// Keyboard, joysticks, CIAs

wire [7:0] key_row, key_col;
wire       kev;
wire [7:0] kev_code;
wire [1:0] kev_flags;
reg        swap = 0, c64_layout = 0;
wire [5:0] joy1 = swap ? joy_a : joy_b;
wire [5:0] joy2 = swap ? joy_b : joy_a;
wire [7:0] c1a_pin = c1a_o & key_col & {3'b111, ~joy2[4:0]};
wire [7:0] c1b_pin = c1b_o & key_row & {3'b111, ~joy1[4:0]};
assign     c1b_pin4 = c1b_pin[4];

c64_keys keys
  ( .clk(clk), .reset(reset), .ps2_clk(ps2_clk), .ps2_data(ps2_data), .hold(!run)
  , .pc_keys(!c64_layout), .space(joy_a[5] | joy_b[5])
  , .col_n(c1a_o & {3'b111, ~joy2[4:0]}), .row_n(c1b_o & {3'b111, ~joy1[4:0]}), .row_o(key_row), .col_o(key_col)
  , .k_restore(k_restore), .k_menu(k_menu), .k_swap(k_swap), .k_reset(k_reset)
  , .ev(kev), .ev_code(kev_code), .ev_flags(kev_flags)
  );

// 50 or 60Hz for the clocks in the CIAs
wire cia1_irq, cia2_irq;
c64_cia cia1
  ( .clk(clk), .reset(c64_reset), .phi(cia_phi), .tick(cpu_tick)
  , .cs(bus_ok && io_cia1), .we(bus_we), .a(A[3:0]), .di(bus_d), .dout(cia1_do)
  , .pa_i(c1a_pin), .pb_i(c1b_pin), .pa_o(c1a_o), .pb_o(c1b_o)
  , .flag_n(1'b1), .tod_in(frame_start && run), .irq(cia1_irq) );

wire iec_atn_n, iec_clk_n, iec_data_n;
c64_cia cia2
  ( .clk(clk), .reset(c64_reset), .phi(cia_phi), .tick(cpu_tick)
  , .cs(bus_ok && io_cia2), .we(bus_we), .a(A[3:0]), .di(bus_d), .dout(cia2_do)
  , .pa_i({iec_data_n, iec_clk_n, 6'h3F}), .pb_i(8'hFF), .pa_o(c2a_o), .pb_o(c2b_o)
  , .flag_n(1'b1), .tod_in(frame_start && run), .irq(cia2_irq) );

assign irq_n = !(cia1_irq || vic_irq || reu_irq);
reg  restore_s = 0;
always @(posedge clk) if (cpu_tick) restore_s <= k_restore;
assign nmi_n = !(cia2_irq || restore_s);

// ---------------------------------------------------------------------------
// SID, REU

reg  m8580 = 0;
wire signed [15:0] sid_out;
c64_sid sid
  ( .clk(clk), .reset(c64_reset), .tick(cpu_tick), .cs(bus_ok && io_sid), .we(bus_we), .a(A[4:0]), .di(bus_d)
  , .dout(sid_do), .m8580(m8580), .audio(sid_out) );

c64_reu reu
  ( .clk(clk), .reset(c64_reset || !reu_on), .slot(slot), .tick(cpu_tick)
  , .cs(bus_ok && io_2), .we(bus_we), .a(A[4:0]), .di(bus_d), .dout(reu_rd)
  , .ff00(bus_ok && bus_we && A == 16'hFF00), .ba(ba)
  , .dma(reu_dma), .bus_act(reu_act), .bus_we(reu_we), .bus_a(reu_a), .bus_do(reu_do), .bus_di(bus_rd)
  , .irq(reu_irq)
  , .m_req(r_req), .m_we(r_we), .m_a(r_a), .m_wd(r_d), .m_rd(sram_q), .m_ack(ack[C_REU]) );

// ---------------------------------------------------------------------------
// The 1541.  Its CPU does a cycle when the last one's data is there and, in
// real time, the next microsecond begins.

wire [15:0] dAf;
assign      dA = dAf[15:0];
wire        d_rw, d_sync;
assign      drv_we = !d_rw;
reg   [7:0] d_di = 0;
reg         d_ce = 0;
reg   [3:0] d_st = 0;                // clocks since d_ce
reg         d_done = 0;
reg   [5:0] d_div = 0;
reg         d_tick = 0;
wire  [7:0] via1_do, via2_do;
wire        via1_irq, via2_irq;
wire        byte_n, soe;

c64_t65 dcpu
  ( .Res_n(!drv_reset), .Enable(d_ce), .Clk(clk)
  , .Rdy(1'b1), .IRQ_n(!((via1_irq || via2_irq) && !overlay && !nmi_req)), .NMI_n(!nmi_req)
  , .SO_n(byte_n || !soe || overlay)
  , .R_W_n(d_rw), .Sync(d_sync)
  , .A(dAf), .DI(d_di), .DO(drv_do)
  );

reg  ret_arm = 0, ret_now = 0;
wire ovl_enter = nmi_req && !overlay && d_rw && dA == 16'hFFFA;
wire ovl_leave = overlay && ret_now && d_sync;
wire ovl       = (overlay || ovl_enter) && !ovl_leave;

// Decoding
wire o_ram  = dA[15:12] < 4'h3;
wire o_win  = dA[15:13] == 3'b011;
wire o_osd  = dA[15:11] == 5'b10000;
wire o_io   = dA[15:11] == 5'b10001;
wire o_rom  = dA[15:13] >= 3'b101;
wire n_ram  = !dA[15] && !dA[12] && !dA[11];
wire n_rom  = dA[15];
wire n_via1 = !dA[15] && dA[12:10] == 3'b110;
wire n_via2 = !dA[15] && dA[12:10] == 3'b111;
reg  [5:0] bank = 0;
assign drv_ma = ovl ? (o_ram ? {5'b00111, dA[13:0]} + 19'h1000 : {bank, dA[12:0]})
                         : (n_ram ? {8'b00111000, dA[10:0]} : {5'b00110, dA[13:0]});
wire drv_mem = ovl ? (o_ram || o_win) : (n_ram || (n_rom && d_rw));
wire d_acc   = d_st == 4'd4;
assign drv_acc_mem = d_acc && drv_mem && !drv_reset;

// Loader ROM, 24K at $A000
reg [7:0] lrom [0:24575];
reg [7:0] lrom_q = 0;
initial $readmemh("c64_loader.hex", lrom);
wire [14:0] lrom_a = dA[14:0] - 15'h2000;
always @(posedge clk) lrom_q <= lrom[lrom_a];

wire [7:0] osd_q;
wire [7:0] lio_q;
assign     lio_w = d_acc && ovl && o_io && drv_we && !drv_reset;
assign     lio_r = d_acc && ovl && o_io && !drv_we && !drv_reset;

always @(posedge clk) begin
  d_ce <= 0;
  if (d_st != 4'd15) d_st <= d_st + 1'd1;
  if (run) begin
    if (d_div == 6'd53) begin d_div <= 0; d_tick <= 1; end
    else d_div <= d_div + 1'd1;
  end

  if (d_acc && !drv_mem) d_done <= 1;
  if (d_st == 4'd6 && !drv_mem)
    d_di <= ovl ? (o_osd ? osd_q : o_io ? lio_q : o_rom ? lrom_q : 8'hFF)
                : (n_via1 ? via1_do : n_via2 ? via2_do : dA[15:8]);
  if (d_acc) begin
    if (ovl_enter) overlay <= 1;
    if (ovl_leave) begin overlay <= 0; ret_arm <= 0; ret_now <= 0; end
  end
  if (ack[C_DRV]) begin
    d_done <= 1;
    if (!d_w) d_di <= sram_q;
  end

  // (nine clocks from cycle to cycle give the CPU's logic time)
  if (d_done && d_st >= 4'd8 && !d_ce && (overlay || nmi_req || d_tick)) begin
    d_ce   <= 1;
    d_st   <= 0;
    d_done <= 0;
    d_tick <= 0;
    if (overlay && ret_arm && d_sync && d_di == 8'h40) ret_now <= 1;
  end
  if (lio_w && dA[4:0] == 5'h0C) ret_arm <= 1;

  if (drst != 0) drst <= drst - 1'd1;
  if (lio_w && dA[4:0] == 5'h0E) begin
    overlay <= 0; drst <= 6'd63; ret_arm <= 0; ret_now <= 0;
  end
  if (reset) begin
    overlay <= 1; drst <= 6'd63; ret_arm <= 0; ret_now <= 0; d_done <= 0;
  end
  if (drst != 0) begin d_done <= 1; d_tick <= 0; d_ce <= 0; d_st <= 4'd8; end
end

// The 6522s
assign d_real = d_ce && !overlay;
wire d_mid  = d_st == 4'd3 && !overlay;
wire [7:0] v1b_o, v1b_t, v2a_o, v2a_t, v2b_o, v2b_t;
wire v2ca2_o, v2ca2_t, v2cb2_o, v2cb2_t;
wire motor = v2b_o[2] & v2b_t[2];
wire drv_led = v2b_o[3] & v2b_t[3];      // the drive's LED
wire wmode = v2cb2_t & ~v2cb2_o;
assign soe = v2ca2_o | ~v2ca2_t;
wire atna = v1b_o[4] & v1b_t[4];

assign iec_atn_n  = !c2a_o[3];
assign iec_clk_n  = !c2a_o[4] && !(v1b_o[3] & v1b_t[3]);
assign iec_data_n = !c2a_o[5] && !(v1b_o[1] & v1b_t[1]) && !(atna ^ !iec_atn_n);

iecdrv_via6522 via1
  ( .clock(clk), .rising(d_mid), .falling(d_real), .reset(drv_reset)
  , .addr(dA[3:0]), .wen(n_via1 && drv_we), .ren(n_via1 && !drv_we), .data_in(drv_do), .data_out(via1_do), .phi2_ref()
  , .port_a_o(), .port_a_t(), .port_a_i(8'hFF)
  , .port_b_o(v1b_o), .port_b_t(v1b_t)
  , .port_b_i({!iec_atn_n, 2'b00, atna, v1b_o[3] | ~v1b_t[3], !iec_clk_n, v1b_o[1] | ~v1b_t[1], !iec_data_n})
  , .ca1_i(!iec_atn_n), .ca2_o(), .ca2_i(1'b1), .ca2_t(), .cb1_o(), .cb1_i(1'b1), .cb1_t()
  , .cb2_o(), .cb2_i(1'b1), .cb2_t(), .irq(via1_irq) );

wire       sync_n;
wire [7:0] gcr_do;
reg  [1:0] disk = 0;                 // in, write protected
reg [18:0] dswap = 0;                // the drive sees the disk being changed
wire       wps_n = (dswap != 0) ? dswap[18] : !disk[1];
wire       gdirty_clr = lio_w && dA[4:0] == 5'h16;
wire [39:0] dirty;

iecdrv_via6522 via2
  ( .clock(clk), .rising(d_mid), .falling(d_real), .reset(drv_reset)
  , .addr(dA[3:0]), .wen(n_via2 && drv_we), .ren(n_via2 && !drv_we), .data_in(drv_do), .data_out(via2_do), .phi2_ref()
  , .port_a_o(v2a_o), .port_a_t(v2a_t), .port_a_i(gcr_do)
  , .port_b_o(v2b_o), .port_b_t(v2b_t)
  , .port_b_i({sync_n, v2b_o[6:5] | ~v2b_t[6:5], wps_n, v2b_o[3:0] | ~v2b_t[3:0]})
  , .ca1_i(byte_n), .ca2_o(v2ca2_o), .ca2_i(1'b1), .ca2_t(v2ca2_t), .cb1_o(), .cb1_i(1'b1), .cb1_t()
  , .cb2_o(v2cb2_o), .cb2_i(1'b1), .cb2_t(v2cb2_t), .irq(via2_irq) );

c64_gcr gcr
  ( .clk(clk), .reset(reset), .run(run), .motor(motor), .stp(v2b_o[1:0]), .dens(v2b_o[6:5]), .writing(wmode)
  , .din(v2a_o), .dout(gcr_do), .sync_n(sync_n), .byte_n(byte_n)
  , .loaded(disk[0] && dswap == 0), .wprot(disk[1])
  , .id_we(lio_w && dA[4:1] == 4'b1010), .id_sel(dA[0]), .id_d(drv_do)
  , .dirty_clr(gdirty_clr), .dirty(dirty)
  , .d_req(g_req), .d_we(g_we), .d_addr(g_a), .d_wd(g_d), .d_rd(sram_q), .d_ack(ack[C_GCR]) );

// ---------------------------------------------------------------------------
// Stopping and going on; the loader's registers

reg        osd_on = 0, led_r = 0;
reg        motor_d = 0, menu_d = 0;
reg  [7:0] lkey = 0;
reg  [2:0] lkeyf = 0;
reg        card_out = 1;
reg  [1:0] cd_s = 2'b11;

always @(posedge clk) begin
  cd_s    <= {cd_s[0], sd_cd_n};
  motor_d <= motor;
  menu_d  <= menu_btn;
  if (cd_s[1]) card_out <= 1;
  if (d_real && dswap != 0) dswap <= dswap - 1'd1;

  if (run) begin
    if (k_menu || (menu_btn && !menu_d)) menu_req <= 1;
    if (motor_d && !motor && dirty != 0) flush_req <= 1;
    if (k_swap) swap <= !swap;
  end
  if (lio_r && dA[4:0] == 5'h09) lkeyf <= 0;
  if (kev && !run && !kev_flags[1]) begin lkey <= kev_code; lkeyf <= {1'b1, kev_flags}; end

  if (frame_start) begin
    if (run) begin
      if (wake != 0) begin
        wake <= wake - 1'd1;
        if (wake == 8'd1) wake_req <= 1;
      end
      if (menu_req || flush_req || wake_req) begin
        run     <= 0;
        nmi_req <= 1;
      end
    end else if (resume) begin
      run     <= 1;
      resume  <= 0;
      vic_rst <= 0;
    end
  end

  if (d_acc && ovl_enter) begin
    nmi_req   <= 0;
    reason    <= {wake_req, flush_req, menu_req};
    menu_req  <= 0;
    flush_req <= 0;
    wake_req  <= 0;
    lkeyf     <= 0;
  end
  if (d_acc && ovl_leave) begin
    resume <= 1;
    osd_on <= 0;
  end

  if (lio_w)
    case (dA[4:0])
    5'h0A: begin osd_on <= drv_do[0]; led_r <= drv_do[1]; end
    5'h0D: begin
      {c64_layout, swap, reu_on, m8580, pal} <= drv_do[4:0];
      if (drv_do[0] != pal) vic_rst <= 1;
    end
    5'h0E: begin resume <= 1; osd_on <= 0; end
    5'h0F: card_out <= 0;
    5'h10: {ckind, game, exrom} <= drv_do[4:0];
    5'h11: cbase <= drv_do[5:0];
    5'h12: cmask <= drv_do[5:0];
    5'h13: begin disk <= drv_do[1:0]; dswap <= 19'h7FFFF; end
    5'h17: wake <= drv_do;
    default: ;
    endcase

  if (reset) begin
    run <= 0; nmi_req <= 0; resume <= 0; vic_rst <= 1;
    menu_req <= 0; flush_req <= 0; wake_req <= 0; wake <= 0;
    osd_on <= 0; disk <= 0; exrom <= 0; game <= 0; ckind <= 0;
    pal <= 0; reu_on <= 0; lkeyf <= 0; dswap <= 0;
  end
end

wire [5:0] pads = joy_a | joy_b;
wire [7:0] dirty_q = (dA[2:0] == 3'd0) ? dirty[7:0] : (dA[2:0] == 3'd1) ? dirty[15:8] :
                     (dA[2:0] == 3'd2) ? dirty[23:16] : (dA[2:0] == 3'd3) ? dirty[31:24] : dirty[39:32];
reg  [7:0] lio_r8 = 0;
assign lio_q = lio_r8;
wire       spi_any;
reg  [7:0] spi_rx = 8'hFF;
always @(posedge clk)
  if (d_acc)
    case (dA[4:0])
    5'h00: lio_r8 <= spi_rx;
    5'h01: lio_r8 <= {spi_any, !cd_s[1], card_out, 5'd0};
    5'h08: lio_r8 <= lkey;
    5'h09: lio_r8 <= {lkeyf[2], 5'd0, lkeyf[1:0]};
    5'h0A: lio_r8 <= {1'b0, menu_btn, pads};
    5'h0B: lio_r8 <= {5'd0, reason};
    5'h0D: lio_r8 <= {3'd0, c64_layout, swap, reu_on, m8580, pal};
    5'h0F: lio_r8 <= frames;
    5'h16: lio_r8 <= {7'd0, motor};
    default: lio_r8 <= dirty_q;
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

// Disk activity for the RGB LED, off and on 7.5 times a second: the SD card, the
// 1541's own LED, and changes that aren't on the card yet.  The LED only with the
// motor: after an error the DOS flashes it until the next command.
wire      active = spi_sel | (drv_led & motor & run) | (dirty != 40'd0 && disk == 2'b01);
reg [2:0] act = 0;
always @(posedge clk) begin
  if (active) act <= 3'd7;
  else if (frame_start && act != 0) act <= act - 1'd1;
  blink <= act != 0 && frames[2];
end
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

  if (lio_w)
    case (dA[4:0])
    5'h00: begin spi_txd <= drv_do; spi_start <= 1; end
    5'h01: {fwd_discard, spi_slow, spi_sel} <= drv_do[2:0];
    5'h02: fwd_lo <= drv_do;
    5'h03: begin fwd_count <= {drv_do, fwd_lo}; fwd_wait <= {drv_do, fwd_lo} != 16'd0; end
    5'h04: w_a[7:0]   <= drv_do;
    5'h05: w_a[15:8]  <= drv_do;
    5'h06: w_a[18:16] <= drv_do[2:0];
    5'h07: bank       <= drv_do[5:0];
    default: ;
    endcase
  if (reset) begin
    spi_sel <= 0; fwd_wait <= 0; fwd_running <= 0; w_req <= 0;
  end
end

// ---------------------------------------------------------------------------
// Picture and sound

c64_video video
  ( .clk(clk), .px(px), .pal(pal), .hx(hx), .hy(hy), .hsync_n_in(hs_n), .vsync_n_in(vs_n), .blank_in(blk)
  , .w_ce(vpx && ena), .w_x(vx), .w_y(vy), .w_c(vcol)
  , .osd_on(osd_on), .osd_we(d_acc && ovl && o_osd && drv_we), .osd_a(dA[10:0]), .osd_d(drv_do), .osd_q(osd_q)
  , .r(vid_r), .g(vid_g), .b(vid_b), .hsync_n(vid_hsync_n), .vsync_n(vid_vsync_n), .blank(vid_blank) );

// Two low-pass stages at about 17kHz, then the DC is taken out
reg         [5:0] adiv = 0;
reg signed [23:0] l1 = 0, l2 = 0;
reg signed [35:0] ldc = 0;
wire signed [23:0] ax = $signed({sid_out, 1'b0});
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
