// Phoenix Vectrex core.
//
// One clock, 54 MHz: 36 clocks for one cycle of the 1.5 MHz 6809.  576p50 is
// 540000 pixels a frame, so 30000 CPU cycles (the Vectrex's usual frame) are
// exactly one display frame.
//
// A CPU cycle by its clock count "c":
//    0  E has fallen: the CPU and the 6522 take their data and move on
//   10  the CPU's address and data are taken (its paths have had 9 clocks)
//   11  the block RAMs read; the SRAM is asked for the cartridge
//   18  E rises: the 6522's timer flags
//   22  the data for the CPU is ready (it has 14 clocks for it)
//   27  Q falls: interrupts are sampled
//
// The system ROM (with Mine Storm) is in block RAM.  Cartridges are in the SRAM at
// 60000, two banks of 32K.  They are put there by the loader (../loader), which
// runs on this CPU in boot mode: from power-on, or after holding reset for a
// second, until it writes to C003.  It draws its menu with the system ROM.
//
//   Boot mode   0000-3FFF  the loader (block RAM); the reset vector is 0000
//               4000-5FFF  its RAM (SRAM 70000)
//               6000-7FFF  one of the cartridge's eight 8K banks (C002)
//               C000-C7FF  SD card port, bank, start (vectrex_sd.v)
//               the rest is the Vectrex as always

