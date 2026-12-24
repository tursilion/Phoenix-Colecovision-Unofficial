// NABU Personal Computer for the CollectorVision Phoenix.
//
// Everything runs from the 25MHz pixel clock, except the F18A video chip,
// which also takes the 100MHz clock.
//
// The NABU PC:
//   - Z80 (tv80) at 3.58MHz, interrupt mode 2 through the NABU's priority
//     encoder,
//   - the F18A (a TMS9918A replacement, from the ColecoVision core) with
//     16K of VRAM; it makes the 640x480 picture,
//   - the AY-3-8910 sound chip (the YM2149 core of the ColecoVision core);
//     its port A is the interrupt enable mask, port B the interrupt status,
//   - 64K of RAM and the boot ROM (4K or 8K) over its first 4K/8K until
//     bit 0 of port 00 is set,
//   - the keyboard's 8251 UART (keys, and the joysticks, which the NABU
//     keyboard reads and sends as codes),
//   - the HCCA UART: the serial link to the cable network adapter.
//
// The network adapter and the keyboard are the 65C02 "net CPU"
// (loader/): it answers the NABU's requests on the HCCA from the SD card
// (the original network's cycles of .pak files, single .nabu programs,
// and NHACP storage for CP/M), and turns PS/2 keys and the controllers
// into NABU keyboard codes.  It is also the loader (the ROM) and the
// menu, which it shows over the picture while the Z80 is held.
//
// SRAM (512K):
//   00000-0FFFF  RAM (64K)
//   10000-11FFF  boot ROM (8K; a 4K ROM is loaded twice)
//   38000-3FFFF  the net CPU's RAM (32K)
//
// Z80 ports:
//   00   W  control: bit0 1 = ROM off, bit1 video (1 = the computer's),
//           bit2 printer strobe, bits 3-5 the front panel lights
//   40   RW AY data (register 14: port A, the interrupt enables;
//           register 15: port B, the interrupt status)
//   41   W  AY address
//   80   RW HCCA: received byte / byte to send
//   90   R  keyboard data            91 R keyboard status (bit1 RxRDY)
//   A0   RW F18A data                A1 RW F18A control
//   B0   W  printer data (ignored)
//   C0-CF   option card slot 1: the floppy disk controller card (WD2797)
//           C0 command / status, C1 track, C2 sector, C3 data,
//           CF W drive select (bit0 single density, bit1 drive 1, bit2
//           drive 2), R 10 (the card's id)
//   D0-FF   option card slots 2-4 (nothing fitted: reads FF)
//
// Interrupts (port A bit = enable, IM2 vector = 2 x (7 - line)):
//   7 HCCA byte received, 6 HCCA ready to send, 5 keyboard byte,
//   4 VDP, 3-0 option cards
//
// The net CPU's map:
//   $0000-$5FFF  RAM (SRAM 38000-3DFFF)
//   $6000-$7FFF  an 8K window into the SRAM (bank register)
//   $8000-$87FF  on-screen display RAM (40x30 characters)
//   $8800-$88FF  I/O (below)
//   $9000-$FFFF  ROM (28K block RAM)
//
// Net CPU I/O ($8800-$88FF):
//  $8800 R  SPI received byte          W  SPI transfer byte
//  $8801 R  bit7 SPI/forward busy, bit6 card present, bit5 the card has
//           been out since $880F was written
//        W  bit0 SD select, bit1 slow SPI clock, bit2 forward discards
//  $8802 W  forward count low; $8803 W high and start: that many SPI
//           bytes (sending $FF) go into the SRAM from the forward address
//  $8804-$8806 W  forward address (bits 7:0, 15:8, 18:16), increments
//  $8807 W  SRAM bank (8K) of the $6000 window
//  $8808 R  PS/2 scan code (reading takes it)   $8809 R bit0: one is there
//  $880A R  pad: bit0 up, 1 down, 2 left, 3 right, 4 fire 1, 5 fire 2,
//           6 menu button
//  $880B W  bit0 display on, bit1 hold the NABU, bit2 LED
//  $880C W  reset the NABU (bit 7 keeps it in reset)
//  $880D R  events: bit0 the NABU was reset   W clear the events whose bits are 1
//  $880E R  frame counter (60Hz)
//  $880F W  clear "the card has been out"
//  $8810 W  a byte for the NABU on the HCCA (into a 1K queue)
//        R  free room in the queue / 4
//  $8811 R  bit0 a byte from the NABU is there, bit1 the queue to the NABU
//           is empty and its last byte was taken
//  $8812 R  byte from the NABU (reading takes it)
//  $8813 W  a keyboard byte (into a 16-byte queue)   R bit0 the queue is full
//  $8814 R  joystick 1: bit0 left, 1 down, 2 right, 3 up, 4 fire (1 = on)
//  $8815 R  joystick 2
//  $8816 W  bit0 the ROM is 8K (else 4K)
//  Floppy controller (the net CPU does the commands; $8820 and $881F do
//  nothing if the command was aborted or another one is waiting):
//  $8818 R  bit0 a command is waiting, bit1 busy, bit2 a transfer is on,
//           bit3 the last transfer was cut short (lost data)
//        W  transfer length low
//  $8819 R  the command (reading takes it)   W transfer length high
//  $881A RW track register   $881B RW sector register   $881C R data register
//  $881D R  drive select (port CF)
//        W  bit0-1 disk in drive 1, 2; bit2-3 drive 1, 2 on track 0;
//           bit4-5 drive 1, 2 write protected
//  $881E RW the 1K sector buffer, the next byte
//  $881F W  start a transfer: bit0 1 = from the NABU to the buffer
//  $8820 W  end the command: status bits 7-2, bit0 1 = a type I command
//  $8821 W  the buffer's next byte is its first

