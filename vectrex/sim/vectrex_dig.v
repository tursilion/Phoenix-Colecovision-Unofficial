// The Vectrex's digital side for the beam model: 6809, 6522, RAM and ROM.
// Four clocks per CPU cycle.  The CPU takes its data and moves on at the
// clock after E falls, so that clock is the end of the cycle for all chips.
// The sound chip, the joystick comparator and the analog side are in C++.

`timescale 1ns / 1ps

module vectrex_dig
   ( input             clk
   , input             reset
   , output      [1:0] phase
   , input       [7:0] pa_in
   , output      [7:0] pa_out
   , output      [7:0] pa_oe
   , input       [7:0] pb_in
   , output      [7:0] pb_out
   , input             ca1
   , output            zero_n        // CA2
   , output            blank_n       // CB2
   , output     [15:0] addr
   , output            rnw
   , output      [7:0] dout
   , output    [111:0] regs
   , output            lic
   , output      [7:0] data
   );

reg [7:0] cart [0:65535] /* verilator public_flat_rw */;
reg [7:0] bios [0:8191]  /* verilator public_flat_rw */;
reg [7:0] ram  [0:1023]  /* verilator public_flat_rw */;

reg [1:0] ph = 0;
always @(posedge clk) ph <= ph + 1'd1;
assign phase = ph;
reg  [7:0] din;
wire e = ph[1];
wire q = ph == 1 || ph == 2;
wire ce_fall = ph == 0;
wire ce_half = ph == 2;

assign data = rnw ? din : dout;
wire       ram_cs = addr[15:12] == 4'hC & addr[11] | addr[15:11] == 5'b11011;
wire       via_cs = addr[15:12] == 4'hD;
wire [7:0] via_rd;
wire       via_irq;
always @*
  if (!addr[15])                 din = cart[{pb_out[6], addr[14:0]}];   // PB6 = bank of a 64K cartridge, high at reset
  else if (addr[15:13] == 3'b111) din = bios[addr[12:0]];
  else if (via_cs)               din = via_rd;
  else if (ram_cs)               din = ram[addr[9:0]];
  else                           din = 8'hFF;

always @(posedge clk)
  if (ce_fall & ram_cs & ~rnw & ~reset) ram[addr[9:0]] <= dout;

mc6809is cpu
   ( .clk(clk), .D(din), .Dout(dout), .ADDR(addr), .RnW(rnw), .E(e), .Q(q), .ce_e(ce_fall), .ce_q(ph == 3)
   , .BS(), .BA(), .nIRQ(~via_irq), .nFIRQ(1'b1), .nNMI(1'b1)
   , .AVMA(), .BUSY(), .LIC(lic), .nHALT(1'b1), .nRESET(~reset), .nDMABREQ(1'b1)
   , .RegData(regs) );

via6522 via
   ( .clk(clk), .reset(reset), .ce_fall(ce_fall), .ce_half(ce_half)
   , .cs(via_cs), .we(~rnw), .rs(addr[3:0]), .wd(dout), .rd(via_rd)
   , .pa_in(pa_in), .pa_out(pa_out), .pa_oe(pa_oe), .pb_in(pb_in), .pb_out(pb_out)
   , .ca1(ca1), .ca2(zero_n), .cb2(blank_n), .irq(via_irq) );

endmodule
