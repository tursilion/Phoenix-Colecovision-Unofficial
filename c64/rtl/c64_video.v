// The Phoenix C64 core's picture: the VIC-II's pixels go into a ring of eight
// lines, and come out doubled in both directions as 720x480 (NTSC, 240 lines)
// or 720x576 (PAL, 288 lines).  Over it, the loader's 40x30 character display.
// See c64_phoenix.v for how the two stay in step.

`timescale 1ns / 1ps

module c64_video
   ( input             clk           // 54MHz
   , input             px            // every second clock: an HDMI pixel
   , input             pal
   , input      [10:0] hx, hy
   , input             hsync_n_in, vsync_n_in, blank_in
   // from the VIC-II
   , input             w_ce
   , input       [9:0] w_x
   , input       [8:0] w_y
   , input       [3:0] w_c
   // the loader's display
   , input             osd_on
   , input             osd_we
   , input      [10:0] osd_a
   , input       [7:0] osd_d
   , output reg  [7:0] osd_q
   , output reg  [7:0] r, g, b
   , output reg        hsync_n = 1, vsync_n = 1, blank = 1
   );

// The left edge: the pixel sequencer is some pixels behind x (136 is the
// first of the 320; the picture shows 20 pixels of border at each side)
localparam [9:0] XOFF = 10'd116;

reg [3:0] ring [0:4095];
wire [9:0] wx = w_x - XOFF;
// NTSC's bottom border is lines 0-7 of the next frame (263 lines)
wire [2:0] wl = w_y[2:0] + ((!pal && w_y < 9'd20) ? 3'd7 : 3'd0);
always @(posedge clk)
  if (w_ce && !wx[9]) ring[{wl, wx[8:0]}] <= w_c;

// The first line shown is 31 (NTSC) or 7 (PAL): both 7 mod 8
wire [2:0] rl = hy[3:1] + 3'd7;
reg  [3:0] c1 = 0, c2 = 0;

// The display: 16x16 pixel characters in the middle
reg [7:0] osd [0:2047];
reg [7:0] font [0:1023];
initial $readmemh("c64_font.hex", font);
always @(posedge clk) begin
  if (osd_we) osd[osd_a] <= osd_d;
  osd_q <= osd[osd_a];
end
wire [10:0] ox = hx - 11'd40;
wire [10:0] oy = pal ? hy - 11'd48 : hy;
wire        oin = ox < 11'd640 && oy < 11'd480;
reg  [10:0] oa = 0;
reg  [10:0] orow = 0;               // 40 x row
reg   [7:0] och = 0, ofq = 0;
reg   [3:0] ox1 = 0, ox2 = 0, ox3 = 0;
reg   [2:0] oy1 = 0;
reg         oin1 = 0, oin2 = 0, oin3 = 0, inv3 = 0;
reg         hs1 = 1, hs2 = 1, hs3 = 1, vs1 = 1, vs2 = 1, vs3 = 1, bl1 = 1, bl2 = 1, bl3 = 1;
reg   [3:0] c3 = 0;

always @(posedge clk) begin
  och <= osd[oa];
  if (px) begin
    orow <= {oy[8:4], 5'd0} + {oy[8:4], 3'd0};
    // 1
    oa   <= orow + ox[9:4];
    ox1  <= ox[3:0]; oin1 <= oin;
    c1   <= ring[{rl, hx[9:1]}];
    hs1  <= hsync_n_in; vs1 <= vsync_n_in; bl1 <= blank_in;
    // 2
    ox2  <= ox1; oin2 <= oin1; c2 <= c1;
    hs2  <= hs1; vs2 <= vs1; bl2 <= bl1;
    // 3
    ofq  <= font[{och[6:0], oy[3:1]}];
    inv3 <= och[7];
    ox3  <= ox2; oin3 <= oin2; c3 <= c2;
    hs3  <= hs2; vs3 <= vs2; bl3 <= bl2;
    // out
    hsync_n <= hs3; vsync_n <= vs3; blank <= bl3;
    if (osd_on) begin
      {r, g, b} <= !oin3 ? 24'h1C1C40 : (ofq[~ox3[3:1]] ^ inv3) ? 24'hC0C8FF : 24'h282860;
    end else
      // Pepto's PAL palette
      case (c3)
      4'h0: {r, g, b} <= 24'h000000;  4'h1: {r, g, b} <= 24'hFFFFFF;
      4'h2: {r, g, b} <= 24'h813338;  4'h3: {r, g, b} <= 24'h75CEC8;
      4'h4: {r, g, b} <= 24'h8E3C97;  4'h5: {r, g, b} <= 24'h56AC4D;
      4'h6: {r, g, b} <= 24'h2E2C9B;  4'h7: {r, g, b} <= 24'hEDF171;
      4'h8: {r, g, b} <= 24'h8E5029;  4'h9: {r, g, b} <= 24'h553800;
      4'hA: {r, g, b} <= 24'hC46C71;  4'hB: {r, g, b} <= 24'h4A4A4A;
      4'hC: {r, g, b} <= 24'h7B7B7B;  4'hD: {r, g, b} <= 24'hA9FF9F;
      4'hE: {r, g, b} <= 24'h706DEB;  default: {r, g, b} <= 24'hB2B2B2;
      endcase
  end
end

endmodule
