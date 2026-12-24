// Mockingboard (sound I/II, "model A"): two 6522 VIAs, each driving an
// AY-3-8910 through its ports (port A = the AY's data bus, port B bits
// 0-2 = BC1, BDIR, /RESET).  The first VIA is at $Cn00-$Cn7F, the second
// at $Cn80-$CnFF; both interrupt the CPU through IRQ.  The AYs run from
// the CPU clock.  Chip 0 is the left channel, chip 1 the right.

`timescale 1ns / 1ps

module mockingboard
   ( input             clk
   , input             reset
   , input             tick          // one CPU cycle
   , input             cs            // one clock per CPU access to $Cn00-$CnFF
   , input             we
   , input       [7:0] a
   , input       [7:0] wd
   , output      [7:0] rd
   , output            irq
   , output      [9:0] left
   , output      [9:0] right
   );

wire [7:0] rd0, rd1, pa0, pa1, pb0, pb1;
wire       irq0, irq1;
wire [7:0] ay_q;

// The AY bus function of each chip: {BDIR, BC1}
wire [1:0] fn0 = {pb0[1], pb0[0]};
wire [1:0] fn1 = {pb1[1], pb1[0]};
reg  [1:0] fn0_d = 0, fn1_d = 0;
always @(posedge clk) begin
  fn0_d <= fn0;
  fn1_d <= fn1;
end
wire act0 = fn0 != fn0_d;
wire act1 = !act0 && fn1 != fn1_d;
wire [1:0] act_fn = act0 ? fn0 : fn1;

via6522 via0
  ( .clk(clk), .reset(reset), .tick(tick)
  , .cs(cs && !a[7]), .we(we), .rs(a[3:0]), .wd(wd), .rd(rd0)
  , .pa_in(fn0 == 2'b01 ? ay_q : 8'hFF), .pa_out(pa0), .pb_out(pb0), .irq(irq0)
  );

via6522 via1
  ( .clk(clk), .reset(reset), .tick(tick)
  , .cs(cs && a[7]), .we(we), .rs(a[3:0]), .wd(wd), .rd(rd1)
  , .pa_in(fn1 == 2'b01 ? ay_q : 8'hFF), .pa_out(pa1), .pb_out(pb1), .irq(irq1)
  );

assign rd  = a[7] ? rd1 : rd0;
assign irq = irq0 | irq1;

// AY clock / 8
reg [2:0] div = 0;
always @(posedge clk)
  if (tick) div <= div + 1'd1;

wire ay_chip = act0 ? 1'b0 : act1 ? 1'b1 : a[7];

ay2 psg
  ( .clk(clk)
  , .tick(tick && div == 3'd0)
  , .chip(ay_chip)
  , .addr_wr((act0 || act1) && act_fn == 2'b11)
  , .data_wr((act0 || act1) && act_fn == 2'b10)
  , .din(act0 ? pa0 : pa1)
  , .dout(ay_q)
  , .chip_reset({reset | ~pb1[2], reset | ~pb0[2]})
  , .out0(left)
  , .out1(right)
  );

`ifdef A2_TRACE
always @(posedge clk) begin
  if (cs && we) $display("MB W %h = %h", a, wd);
  if ((act0 || act1) && act_fn[1]) $display("AY %s chip %b %h", act_fn == 2'b11 ? "addr" : "data", ay_chip, act0 ? pa0 : pa1);
end
`endif

endmodule
