// MSX (MSX1) for the CollectorVision Phoenix.
//
// Everything runs from the 25MHz pixel clock, except the F18A video chip,
// which also takes the 100MHz clock.
//
// The MSX:
//   - Z80 (tv80) at 3.58MHz with the MSX's wait state in every opcode fetch,
//   - the F18A (a TMS9918A replacement, from the ColecoVision core),
//   - the AY-3-8910 (the YM2149 core of the ColecoVision core), whose
//     register 14 reads the joysticks,
//   - the 8255 PPI: slot select, keyboard, key click,
//   - slot 0: BIOS and BASIC (32K; C-BIOS has 16K more at 8000),
//     slot 1: cartridge, slot 2: cartridge or disk interface, slot 3: 64K RAM.
//     No slot is expanded.
//   - cartridges: plain, ASCII 8K, ASCII 16K, Konami and Konami SCC
//     (msx_scc.v, one chip for both slots).
//
// There is no second CPU.  The Z80 itself runs the loader (loader/) in an
// overlay: another memory map, with its own ROM, RAM and ports, in
// which it also runs at up to 12.5MHz.  The Z80 enters it
//   - at reset (at address 0),
//   - through an NMI (at address 66), when the menu is asked for (F12 or the
//     pad), and when an OUT to port 2F was executed.  The loader puts such
//     OUTs into the BIOS's tape routines and the disk ROM's driver, and
//     does their work, on the SD card.
// The NMI's return address goes into a register, not to the MSX's stack, so
// the MSX's memory isn't touched.  A write to port 0D arms the way out: the
// next two bytes that are read as data are the return address (the RETN's),
// and then the overlay is off.
//
// SRAM (512K):
//   00000-0FFFF  RAM (slot 3)
//   10000-17FFF  BIOS and BASIC (slot 0)
//   18000-1BFFF  slot 0, 8000-BFFF (C-BIOS's logo)
//   1C000-1FFFF  disk ROM
//   20000-23FFF  the loader's RAM
//   24000-7FFFF  cartridges (368K)
//
// The overlay's map:
//   0000-5FFF  ROM (24K block RAM)
//   7000-77FF  on-screen display RAM (40x30 characters)
//   8000-BFFF  a 16K window into the SRAM (port 04)
//   C000-FFFF  RAM (SRAM 20000)
//
// The overlay's ports (00-1F):
//   00 W  SPI: send a byte         R  the received byte
//   01 R  the received byte, and send FF (the next one)
//   02 W  bit0 SD select, bit1 slow clock
//      R  bit7 SPI busy, bit6 card present, bit5 the card has been out
//   03 W  forget that the card has been out
//   04 W  the window's 16K bank
//   05 W  bit0 display on (sound off, keys to the menu), bit1 LED
//   06 R  frame counter (60Hz)
//   07 R  PS/2 scan code (reading takes it)   08 R  bit0 one is there
//   09 R  pad: 0 up, 1 down, 2 left, 3 right, 4 fire 1, 5 fire 2, 6 menu
//   0A R  why: bit0 OUT to 2F, bit1 menu, bit2 power-on or reset button,
//         bit3 MSX reset           W  clear them
//   0B, 0C RW  the return address, low and high
//   0D W  arm the way out
//   0E W  reset the MSX
//   0F W  bit0 slot 0 has a ROM at 8000
//   10, 11 W  cartridge type of slot 1, 2 (M_* below)
//   12, 13 W  first 8K page of the cartridge in the SRAM
//   14, 15 W  mask for its page numbers
//   16 W  bank register for port 17: bit3 slot 2, bits 2-0 address / 8K
//   17 W  its value: bit7 there is ROM, bits 5-0 the page (8K)
//
// MSX ports: 98, 99 VDP; A0 PSG address, A1 write, A2 read; A8-AB PPI; 2F
// the loader's call; the rest reads FF (a printer that isn't ready).

