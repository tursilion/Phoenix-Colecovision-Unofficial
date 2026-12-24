// Coleco ADAM for the CollectorVision Phoenix.
//
// Everything runs from the 25MHz pixel clock, except the F18A video chip,
// which also takes the 100MHz clock.
//
// The ADAM:
//   - Z80 (tv80) at 3.58MHz, with the ADAM's one wait state in every M1
//     cycle,
//   - the F18A (a TMS9918A replacement, from the ColecoVision core) with
//     16K of VRAM; it makes the 640x480 picture and gives the Z80 its NMI,
//   - the SN76489 sound chip,
//   - 64K of RAM, the 64K memory expander (and up to 256K: four 64K banks
//     through port 42h), SmartWRITER and EOS, OS-7, a 32K cartridge,
//   - the two controller ports (the Phoenix's DB9 ports, the SNES pad).
//
// AdamNet: on an ADAM the Z80 never talks to the peripherals.  It writes
// command blocks (the PCB at FEC0h and the DCBs after it) into its RAM,
// and a 6801 on the memory board (the AdamNet master) reads them, runs
// the command on the serial bus and writes the result back into the Z80's
// RAM.  Here a 65C02 (the "net CPU", loader/) does the master's work: it
// reads the blocks through a window into the SRAM, and answers them
// itself: keys from the PS/2 keyboard, disk and data pack blocks from the
// image files on the SD card, the printer's bytes thrown away.  It is
// also the loader (ROMs and media from the SD card) and the menu, which
// it shows over the picture while the Z80 is held.
//
// SRAM (512K):
//   00000-0FFFF  intrinsic RAM (64K)
//   10000-17FFF  SmartWRITER ROM (32K)
//   18000-19FFF  EOS ROM (8K)
//   1A000-1BFFF  OS-7 ROM (8K)
//   20000-27FFF  cartridge ROM (32K), when it comes from the SD card; or the
//                cartridge port (as on the ColecoVision core: the Z80's
//                address and the four 8K selects go out, a read waits
//                about 480ns for the cartridge's ROM)
//   38000-3FFFF  the net CPU's RAM (32K)
//   40000-7FFFF  expansion RAM (4 x 64K)
//
// Z80 ports (ADAM Technical Manual 2.4, ColecoVision):
//   20-3F W  AdamNet reset (bit 0, active while set), EOS enable (bit 1)
//   42   W  expansion RAM bank (third-party expanders; 0-3 here)
//   60-7F W  memory map: bits 1:0 lower 32K (0 SmartWRITER(+EOS), 1 RAM,
//            2 expansion RAM, 3 OS-7 + 24K RAM), bits 3:2 upper 32K
//            (0 RAM, 1 expansion ROM (none), 2 expansion RAM, 3 cartridge)
//   80-9F W  controllers to keypad mode    C0-DF W  joystick mode
//   A0-BF RW F18A (A0 data, A1 control)
//   E0-FF W  SN76489                        R  controllers (A1: port 2)
//
// The net CPU's map:
//   $0000-$5FFF  RAM (SRAM 38000-3DFFF)
//   $6000-$7FFF  an 8K window into the SRAM (bank register)
//   $8000-$87FF  on-screen display RAM (40x30 characters)
//   $8800-$88FF  I/O (below)
//   $A000-$FFFF  ROM (24K block RAM)
//
// Net CPU I/O ($8800-$88FF):
//  $8800 R  SPI received byte          W  SPI transfer byte
//  $8801 R  bit7 SPI/forward busy, bit6 card present, bit5 the card has
//           been out since $880F was written
//        W  bit0 SD select, bit1 slow SPI clock, bit2 forward discards
//  $8802 W  forward count low; $8803 W high and start: that many SPI
//           bytes (sending $FF) go into the SRAM from the forward address
//  $8804-$8806 W  forward address (bits 7:0, 15:8, 18:16), increments
//  $8807 W  SRAM bank (8K) of the $8000 window
//  $8808 R  PS/2 scan code (reading takes it)   $8809 R bit0: one is there
//  $880A R  pad: bit0 up, 1 down, 2 left, 3 right, 4 fire 1, 5 fire 2,
//           6 menu button
//  $880B W  bit0 display on, bit1 hold the Z80, bit2 LED
//  $880C W  reset the ADAM: 1 computer reset (SmartWRITER), 2 cartridge
//           reset (OS-7 and the cartridge); bit 7 keeps it in reset
//  $880D R  events: bit0 AdamNet reset (port 3F bit 0, or an ADAM reset)
//        W  clear the events whose bits are 1
//  $880E R  frame counter (60Hz)
//  $880F W  clear "the card has been out"
//  $8810 W  bit0: the cartridge is the one in the cartridge port
//  $8811/$8812 W  cartridge port address (15 bits) for reading it while the
//           ADAM is held or in reset; $8813 R the byte there

