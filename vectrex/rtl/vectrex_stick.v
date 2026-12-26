// One axis of the analog stick from two digital buttons.  Digital: straight to
// the end.  Analog: sweeps out while held and back to the centre when released,
// about 0.75 s from the centre to the end.

`timescale 1ns / 1ps

module vectrex_stick
   ( input                   clk
   , input                   tick       // 170 a second
   , input                   analog
   , input                   plus, minus
   , output reg signed [7:0] pos = 0
   );

wire signed [7:0] goal = (plus == minus) ? 8'sd0 : plus ? 8'sd127 : -8'sd127;
always @(posedge clk)
  if (!analog) pos <= goal;
  else if (tick) begin
    if (pos < goal) pos <= pos + 8'sd1;
    else if (pos > goal) pos <= pos - 8'sd1;   // (1'sd1 would be -1)
  end

endmodule
