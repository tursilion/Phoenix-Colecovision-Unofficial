// From the beam to the HDMI picture, 54 MHz.
//
//   beam position + light -> a window of 2x2 pixels collects the light
//   -> pixels the beam has left go through a queue into the frame buffer
//   -> scan-out reads each line once, four lines ahead, into line buffers
//   -> the spot's width (5x5) and a glow (7x7) -> video level
//
// Frame buffer: 432 x 576 bytes at 0 in the SRAM (675 x 576 with the picture on
// its side; the beam's position comes turned already), {stamp, code}.  code = 6 bits
// of light (vx_dec.hex).  stamp = the display frame it was drawn in, modulo
// 4: how long ago that was gives the phosphor's fading (vx_fade.hex), and the
// pixel is cleared when it has shown its last frame.  Light of an earlier
// display frame is replaced, not added to: games redraw at any rate.
//
// The SRAM is shared with the CPU (cartridge ROM at 60000).  A read takes two
// clocks, a write three.

`timescale 1ns / 1ps

module vectrex_beam
   #( parameter QB = 11 )                      // pixels in the queue (log2)
   ( input                    clk
   , input                    reset

   // the spot and the glow (its light in sixteenths), a constant in the core
   // (the user chose 1):
   // 0 = medium 1, 1 = sharp 1, 2 = sharp without, 3 = soft 2 (as in the model)
   , input              [1:0] look

   , input                    rot_want         // the picture on its side ...
   , output reg               rot = 0          // ... from the next frame on

   , input signed      [14:0] px, py           // 1/16 pixel
   , input             [10:0] e

   // CPU: hold cpu_req until cpu_ack
   , input                    cpu_req
   , input                    cpu_we
   , input              [7:0] cpu_d
   , input             [18:0] cpu_addr
   , output reg               cpu_ack = 0
   , output reg         [7:0] cpu_q = 0

   , output reg        [18:0] sram_addr = 0
   , output reg         [7:0] sram_dout = 0
   , input              [7:0] sram_din
   , output reg               sram_doe = 0
   , output reg               sram_we_n = 1
   , output reg               sram_oe_n = 0

   , output reg         [7:0] vid = 0          // changes every second clock
   , output reg               vid_hsync_n = 1
   , output reg               vid_vsync_n = 1
   , output reg               vid_blank = 1
   , output reg               overflow = 0     // the queue was full
   , output reg               busy = 0         // it is a quarter full
   );

// ===========================================================================
// 720x576p50: two clocks a pixel

reg        pix = 0;
reg  [9:0] hx = 0, hy = 0;
always @(posedge clk) begin
  pix <= !pix;
  if (pix) begin
    hx <= hx + 1'd1;
    if (hx == 10'd863) begin
      hx <= 0;
      hy <= (hy == 10'd624) ? 10'd0 : hy + 1'd1;
    end
  end
end

wire [9:0] width = rot ? 10'd675 : 10'd432;

// ===========================================================================
// Collecting light

// 1: split the position, 2: the shares of the four pixels, 3: light x share
reg signed [10:0] x1 = 0, y1 = 0, x2 = 0, y2 = 0, x3 = 0, y3 = 0;
reg         [3:0] fx1 = 0, fy1 = 0;
reg        [10:0] e1 = 0, e2 = 0;
reg         [8:0] w00 = 0, w10 = 0, w01 = 0, w11 = 0;
reg        [19:0] p00 = 0, p10 = 0, p01 = 0, p11 = 0;
reg               on3 = 0;
wire        [7:0] fxy = fx1 * fy1;
always @(posedge clk) begin
  x1 <= px[14:4]; fx1 <= px[3:0];
  y1 <= py[14:4]; fy1 <= py[3:0];
  e1 <= e;
  x2 <= x1; y2 <= y1; e2 <= e1;
  w11 <= {1'b0, fxy};
  w10 <= {1'b0, fx1, 4'd0} - fxy;
  w01 <= {1'b0, fy1, 4'd0} - fxy;
  w00 <= 9'd256 - {1'b0, fx1, 4'd0} - {1'b0, fy1, 4'd0} + fxy;
  x3 <= x2; y3 <= y2; on3 <= e2 != 0;
  p00 <= e2 * w00;
  p10 <= e2 * w10;
  p01 <= e2 * w01;
  p11 <= e2 * w11;
end

// The four cells: cell {b,a} holds the pixel with x[0] = a, y[0] = b.
// Light in 1/2048 of the frame buffer's unit.
wire  [3:0] ev_v;
wire [43:0] ev_x, ev_y;
wire [63:0] ev_l;
reg   [3:0] ev_take;
genvar g;
generate for (g = 0; g < 4; g = g + 1) begin : cell_
  wire a = g & 1, b = g >> 1;
  wire dx = x3[0] ^ a, dy = y3[0] ^ b;               // the pixel is x3+dx, y3+dy
  // registered: the pixel's coordinates and its light
  reg signed [10:0] nx = 0, ny = 0;
  reg        [19:0] np = 0;
  reg               non = 0;
  always @(posedge clk) begin
    nx  <= x3 + {10'd0, dx};
    ny  <= y3 + {10'd0, dy};
    np  <= dy ? (dx ? p11 : p01) : (dx ? p10 : p00);
    non <= on3;
  end
  reg signed [10:0] cx = 0, cy = 0, lx = 0, ly = 0;
  reg        [27:0] acc = 0;                         // bit 27: full
  reg               used = 0, pend = 0;
  reg        [15:0] ll = 0;
  wire same = cx == nx && cy == ny;
  always @(posedge clk) begin
    if (ev_take[g]) pend <= 0;
    if (non && used && same) begin
      if (!acc[27]) acc <= acc + np;
    end else begin
      // The beam has left it.  A pixel can still be waiting for its turn (four
      // clocks at most): that one stays, this one had three clocks of light at most.
      if (used && (!pend || ev_take[g])) begin
        lx   <= cx; ly <= cy;
        ll   <= acc[27] ? 16'hFFFF : acc[26:11];
        // the comparisons are unsigned, so they drop what is left of or above the screen too
        pend <= (acc[27:11] != 0) && $unsigned(cx) < {1'b0, width} && $unsigned(cy) < 11'd576;
      end
      used <= non;
      cx <= nx; cy <= ny; acc <= {8'd0, np};
    end
    if (reset) begin used <= 0; pend <= 0; end
  end
  assign ev_v[g] = pend;
  assign ev_x[g*11 +: 11] = lx;
  assign ev_y[g*11 +: 11] = ly;
  assign ev_l[g*16 +: 16] = ll;
end endgenerate

// One a clock into the queue.  Lines below "sline" have been read for the
// display frame "fcnt": what is drawn there now gets its stamp, the rest still
// the one before.
reg  [1:0] fcnt = 0;
reg  [9:0] sline = 10'd576;

reg  [1:0] rr = 0;
always @(posedge clk) rr <= rr + 1'd1;
always @* begin ev_take = 0; ev_take[rr] = ev_v[rr]; end

reg        q1_v = 0, q2_v = 0, q3_v = 0;
reg  [9:0] q1_x = 0, q2_x = 0;
reg  [9:0] q1_y = 0;
reg [15:0] q1_l = 0, q2_l = 0, q3_l = 0;
reg [18:0] q2_a = 0, q3_a = 0;
reg  [1:0] q2_s = 0, q3_s = 0;
always @(posedge clk) begin
  q1_v <= ev_v[rr];
  q1_x <= ev_x[rr*11 +: 10];
  q1_y <= ev_y[rr*11 +: 10];
  q1_l <= ev_l[rr*16 +: 16];
  q2_v <= q1_v; q2_x <= q1_x; q2_l <= q1_l;
  q2_a <= q1_y * width;
  q2_s <= (q1_y < sline) ? fcnt : fcnt - 1'd1;
  q3_v <= q2_v; q3_l <= q2_l; q3_s <= q2_s;
  q3_a <= q2_a + q2_x;
end

(* ram_style = "block" *) reg [35:0] fifo [0:(1<<QB)-1];
reg [QB-1:0] fw = 0, fr = 0;
reg [35:0] fq = 0;
wire [QB-1:0] fw1 = fw + 1'd1, level = fw - fr;
wire       full = fw1 == fr;
always @(posedge clk) begin
  if (q3_v && !full) begin
    fifo[fw] <= {q3_s, q3_a, q3_l[15:1]};
    fw <= fw + 1'd1;
  end
  fq <= fifo[fr];
  overflow <= q3_v && full;
  busy <= level[QB-1:QB-2] != 0;
end

// ===========================================================================
// Pixels from the queue into the frame buffer

reg [15:0] dec [0:63];
reg [15:0] thr [0:63];
initial begin $readmemh("vx_dec.hex", dec); $readmemh("vx_thr.hex", thr); end

localparam B_IDLE = 0, B_WAIT = 1, B_GET = 2, B_READ = 3, B_DEC = 4, B_CMP = 5, B_ADD = 6, B_ENC = 7, B_WRITE = 8;
reg  [3:0] bst = B_IDLE;
reg        b_req = 0, b_we = 0;
reg [18:0] b_a = 0;
reg  [1:0] b_s = 0;
reg [15:0] b_l = 0, b_o = 0, b_hi = 0, b_lo = 0, b_sum = 0;
reg  [5:0] b_c = 0, b_bit = 0;
reg        b_fresh = 0;
wire       b_ack;
reg  [7:0] sq = 0;                                   // the SRAM's data
wire [16:0] b_add = b_hi + (b_lo >> 1);
wire  [5:0] b_try = b_c | b_bit;

always @(posedge clk) begin
  case (bst)
  B_IDLE: if (fr != fw) bst <= B_WAIT;               // (fq follows fr by a clock)
  B_WAIT: bst <= B_GET;
  B_GET: begin
    {b_s, b_a, b_l} <= {fq, 1'b0};
    fr <= fr + 1'd1;
    b_req <= 1; b_we <= 0;
    bst <= B_READ;
  end
  B_READ: if (b_ack) begin b_req <= 0; bst <= B_DEC; end
  B_DEC: begin
    b_o <= (sq[7:6] == b_s) ? dec[sq[5:0]] : 16'd0;
    b_fresh <= sq[7:6] == b_s;
    bst <= B_CMP;
  end
  B_CMP: begin
    if (b_o > b_l) begin b_hi <= b_o; b_lo <= b_l; end
    else           begin b_hi <= b_l; b_lo <= b_o; end
    bst <= B_ADD;
  end
  B_ADD: begin
    b_sum <= b_add[16] ? 16'hFFFF : b_add[15:0];
    b_c <= 0; b_bit <= 6'h20;
    bst <= B_ENC;
  end
  B_ENC: begin                                       // binary search
    if (b_sum >= thr[b_try]) b_c <= b_try;
    b_bit <= b_bit >> 1;
    if (b_bit[0]) begin b_req <= 1; b_we <= 1; bst <= B_WRITE; end
  end
  default: if (b_ack) begin b_req <= 0; bst <= B_IDLE; end
  endcase
  if (reset) begin bst <= B_IDLE; b_req <= 0; end
end

// ===========================================================================
// Scan-out: during display line y, line y + 4 comes into its line buffer
// (y mod 8).  Lines 576-583 are black.

reg        s_run = 0;                                // reading
reg        s_blk = 0;                                // black line
reg  [9:0] s_x = 0;                                  // next pixel to ask for
reg [18:0] s_a = 0;
reg  [2:0] s_slot = 0;
reg        s_done = 0;
wire       s_req = s_run && !s_blk;
wire       s_ack;
reg        line_go = 0;
reg  [9:0] nline = 0;
always @(posedge clk) begin
  line_go <= pix && hx == 10'd0 && (hy <= 10'd579 || hy >= 10'd621);
  nline   <= (hy >= 10'd621) ? hy - 10'd621 : hy + 10'd4;
  if (s_done) sline <= sline + 1'd1;
  s_done <= 0;
  if (line_go) begin
    s_run  <= 1;
    s_blk  <= nline >= 10'd576;
    s_x    <= 0;
    s_slot <= nline[2:0];
    if (nline == 0) begin s_a <= 0; sline <= 0; fcnt <= fcnt + 1'd1; rot <= rot_want; end
  end else if (s_run && (s_blk || s_ack)) begin
    s_x <= s_x + 1'd1;
    if (!s_blk) s_a <= s_a + 1'd1;
    if (s_x == width - 1'd1) begin s_run <= 0; s_done <= !s_blk; end
  end
  if (reset) begin s_run <= 0; end
end
// synthesis translate_off
always @(posedge clk) if (line_go && s_run && !reset) $display("LINE CUT at %d", s_x);
// synthesis translate_on

// ===========================================================================
// SRAM.  The CPU comes first.  A line's scan must be over in its 864 pixels'
// time, two clocks for each it reads: while it is less than 128 pixels behind the
// display's, the others may go before it.  675 + 128 + the CPU's 48 is 851.

localparam W_CPU = 0, W_SCAN = 1, W_CLR = 2, W_BEAM = 3;
localparam M_IDLE = 0, M_R1 = 1, M_R2 = 2, M_W1 = 3, M_W2 = 4, M_W3 = 5, M_C = 6;
reg  [2:0] m = M_IDLE;
reg  [1:0] who = 0;
reg        clr_req = 0;
reg [18:0] clr_a = 0, m_clr = 0;
reg        sv = 0;                                   // sq is scan data
reg  [9:0] sv_x = 0, m_x = 0;
reg  [2:0] sv_slot = 0, m_slot = 0;
wire       decide = m == M_IDLE || (m == M_R2 && who != W_CLR) || m == M_W3;
wire       go_cpu  = decide && cpu_req && !cpu_ack && !(m != M_IDLE && who == W_CPU);
wire [9:0] behind = hx - s_x;
reg        room = 0;
always @(posedge clk) room <= behind[9:7] == 0;
wire       b_busy  = who == W_BEAM && m != M_IDLE;   // its request is still up
reg        b_ack_r = 0;
wire       go_beam = decide && !go_cpu && (!s_req || room) && b_req && !b_busy && !b_ack_r;
wire       go_clr  = decide && !go_cpu && (!s_req || room) && !go_beam && clr_req;
wire       go_scan = decide && !go_cpu && s_req && !go_beam && !go_clr;
assign     s_ack = go_scan;
assign     b_ack = b_ack_r;

// what the scan sees: the pixel's age in display frames
wire [1:0] age   = fcnt - 1'd1 - sq[7:6];
reg  [5:0] fade [0:255];
initial $readmemh("vx_fade.hex", fade);
reg [18:0] m_a = 0;

// The last frame of a pixel: clear it, or its stamp would come round again and
// it would light up once more.  The pixels to clear wait in a queue.  When one's
// turn comes it is read again: the beam may have drawn there since.
(* ram_style = "block" *) reg [18:0] cf [0:2047];
reg [10:0] cw = 0, cr = 0;
wire [10:0] cw1 = cw + 1'd1;
wire       c_full = cw1 == cr;                       // later, then: in four frames
reg [18:0] cq = 0;
reg        c_wait = 0;
always @(posedge clk) begin
  if (sv && age == 2'd3 && sq[5:0] != 0 && !c_full) begin
    cf[cw] <= clr_a;
    cw <= cw1;
  end
  cq <= cf[cr];
  c_wait <= !clr_req && !c_wait && cw != cr;
  if (c_wait) begin m_clr <= cq; clr_req <= 1; cr <= cr + 1'd1; end
  else if (go_clr) clr_req <= 0;
  if (reset) begin cw <= 0; cr <= 0; c_wait <= 0; clr_req <= 0; end
end

always @(posedge clk) begin
  cpu_ack <= 0;
  b_ack_r <= 0;
  sv      <= 0;
  sram_we_n <= 1;
  case (m)
  M_R1: m <= M_R2;
  M_W1: begin sram_doe <= 1; sram_we_n <= 0; m <= M_W2; end
  M_W2: m <= M_W3;
  M_R2: m <= (who == W_CLR) ? M_C : M_IDLE;
  M_C:  if (age == 2'd3) begin sram_dout <= 8'h00; sram_oe_n <= 1; m <= M_W1; end else m <= M_IDLE;
  default: m <= M_IDLE;
  endcase
  if (m == M_R2) begin
    sq <= sram_din;
    case (who)
    W_CPU:  begin cpu_ack <= 1; cpu_q <= sram_din; end
    W_SCAN: begin sv <= 1; sv_x <= m_x; sv_slot <= m_slot; clr_a <= m_a; end
    W_BEAM: b_ack_r <= 1;
    default: ;
    endcase
  end
  if (m == M_W3) begin
    sram_doe <= 0;
    if (who == W_BEAM) b_ack_r <= 1;
    if (who == W_CPU)  cpu_ack <= 1;
  end
  if (decide) begin
    sram_oe_n <= 0;
    if (go_cpu) begin
      who <= W_CPU; sram_addr <= cpu_addr; sram_dout <= cpu_d; sram_oe_n <= cpu_we; m <= cpu_we ? M_W1 : M_R1;
    end else if (go_clr) begin
      who <= W_CLR; sram_addr <= m_clr; m <= M_R1;
    end else if (go_scan) begin
      who <= W_SCAN; sram_addr <= s_a; m_a <= s_a; m_x <= s_x; m_slot <= s_slot; m <= M_R1;
    end else if (go_beam) begin
      who <= W_BEAM; sram_addr <= b_a; sram_dout <= {b_s, b_c}; sram_oe_n <= b_we; m <= b_we ? M_W1 : M_R1;
    end
  end
  if (reset) begin m <= M_IDLE; sram_doe <= 0; end
end

// ===========================================================================
// Line buffers: eight lines, read together

reg        lw = 0;
reg  [9:0] lw_x = 0;
reg  [2:0] lw_s = 0;
reg  [5:0] lw_d = 0;
always @(posedge clk) begin
  lw   <= sv || (s_run && s_blk);
  lw_x <= sv ? sv_x : s_x;
  lw_s <= sv ? sv_slot : s_slot;
  lw_d <= sv ? fade[{age, sq[5:0]}] : 6'd0;
end

// The picture is at 144-575 of the 720 pixels, on its side at 22-696.  The filters are symmetrical and
// look 3 pixels ahead.
localparam LEAD = 13;                               // pixels from rx to vid
wire [9:0] rx0 = hx - (rot ? 10'd22 - LEAD : 10'd144 - LEAD);
reg  [9:0] rx = 0;
reg        rin = 0;
always @(posedge clk) if (pix) begin
  rx   <= rx0;
  rin  <= rx0 < width;
end

wire [47:0] lq;
generate for (g = 0; g < 8; g = g + 1) begin : lb
  (* ram_style = "block" *) reg [5:0] mem [0:1023];
  reg [5:0] q = 0;
  always @(posedge clk) begin
    if (lw && lw_s == g) mem[lw_x] <= lw_d;
    q <= mem[rx];
  end
  assign lq[g*6 +: 6] = q;
end endgenerate

// taps: lines y-3 .. y+3
wire [111:0] tq;
generate for (g = 0; g < 7; g = g + 1) begin : tap
  wire [2:0] sl = hy[2:0] + g + 3'd5;                // y - 3 + g
  reg  [5:0] c = 0;
  reg [15:0] rom [0:63];
  initial $readmemh("vx_lit.hex", rom);
  reg [15:0] t = 0;
  always @(posedge clk) if (pix) begin
    c <= rin ? lq[sl*6 +: 6] : 6'd0;
    t <= rom[c];
  end
  assign tq[g*16 +: 16] = t;
end endgenerate

// Down the lines: spot 1 8 14 8 1, 0 6 20 6 0 or 0 4 24 4 0 (/32), glow
// 1 2 3 4 3 2 1 (/16)
wire wide = look == 2'd3, med = look == 2'd0;
reg [16:0] v1 = 0, v2 = 0, v3 = 0;
reg [15:0] v0 = 0;
reg [15:0] vs = 0;
reg [12:0] vg = 0;
wire [20:0] vs_w = wide ? v2 + {v1, 3'd0} + {v0, 4'd0} - {v0, 1'b0} : {v1, 2'd0} + (med ? {v1, 1'b0} : 18'd0) + {v0, 4'd0} + (med ? {v0, 2'd0} : {v0, 3'd0});
wire [19:0] vg_w = v3 + {v2, 1'b0} + {v1, 1'b0} + v1 + {v0, 2'd0};
// and along them
reg [15:0] hs0 = 0, hs1 = 0, hs2 = 0, hs3 = 0, hs4 = 0, hs5 = 0;
reg [12:0] hg0 = 0, hg1 = 0, hg2 = 0, hg3 = 0, hg4 = 0, hg5 = 0, hg6 = 0;
reg [16:0] s1 = 0, s2 = 0;
reg [15:0] s0 = 0;
reg [13:0] g1 = 0, g2 = 0, g3 = 0;
reg [12:0] g0 = 0;
reg [15:0] hs = 0;
reg [12:0] hg = 0;
wire [20:0] hs_w = wide ? s2 + {s1, 3'd0} + {s0, 4'd0} - {s0, 1'b0} : {s1, 2'd0} + (med ? {s1, 1'b0} : 18'd0) + {s0, 4'd0} + (med ? {s0, 2'd0} : {s0, 3'd0});
wire [16:0] hg_w = g3 + {g2, 1'b0} + {g1, 1'b0} + g1 + {g0, 2'd0};
reg [16:0] light = 0;
always @(posedge clk) if (pix) begin
  v0 <= tq[3*16 +: 16];
  v1 <= tq[2*16 +: 16] + tq[4*16 +: 16];
  v2 <= tq[1*16 +: 16] + tq[5*16 +: 16];
  v3 <= tq[0*16 +: 16] + tq[6*16 +: 16];
  vs <= vs_w[20:5];
  vg <= vg_w[19:7];                                  // in eighths of the light
  {hs5, hs4, hs3, hs2, hs1, hs0} <= {hs4, hs3, hs2, hs1, hs0, vs};
  {hg6, hg5, hg4, hg3, hg2, hg1, hg0} <= {hg5, hg4, hg3, hg2, hg1, hg0, vg};
  s0 <= hs3; s1 <= hs2 + hs4; s2 <= hs1 + hs5;
  g0 <= hg3; g1 <= hg2 + hg4; g2 <= hg1 + hg5; g3 <= hg0 + hg6;
  hs <= hs_w[20:5];
  hg <= hg_w[16:4];                                  // the glow's strength: 1/8
  light <= hs + (wide ? hg : look == 2'd2 ? 13'd0 : hg[12:1]);
end

// Video level: a table over exponent and mantissa
reg [9:0] ti = 0;
always @(posedge clk) if (pix)
  casez (light[16:6])
  11'b1??????????: ti <= {4'd11, light[15:10]};
  11'b01?????????: ti <= {4'd10, light[14:9]};
  11'b001????????: ti <= {4'd9,  light[13:8]};
  11'b0001???????: ti <= {4'd8,  light[12:7]};
  11'b00001??????: ti <= {4'd7,  light[11:6]};
  11'b000001?????: ti <= {4'd6,  light[10:5]};
  11'b0000001????: ti <= {4'd5,  light[9:4]};
  11'b00000001???: ti <= {4'd4,  light[8:3]};
  11'b000000001??: ti <= {4'd3,  light[7:2]};
  11'b0000000001?: ti <= {4'd2,  light[6:1]};
  11'b00000000001: ti <= {4'd1,  light[5:0]};
  default:         ti <= {4'd0,  light[5:0]};
  endcase
(* ram_style = "block" *) reg [7:0] tone [0:1023];
initial $readmemh("vx_tone.hex", tone);
reg [7:0] tn = 0;
always @(posedge clk) tn <= tone[ti];

// After turning, the buffer is full of rubbish: dark until it has been cleared
reg  [2:0] hide = 0;
always @(posedge clk)
  if (line_go && nline == 0) begin
    if (rot != rot_want) hide <= 3'd7; else if (hide != 0) hide <= hide - 1'd1;
  end else if (hide != 0 && sv && c_full) hide <= 3'd7;

// Syncs, as late as the picture
always @(posedge clk) if (pix) begin
  vid         <= (hx < 10'd720 && hide == 0) ? tn : 8'd0;
  vid_blank   <= !(hx < 10'd720 && hy < 10'd576);
  vid_hsync_n <= !(hx >= 10'd732 && hx < 10'd796);
  vid_vsync_n <= !(hy >= 10'd581 && hy < 10'd586);
end

endmodule
