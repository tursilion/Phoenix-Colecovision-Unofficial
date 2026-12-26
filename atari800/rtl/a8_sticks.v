// The Atari 5200's analog sticks from digital ones, as POKEY's pots see them.
//
// A pot's line goes high some lines after POKEY lets go of it: about 15 for left and
// up, 112 in the middle, 210 for right and down.  Not hold: the stick is at an end
// while it is pushed and back in the middle at once.  hold: pushing it moves it, and it
// stays where it is, for games in which the position matters (paddles, crosshairs).

`timescale 1ns / 1ps

module a8_sticks
   ( input             clk
   , input             reset
   , input             tick          // once a frame, while the machine runs
   , input             en            // once a cycle of the machine
   , input             hold
   , input       [3:0] joy1, joy2    // 0 up, 1 down, 2 left, 3 right
   , input             dump          // POKEY keeps the lines low
   , output      [3:0] pots          // stick 1 X, Y, stick 2 X, Y
   );

localparam [7:0] LOW = 8'd15, MID = 8'd112, HIGH = 8'd210, STEP = 8'd4;

reg  [6:0] div = 0;
reg  [7:0] lines = 0;
always @(posedge clk)
  if (dump) begin
    div <= 0; lines <= 0;
  end else if (en) begin
    div <= (div == 7'd113) ? 7'd0 : div + 1'd1;
    if (div == 7'd113 && lines != 8'hFF) lines <= lines + 1'd1;
  end

wire [3:0] less = {joy2[0], joy2[2], joy1[0], joy1[2]};
wire [3:0] more = {joy2[1], joy2[3], joy1[1], joy1[3]};
genvar i;
generate for (i = 0; i < 4; i = i + 1) begin : ax
  reg [7:0] p = MID;
  always @(posedge clk) begin
    if (reset || (tick && !hold && less[i] == more[i])) p <= MID;
    else if (tick && less[i] && !more[i]) p <= (!hold || p < LOW + STEP) ? LOW : p - STEP;
    else if (tick && more[i] && !less[i]) p <= (!hold || p > HIGH - STEP) ? HIGH : p + STEP;
  end
  assign pots[i] = lines >= p;
end endgenerate

endmodule