`timescale 1ns / 1ps

module vectrex_phoenix
   #( parameter SEED_BITS = 19     // SRAM bytes read for the RAM's power-up contents (log2)
    , parameter BOOT = 1 )         // start in the loader (0: for the simulation)
   ( input             clk
   , input             reset

   , output     [18:0] sram_addr
   , output      [7:0] sram_dout
   , input       [7:0] sram_din
   , output            sram_doe
   , output            sram_we_n
   , output            sram_oe_n

   // controllers, 1 = pressed: right, left, down, up, buttons 4-1
   , input       [7:0] pad_a
   , input       [7:0] pad_b
   , input             analog_btn     // switches the sticks between digital and analog

   , input             rot_btn        // turns the picture on its side and back

   , input             ps2_clk, ps2_data  // Scroll Lock: show the beam where it is off

   , output            sd_cs_n, sd_sclk, sd_mosi
   , input             sd_miso, sd_cd_n

   , output      [7:0] vid
   , output            vid_hsync_n, vid_vsync_n, vid_blank
   , output reg [15:0] audio = 0

   // for the simulation
   , output            dbg_ce
   , output     [10:0] dbg_pins
   );

reg [5:0] c = 0;
always @(posedge clk) c <= (c == 6'd35) ? 6'd0 : c + 1'd1;
reg ce_fall = 0, ce_half = 0, ce_q = 0, ce_bus = 0, ce_mem = 0, ce_din = 0;
always @(posedge clk) begin
  ce_fall <= c == 6'd35;           // c = 0
  ce_bus  <= c == 6'd9;            // 10
  ce_mem  <= c == 6'd10;           // 11
  ce_half <= c == 6'd17;           // 18
  ce_din  <= c == 6'd21;           // 22
  ce_q    <= c == 6'd26;           // 27
end
reg e = 0, q = 0;
always @(posedge clk) begin
  if (ce_half) e <= 1; else if (ce_fall) e <= 0;
  if (ce_bus)  q <= 1; else if (ce_q)    q <= 0;
end
reg rst = 1;                       // for whole cycles
reg boot = BOOT;
reg start = 0;                     // the loader starts the game
reg filled = 0;                    // the RAM has its power-up contents
reg [3:0] rstc = 15;
always @(posedge clk)
  if (reset || !filled || start) begin rst <= 1; rstc <= 15; end
  else if (ce_din) begin if (rstc != 0) rstc <= rstc - 1'd1; else rst <= 0; end

// ---------------------------------------------------------------------------
// CPU

wire [15:0] cpu_a;
wire  [7:0] cpu_do;
wire        cpu_rnw;
reg   [7:0] cpu_di = 0;
wire        via_irq;
mc6809is cpu
   ( .clk(clk), .D(cpu_di), .Dout(cpu_do), .ADDR(cpu_a), .RnW(cpu_rnw), .E(e), .Q(q)
   , .ce_e(ce_fall), .ce_q(ce_q)
   , .BS(), .BA(), .nIRQ(~via_irq), .nFIRQ(1'b1), .nNMI(1'b1)
   , .AVMA(), .BUSY(), .LIC(), .nHALT(1'b1), .nRESET(~rst), .nDMABREQ(1'b1), .RegData() );

reg [15:0] ba = 0;
reg  [7:0] bd = 0;
reg        bw = 0;
always @(posedge clk) if (ce_bus) begin ba <= cpu_a; bd <= cpu_do; bw <= !cpu_rnw && !rst; end

wire ram_cs = ba[15:11] == 5'b11001 || ba[15:11] == 5'b11011;
wire via_cs = ba[15:12] == 4'hD;
wire rom_cs = ba[15:13] == 3'b111;

(* ram_style = "block" *) reg [7:0] bios [0:8191];
initial $readmemh("vx_bios.hex", bios);
reg [7:0] bios_q = 0;
always @(posedge clk) bios_q <= bios[ba[12:0]];

(* ram_style = "block" *) reg [7:0] ldr [0:16383];
initial $readmemh("vx_loader.hex", ldr);
reg [7:0] ldr_q = 0;
always @(posedge clk) ldr_q <= ldr[ba[13:0]];

// The loader's registers.  Holding reset for a second returns to it.
wire       io_cs = boot && ba[15:11] == 5'b11000;
wire [7:0] io_q;
reg  [2:0] bank = 0;
reg        big = 0;                          // a 64K cartridge: PB6 is its bank
reg        stick_tick = 0;                   // 170 a second
reg  [7:0] hold = 0;
always @(posedge clk) begin
  start <= 0;
  if (ce_mem && io_cs && bw && ba[3:0] == 4'h2) bank <= bd[2:0];
  if (ce_mem && io_cs && bw && ba[3:0] == 4'h3) begin big <= bd[0]; boot <= 0; start <= 1; end
  if (!reset) hold <= 0;
  else if (stick_tick) begin
    if (hold == 8'd170) boot <= BOOT; else hold <= hold + 1'd1;
  end
end
vectrex_sd sd
   ( .clk(clk), .reset(rst), .wr(ce_mem && io_cs && bw), .rd(ce_mem && io_cs && !bw), .a(ba[3:0]), .d(bd), .q(io_q)
   , .sd_cs_n(sd_cs_n), .sd_sclk(sd_sclk), .sd_mosi(sd_mosi), .sd_miso(sd_miso), .sd_cd_n(sd_cd_n) );

// The RAM must not start as zeros: the system ROM only increments the first of
// the three bytes of the random numbers' seed (C87D-C87F) and otherwise takes what
// is there.  From 01 00 00 Mine Storm puts nearly all mines of the first fields
// on the right.  So once, at power-on, the whole SRAM is read (what it holds then
// is different every time) into a 32-bit shift register, which then fills the RAM.
// Then the SRAM is cleared: the beam's frame buffer would take long to do it.
// The reset button leaves the RAM alone, as on the Vectrex.
reg         crt_req = 0;
wire        crt_ack;
wire  [7:0] crt_q;
reg [SEED_BITS+1:0] sd_a = 0;                // top bits: 0 read, 1 clear, 2 done
wire        sd_run = !sd_a[SEED_BITS+1], sd_clr = sd_a[SEED_BITS];
reg  [31:0] h = 32'h56454354;
reg   [9:0] fill_a = 0;
always @(posedge clk) begin
  h <= {h[30:0], h[31] ^ h[21] ^ h[1] ^ h[0]} ^ ((!filled && !sd_clr && sd_run && crt_ack) ? {24'd0, crt_q} : 32'd0);
  if (!reset && !filled) begin
    if (sd_run) begin
      if (crt_ack) sd_a <= sd_a + 1'd1;
    end else if (ce_mem) begin               // 36 shifts for every byte
      fill_a <= fill_a + 1'd1;
      if (fill_a == 10'd1023) filled <= 1;
    end
  end
  if (crt_ack) crt_req <= 0;
  else if (ce_mem && (filled ? !ba[15] && (boot ? ba[14] : !bw) : sd_run && !reset)) crt_req <= 1;
end
wire        crt_we = filled ? boot && bw : sd_clr;
wire  [7:0] crt_d  = filled ? bd : 8'h00;
wire [18:0] crt_a = filled ? (!boot ? {3'b110, pb[6] && big, ba[14:0]} : ba[13] ? {3'b110, bank, ba[12:0]} : {6'b111000, ba[12:0]}) : {{(19-SEED_BITS){1'b0}}, sd_a[SEED_BITS-1:0]};

(* ram_style = "block" *) reg [7:0] ram [0:1023];
reg  [7:0] ram_q = 0;
wire [9:0] ram_a  = filled ? ba[9:0] : fill_a;
wire [7:0] ram_d  = filled ? bd : h[7:0];
wire       ram_we = ce_mem && (!filled || (ram_cs && bw));
always @(posedge clk) begin
  if (ram_we) ram[ram_a] <= ram_d;
  ram_q <= ram[ram_a];
end

wire [7:0] via_do;
always @(posedge clk) if (ce_din)
  cpu_di <= rom_cs ? ((boot && (&ba[12:1])) ? 8'h00 : bios_q) : via_cs ? via_do : ram_cs ? ram_q
          : io_cs ? io_q : ba[15] ? 8'hFF : (boot && !ba[14]) ? ldr_q : crt_q;

// ---------------------------------------------------------------------------
// 6522 and the sound chip

wire [7:0] pa, pb, ay_do;
wire       zero_n, blank_n, compare;
wire       ay_bc = pb[3], ay_bdir = pb[4];
reg  [3:0] ay_r = 0;
wire [7:0] btn_n = ~{pad_b[3:0], pad_a[3:0]};
wire [7:0] pa_in = !(ay_bc && !ay_bdir) ? 8'hFF : ay_r == 4'd14 ? btn_n : ay_do;

via6522 via
   ( .clk(clk), .reset(rst), .ce_fall(ce_fall), .ce_half(ce_half)
   , .cs(via_cs), .we(bw), .rs(ba[3:0]), .wd(bd), .rd(via_do)
   , .pa_in(pa_in), .pa_out(pa), .pa_oe(), .pb_in({2'b11, compare, 5'b11111}), .pb_out(pb)
   , .ca1(btn_n[7]), .ca2(zero_n), .cb2(blank_n), .irq(via_irq) );

reg       ay_aw = 0, ay_dw = 0, ay_tick = 0;
reg [2:0] ay_div = 0;
always @(posedge clk) begin
  ay_aw <= ce_bus && ay_bdir && ay_bc;       // the port's outputs have settled
  ay_dw <= ce_bus && ay_bdir && !ay_bc;
  if (ay_aw) ay_r <= pa[3:0];
  ay_tick <= ce_fall && ay_div == 0;
  if (ce_fall) ay_div <= ay_div + 1'd1;
end
wire [9:0] ay_out;
ay2 ay
   ( .clk(clk), .tick(ay_tick), .chip(1'b0), .addr_wr(ay_aw), .data_wr(ay_dw), .din(pa), .dout(ay_do)
   , .chip_reset({1'b0, rst}), .out0(ay_out), .out1() );

// ---------------------------------------------------------------------------
// Sticks.  The port's mux also chooses which axis the comparator sees.

reg        analog = 0;
reg  [1:0] ab = 0, rb = 0;
reg        rot_want = 1;                     // it starts on its side
reg [18:0] sdiv = 0;
always @(posedge clk) begin
  stick_tick <= sdiv == 19'd317646;          // 54 MHz / 170
  sdiv <= stick_tick ? 19'd0 : sdiv + 1'd1;
  if (stick_tick) begin ab <= {ab[0], analog_btn}; if (ab == 2'b01) analog <= !analog;
                         rb <= {rb[0], rot_btn};    if (rb == 2'b01) rot_want <= !rot_want; end
end
wire signed [7:0] j1x, j1y, j2x, j2y;
vectrex_stick sx1 (.clk(clk), .tick(stick_tick), .analog(analog), .plus(pad_a[7]), .minus(pad_a[6]), .pos(j1x));
vectrex_stick sy1 (.clk(clk), .tick(stick_tick), .analog(analog), .plus(pad_a[4]), .minus(pad_a[5]), .pos(j1y));
vectrex_stick sx2 (.clk(clk), .tick(stick_tick), .analog(analog), .plus(pad_b[7]), .minus(pad_b[6]), .pos(j2x));
vectrex_stick sy2 (.clk(clk), .tick(stick_tick), .analog(analog), .plus(pad_b[4]), .minus(pad_b[5]), .pos(j2y));
reg signed [7:0] pot = 0;
always @(posedge clk)
  case (pb[2:1])
  2'd0: pot <= j1x;
  2'd1: pot <= j1y;
  2'd2: pot <= j2x;
  2'd3: pot <= j2y;
  endcase

// ---------------------------------------------------------------------------
// The beam

wire signed  [7:0] sound;
wire signed [14:0] px, py;
wire               rot, show, busy;
vectrex_key key (.clk(clk), .ps2_clk(ps2_clk), .ps2_data(ps2_data), .on(show));
wire        [10:0] be;
assign dbg_ce   = c == 6'd3 || c == 6'd12 || c == 6'd21 || c == 6'd30;
assign dbg_pins = {blank_n, zero_n, pb[7], pa};

vectrex_analog analog_board
   ( .clk(clk), .dac(pa), .mux_n(pb[0]), .sel(pb[2:1]), .ramp_n(pb[7]), .zero_n(zero_n), .blank_n(blank_n)
   , .pot(pot), .compare(compare), .sound(sound), .show(show && !busy), .rot(rot), .px(px), .py(py), .e(be) );

vectrex_beam beam
   ( .clk(clk), .reset(reset), .look(2'd1), .rot_want(rot_want), .rot(rot), .px(px), .py(py), .e(be)
   , .cpu_req(crt_req), .cpu_we(crt_we), .cpu_d(crt_d), .cpu_addr(crt_a), .cpu_ack(crt_ack), .cpu_q(crt_q)
   , .sram_addr(sram_addr), .sram_dout(sram_dout), .sram_din(sram_din), .sram_doe(sram_doe)
   , .sram_we_n(sram_we_n), .sram_oe_n(sram_oe_n)
   , .vid(vid), .vid_hsync_n(vid_hsync_n), .vid_vsync_n(vid_vsync_n), .vid_blank(vid_blank), .overflow(), .busy(busy) );

// ---------------------------------------------------------------------------
// Sound: the AY's three channels and the DAC, with the DC level taken out
// slowly and a one-pole low-pass at about 13 kHz

reg signed [16:0] mix = 0;
reg signed [27:0] dc = 0, lp = 0;
wire signed [16:0] ac = mix - dc[27:11];
always @(posedge clk) begin
  mix <= $signed({2'b00, ay_out, 5'd0}) + $signed({{4{sound[7]}}, sound, 5'd0});
  if (ce_fall) begin
    dc <= dc + ac;
    lp <= lp + ((($signed({ac, 11'd0})) - lp) >>> 4);
  end
  audio <= (lp[27] != lp[26]) ? {lp[27], {15{!lp[27]}}} : lp[26:11];
end

endmodule