`timescale 1ns / 1ps

module adam_phoenix
  #( parameter LOADER_FILE = "adam_loader.hex"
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

   // ColecoVision cartridge port (through the board's 74245: cart_rd
   // turns it towards the FPGA)
   , output     [14:0] cart_a
   , output      [3:0] cart_en_n     // 8000, A000, C000, E000 chip selects
   , output            cart_rd
   , output      [7:0] cart_wd
   , input       [7:0] cart_din

   // PS/2 keyboard
   , input             ps2_clk
   , input             ps2_data

   // ColecoVision controller ports: the select outputs and the pins of
   // both ports (index 0 = port 1), active low, already mixed with the
   // SNES pad at the top level
   , output            ctrl_p5       // low: keypad half
   , output            ctrl_p8       // low: stick half
   , input       [1:0] ctrl_p1
   , input       [1:0] ctrl_p2
   , input       [1:0] ctrl_p3
   , input       [1:0] ctrl_p4
   , input       [1:0] ctrl_p6
   , output            menu_hold     // the menu holds the ADAM (and reads the pads itself)

   // The menu's pad (1 = pressed): 0 up, 1 down, 2 left, 3 right, 4 fire 1,
   // 5 fire 2; and the menu button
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
   , output reg [15:0] audio = 0

   , output            led
   );

// ---------------------------------------------------------------------------
// ADAM reset and the Z80's clock

reg  [4:0] z_rst = 5'd31;         // reset counter
reg        z_rst_hold = 1;        // held in reset by the net CPU
wire       z_reset = reset | z_rst != 0 | z_rst_hold;
reg        game_reset = 0;        // the last reset was a cartridge reset

// 3.575MHz: 143 ticks in 1000 clocks
reg  [9:0] zc_acc = 0;
reg  [1:0] z_due = 0;             // Z80 clocks owed
reg        z_hold = 0;            // the menu holds the Z80
assign     menu_hold = z_hold;
wire [10:0] zc_sum = zc_acc + 10'd143;

wire        z_stall;              // waiting for the SRAM or the PSG
reg         z_cen = 0;
wire        z_tick = zc_sum >= 11'd1000 && !z_hold;
wire        z_fire = z_due != 0 && !z_stall && !z_cen;

always @(posedge clk) begin
  zc_acc <= (zc_sum >= 11'd1000) ? zc_sum - 11'd1000 : zc_sum[9:0];
  z_cen  <= z_fire;
  if (z_tick && !z_fire && z_due != 2'd3) z_due <= z_due + 1'd1;
  else if (!z_tick && z_fire)             z_due <= z_due - 1'd1;
end

// ---------------------------------------------------------------------------
// Z80

wire [15:0] zA;
wire  [7:0] z_dout;
wire        z_m1_n, z_mreq_n, z_iorq_n, z_rd_n, z_wr_n, z_rfsh_n, z_halt_n;
reg   [7:0] z_di = 8'hFF;
wire        vdp_int_n;

// The ADAM's game board holds WAIT for one clock in every opcode fetch
// (74LS74 U8): T2 of an M1 cycle is followed by one wait state.
reg         m1_waited = 0;
always @(posedge clk)
  if (z_cen)
    m1_waited <= !z_m1_n && !z_mreq_n && z_rfsh_n && !m1_waited;
wire        z_wait_n = !(!z_m1_n && !z_mreq_n && z_rfsh_n && !m1_waited);

tv80e #(.Mode(0), .T2Write(1), .IOWait(1)) z80
  ( .reset_n(!z_reset), .clk(clk), .cen(z_cen)
  , .wait_n(z_wait_n), .int_n(1'b1), .nmi_n(vdp_int_n), .busrq_n(1'b1)
  , .m1_n(z_m1_n), .mreq_n(z_mreq_n), .iorq_n(z_iorq_n), .rd_n(z_rd_n), .wr_n(z_wr_n)
  , .rfsh_n(z_rfsh_n), .halt_n(z_halt_n), .busak_n()
  , .A(zA), .di(z_di), .dout(z_dout)
  );

// ---------------------------------------------------------------------------
// Memory map

reg  [3:0] mmap = 4'b0000;
reg  [1:0] p3f = 2'b00;           // bit0 AdamNet reset, bit1 EOS enable
reg  [1:0] xbank = 0;

reg        z_mem_ok;              // there is memory at this address
reg        z_mem_ro;
reg [18:0] z_maddr;
always @* begin
  z_mem_ok = 1;
  z_mem_ro = 0;
  z_maddr  = {3'b000, zA};
  if (!zA[15])
    case (mmap[1:0])
    2'd0: begin
      z_mem_ro = 1;
      if (p3f[1] && zA[14:13] == 2'b11) z_maddr = {6'b001100, zA[12:0]};   // EOS 18000
      else                              z_maddr = {4'b0010, zA[14:0]};    // SmartWRITER 10000
    end
    2'd1: z_maddr = {3'b000, zA};
    2'd2: z_maddr = {1'b1, xbank, zA};
    default:
      if (zA[14:13] == 2'b00) begin
        z_mem_ro = 1;
        z_maddr  = {6'b001101, zA[12:0]};                                  // OS-7 1A000
      end
    endcase
  else
    case (mmap[3:2])
    2'd0: z_maddr = {3'b000, zA};
    2'd1: z_mem_ok = 0;                                                   // no expansion ROM
    2'd2: z_maddr = {1'b1, xbank, zA};
    default: begin
      z_mem_ro = 1;
      z_maddr  = {4'b0100, zA[14:0]};                                     // cartridge 20000
    end
    endcase
end

// ---------------------------------------------------------------------------
// The net CPU (65C02)

wire [15:0] nA;
wire  [7:0] n_dout;
wire        n_we;
wire        n_sync, n_vp, n_int_seq, n_rti_done, n_wai, n_stp;
reg   [7:0] n_din = 0;
reg         n_ce = 0;
reg         n_io = 0;             // the clock after n_ce: the cycle's address is out

wdc65c02 #(.WDC_MODE(1'b1)) ncpu
  ( .clk(clk)
  , .ce(n_ce)
  , .ce_n(1'b0)
  , .reset(reset)
  , .stall(1'b0)
  , .irq_n(1'b1)
  , .nmi_n(1'b1)
  , .rdy(1'b1)
  , .stp_nop(1'b1)
  , .addr(nA)
  , .dout(n_dout)
  , .din(n_din)
  , .we(n_we)
  , .sync(n_sync)
  , .vector_pull(n_vp)
  , .int_seq(n_int_seq)
  , .rti_done(n_rti_done)
  , .in_wai(n_wai)
  , .in_stp(n_stp)
  , .ss_addr(10'd0)
  , .ss_wdata(64'd0)
  , .ss_wren(1'b0)
  , .ss_rdata()
  );

// ROM, 24K at $A000
reg  [7:0] lrom [0:24575];
reg  [7:0] lrom_q;
initial $readmemh(LOADER_FILE, lrom);
wire [14:0] lrom_a = nA[14:0] - 15'h2000;
always @(posedge clk)
  lrom_q <= lrom[lrom_a];

// ---------------------------------------------------------------------------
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

// ---------------------------------------------------------------------------
// SRAM: one access at a time.  A read puts the address out and takes the
// data at the next clock; a write takes four clocks (bus turn-around, WE
// low, WE high, release).  The Z80 goes first, then the net CPU, then the
// forward engine.

localparam C_Z80 = 2'd0, C_NET = 2'd1, C_FWD = 2'd2;
localparam S_IDLE = 3'd0, S_RD = 3'd1, S_W1 = 3'd2, S_W2 = 3'd3, S_W3 = 3'd4;

reg  [2:0] s_state = S_IDLE;
reg  [1:0] s_who = 0;
reg  [7:0] sram_q = 0;

reg        zr_req = 0, zr_we = 0;  // Z80
reg [18:0] zr_addr = 0;
reg  [7:0] zr_wd = 0;
reg        zr_ack = 0;
reg        nr_req = 0, nr_we = 0;  // net CPU
reg [18:0] nr_addr = 0;
reg  [7:0] nr_wd = 0;
reg        nr_ack = 0;
reg        w_req = 0;              // forward engine
reg  [7:0] w_data = 0;
reg        w_ack = 0;
reg [18:0] fwd_addr = 0;

always @(posedge clk) begin
  zr_ack <= 0;
  nr_ack <= 0;
  w_ack  <= 0;
  case (s_state)
  S_IDLE: begin
    if (zr_req && !zr_ack) begin
      s_who <= C_Z80; sram_addr <= zr_addr; sram_dout <= zr_wd;
      if (zr_we) begin sram_oe_n <= 1; s_state <= S_W1; end else s_state <= S_RD;
    end else if (nr_req && !nr_ack) begin
      s_who <= C_NET; sram_addr <= nr_addr; sram_dout <= nr_wd;
      if (nr_we) begin sram_oe_n <= 1; s_state <= S_W1; end else s_state <= S_RD;
    end else if (w_req && !w_ack) begin
      s_who <= C_FWD; sram_addr <= fwd_addr; sram_dout <= w_data;
      sram_oe_n <= 1; s_state <= S_W1;
    end
  end
  S_RD: begin
    sram_q  <= sram_din;
    s_state <= S_IDLE;
    if (s_who == C_Z80) zr_ack <= 1; else nr_ack <= 1;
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
    C_Z80: zr_ack <= 1;
    C_NET: nr_ack <= 1;
    default: w_ack <= 1;
    endcase
  end
  endcase
end

// ---------------------------------------------------------------------------
// The Z80's bus cycles
//
// tv80e puts MREQ/IORQ and RD/WR out after the clock that ends T1; the
// data of a read is taken at the clock that ends T2 (or the last wait
// state).  An SRAM read is started at once and the Z80's clock is held
// until the data is there.

reg        z_mrd_d = 0, z_mwr_d = 0, z_iord_d = 0, z_iowr_d = 0;
wire       z_mrd  = !z_mreq_n && !z_rd_n && z_rfsh_n;
wire       z_mwr  = !z_mreq_n && !z_wr_n;
wire       z_iord = !z_iorq_n && !z_rd_n && z_m1_n;
wire       z_iowr = !z_iorq_n && !z_wr_n && z_m1_n;
wire       z_inta = !z_iorq_n && !z_m1_n;
reg        z_rd_pend = 0;

// F18A
wire       vdp_sel = zA[7:5] == 3'b101;
wire [7:0] vdp_q;
// The F18A and the PSG take their selects as levels, held for the cycle
wire       vdp_w_n = !(z_iowr && vdp_sel);
wire       vdp_r_n = !(z_iord && vdp_sel);

// SN76489
wire       psg_ready;
wire       psg_we_n = !(z_iowr && zA[7:5] == 3'b111);
assign     z_stall = z_rd_pend || (z_mrd && !z_mrd_d) || !psg_ready;

// Controllers: the select outputs, and the pins through a short filter
reg        kp_mode = 0;           // 1: keypad half selected
assign     ctrl_p5 = !kp_mode;
assign     ctrl_p8 = kp_mode;
reg  [4:0] c1_s0 = 5'h1F, c1_s1 = 5'h1F, c1 = 5'h1F;   // p1 p2 p3 p4 p6
reg  [4:0] c2_s0 = 5'h1F, c2_s1 = 5'h1F, c2 = 5'h1F;
always @(posedge clk) begin
  c1_s0 <= {ctrl_p6[0], ctrl_p4[0], ctrl_p3[0], ctrl_p2[0], ctrl_p1[0]};
  c2_s0 <= {ctrl_p6[1], ctrl_p4[1], ctrl_p3[1], ctrl_p2[1], ctrl_p1[1]};
  c1_s1 <= c1_s0;
  c2_s1 <= c2_s0;
  if (c1_s0 == c1_s1) c1 <= c1_s1;
  if (c2_s0 == c2_s1) c2 <= c2_s1;
end
// Input byte: 0 fire 1 1 pin3 pin2 pin4 pin1 (stick: L D R U)
wire [7:0] ctrl_q = zA[1] ? {1'b0, c2[4], 2'b11, c2[2], c2[1], c2[3], c2[0]}
                          : {1'b0, c1[4], 2'b11, c1[2], c1[1], c1[3], c1[0]};

wire [7:0] z_io_q = vdp_sel ? vdp_q : (zA[7:5] == 3'b111) ? ctrl_q : 8'hFF;

// Cartridge port
reg        phys_cart = 0;         // the cartridge is the one in the port
reg [14:0] n_cart_a = 0;          // the net CPU's probe address
reg  [3:0] cart_cnt = 0;          // a Z80 read waiting for the cartridge
reg        cart_rd_r = 0;
reg  [7:0] cart_s = 8'hFF, cart_q = 8'hFF;
wire       z_cart = phys_cart && zA[15] && mmap[3:2] == 2'b11;
wire       probe = z_reset || z_hold;
reg  [3:0] cart_en_r = 4'hF;
always @(posedge clk) begin
  cart_s <= cart_din;
  cart_q <= cart_s;
  cart_en_r <= 4'hF;
  if (probe)
    cart_en_r[n_cart_a[14:13]] <= 0;
  else if (z_cart && !z_mreq_n && z_rfsh_n)
    cart_en_r[zA[14:13]] <= 0;
end
assign cart_a    = probe ? n_cart_a : zA[14:0];
assign cart_en_n = cart_en_r;
assign cart_rd   = probe || cart_rd_r;
assign cart_wd   = z_dout;

reg        net_rst_ev = 0;        // event for the net CPU
reg        net_rst_set = 0;
reg        p3f0_d = 0;

always @(posedge clk) begin
  z_mrd_d  <= z_mrd;
  z_mwr_d  <= z_mwr;
  z_iord_d <= z_iord;
  z_iowr_d <= z_iowr;

  if (zr_ack) begin
    zr_req <= 0;
    if (!zr_we) begin
      z_di      <= sram_q;
      z_rd_pend <= 0;
    end
  end

  // Memory
  // (while the menu holds the ADAM the net CPU has the port: a read in
  // progress starts its wait again)
  if (cart_cnt != 0 && probe)
    cart_cnt <= 4'd12;
  else if (cart_cnt != 0) begin
    cart_cnt <= cart_cnt - 1'd1;
    if (cart_cnt == 4'd1) begin
      z_di      <= cart_q;
      z_rd_pend <= 0;
      cart_rd_r <= 0;
    end
  end
  if (z_mrd && !z_mrd_d) begin
    if (z_cart) begin
      cart_rd_r <= 1;
      cart_cnt  <= 4'd12;
      z_rd_pend <= 1;
    end else if (z_mem_ok) begin
      zr_req    <= 1;
      zr_we     <= 0;
      zr_addr   <= z_maddr;
      z_rd_pend <= 1;
    end else
      z_di <= 8'hFF;
  end
  if (z_mwr && !z_mwr_d && z_mem_ok && !z_mem_ro && !z_cart) begin
    zr_req  <= 1;
    zr_we   <= 1;
    zr_addr <= z_maddr;
    zr_wd   <= z_dout;
  end

  // I/O
  if (z_inta) z_di <= 8'hFF;
  if (z_iord) z_di <= z_io_q;
  if (z_iowr && !z_iowr_d) begin
    case (zA[7:5])
    3'b001: p3f <= z_dout[1:0];
    3'b010: if (zA[7:0] == 8'h42) xbank <= z_dout[1:0];
    3'b011: mmap <= z_dout[3:0];
    3'b100: kp_mode <= 1;
    3'b110: kp_mode <= 0;
    default: ;
    endcase
  end

  // AdamNet reset: port 3F bit 0 going to 0 after 1
  p3f0_d <= p3f[0];
  net_rst_set <= (p3f0_d && !p3f[0]) || z_reset;

  if (z_reset) begin
    zr_req    <= 0;
    z_rd_pend <= 0;
    cart_cnt  <= 0;
    cart_rd_r <= 0;
    p3f       <= 2'b00;
    xbank     <= 0;
    kp_mode   <= 0;
    mmap      <= game_reset ? 4'b1111 : 4'b0000;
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
// SN76489

wire [13:0] psg_pcm;
reg         psg_en = 0;           // 3.58MHz enable
reg   [2:0] psg_div = 0;
always @(posedge clk) begin
  psg_div <= (psg_div == 3'd6) ? 3'd0 : psg_div + 1'd1;
  psg_en  <= psg_div == 3'd6 && !z_hold;
end

// (The simulation's GHDL conversion has the generic built in.)
sn76489_audio
`ifndef VERILATOR
  #(.MIN_PERIOD_CNT_G(17))
