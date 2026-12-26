// The Phoenix Atari 800XL core's picture: GTIA's colours go into a ring of eight
// lines, and come out doubled in both directions as 720x480 (NTSC: all of ANTIC's
// 240 lines) or 720x576 (PAL: the 240 lines in the middle).  A line shows 360
// high resolution pixels: the 320 of the normal playfield and 20 at each side.
// Over it, the menu's 40x30 character display.  See atari_phoenix.v for how the
// two stay in step.

`timescale 1ns / 1ps

module a8_video
   ( input             clk           // 54MHz
   , input             px            // every second clock: an HDMI pixel
   , input             pal
   , input             artifact      // NTSC's colours of single high resolution pixels
   , input      [10:0] hx, hy
   , input             hsync_n_in, vsync_n_in, blank_in
   // from GTIA
   , input             w_ce
   , input       [8:0] w_x           // 0-359 is shown
   , input       [2:0] w_y           // ANTIC's line
   , input       [7:0] w_c
   // the menu's display
   , input             osd_on
   , input             osd_we
   , input      [10:0] osd_a
   , input       [7:0] osd_d
   , output reg  [7:0] osd_q
   , output reg  [7:0] r, g, b
   , output reg        hsync_n = 1, vsync_n = 1, blank = 1
   );

reg [7:0] ring [0:4095];
always @(posedge clk) if (w_ce) ring[{w_y, w_x}] <= w_c;

// The first line shown is ANTIC's 8; for PAL it comes 48 HDMI lines down
wire [10:0] hyn = (hx >= 11'd720) ? hy + 1'd1 : hy;
wire  [2:0] rl = hyn[3:1];
wire        in = !pal || (hy >= 11'd48 && hy < 11'd528);

// Palette: NTSC's 256 colours, then PAL's
reg [23:0] palette [0:511];
initial $readmemh("a8_palette.hex", palette);
reg [23:0] rgb = 0;
reg  [8:0] pa = 0;
always @(posedge clk) rgb <= palette[pa];

// The menu's display: 16x16 pixel characters in the middle
reg [7:0] osd [0:2047];
reg [7:0] font [0:1023];
initial $readmemh("a8_font.hex", font);
always @(posedge clk) begin
  if (osd_we) osd[osd_a] <= osd_d;
  osd_q <= osd[osd_a];
end
wire [10:0] ox = hx - 11'd40;
wire [10:0] oy = pal ? hy - 11'd48 : hy;
wire        oin = ox < 11'd640 && oy < 11'd480;
// The font's margins are right and below only: half of a dot of them goes to the
// other sides, for the inverse characters
wire  [3:0] fy = oy[3:0] - 4'd1;
reg  [10:0] oa = 0;
reg  [10:0] orow = 0;               // 40 x row
reg   [7:0] och = 0, ofq = 0;
reg   [3:0] ox1 = 0, ox2 = 0;
wire  [3:0] fx = ox2 - 4'd1;
reg         inv2 = 0, op3 = 0;
reg   [2:0] din = 0, dp = 0, dh = 7, dv = 7, db = 7;

// The ring's pixels: cur, and its neighbours at the right and the left
reg   [7:0] rq = 0, n1 = 0, cur = 0, prv = 0;
reg   [8:0] ra = 0;
reg   [1:0] hx1 = 0;
reg         odd = 0;
always @(posedge clk) rq <= ring[{rl, ra}];

// A single bright pixel between dark ones, or a dark one between bright ones, all of
// one hue: a colour that depends on whether its place is odd or even
wire        same = n1[7:4] == cur[7:4] && prv[7:4] == cur[7:4];
wire        peak = same && cur[3:1] > n1[3:1] && cur[3:1] > prv[3:1];
wire        dip  = same && cur[3:1] < n1[3:1] && cur[3:1] < prv[3:1];
wire  [3:0] sum  = {1'b0, cur[3:1]} + {1'b0, n1[3:1]} + 4'd1;
wire  [7:0] ac   = {(odd ^ dip) ? 4'h3 : 4'hA, sum[3:1], 1'b0};

always @(posedge clk) begin
  och <= osd[oa];
  if (px) begin
    // 1: addresses
    orow <= {oy[8:4], 5'd0} + {oy[8:4], 3'd0};
    oa   <= orow + ox[9:4];
    ox1  <= ox[3:0];
    ra   <= (hx >= 11'd720) ? 9'd0 : hx[9:1] + 9'd1;
    hx1  <= hx[1:0];
    din  <= {din[1:0], oin};
    dp   <= {dp[1:0], in};
    dh   <= {dh[1:0], hsync_n_in};
    dv   <= {dv[1:0], vsync_n_in};
    db   <= {db[1:0], blank_in};
    // 2: a new high resolution pixel every other time; the font
    if (!hx1[0]) begin
      n1  <= rq;
      cur <= n1;
      prv <= cur;
      odd <= hx1[1];
    end
    ofq  <= font[{och[6:0], fy[3:1]}];
    inv2 <= och[7];
    ox2  <= ox1;
    // 3: the colour's number
    pa   <= {pal, !dp[1] ? 8'h00 : (artifact && !pal && (peak || dip)) ? ac : cur};
    op3  <= (ofq[~fx[3:1]] && oy[3:0] != 0) ^ inv2;
    // 4: out
    hsync_n <= dh[2]; vsync_n <= dv[2]; blank <= db[2];
    if (osd_on)
      {r, g, b} <= !din[2] ? 24'h301810 : op3 ? 24'hFFD8A0 : 24'h482818;
    else
      {r, g, b} <= rgb;
  end
end

endmodule