`timescale 1ns / 1ps

module nabu_phoenix
  #( parameter LOADER_FILE = "nabu_loader.hex"
   , parameter HCCA_BYTE   = 2235    // clocks per HCCA byte (111.86 kbaud, 10 bits)
   , parameter HCCA_RX     = 2458    // the same, to the NABU: with 2 stop bits, as
                                     // the adapters send; Ishkur CP/M loses bytes
                                     // that come faster
   , parameter KBD_BYTE    = 35750   // clocks per keyboard byte (6992 baud)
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

   // The joysticks (1 = on): 0 left, 1 down, 2 right, 3 up, 4 fire
   , input       [4:0] joy1
   , input       [4:0] joy2
   , output            menu_hold     // the menu holds the NABU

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
   , output      [2:0] panel         // front panel lights: 0 bit3, 1 bit4, 2 bit5 of port 00
   );

// ---------------------------------------------------------------------------
// NABU reset and the Z80's clock

reg  [4:0] z_rst = 5'd31;         // reset counter
reg        z_rst_hold = 1;        // held in reset by the net CPU
wire       z_reset = reset | z_rst != 0 | z_rst_hold;

// 3.575MHz: 143 ticks in 1000 clocks
reg  [9:0] zc_acc = 0;
reg  [1:0] z_due = 0;             // Z80 clocks owed
reg        z_hold = 0;            // the menu holds the Z80
assign     menu_hold = z_hold;
wire [10:0] zc_sum = zc_acc + 10'd143;

wire        z_stall;              // waiting for the SRAM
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
wire        z_int_n;

tv80e #(.Mode(0), .T2Write(1), .IOWait(1)) z80
  ( .reset_n(!z_reset), .clk(clk), .cen(z_cen)
  , .wait_n(1'b1), .int_n(z_int_n), .nmi_n(1'b1), .busrq_n(1'b1)
  , .m1_n(z_m1_n), .mreq_n(z_mreq_n), .iorq_n(z_iorq_n), .rd_n(z_rd_n), .wr_n(z_wr_n)
  , .rfsh_n(z_rfsh_n), .halt_n(z_halt_n), .busak_n()
  , .A(zA), .di(z_di), .dout(z_dout)
  );

// ---------------------------------------------------------------------------
// Memory map: the ROM over the RAM for reads until port 00 bit 0 is set;
// writes always go to the RAM.

reg  [7:0] ctrl = 0;              // port 00
reg        rom8k = 1;             // the ROM is 8K
wire       z_rom = !ctrl[0] && zA[15:13] == 3'b000 && (rom8k || !zA[12]);
wire [18:0] z_raddr = z_rom ? {6'b001000, zA[12:0]} : {3'b000, zA};
assign     panel = ctrl[5:3];

// ---------------------------------------------------------------------------
// The net CPU (65C02)

wire [15:0] nA;
wire  [7:0] n_dout;
wire        n_we;
wire        n_sync, n_vp, n_int_seq, n_rti_done, n_wai, n_stp;
reg   [7:0] n_din = 0;
reg         n_ce = 0;
reg         n_io = 0;             // the clock after n_ce: the cycle's address is out

wdc65c02 #(.WDC_MODE(1'b1), .TRIM(1'b1)) ncpu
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

// ROM, 28K at $9000
reg  [7:0] lrom [0:28671];
reg  [7:0] lrom_q;
initial $readmemh(LOADER_FILE, lrom);
wire [14:0] lrom_a = nA[14:0] - 15'h1000;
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
assign     z_stall = z_rd_pend || (z_mrd && !z_mrd_d);

wire [3:0] port = zA[7:4];

// F18A (A0/A1); it takes its selects as levels, held for the cycle
wire       vdp_sel = port == 4'hA;
wire [7:0] vdp_q;
wire       vdp_w_n = !(z_iowr && vdp_sel);
wire       vdp_r_n = !(z_iord && vdp_sel);

// AY-3-8910 (40 data, 41 address): bus control levels as in the
// ColecoVision core.  Registers 14 and 15 are the I/O ports, done here.
wire       psg_sel = port == 4'h4;
wire       psg_bdir = z_iowr && psg_sel;
wire       psg_bc   = (z_iowr && psg_sel && zA[0]) || (z_iord && psg_sel && !zA[0]);
wire [7:0] psg_q;
reg  [3:0] psg_reg = 0;
reg  [7:0] int_mask = 0;          // port A

// Interrupts: the F9318 priority encoder
wire       hcca_dav, hcca_tbmt, kb_rxrdy;
wire [7:0] int_lines = {hcca_dav, hcca_tbmt, kb_rxrdy, !vdp_int_n, 4'b0000};
wire [7:0] int_pend = int_lines & int_mask;
reg  [2:0] int_hi;                // highest pending line
integer    ii;
always @* begin
  int_hi = 0;
  for (ii = 0; ii < 8; ii = ii + 1)
    if (int_pend[ii]) int_hi = ii[2:0];
end
wire       int_any = int_pend != 0;
assign     z_int_n = !int_any;
wire [7:0] status_b = {4'b0000, int_any ? ~int_hi : 3'b111, int_any};
wire [7:0] int_vec  = {4'b0000, ~int_hi, 1'b0};

wire [7:0] fdc_q;                 // the floppy controller

// HCCA and keyboard UART registers
reg  [7:0] hcca_rx = 0;
reg  [7:0] kb_rx = 0;

wire [7:0] z_io_q =
  vdp_sel ? vdp_q :
  psg_sel ? (zA[0] ? 8'hFF : psg_reg == 4'hE ? int_mask : psg_reg == 4'hF ? status_b : psg_q) :
  port == 4'h8 ? hcca_rx :
  port == 4'h9 ? (zA[0] ? {6'b000001, kb_rxrdy, 1'b1} : kb_rx) :
  port == 4'hC ? fdc_q :
  8'hFF;

reg        hcca_rd = 0, hcca_wr = 0, kb_rd = 0;   // pulses to the UARTs
reg        rd_hcca = 0, rd_kb = 0;               // a read of theirs is in progress

always @(posedge clk) begin
  z_mrd_d  <= z_mrd;
  z_mwr_d  <= z_mwr;
  z_iord_d <= z_iord;
  z_iowr_d <= z_iowr;
  hcca_rd  <= 0;
  hcca_wr  <= 0;
  kb_rd    <= 0;

  if (zr_ack) begin
    zr_req <= 0;
    if (!zr_we) begin
      z_di      <= sram_q;
      z_rd_pend <= 0;
    end
  end

  // Memory
  if (z_mrd && !z_mrd_d) begin
    zr_req    <= 1;
    zr_we     <= 0;
    zr_addr   <= z_raddr;
    z_rd_pend <= 1;
  end
  if (z_mwr && !z_mwr_d) begin
    zr_req  <= 1;
    zr_we   <= 1;
    zr_addr <= {3'b000, zA};
    zr_wd   <= z_dout;
  end

  // I/O
  if (z_inta) z_di <= int_vec;
  if (z_iord) z_di <= z_io_q;
  // a read takes the UART's byte when it ends (the next byte may come in
  // straight after, and must not change the one being read)
  if (z_iord && !z_iord_d) begin
    rd_hcca <= port == 4'h8;
    rd_kb   <= port == 4'h9 && !zA[0];
  end
  if (!z_iord && z_iord_d) begin
    hcca_rd <= rd_hcca;
    kb_rd   <= rd_kb;
    rd_hcca <= 0;
    rd_kb   <= 0;
  end
  if (z_iowr && !z_iowr_d) begin
    case (port)
    4'h0: ctrl <= z_dout;
    4'h4: if (zA[0]) begin
            if (z_dout[7:4] == 4'h0) psg_reg <= z_dout[3:0];
          end else if (psg_reg == 4'hE)
            int_mask <= z_dout;
    4'h8: hcca_wr <= 1;
    default: ;
    endcase
  end

  if (z_reset) begin
    zr_req    <= 0;
    z_rd_pend <= 0;
    ctrl      <= 0;
    psg_reg   <= 0;
    int_mask  <= 0;
  end
end

// ---------------------------------------------------------------------------
// HCCA: the queue from the net CPU (the adapter) to the NABU, a byte every
// HCCA_RX clocks at most and only once the last one was read; and a
// small queue from the NABU to the net CPU.  The UART is ready to send
// again a byte time after a byte was written.

reg  [7:0] rxq [0:1023];          // to the NABU
reg  [9:0] rxq_w = 0, rxq_r = 0;
reg  [7:0] rxq_q = 0;
reg        rxq_we = 0;
reg  [7:0] rxq_wd = 0;
reg        rx_dav = 0;
reg        rx_load = 0;           // rxq_q is the next byte
reg [11:0] rx_timer = 0;
wire [9:0] rxq_used = rxq_w - rxq_r;
wire [9:0] rxq_free = 10'd1023 - rxq_used;
assign     hcca_dav = rx_dav;

reg  [7:0] txq [0:15];            // from the NABU
reg  [3:0] txq_w = 0, txq_r = 0;
reg        txq_pop = 0;
reg [11:0] tx_timer = 0;
assign     hcca_tbmt = tx_timer == 0;

always @(posedge clk) begin
  if (rxq_we) rxq[rxq_w] <= rxq_wd;
  rxq_q <= rxq[rxq_r];
end

reg        hcca_flush = 0;        // set at the NABU's reset

always @(posedge clk) begin
  if (rx_timer != 0) rx_timer <= rx_timer - 1'd1;
  if (tx_timer != 0) tx_timer <= tx_timer - 1'd1;
  rx_load <= 0;
  if (rxq_we) rxq_w <= rxq_w + 1'd1;
  if (hcca_rd) rx_dav <= 0;
  if (!rx_dav && !rx_load && !hcca_rd && rx_timer == 0 && rxq_used != 0 && !z_hold) begin
    rx_load <= 1;                 // rxq_q holds rxq[rxq_r] by now
  end
  if (rx_load) begin
    hcca_rx  <= rxq_q;
    rx_dav   <= 1;
    rxq_r    <= rxq_r + 1'd1;
    rx_timer <= HCCA_RX;
  end
  if (hcca_wr) begin
    if (txq_w + 1'd1 != txq_r) begin
      txq[txq_w] <= z_dout;
      txq_w <= txq_w + 1'd1;
    end
    tx_timer <= HCCA_BYTE;
  end
  if (txq_pop && txq_w != txq_r) txq_r <= txq_r + 1'd1;
  if (hcca_flush) begin
    rxq_r    <= rxq_w + (rxq_we ? 1'd1 : 1'd0);
    rx_dav   <= 0;
    rx_load  <= 0;
    txq_r    <= txq_w;
    tx_timer <= 0;
  end
end

// ---------------------------------------------------------------------------
// Keyboard UART: bytes from the net CPU, one every KBD_BYTE clocks.  A byte
// that isn't read is overwritten by the next (as on the real thing), but
// only after 100ms: a program that is busy for a moment doesn't lose keys.

reg  [7:0] kbq [0:15];
reg  [3:0] kbq_w = 0, kbq_r = 0;
reg        kbq_we = 0;
reg  [7:0] kbq_wd = 0;
reg [15:0] kb_timer = 0;
reg        kb_dav = 0;
reg [21:0] kb_hold = 0;
assign     kb_rxrdy = kb_dav;
wire       kbq_full = kbq_w + 1'd1 == kbq_r;

always @(posedge clk) begin
  if (kb_timer != 0) kb_timer <= kb_timer - 1'd1;
  if (kb_hold != 0) kb_hold <= kb_hold - 1'd1;
  if (kbq_we && !kbq_full) begin
    kbq[kbq_w] <= kbq_wd;
    kbq_w <= kbq_w + 1'd1;
  end
  if (kb_rd) kb_dav <= 0;
  if (kb_timer == 0 && kbq_w != kbq_r && !z_hold && !kb_rd && !rd_kb && (!kb_dav || kb_hold == 0)) begin
    kb_rx    <= kbq[kbq_r];
    kb_dav   <= 1;
    kbq_r    <= kbq_r + 1'd1;
    kb_timer <= KBD_BYTE;
    kb_hold  <= 22'd2500000;
  end
  if (z_reset) kb_dav <= 0;
end

// ---------------------------------------------------------------------------
// Floppy disk controller card: the WD2797's registers and its data
// transfers.  A command sets busy and waits for the net CPU (loader/fdc.c),
// which moves the heads, reads and writes the disk images, and starts the
// transfers between the 1K buffer and the NABU.  "Force interrupt" is done
// here.  The data request comes as soon as the last byte is taken, so a
// disk is faster than the real one.  A byte that the NABU doesn't take or
// send for 2.6ms (the real chip waits 32us) ends the transfer with "lost
// data": NABU CP/M's boot sector starts a Read Address and never takes it.

reg  [7:0] fbuf [0:1023];
reg  [7:0] fbuf_q = 0;
reg  [9:0] f_ptr = 0;
reg  [7:0] f_cmd = 0, f_trk = 0, f_sec = 1, f_dat = 0;
reg  [2:0] f_sel = 0;
reg  [5:0] f_st = 0;              // status bits 7-2 of the last command
reg        f_type1 = 1;           // the status is a type I command's
reg        f_busy = 0, f_new = 0, f_drq = 0;
reg        f_xfer = 0, f_dir = 0; // dir 1: from the NABU
reg [12:0] f_cnt = 0;
reg        f_lost = 0;
reg [15:0] f_wait = 0;            // how long the data request has waited
reg  [2:0] f_gap = 0;             // clocks until the next data request
reg  [5:0] f_lines = 0;
reg [22:0] f_rot = 0;             // 300 turns a minute
reg        f_index = 0;

// from the net CPU
reg        fn_we = 0;             // a register write (fn_a, fn_d)
reg        fn_rd = 0;             // a read that changes something
reg  [3:0] fn_a = 0;
reg  [7:0] fn_d = 0;

reg        fz_rd = 0;             // the NABU is reading the data register
wire       fz_wr = z_iowr && !z_iowr_d && port == 4'hC;
wire       fz_rd_end = fz_rd && !z_iord;
wire       fn_ok = f_busy && !f_new;

wire       f_d2 = f_sel[2];
wire       f_d1 = f_sel[1] && !f_sel[2];
wire       f_in = (f_d1 && f_lines[0]) || (f_d2 && f_lines[1]);
wire       f_t0 = (f_d1 && f_lines[2]) || (f_d2 && f_lines[3]);
wire       f_wp = (f_d1 && f_lines[4]) || (f_d2 && f_lines[5]);
wire [7:0] f_status = f_type1 ? {1'b0, f_wp, 1'b1, f_st[2], f_st[1], f_t0, f_index && f_in, f_busy}
                              : {f_st, f_drq, f_busy};
assign     fdc_q = zA[3:0] == 4'h0 ? f_status :
                   zA[3:0] == 4'h1 ? f_trk :
                   zA[3:0] == 4'h2 ? f_sec :
                   zA[3:0] == 4'h3 ? f_dat :
                   zA[3:0] == 4'hF ? 8'h10 : 8'hFF;

wire       fb_zw = fz_wr && zA[3:0] == 4'h3 && f_xfer && f_dir && f_drq;
wire       fb_nw = fn_we && fn_a == 4'h6;
always @(posedge clk) begin
  if (fb_zw || fb_nw) fbuf[f_ptr] <= fb_nw ? fn_d : z_dout;
  fbuf_q <= fbuf[f_ptr];
end

always @(posedge clk) begin
  f_rot   <= (f_rot == 23'd4999999) ? 23'd0 : f_rot + 1'd1;
  f_index <= f_rot < 23'd100000;  // 4ms

  if (f_gap != 0) f_gap <= f_gap - 1'd1;
  if (!f_drq)       f_wait <= 0;
  else if (!z_hold) f_wait <= f_wait + 1'd1;
  if (f_drq && f_wait == 16'hFFFF && !fz_rd) begin
    f_lost <= 1; f_drq <= 0; f_xfer <= 0;
  end
  if (f_xfer && !f_drq && f_gap == 0) begin
    f_drq <= 1;
    if (!f_dir) f_dat <= fbuf_q;
  end

  // the net CPU
  if (fn_rd) begin
    if (fn_a == 4'h1) f_new <= 0;
    if (fn_a == 4'h6) f_ptr <= f_ptr + 1'd1;
  end
  if (fn_we)
    case (fn_a)
    4'h0: f_cnt[7:0]  <= fn_d;
    4'h1: f_cnt[12:8] <= fn_d[4:0];
    4'h2: if (fn_ok) f_trk <= fn_d;
    4'h3: if (fn_ok) f_sec <= fn_d;
    4'h5: f_lines <= fn_d[5:0];
    4'h6: f_ptr <= f_ptr + 1'd1;
    4'h7: if (fn_ok) begin
            f_xfer <= 1; f_dir <= fn_d[0]; f_drq <= 0; f_ptr <= 0; f_gap <= 3'd4;
          end
    4'h8: if (fn_ok) begin
            f_busy <= 0; f_drq <= 0; f_xfer <= 0;
            f_st <= {fn_d[7:3], fn_d[2] | f_lost}; f_type1 <= fn_d[0];
          end
    4'h9: f_ptr <= 0;
    default: ;
    endcase

  // the NABU; a read of the data register takes the byte when it ends
  if (z_iord && !z_iord_d) fz_rd <= port == 4'hC && zA[3:0] == 4'h3;
  if (fz_rd_end) fz_rd <= 0;
  if ((fz_rd_end && f_xfer && !f_dir && f_drq) || fb_zw) begin
    f_drq <= 0;
    f_ptr <= f_ptr + 1'd1;
    f_cnt <= f_cnt - 1'd1;
    f_gap <= 3'd4;
    if (f_cnt == 13'd1) f_xfer <= 0;
  end
  if (fz_wr)
    case (zA[3:0])
    4'h0: if (z_dout[7:4] == 4'hD) begin     // force interrupt
            if (!f_busy) begin f_type1 <= 1; f_st <= 0; end
            f_busy <= 0; f_new <= 0; f_drq <= 0; f_xfer <= 0;
          end else if (!f_busy) begin
            f_cmd <= z_dout; f_new <= 1; f_busy <= 1; f_st <= 0;
            f_type1 <= !z_dout[7];
            f_drq <= 0; f_xfer <= 0; f_lost <= 0;
          end
    4'h1: f_trk <= z_dout;
    4'h2: f_sec <= z_dout;
    4'h3: f_dat <= z_dout;
    4'hF: f_sel <= z_dout[2:0];
    default: ;
    endcase

  if (z_reset) begin
    f_busy <= 0; f_new <= 0; f_drq <= 0; f_xfer <= 0;
    f_type1 <= 1; f_st <= 0; f_sel <= 0; f_trk <= 0; f_sec <= 1; fz_rd <= 0;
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
// AY-3-8910 at 1.79MHz (a 3.58MHz enable, divided by two inside)

wire [13:0] psg_pcm;
reg         psg_en = 0;
reg   [2:0] psg_div = 0;
always @(posedge clk) begin
  psg_div <= (psg_div == 3'd6) ? 3'd0 : psg_div + 1'd1;
  psg_en  <= psg_div == 3'd6 && !z_hold;
end

ym2149_audio psg
  ( .clk_i(clk)
  , .en_clk_psg_i(psg_en)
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

always @(posedge clk)
  audio <= z_hold ? 16'd0 : {psg_pcm, 2'b00};

// ---------------------------------------------------------------------------
// Video out: the F18A's picture, the menu over it

reg        osd_on = 0;
wire [7:0] osd_q;
wire       osd_we = n_io && nA[15:11] == 5'b10000 && n_we;
wire       frame_tick;

nabu_osd osd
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

nabu_ps2 ps2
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
reg        rst_ev = 0;            // the NABU was reset
reg        z_reset_d = 0;

// joysticks, synchronised
reg  [4:0] j1_s = 0, j2_s = 0;
always @(posedge clk) begin
  j1_s <= joy1;
  j2_s <= joy2;
end

wire [7:0] pad = {1'b0, menu_btn, joy};
wire       txq_any = txq_w != txq_r;

wire [7:0] net_io =
  (nA[7:0] == 8'h00) ? spi_rx :
  (nA[7:0] == 8'h01) ? {spi_busy | fwd_wait | w_req, !sd_cd_n, card_out, 5'd0} :
  (nA[7:0] == 8'h08) ? kb_code :
  (nA[7:0] == 8'h09) ? {7'd0, kb_avail} :
  (nA[7:0] == 8'h0A) ? pad :
  (nA[7:0] == 8'h0D) ? {7'd0, rst_ev} :
  (nA[7:0] == 8'h0E) ? frames :
  (nA[7:0] == 8'h10) ? rxq_free[9:2] :
  (nA[7:0] == 8'h11) ? {6'd0, rxq_used == 0 && !rx_dav && !rx_load, txq_any} :
  (nA[7:0] == 8'h12) ? txq[txq_r] :
  (nA[7:0] == 8'h13) ? {7'd0, kbq_full} :
  (nA[7:0] == 8'h14) ? {3'd0, j1_s} :
  (nA[7:0] == 8'h15) ? {3'd0, j2_s} :
  (nA[7:0] == 8'h18) ? {4'd0, f_lost, f_xfer, f_busy, f_new} :
  (nA[7:0] == 8'h19) ? f_cmd :
  (nA[7:0] == 8'h1A) ? f_trk :
  (nA[7:0] == 8'h1B) ? f_sec :
  (nA[7:0] == 8'h1C) ? f_dat :
  (nA[7:0] == 8'h1D) ? {5'd0, f_sel} :
  (nA[7:0] == 8'h1E) ? fbuf_q :
  8'hFF;

wire        n_sram  = !nA[15];
wire [18:0] n_saddr = (nA[14:13] == 2'b11) ? {bank, nA[12:0]} : {4'b0111, nA[14:0]};

always @(posedge clk) begin
  n_ce      <= 0;
  n_io      <= n_ce;
  spi_start <= 0;
  kb_pop    <= 0;
  txq_pop   <= 0;
  rxq_we    <= 0;
  kbq_we    <= 0;
  fn_we     <= 0;
  fn_rd     <= 0;
  w_req     <= w_req && !w_ack;
  if (cd_s[1]) card_out <= 1;
  if (z_rst != 0) z_rst <= z_rst - 1'd1;
  z_reset_d  <= z_reset;
  hcca_flush <= z_reset;
  if (z_reset && !z_reset_d) rst_ev <= 1;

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
    end else if (nA[15:12] >= 4'h9 || nA[15:11] == 5'b10000) begin
      bram_pend <= 1;
      bram_osd  <= nA[15:11] == 5'b10000;
    end else begin
      n_din  <= (nA[15:8] == 8'h88) ? net_io : 8'hFF;
      if (nA[15:8] == 8'h88) begin
        // $8818-$8821: the floppy controller
        if (nA[7:3] == 5'b00011 || nA[7:1] == 7'b0010000) begin
          fn_we <= n_we;
          fn_rd <= !n_we;
          fn_a  <= {nA[5], nA[2:0]};
          fn_d  <= n_dout;
        end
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
          end
          8'h0D: if (n_dout[0]) rst_ev <= 0;
          8'h0F: card_out <= 0;
          8'h10: begin rxq_we <= 1; rxq_wd <= n_dout; end
          8'h13: begin kbq_we <= 1; kbq_wd <= n_dout; end
          8'h16: rom8k <= n_dout[0];
          default: ;
          endcase
        else if (nA[7:0] == 8'h08)
          kb_pop <= 1;
        else if (nA[7:0] == 8'h12)
          txq_pop <= 1;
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

  if (reset) begin
    osd_on      <= 0;
    z_hold      <= 0;
    z_rst_hold  <= 1;
    fwd_wait    <= 0;
    fwd_running <= 0;
    spi_sel     <= 0;
    nr_req      <= 0;
    bram_pend   <= 0;
    rom8k       <= 1;
  end
end

`ifdef NABU_TRACE
reg [31:0] tr_clk = 0;
always @(posedge clk) tr_clk <= tr_clk + 1;
// +pcfrom=us +pcto=us: every opcode fetch in that time
integer pc_from = 0, pc_to = 0;
initial begin
  if (!$value$plusargs("pcfrom=%d", pc_from)) pc_from = 0;
  if (!$value$plusargs("pcto=%d", pc_to)) pc_to = 0;
