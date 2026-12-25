// PS/2 keyboard receiver: scan codes (set 2, as the keyboard sends them,
// with the E0/F0 prefixes) into a 64-byte FIFO for the menu, and as
// they come, for the MSX keyboard matrix (msx_keys.v).

`timescale 1ns / 1ps

module msx_ps2
   ( input             clk           // 25MHz
   , input             reset
   , input             ps2_clk
   , input             ps2_data
   , output      [7:0] code          // the oldest code
   , output            avail         // there is one
   , input             pop           // take it
   , output            stb           // a code just came
   , output      [7:0] last          // that code
   );

reg  [7:0] cf = 8'hFF;            // clock filter
reg        pclk = 1, pclk_d = 1;
reg  [1:0] pdat = 2'b11;
reg  [3:0] bits = 0;
reg [10:0] sr = 0;
reg [15:0] tmo = 0;               // frame time-out
reg        code_stb = 0;
reg  [7:0] rx = 0;

always @(posedge clk) begin
  cf   <= {cf[6:0], ps2_clk};
  pdat <= {pdat[0], ps2_data};
  if (cf == 8'hFF) pclk <= 1;
  else if (cf == 8'h00) pclk <= 0;
  pclk_d   <= pclk;
  code_stb <= 0;

  if (pclk_d && !pclk) begin      // falling edge: a bit
    tmo <= 0;
    sr  <= {pdat[1], sr[10:1]};
    if (bits == 4'd10) begin
      bits <= 0;
      if (!sr[1] && pdat[1]) begin   // start bit 0 (now in sr[1]), stop bit 1
        rx       <= sr[9:2];
        code_stb <= 1;
      end
    end else
      bits <= bits + 1'd1;
  end else if (tmo != 16'hFFFF)
    tmo <= tmo + 1'd1;
  else
    bits <= 0;                    // 2.6ms without a clock: start again

  if (reset) bits <= 0;
end

reg  [7:0] fifo [0:63];
reg  [5:0] wp = 0, rp = 0;
assign code  = fifo[rp];
assign avail = wp != rp;
assign stb   = code_stb;
assign last  = rx;

always @(posedge clk) begin
  if (code_stb && (wp + 1'd1) != rp) begin
    fifo[wp] <= rx;
    wp <= wp + 1'd1;
  end
  if (pop && avail)
    rp <= rp + 1'd1;
  if (reset) begin
    wp <= 0;
    rp <= 0;
  end
end

endmodule
