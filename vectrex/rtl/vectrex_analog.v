// The Vectrex's analog board, every 54 MHz clock.  See ../README.md and
// ../sim/tb.cpp, where the values come from; the arithmetic here is the same,
// with constants rounded to shifts where that makes no visible difference.
//
// Voltages are in 1/65536 of a DAC step, the integrators in 1/256 step x
// clocks (9216 = one step for one CPU cycle).

`timescale 1ns / 1ps

module vectrex_analog
   ( input                    clk
   , input              [7:0] dac         // port A
   , input                    mux_n       // PB0
   , input              [1:0] sel         // PB2-1
   , input                    ramp_n      // PB7
   , input                    zero_n      // CA2
   , input                    blank_n     // CB2
   , input signed       [7:0] pot         // the joystick axis chosen by sel
   , output reg               compare = 0 // PB5
   , output reg signed  [7:0] sound = 0   // the DAC's sound channel
   , input                    show        // debug: the beam is never quite off (but the real lines go first)
   , input                    rot         // the picture on its side, 675 x 576
   , output reg signed [14:0] px = 0      // beam position, 1/16 pixel
   , output reg signed [14:0] py = 0
   , output reg        [10:0] e = 0       // light in this clock, 0 = beam off
   );

parameter RON = 5, ROFF = 70;             // /RAMP to switch closed, open
parameter ZON = 5, ZOFF = 27;             // the same for /ZERO
parameter LAGX = 391, LAGY = 351;         // deflection delay
parameter signed [17:0] KX = 18'sd94388;  // 2^36 / (79.0 x 9216): pixels are 16:15
parameter signed [17:0] KY = 18'sd104728; // 2^36 / (71.2 x 9216)
// On its side it is larger: x (down the screen) 576 for 432, y (across it) 675 for
// 576, which is the same in both directions as the pixels aren't square.
parameter signed [17:0] KXR = 18'sd125851, KYR = 18'sd122728;
localparam signed [28:0] CLAMP = 29'sd211812352;   // 4 V: the op-amps saturate

// ---- DAC (3.6K x 47 pF) and the hold capacitors (4052 into 0.01 uF) ----
reg signed [23:0] vdac = 0, shy = 0, shr = 0, shz = 0;
wire signed [24:0] ddac = {dac[7], dac, 16'd0} - {vdac[23], vdac};
reg  signed [23:0] shc;
always @*
  case (sel)
  2'd0:    shc = shy;
  2'd1:    shc = shr;
  default: shc = shz;
  endcase
wire signed [24:0] dsh = {vdac[23], vdac} - {shc[23], shc};
wire signed [23:0] shn = shc + (dsh >>> 6);
reg  signed  [7:0] poth = 0;

always @(posedge clk) begin
  vdac <= vdac + (ddac >>> 3);
  if (!mux_n) begin
    case (sel)
    2'd0: shy <= shn;
    2'd1: shr <= shn;
    2'd2: shz <= shn;
    2'd3: sound <= vdac[23:16];
    endcase
    poth <= pot;
  end
  compare <= $signed({poth, 16'd0}) > vdac;
end

// ---- the switches follow their control lines late ----
reg       ramp = 0, zero = 0;
reg [6:0] rcnt = 0, zcnt = 0;
always @(posedge clk) begin
  if (ramp == !ramp_n) rcnt <= 0;
  else if (rcnt == (ramp ? ROFF - 1 : RON - 1)) begin ramp <= !ramp; rcnt <= 0; end
  else rcnt <= rcnt + 1'd1;
  if (zero == !zero_n) zcnt <= 0;
  else if (zcnt == (zero ? ZOFF - 1 : ZON - 1)) begin zero <= !zero; zcnt <= 0; end
  else zcnt <= zcnt + 1'd1;
end

// ---- integrators: 10K into 0.01 uF; zeroing through 220R + the 4066 ----
reg  signed [24:0] sx = 0, sy = 0;
reg  signed [28:0] xi = 0, yi = 0;
reg  signed [22:0] lx = 0, ly = 0;
reg                rampd = 0;
wire signed [28:0] xn = xi + (rampd ? {{12{sx[24]}}, sx[24:8]} : 29'sd0) - (zero ? {{6{lx[22]}}, lx} : 29'sd0);
wire signed [28:0] yn = yi + (rampd ? {{12{sy[24]}}, sy[24:8]} : 29'sd0) - (zero ? {{6{ly[22]}}, ly} : 29'sd0);
always @(posedge clk) begin
  rampd <= ramp;
  sx <= {vdac[23], vdac} - {shr[23], shr};
  sy <= {shy[23], shy} - {shr[23], shr};
  lx <= (xi >>> 7) - (xi >>> 9);
  ly <= (yi >>> 7) - (yi >>> 9);
  xi <= xn > CLAMP ? CLAMP : xn < -CLAMP ? -CLAMP : xn;
  yi <= yn > CLAMP ? CLAMP : yn < -CLAMP ? -CLAMP : yn;
end

// ---- to pixels; the outputs sit on the zero reference (x 150 cycles) ----
reg  signed [28:0] ofs = 0, xo = 0, yo = 0;
reg  signed [35:0] mx = 0, my = 0;
wire signed [28:0] shr_w = {{5{shr[23]}}, shr};
always @(posedge clk) begin
  ofs <= (shr_w <<< 4) + (shr_w <<< 2) + shr_w;
  xo  <= xi - ofs;
  yo  <= yi - ofs;
  mx  <= $signed(xo[28:11]) * (rot ? KXR : KX);
  my  <= $signed(yo[28:11]) * (rot ? KYR : KY);
end

// ---- deflection amplifiers and yoke: a delay ----
// (5 clocks less than LAG: the pipeline here is longer than the beam's)
reg [14:0] dlx [0:511];
reg [14:0] dly [0:511];
integer i;
initial for (i = 0; i < 512; i = i + 1) begin dlx[i] = 0; dly[i] = 0; end
reg [8:0] wp = 0, rx = 0, ry = 0;
reg signed [14:0] qx = 0, qy = 0;
always @(posedge clk) begin
  wp <= wp + 1'd1;
  rx <= wp - (LAGX - 5);
  ry <= wp - (LAGY - 5);
  dlx[wp] <= mx[35:21];
  dly[wp] <= my[35:21];
  qx <= dlx[rx];
  qy <= dly[ry];
  px <= rot ? 15'sd5400 - qy : 15'sd3456 + qx;       // 337.5, 216.0
  py <= 15'sd4608 - (rot ? qx : qy);                 // 288.0
end

// ---- beam current: the Z voltage, or off by /BLANK ----
reg [10:0] ztab [0:255];                  // the larger picture needs more light
initial $readmemh("vx_z.hex", ztab);
wire [10:0] z = ztab[{rot, shz[22:16]}];
wire        off = !blank_n || shz[23];
parameter SHOW = 7;                       // its light then: 2^SHOW
always @(posedge clk)
  e <= (show && (off || z[10:SHOW] == 0)) ? 11'd1 << SHOW : off ? 11'd0 : z;

endmodule
