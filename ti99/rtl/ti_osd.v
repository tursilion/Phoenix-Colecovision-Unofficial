// The on-screen display over the F18A's 640x480 picture.
//
// The position on the screen is counted from the F18A's own blank and
// sync signals: the pixel count restarts with every line's picture, the
// line count at vertical sync.  When the display is on it replaces the
// picture: 40x30 characters of 16x16 pixels (an 8x8 font doubled) from a
// 2K RAM that the loader writes (words, as the 9900's bus; the left
// character is the high byte); bit 7 of a character inverts it.  The
// F18A's signals are delayed three clocks to line up with the font.

`timescale 1ns / 1ps

module ti_osd
   ( input             clk           // 25MHz
   , input       [3:0] in_r
   , input       [3:0] in_g
   , input       [3:0] in_b
   , input             in_hsync_n
   , input             in_vsync_n
   , input             in_blank

   , input             osd_on
   , input             osd_we
   , input       [9:0] osd_addr      // CPU port, words
   , input      [15:0] osd_wdata
   , output reg [15:0] osd_rdata

   , output reg  [7:0] vid_r = 0
   , output reg  [7:0] vid_g = 0
   , output reg  [7:0] vid_b = 0
   , output reg        vid_hsync_n = 1
   , output reg        vid_vsync_n = 1
   , output reg        vid_blank = 1
   , output reg        frame = 0     // one clock at the start of vertical sync
   );

// Position
reg  [9:0] cx = 0, cy = 0;
reg        act_d = 0, vs_d = 1;
wire       act = !in_blank;
always @(posedge clk) begin
  act_d <= act;
  vs_d  <= in_vsync_n;
  frame <= vs_d && !in_vsync_n;
  cx <= act ? cx + 1'd1 : 10'd0;
  if (vs_d && !in_vsync_n) cy <= 0;
  else if (act_d && !act)  cy <= cy + 1'd1;
end

// Display RAM and font
reg [15:0] osd [0:1023] /*verilator public_flat*/;
reg [15:0] osd_w;
reg        osd_lo = 0;
wire [7:0] osd_q = osd_lo ? osd_w[7:0] : osd_w[15:8];
reg  [7:0] fnt [0:1023];          // 128 chars x 8 rows, MSB = left pixel
reg  [7:0] fnt_q;
initial $readmemh("ti_font.hex", fnt);

always @(posedge clk) begin
  if (osd_we)
    osd[osd_addr] <= osd_wdata;
  osd_rdata <= osd[osd_addr];
end

wire [5:0]  ocol  = cx[9:4];
wire [4:0]  orow  = cy[8:4];
wire [10:0] oaddr = {orow, 5'b0} + {orow, 3'b0} + ocol;   // row*40 + col
reg  [2:0]  frow1;
reg  [9:0]  cx1 = 0, cx2 = 0;
reg         oinv = 0;
always @(posedge clk) begin
  osd_w <= osd[oaddr[10:1]];
  osd_lo <= oaddr[0];
  frow1 <= cy[3:1];
  cx1   <= cx;
  fnt_q <= fnt[{osd_q[6:0], frow1}];
  oinv  <= osd_q[7];
  cx2   <= cx1;
end
wire obit = fnt_q[~cx2[3:1]] ^ oinv;

// Output: three clocks behind the F18A
reg [11:0] rgb1 = 0, rgb2 = 0;
reg  [2:0] sy1 = 3'b111, sy2 = 3'b111;   // hsync, vsync, blank
always @(posedge clk) begin
  rgb1 <= {in_r, in_g, in_b};
  rgb2 <= rgb1;
  sy1  <= {in_hsync_n, in_vsync_n, in_blank};
  sy2  <= sy1;
  {vid_hsync_n, vid_vsync_n, vid_blank} <= sy2;
  if (osd_on)
    {vid_r, vid_g, vid_b} <= obit ? 24'hFFFFFF : 24'h0C1C50;
  else
    {vid_r, vid_g, vid_b} <= {rgb2[11:8], rgb2[11:8], rgb2[7:4], rgb2[7:4], rgb2[3:0], rgb2[3:0]};
end

endmodule