`timescale 1ns / 1ps

module msx_phoenix
  #( parameter LOADER_FILE = "msx_loader.hex"
   )
   ( input             clk           // 25MHz
   , input             clk100        // 100MHz, for the F18A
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

   // Joysticks, 1 = on: 0 up, 1 down, 2 left, 3 right, 4 trigger A,
   // 5 trigger B; joystick 1 is also the menu's pad
   , input       [5:0] joy1
   , input       [5:0] joy2
   , input       [2:0] joy_keys      // pad buttons that are keys: SPACE, F1, RETURN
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
// Reset and the Z80's clock

reg  [4:0] z_rst = 5'd31;         // reset counter
reg        z_reset = 1;
reg        ovl = 1;               // the overlay is on
reg        osd_on /*verilator public_flat*/ = 0;

// 3.579545MHz: 63 ticks in 440 clocks
reg  [8:0] zc_acc = 0;
wire [9:0] zc_sum = zc_acc + 9'd63;
wire       tick = zc_sum >= 10'd440;
reg        tick_r = 0;            // for the sound chips
reg  [1:0] z_due = 0;             // Z80 clocks owed
wire       z_stall;               // waiting for memory
reg        z_cen = 0;
wire       z_fire = (ovl || z_due != 0) && !z_stall && !z_cen;

always @(posedge clk) begin
  zc_acc <= tick ? zc_sum - 10'd440 : zc_sum[8:0];
  tick_r <= tick && !osd_on;
  z_cen  <= z_fire;
  if (ovl)                                z_due <= 0;
  else if (tick && !z_fire && z_due != 3) z_due <= z_due + 1'd1;
  else if (!tick && z_fire)               z_due <= z_due - 1'd1;
end

// ---------------------------------------------------------------------------
// Z80

wire [15:0] zA;
wire  [7:0] z_dout;
wire        z_m1_n, z_mreq_n, z_iorq_n, z_rd_n, z_wr_n, z_rfsh_n;
wire        z_nmiack;             // the NMI's stack writes
reg   [7:0] z_di = 8'hFF;
wire        vdp_int_n;
reg         why_call = 0, why_menu = 0, why_cold = 1, why_warm = 0;

// One wait state in every opcode fetch
reg         m1_waited = 0;
wire        m1_fetch = !z_m1_n && !z_mreq_n && z_rfsh_n;
always @(posedge clk)
  if (z_cen) m1_waited <= m1_fetch && !m1_waited;
wire        z_wait_n = ovl || !(m1_fetch && !m1_waited);

tv80e #(.Mode(0), .T2Write(1), .IOWait(1)) z80
  ( .reset_n(!z_reset), .clk(clk), .cen(z_cen)
  , .wait_n(z_wait_n), .int_n(vdp_int_n || ovl), .nmi_n(ovl || !(why_call || why_menu)), .busrq_n(1'b1)
  , .m1_n(z_m1_n), .mreq_n(z_mreq_n), .iorq_n(z_iorq_n), .rd_n(z_rd_n), .wr_n(z_wr_n)
  , .rfsh_n(z_rfsh_n), .halt_n(), .busak_n(), .nmicycle(z_nmiack)
  , .A(zA), .di(z_di), .dout(z_dout)
  );

// tv80e puts MREQ/IORQ and RD/WR out after the clock that ends T1; the
// data of a read is taken at the clock that ends T2 (or the last wait
// state).
reg        z_mrd_d = 0, z_mwr_d = 0, z_iord_d = 0, z_iowr_d = 0;
wire       z_mrd  = !z_mreq_n && !z_rd_n && z_rfsh_n;
wire       z_mwr  = !z_mreq_n && !z_wr_n;
wire       z_iord = !z_iorq_n && !z_rd_n && z_m1_n;
wire       z_iowr = !z_iorq_n && !z_wr_n && z_m1_n;
wire       mrd_go  = z_mrd && !z_mrd_d;
wire       mwr_go  = z_mwr && !z_mwr_d;
wire       iord_go = z_iord && !z_iord_d;
wire       iowr_go = z_iowr && !z_iowr_d;

// ---------------------------------------------------------------------------
// Slots and cartridges

localparam M_PLAIN = 3'd0, M_ASCII8 = 3'd1, M_ASCII16 = 3'd2, M_KONAMI = 3'd3, M_SCC = 3'd4;

reg  [7:0] ppi_a = 0;             // port A8: the pages' slots
reg  [7:0] ppi_c = 0;             // port AA: keyboard row, motor, caps, click
reg        logo_rom = 0;
wire [1:0] slot = zA[15] ? (zA[14] ? ppi_a[7:6] : ppi_a[5:4])
                         : (zA[14] ? ppi_a[3:2] : ppi_a[1:0]);
wire       in_cart = slot == 2'd1 || slot == 2'd2;
wire       cs = slot[1];          // 0: slot 1, 1: slot 2

reg  [2:0] c_type0 = 0, c_type1 = 0;
reg  [5:0] c_base0 = 0, c_base1 = 0;
reg  [5:0] c_mask0 = 0, c_mask1 = 0;
wire [2:0] c_type = cs ? c_type1 : c_type0;
wire [5:0] c_base = cs ? c_base1 : c_base0;
wire [5:0] c_mask = cs ? c_mask1 : c_mask0;

// Bank registers: {there is ROM, 8K page}, by slot and 8K of the address
reg  [6:0] banks [0:15];
reg        b_we = 0;
reg  [3:0] b_wa = 0, b_sel = 0;
reg  [6:0] b_wd = 0;
always @(posedge clk)
  if (b_we) banks[b_wa] <= b_wd;

wire       asc16 = c_type == M_ASCII16;
wire [6:0] b_q = banks[{cs, zA[15:14], zA[13] && !asc16}];
wire [5:0] c_page = (b_q[5:0] | {5'd0, zA[13] && asc16}) + c_base;

// The mappers' registers
wire [2:0] a8k = zA[15:13];
reg        map_hit;
reg  [2:0] map_idx;
always @* begin
  map_hit = 0;
  map_idx = a8k;
  case (c_type)
  M_ASCII8:  begin map_hit = a8k == 3'd3; map_idx = 3'd2 + zA[12:11]; end
  M_ASCII16: begin map_hit = a8k == 3'd3 && !zA[11]; map_idx = zA[12] ? 3'd4 : 3'd2; end
  M_KONAMI:  map_hit = a8k == 3'd3 || a8k == 3'd4 || a8k == 3'd5;
  M_SCC:     map_hit = (a8k == 3'd2 || a8k == 3'd3 || a8k == 3'd4 || a8k == 3'd5) && zA[12:11] == 2'b10;
  default: ;
  endcase
end

reg  [1:0] scc_on = 0;            // the SCC is in the slot's 9800-9FFF
wire       scc_sel = in_cart && c_type == M_SCC && scc_on[cs] && zA[15:11] == 5'b10011;
wire [7:0] scc_q;

// ---------------------------------------------------------------------------
// The overlay's ROM, 24K

reg  [7:0] lrom [0:24575];
reg  [7:0] lrom_q;
initial $readmemh(LOADER_FILE, lrom);
always @(posedge clk)
  lrom_q <= lrom[zA[14:0]];
reg  [4:0] win = 0;

// ---------------------------------------------------------------------------
// Memory accesses
//
// A read puts the address out and takes the data at the next clock, with
// the Z80's clock held meanwhile; a write takes four clocks (bus
// turn-around, WE low, WE high, release).

localparam F_SRAM = 3'd0, F_NONE = 3'd1, F_LROM = 3'd2, F_OSD = 3'd3, F_SCC = 3'd4,
           F_PCL = 3'd5, F_PCH = 3'd6;

reg [18:0] m_addr;                // where zA is in the SRAM
reg  [2:0] m_from;                // what a read reads
reg        m_wr;                  // a write goes to the SRAM
always @* begin
  m_addr = {3'b000, zA};
  m_from = F_NONE;
  m_wr   = 0;
  if (ovl) begin
    if (zA[15]) begin
      m_addr = zA[14] ? {5'b01000, zA[13:0]} : {win, zA[13:0]};
      m_from = F_SRAM;
      m_wr   = 1;
    end else if (zA[14:13] != 2'b11)
      m_from = F_LROM;
    else if (zA[12])
      m_from = F_OSD;
  end else
    case (slot)
    2'd0: begin
      m_addr = {3'b001, zA};
      if (!zA[15] || (logo_rom && !zA[14])) m_from = F_SRAM;
    end
    2'd3: begin
      m_from = F_SRAM;
      m_wr   = 1;
    end
    default: begin
      m_addr = {c_page, zA[12:0]};
      if (scc_sel)     m_from = F_SCC;
      else if (b_q[6]) m_from = F_SRAM;
    end
    endcase
end

reg        rd_pend = 0;
reg  [2:0] rd_from = 0;
reg  [1:0] wr_st = 0;
assign     z_stall = rd_pend || mrd_go || mwr_go || wr_st != 0;

reg [15:0] ret_pc = 0;            // the NMI's return address
reg        nmi_wr2 = 0;           // the second of its writes comes next
reg        leave = 0;             // the way out is armed
reg        leave2 = 0;            // its second byte comes next
reg        leave_end = 0;

wire       osd_we = mwr_go && ovl && zA[15:12] == 4'h7;
wire [7:0] osd_q;
wire       scc_we = mwr_go && !ovl && !z_nmiack && scc_sel;

// ---------------------------------------------------------------------------
// I/O

wire       p_vdp = zA[7:1] == 7'b1001100;          // 98, 99
wire       p_psg = zA[7:2] == 6'b101000;           // A0-A3
wire       p_ppi = zA[7:2] == 6'b101010;           // A8-AB
wire       p_ovl = ovl && zA[7:5] == 3'b000;       // the overlay's
wire       wr_ovl = iowr_go && p_ovl;
wire       rd_ovl = iord_go && p_ovl;

wire [7:0] vdp_q;
wire       vdp_w_n = !(z_iowr && p_vdp && !ovl);
wire       vdp_r_n = !(z_iord && p_vdp && !ovl);

// AY-3-8910; registers 14 (joysticks) and 15 (joystick select) are here
wire       psg_w = z_iowr && p_psg && !zA[1] && !ovl;
wire       psg_r = z_iord && p_psg && zA[1:0] == 2'b10 && !ovl;
wire       psg_bdir = psg_w;
wire       psg_bc   = (psg_w && !zA[0]) || psg_r;
wire [7:0] psg_q;
reg  [3:0] psg_reg = 0;
reg  [7:0] psg_b = 0;             // register 15
reg  [5:0] j1_s = 0, j2_s = 0;
reg  [2:0] jk_s = 0;
wire       j_pin8 = psg_b[6] ? psg_b[5] : psg_b[4];   // the joystick's common: 1 = off
wire [5:0] j_now  = psg_b[6] ? j2_s : j1_s;
wire [7:0] psg_a  = {2'b00, j_pin8 ? 6'h3F : ~j_now};

wire [7:0] key_cols;
wire [3:0] krow = ppi_c[3:0];
wire [7:0] pad_cols = { !(krow == 4'd7 && jk_s[2]), 1'b1, !(krow == 4'd6 && jk_s[1])
                      , 4'b1111, !(krow == 4'd8 && jk_s[0]) };

wire [7:0] z_io_q =
  p_vdp ? vdp_q :
  p_psg ? (zA[1:0] != 2'b10 ? 8'hFF : psg_reg == 4'hE ? psg_a : psg_reg == 4'hF ? psg_b : psg_q) :
  p_ppi ? (zA[1:0] == 2'd0 ? ppi_a : zA[1:0] == 2'd1 ? (key_cols & pad_cols) : zA[1:0] == 2'd2 ? ppi_c : 8'hFF) :
  8'hFF;

// SD card SPI
reg        spi_sel = 0;
reg        spi_slow = 1;
reg        spi_busy = 0;
reg  [7:0] spi_tx = 8'hFF, spi_rx = 8'hFF;
reg  [7:0] spi_txd = 8'hFF;
reg  [2:0] spi_bit = 0;
reg  [5:0] spi_div = 0;
reg        spi_sclk_r = 0;
reg        spi_start = 0;
reg        led_r = 0;
reg        card_out = 1;
reg  [1:0] cd_s = 2'b11;
always @(posedge clk)
  cd_s <= {cd_s[0], sd_cd_n};

assign sd_cs_n = !spi_sel;
assign sd_sclk = spi_sclk_r;
assign sd_mosi = spi_tx[7];
assign led     = spi_sel | led_r;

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

// Keyboard
wire [7:0] kb_code, kb_last;
wire       kb_avail, kb_stb, key_f12, key_cad;
reg        kb_pop = 0;
msx_ps2 ps2
  ( .clk(clk), .reset(reset), .ps2_clk(ps2_clk), .ps2_data(ps2_data)
  , .code(kb_code), .avail(kb_avail), .pop(kb_pop), .stb(kb_stb), .last(kb_last)
  );
msx_keys keys
  ( .clk(clk), .reset(reset), .stb(kb_stb), .code(kb_last), .menu(osd_on)
  , .row(krow), .cols(key_cols), .f12(key_f12), .cad(key_cad)
  );

reg  [7:0] frames = 0;
wire       frame_tick;
always @(posedge clk)
  if (frame_tick) frames <= frames + 1'd1;

reg  [7:0] ovl_q;
always @*
  case (zA[4:0])
  5'h00, 5'h01: ovl_q = spi_rx;
  5'h02: ovl_q = {spi_busy | spi_start, !cd_s[1], card_out, 5'd0};
  5'h06: ovl_q = frames;
  5'h07: ovl_q = kb_code;
  5'h08: ovl_q = {7'd0, kb_avail};
  5'h09: ovl_q = {1'b0, menu_btn, j1_s};
  5'h0A: ovl_q = {4'd0, why_warm, why_cold, why_menu, why_call};
  5'h0B: ovl_q = ret_pc[7:0];
  5'h0C: ovl_q = ret_pc[15:8];
  default: ovl_q = 8'hFF;
  endcase

// ---------------------------------------------------------------------------
// The bus

reg        menu_d = 0;
reg  [1:0] menu_s = 0;

always @(posedge clk) begin
  z_mrd_d  <= z_mrd;
  z_mwr_d  <= z_mwr;
  z_iord_d <= z_iord;
  z_iowr_d <= z_iowr;
  j1_s     <= joy1;
  j2_s     <= joy2;
  jk_s     <= joy_keys;
  menu_s   <= {menu_s[0], menu_btn};
  menu_d   <= menu_s[1];
  b_we      <= 0;
  spi_start <= 0;
  kb_pop    <= 0;
  if (cd_s[1]) card_out <= 1;

  z_reset <= z_rst != 0;
  if (z_rst != 0) z_rst <= z_rst - 1'd1;

  // Memory reads
  if (mrd_go) begin
    rd_pend   <= 1;
    rd_from   <= m_from;
    sram_addr <= m_addr;
    // the RETN's two reads get the return address
    if (leave && z_m1_n) begin
      rd_from <= leave2 ? F_PCH : F_PCL;
      leave2  <= 1;
      if (leave2) begin leave <= 0; leave2 <= 0; leave_end <= 1; end
    end
  end
  if (rd_pend) begin
    rd_pend <= 0;
    case (rd_from)
    F_SRAM:  z_di <= sram_din;
    F_LROM:  z_di <= lrom_q;
    F_OSD:   z_di <= osd_q;
    F_SCC:   z_di <= scc_q;
    F_PCL:   z_di <= ret_pc[7:0];
    F_PCH:   z_di <= ret_pc[15:8];
    default: z_di <= 8'hFF;
    endcase
  end
  if (leave_end && !z_mrd) begin
    leave_end <= 0;
    ovl       <= 0;
  end

  // Memory writes
  case (wr_st)
  2'd1: begin sram_doe <= 1; sram_we_n <= 0; wr_st <= 2'd2; end
  2'd2: begin sram_we_n <= 1; wr_st <= 2'd3; end
  2'd3: begin sram_doe <= 0; sram_oe_n <= 0; wr_st <= 2'd0; end
  default: ;
  endcase
  if (mwr_go) begin
    if (z_nmiack) begin
      // the return address; then the overlay is on
      nmi_wr2 <= !nmi_wr2;
      if (!nmi_wr2) ret_pc[15:8] <= z_dout;
      else begin
        ret_pc[7:0] <= z_dout;
        ovl <= 1;
      end
    end else if (m_wr) begin
      sram_addr <= m_addr;
      sram_dout <= z_dout;
      sram_oe_n <= 1;
      wr_st     <= 2'd1;
    end else if (!ovl && in_cart && map_hit) begin
      b_we <= 1;
      b_wa <= {cs, map_idx};
      b_wd <= {1'b1, (asc16 ? {z_dout[4:0], 1'b0} : z_dout[5:0]) & c_mask};
      if (c_type == M_SCC && a8k == 3'd4) scc_on[cs] <= z_dout[5:0] == 6'h3F;
    end
  end

  // I/O.  The overlay's ports are read once; the VDP and the PSG answer
  // later in the cycle.
  if (rd_ovl)              z_di <= ovl_q;
  else if (z_iord && !ovl) z_di <= z_io_q;
  else if (!z_iorq_n && !z_m1_n) z_di <= 8'hFF;   // interrupt acknowledge

  if (iowr_go && !ovl) begin
    if (zA[7:0] == 8'h2F) why_call <= 1;
    if (p_psg && zA[1:0] == 2'd0) psg_reg <= z_dout[3:0];
    if (p_psg && zA[1:0] == 2'd1 && psg_reg == 4'hF) psg_b <= z_dout;
    if (p_ppi)
      case (zA[1:0])
      2'd0: ppi_a <= z_dout;
      2'd2: ppi_c <= z_dout;
      2'd3: if (z_dout[7]) begin ppi_a <= 0; ppi_c <= 0; end
            else ppi_c[z_dout[3:1]] <= z_dout[0];
      default: ;
      endcase
  end

  if (rd_ovl) begin
    if (zA[4:0] == 5'h01) begin spi_txd <= 8'hFF; spi_start <= 1; end
    if (zA[4:0] == 5'h07) kb_pop <= 1;
  end
  if (wr_ovl)
    case (zA[4:0])
    5'h00: begin spi_txd <= z_dout; spi_start <= 1; end
    5'h02: begin spi_sel <= z_dout[0]; spi_slow <= z_dout[1]; end
    5'h03: card_out <= 0;
    5'h04: win <= z_dout[4:0];
    5'h05: begin osd_on <= z_dout[0]; led_r <= z_dout[1]; end
    5'h0A: begin why_call <= 0; why_menu <= 0; why_cold <= 0; why_warm <= 0; end
    5'h0B: ret_pc[7:0]  <= z_dout;
    5'h0C: ret_pc[15:8] <= z_dout;
    5'h0D: begin leave <= 1; leave2 <= 0; end
    5'h0E: begin z_rst <= 5'd31; why_warm <= 1; end
    5'h0F: logo_rom <= z_dout[0];
    5'h10: c_type0 <= z_dout[2:0];
    5'h11: c_type1 <= z_dout[2:0];
    5'h12: c_base0 <= z_dout[5:0];
    5'h13: c_base1 <= z_dout[5:0];
    5'h14: c_mask0 <= z_dout[5:0];
    5'h15: c_mask1 <= z_dout[5:0];
    5'h16: b_sel <= z_dout[3:0];
    5'h17: begin b_we <= 1; b_wa <= b_sel; b_wd <= {z_dout[7], z_dout[5:0]}; end
    default: ;
    endcase

  if (!ovl && (key_f12 || (menu_s[1] && !menu_d))) why_menu <= 1;
  if (!ovl && key_cad) begin z_rst <= 5'd31; why_warm <= 1; end

  if (reset) begin
    z_rst    <= 5'd31;
    why_cold <= 1;
    osd_on   <= 0;
    spi_sel  <= 0;
  end
  if (reset || z_reset) begin
    ovl       <= 1;
    leave     <= 0;
    leave2    <= 0;
    leave_end <= 0;
    nmi_wr2   <= 0;
    why_call  <= 0;
    why_menu  <= 0;
    rd_pend   <= 0;
    ppi_a     <= 0;
    ppi_c     <= 0;
    psg_reg   <= 0;
    psg_b     <= 0;
    scc_on    <= 0;
  end
end

// ---------------------------------------------------------------------------
// F18A

wire [3:0] f_r, f_g, f_b;
wire       f_hs, f_vs, f_blank;

f18a_core f18a
  ( .clk_100m0_i(clk100)
  , .clk_25m0_i(clk)
  , .reset_n_i(!z_reset)
  , .mode_i(zA[0])
  , .csw_n_i(vdp_w_n)
  , .csr_n_i(vdp_r_n)
  , .int_n_o(vdp_int_n)
  , .cd_i(z_dout)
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
// Sound: the AY-3-8910 at 1.79MHz (the 3.58MHz enable, divided by two
// inside), the SCC, the key click

wire [13:0] psg_pcm;
ym2149_audio psg
  ( .clk_i(clk)
  , .en_clk_psg_i(tick_r)
  , .sel_n_i(1'b0)
  , .reset_n_i(!z_reset)
  , .bc_i(psg_bc)
  , .bdir_i(psg_bdir)
  , .data_i(z_dout)
  , .data_r_o(psg_q)
  , .ch_a_o(), .ch_b_o(), .ch_c_o()
  , .mix_audio_o()
  , .pcm14s_o(psg_pcm)
  );

wire signed [14:0] scc_pcm;
msx_scc scc
  ( .clk(clk), .en(tick_r), .reset(z_reset)
  , .we(scc_we), .a(zA[7:0]), .d(z_dout), .q(scc_q), .pcm(scc_pcm)
  );

reg signed [16:0] mix = 0;
always @(posedge clk) begin
  mix <= $signed({{2{psg_pcm[13]}}, psg_pcm, 1'b0}) + $signed({scc_pcm[14], scc_pcm, 1'b0})
       + $signed({5'd0, ppi_c[7], 11'd0});
  if (osd_on)                  audio <= 16'd0;
  else if (mix[16] != mix[15]) audio <= mix[16] ? 16'h8000 : 16'h7FFF;
  else                         audio <= mix[15:0];
end

// ---------------------------------------------------------------------------
// Video out: the F18A's picture, the menu over it

msx_osd osd
  ( .clk(clk)
  , .in_r(f_r), .in_g(f_g), .in_b(f_b)
  , .in_hsync_n(f_hs), .in_vsync_n(f_vs), .in_blank(f_blank)
  , .osd_on(osd_on), .osd_we(osd_we), .osd_addr(zA[10:0]), .osd_wdata(z_dout), .osd_rdata(osd_q)
  , .vid_r(vid_r), .vid_g(vid_g), .vid_b(vid_b)
  , .vid_hsync_n(vid_hsync_n), .vid_vsync_n(vid_vsync_n), .vid_blank(vid_blank)
  , .frame(frame_tick)
  );

`ifdef MSX_TRACE
reg [31:0] tr_clk = 0;
reg        tr_ovl = 0;
integer    pc_from = 0, pc_to = 0;
initial begin
  if (!$value$plusargs("pcfrom=%d", pc_from)) pc_from = 0;
  if (!$value$plusargs("pcto=%d", pc_to)) pc_to = 0;
end
always @(posedge clk) begin
  tr_clk <= tr_clk + 1;
  tr_ovl <= ovl;
  if (ovl && !tr_ovl) $display("%0d us OVL in, pc %h why %b", tr_clk / 25, {ret_pc[15:8], z_dout}, {why_menu, why_call});
  if (!ovl && tr_ovl) $display("%0d us OVL out, pc %h", tr_clk / 25, ret_pc);
  if (mrd_go && !z_m1_n && tr_clk / 25 >= pc_from && tr_clk / 25 < pc_to)
    $display("%0d us M1 %h ovl %b", tr_clk / 25, zA, ovl);
  if (mrd_go && !z_m1_n && tr_clk % 250000 < 8)
    $display("%0d ms PC %h ovl %b slots %h", tr_clk / 25000, zA, ovl, ppi_a);
end
`endif

endmodule
