// One key of a PS/2 keyboard: "on" changes with every press of Scroll Lock (7E).
// The keyboard only talks; nothing is sent to it, so its light stays off.

`timescale 1ns / 1ps

module vectrex_key
   ( input      clk                 // 54 MHz
   , input      ps2_clk, ps2_data
   , output reg on = 0
   );

// the clock line, steady for 64 clocks (1.2 us; its half periods are 30-50 us)
reg  [1:0] cs = 3, ds = 3;
reg  [5:0] n = 0;
reg        ck = 1, fall = 0;
reg [13:0] idle = 0;                // 300 us without an edge: a new byte
always @(posedge clk) begin
  cs <= {cs[0], ps2_clk};
  ds <= {ds[0], ps2_data};
  fall <= 0;
  if (cs[1] == ck) n <= 0;
  else begin
    n <= n + 1'd1;
    if (&n) begin ck <= cs[1]; fall <= ck; end
  end
  if (fall) idle <= 0; else if (!(&idle)) idle <= idle + 1'd1;
end

// start, 8 bits from bit 0, odd parity, stop
reg [10:0] sh = 0;
reg  [3:0] cnt = 0;
reg        got = 0, up = 0, held = 0;
always @(posedge clk) begin
  got <= 0;
  if (fall) begin
    sh  <= {ds[1], sh[10:1]};
    cnt <= (cnt == 4'd10) ? 4'd0 : cnt + 1'd1;
    got <= cnt == 4'd10;
  end else if (&idle) cnt <= 0;
  if (got && !sh[0] && sh[10] && ^sh[9:1]) begin
    up <= sh[8:1] == 8'hF0;
    if (sh[8:1] == 8'h7E) begin     // it repeats while it is held
      held <= !up;
      if (!up && !held) on <= !on;
    end
  end
end

endmodule