`endif
  psg
  ( .clk_i(clk)
  , .en_clk_psg_i(psg_en)
  , .ce_n_i(psg_we_n)
  , .wr_n_i(psg_we_n)
  , .ready_o(psg_ready)
  , .data_i(z_dout)
  , .ch_a_o(), .ch_b_o(), .ch_c_o(), .noise_o()
  , .mix_audio_o()
  , .pcm14s_o(psg_pcm)
  );

always @(posedge clk)
  audio <= z_hold ? 16'd0 : {psg_pcm, 2'b00};

// ---------------------------------------------------------------------------
// Video out: the F18A's picture, the menu over it

reg        osd_on = 0;
wire [7:0] osd_q;
wire       osd_we = n_io && nA[15:11] == 5'b10000 && n_we;
wire       frame_tick;

adam_osd osd
  ( .clk(clk)
  , .in_r(f_r), .in_g(f_g), .in_b(f_b)
  , .in_hsync_n(f_hs), .in_vsync_n(f_vs), .in_blank(f_blank)
  , .osd_on(osd_on), .osd_we(osd_we), .osd_addr(nA[10:0]), .osd_wdata(n_dout), .osd_rdata(osd_q)
  , .vid_r(vid_r), .vid_g(vid_g), .vid_b(vid_b)
  , .vid_hsync_n(vid_hsync_n), .vid_vsync_n(vid_vsync_n), .vid_blank(vid_blank)
  , .frame(frame_tick)
  );

// ---------------------------------------------------------------------------
// PS/2 keyboard: scan codes for the net CPU

wire [7:0] kb_code;
wire       kb_avail;
reg        kb_pop = 0;

adam_ps2 ps2
  ( .clk(clk), .reset(reset), .ps2_clk(ps2_clk), .ps2_data(ps2_data)
  , .code(kb_code), .avail(kb_avail), .pop(kb_pop)
  );

// ---------------------------------------------------------------------------
// The net CPU's cycles and registers

reg  [7:0] frames = 0;
always @(posedge clk)
  if (frame_tick) frames <= frames + 1'd1;

reg [15:0] fwd_count = 0;
reg  [7:0] fwd_lo = 0;
reg        fwd_discard = 0;
reg        fwd_wait = 0;
reg        fwd_running = 0;
reg  [5:0] bank = 0;
reg        bram_pend = 0;
reg        bram_osd = 0;

wire [7:0] pad = {1'b0, menu_btn, joy};

wire [7:0] net_io =
  (nA[7:0] == 8'h00) ? spi_rx :
  (nA[7:0] == 8'h01) ? {spi_busy | fwd_wait | w_req, !sd_cd_n, card_out, 5'd0} :
  (nA[7:0] == 8'h08) ? kb_code :
  (nA[7:0] == 8'h09) ? {7'd0, kb_avail} :
  (nA[7:0] == 8'h0A) ? pad :
  (nA[7:0] == 8'h0D) ? {7'd0, net_rst_ev} :
  (nA[7:0] == 8'h0E) ? frames :
  (nA[7:0] == 8'h13) ? cart_q :
  8'hFF;

wire        n_sram  = !nA[15];
wire [18:0] n_saddr = (nA[14:13] == 2'b11) ? {bank, nA[12:0]} : {4'b0111, nA[14:0]};

always @(posedge clk) begin
  n_ce      <= 0;
  n_io      <= n_ce;
  spi_start <= 0;
  kb_pop    <= 0;
  w_req     <= w_req && !w_ack;
  if (cd_s[1]) card_out <= 1;
  if (z_rst != 0) z_rst <= z_rst - 1'd1;

  // The next cycle starts when this one's data is in
  if (!n_ce && !n_io && !bram_pend && !nr_req)
    n_ce <= 1;

  if (nr_ack) begin
    nr_req <= 0;
    n_din  <= sram_q;
  end

  if (bram_pend) begin
    bram_pend <= 0;
    n_din     <= bram_osd ? osd_q : lrom_q;
  end

  if (n_io) begin
    if (reset) begin
      // no accesses while in reset
    end else if (n_sram) begin
      nr_req  <= 1;
      nr_we   <= n_we;
      nr_addr <= n_saddr;
      nr_wd   <= n_dout;
    end else if (nA[15:13] >= 3'b101 || nA[15:11] == 5'b10000) begin
      bram_pend <= 1;
      bram_osd  <= nA[15:11] == 5'b10000;
    end else begin
      n_din  <= (nA[15:8] == 8'h88) ? net_io : 8'hFF;
      if (nA[15:8] == 8'h88) begin
        if (n_we)
          case (nA[7:0])
          8'h00: begin spi_txd <= n_dout; spi_start <= 1; end
          8'h01: begin spi_sel <= n_dout[0]; spi_slow <= n_dout[1]; fwd_discard <= n_dout[2]; end
          8'h02: fwd_lo <= n_dout;
          8'h03: begin fwd_count <= {n_dout, fwd_lo}; fwd_wait <= ({n_dout, fwd_lo} != 16'd0); end
          8'h04: fwd_addr[7:0]   <= n_dout;
          8'h05: fwd_addr[15:8]  <= n_dout;
          8'h06: fwd_addr[18:16] <= n_dout[2:0];
          8'h07: bank <= n_dout[5:0];
          8'h0B: begin osd_on <= n_dout[0]; z_hold <= n_dout[1]; led_r <= n_dout[2]; end
          8'h0C: begin
            z_rst      <= 5'd31;
            z_rst_hold <= n_dout[7];
            game_reset <= n_dout[1:0] == 2'd2;
          end
          8'h0D: if (n_dout[0]) net_rst_ev <= 0;
          8'h0F: card_out <= 0;
          8'h10: phys_cart <= n_dout[0];
          8'h11: n_cart_a[7:0]  <= n_dout;
          8'h12: n_cart_a[14:8] <= n_dout[6:0];
          default: ;
          endcase
        else if (nA[7:0] == 8'h08)
          kb_pop <= 1;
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
  if (net_rst_set) net_rst_ev <= 1;

  if (reset) begin
    osd_on      <= 0;
    z_hold      <= 0;
    z_rst_hold  <= 1;
    game_reset  <= 0;
    fwd_wait    <= 0;
    fwd_running <= 0;
    spi_sel     <= 0;
    nr_req      <= 0;
    bram_pend   <= 0;
  end
end

`ifdef ADAM_TRACE
reg [31:0] tr_clk = 0;
integer tr_pcn = 0;
always @(posedge clk) tr_clk <= tr_clk + 1;
always @(posedge clk) begin
  if (z_iowr && !z_iowr_d && zA[7:5] != 3'b101 && zA[7:5] != 3'b111)
    $display("%0d ms Z80 OUT %h = %h", tr_clk / 25000, zA[7:0], z_dout);
  if (!z_m1_n && !z_mreq_n && z_rfsh_n && tr_clk % 25000 == 0)
    $display("%0d ms Z80 PC %h", tr_clk / 25000, zA);
  if (n_io && n_we && nA[15:13] == 3'b011 && bank == 6'd7 && nA[12:0] >= 13'h1EC0)
    $display("%0d ms NETW %h = %h", tr_clk / 25000, {3'b111, nA[12:0]}, n_dout);
  if (z_mwr && !z_mwr_d && zA >= 16'hFEC0 && (zA - 16'hFEC4) % 21 == 0)
    $display("%0d ms Z80W %h = %h", tr_clk / 25000, zA, z_dout);
  if (n_io && n_we && nA == 16'h8803 && !fwd_discard)
    $display("%0d ms FWD %h x %0d", tr_clk / 25000, fwd_addr, {n_dout, fwd_lo});
  if (n_io && n_we && nA[15:8] == 8'h88 && nA[7:0] > 8'h07)
    $display("%0d ms NET %h = %h", tr_clk / 25000, nA[7:0], n_dout);
end
`endif

endmodule
