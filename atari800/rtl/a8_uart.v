// The disk drives' end of the serial bus (SIO), for the Phoenix Atari 800XL
// core: a receiver and a transmitter, 8 bits, no parity.  Time goes in the
// Atari's cycles, so that it stands still with the Atari.

`timescale 1ns / 1ps

module a8_uart
   ( input             clk
   , input             reset
   , input             tick          // once an Atari cycle
   , input       [7:0] div           // cycles per bit
   , input             rxd
   , output            txd
   , input             tx_we
   , input       [7:0] tx_d
   , output            tx_busy       // tx_we would lose a byte
   , output reg  [7:0] rx_d = 0
   , output reg        rx_v = 0      // a byte is there
   , output reg        rx_err = 0    // no stop bit, or a byte got lost (cleared with clr)
   , input             rx_rd         // taken
   , input             clr
   );

reg  [1:0] rs = 2'b11;
reg  [7:0] rc = 0, rsr = 0;
reg  [3:0] rb = 0;                // 0 waiting, 1 the start bit, 2-9 data, 10 stop
reg  [7:0] tc = 0, th = 0;
reg  [9:0] tsr = 10'h3FF;
reg  [3:0] tb = 0;
reg        thv = 0;
assign txd     = tsr[0];
assign tx_busy = thv;

always @(posedge clk) begin
  rs <= {rs[0], rxd};
  if (rx_rd) rx_v <= 0;
  if (clr) begin rx_v <= 0; rx_err <= 0; rb <= 0; end
  else if (tick) begin
    if (rb == 0) begin
      rc <= {1'b0, div[7:1]};
      if (!rs[1]) rb <= 1;
    end else if (rc != 8'd1) rc <= rc - 1'd1;
    else begin                    // the middle of a bit
      rc  <= div;
      rb  <= rb + 1'd1;
      rsr <= {rs[1], rsr[7:1]};
      if (rb == 1 && rs[1]) rb <= 0;
      if (rb == 10) begin
        rb   <= 0;
        rx_d <= rsr;
        rx_v <= 1;
        if (!rs[1] || rx_v) rx_err <= 1;
      end
    end
  end

  if (tx_we) begin th <= tx_d; thv <= 1; end
  if (tick) begin
    if (tb != 0) begin
      if (tc != 8'd1) tc <= tc - 1'd1;
      else begin tc <= div; tb <= tb - 1'd1; tsr <= {1'b1, tsr[9:1]}; end
    end else if (thv) begin
      thv <= 0; tsr <= {1'b1, th, 1'b0}; tb <= 4'd10; tc <= div;
    end
  end
  if (reset) begin rb <= 0; tb <= 0; thv <= 0; tsr <= 10'h3FF; rx_v <= 0; rx_err <= 0; end
end

endmodule
