// A quick stand-in for the F18A in the functional tests (make OBJ=obj_fast
// FAST=1): a TMS9918A's CPU side (registers, VRAM, status, the interrupt)
// and the 640x480 timing, no picture.  It only uses the 25MHz clock, which
// makes the simulation several times faster.  The testbench shows the text
// screen from its VRAM (--text).

module f18a_core
  ( input clk_100m0_i, input clk_25m0_i, input reset_n_i
  , input mode_i, input csw_n_i, input csr_n_i, output int_n_o
  , input [7:0] cd_i, output [7:0] cd_o
  , output reg blank_o, output reg hsync_o, output reg vsync_o
  , output [3:0] red_o, output [3:0] grn_o, output [3:0] blu_o
  , input sprite_max_i, input scanlines_i
  , output spi_clk_o, output spi_cs_o, output spi_mosi_o, input spi_miso_i );

reg  [7:0] vram [0:16383] /*verilator public_flat*/;
reg  [7:0] vr [0:7] /*verilator public_flat*/;
reg [13:0] addr = 0;
reg  [7:0] ahead = 0, first = 0, rdq = 0;
reg        second = 0, f = 0, w_d = 1, r_d = 1, r_mode = 0;
reg  [9:0] x = 0, y = 0;
wire       clk = clk_25m0_i;

assign cd_o = rdq;
assign int_n_o = !(f && vr[1][5]);
assign {red_o, grn_o, blu_o} = 12'h000;
assign {spi_clk_o, spi_cs_o, spi_mosi_o} = 3'b010;

always @(posedge clk) begin
  x <= x == 799 ? 0 : x + 1;
  if (x == 799) y <= y == 524 ? 0 : y + 1;
  blank_o <= !(x < 640 && y < 480);
  hsync_o <= !(x >= 656 && x < 752);
  vsync_o <= !(y >= 490 && y < 492);
  if (x == 0 && y == 432) f <= 1;     // the end of the 192 lines

  w_d <= csw_n_i;
  r_d <= csr_n_i;
  if (w_d && !csw_n_i) begin
    if (!mode_i) begin
      vram[addr] <= cd_i; ahead <= cd_i; addr <= addr + 1; second <= 0;
    end else if (!second) begin
      first <= cd_i; second <= 1; addr[7:0] <= cd_i;
    end else begin
      second <= 0;
      if (cd_i[7]) vr[cd_i[2:0]] <= first;
      else begin
        addr <= {cd_i[5:0], first};
        if (!cd_i[6]) begin ahead <= vram[{cd_i[5:0], first}]; addr <= {cd_i[5:0], first} + 1; end
      end
    end
  end
  if (r_d && !csr_n_i) begin
    second <= 0;
    if (!mode_i) begin
      rdq <= ahead; ahead <= vram[addr]; addr <= addr + 1;
    end else begin
      rdq <= {f, 7'd0}; f <= 0;
    end
  end
  if (!reset_n_i) begin
    second <= 0; f <= 0;
    vr[0] <= 0; vr[1] <= 0;
  end
end
endmodule