end
reg m1_d = 0;
always @(posedge clk) begin
  // +netpc: the net CPU's opcode address every 100us
  if (n_sync && n_ce && tr_clk % 2500 < 4 && $test$plusargs("netpc"))
    $display("%0d us NPC %h", tr_clk / 25, nA);
  m1_d <= !z_m1_n && !z_mreq_n;
  if (!z_m1_n && !z_mreq_n && !m1_d && tr_clk / 25 >= pc_from && tr_clk / 25 < pc_to)
    $display("%0d us M1 %h", tr_clk / 25, zA);
end
always @(posedge clk) begin
  if (z_iowr && !z_iowr_d && port != 4'hA && port != 4'h4)
    $display("%0d ms Z80 OUT %h = %h", tr_clk / 25000, zA[7:0], z_dout);
  if (!z_m1_n && !z_mreq_n && z_rfsh_n && tr_clk % 25000 == 0)
    $display("%0d ms Z80 PC %h", tr_clk / 25000, zA);
  if (rx_load)
    $display("%0d ms HCCA> %h", tr_clk / 25000, rxq_q);
  if (hcca_wr)
    $display("%0d ms HCCA< %h", tr_clk / 25000, z_dout);
  if (kb_timer == 0 && kbq_w != kbq_r && !z_hold && !kb_rd && !rd_kb && (!kb_dav || kb_hold == 0))
    $display("%0d ms KBD> %h (dav %b)", tr_clk / 25000, kbq[kbq_r], kb_dav);
  if (kb_rd)
    $display("%0d ms KBD rd %h", tr_clk / 25000, kb_rx);
  if (z_iowr && !z_iowr_d && psg_sel && !zA[0] && psg_reg == 4'hE && tr_clk > 125000000)
    $display("%0d ms INTMASK %h", tr_clk / 25000, z_dout);
  if (z_iord && !z_iord_d && port == 4'h8)
    $display("%0d us HCCA rd %h dav %b", tr_clk / 25, hcca_rx, rx_dav);
  if (z_inta && z_cen)
    $display("%0d ms INTA vec %h", tr_clk / 25000, int_vec);
  if (n_io && n_we && nA[15:8] == 8'h88 && nA[7:0] >= 8'h0B && nA[7:0] != 8'h10 && nA[7:0] != 8'h13 && nA[7:0] != 8'h1E)
    $display("%0d ms NET %h = %h", tr_clk / 25000, nA[7:0], n_dout);
end
`endif

endmodule
