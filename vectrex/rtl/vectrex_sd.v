// The loader's SD card port (SPI), at C000-C7FF in boot mode, from the Williams
// cores' (williams/core/rtl/williams_phoenix.v).
//
//  0 W  send a byte            R  the last byte received
//  1 W  b0 select, b1 slow     R  b7 busy, b6 card present
//  2 W  bank at 6000-7FFF      (vectrex_phoenix.v)
//  3 W  start the game, b0 = 64K cartridge  (vectrex_phoenix.v)
//  F    R  the last byte received, and the next transfer starts (sending FF)

`timescale 1ns / 1ps

module vectrex_sd
   ( input             clk          // 54 MHz
   , input             reset
   , input             wr, rd       // one clock each
   , input       [3:0] a
   , input       [7:0] d
   , output reg  [7:0] q = 0
   , output            sd_cs_n, sd_sclk, sd_mosi
   , input             sd_miso, sd_cd_n
   );

reg        sel = 0, slow = 1, busy = 0, start = 0, sclk = 0;
reg  [7:0] tx = 8'hff, rx = 8'hff, data = 8'hff, txd = 8'hff;
reg  [2:0] nbit = 0;
reg  [6:0] div = 0;
reg  [1:0] cd = 0;
assign sd_cs_n = !sel;
assign sd_sclk = sclk;
assign sd_mosi = tx[7];

// SPI half period: 3 clocks fast (9 MHz), 120 clocks slow (225 kHz).  MISO is
// taken at the end of SCLK's high half.
wire tick = slow ? (div == 7'd119) : (div == 7'd2);
always @(posedge clk) begin
  div <= tick ? 7'd0 : div + 1'd1;
  if (start) begin
    tx <= txd; busy <= 1; nbit <= 0; sclk <= 0; div <= 0;
  end else if (busy && tick) begin
    sclk <= !sclk;
    if (sclk) begin
      rx   <= {rx[6:0], sd_miso};
      tx   <= {tx[6:0], 1'b1};
      nbit <= nbit + 1'd1;
      if (nbit == 3'd7) begin busy <= 0; data <= {rx[6:0], sd_miso}; end
    end
  end
  start <= 0;
  if (wr && a == 4'h0) begin txd <= d; start <= 1; end
  if (rd && a == 4'hF) begin txd <= 8'hff; start <= 1; end
  if (wr && a == 4'h1) begin sel <= d[0]; slow <= d[1]; end
  if (reset) begin sel <= 0; slow <= 1; busy <= 0; sclk <= 0; tx <= 8'hff; end
  cd <= {cd[0], !sd_cd_n};
  q  <= (a == 4'h1) ? {busy || start, cd[1], 6'd0} : data;
end

endmodule
