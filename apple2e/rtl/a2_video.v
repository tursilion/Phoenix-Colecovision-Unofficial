// Apple IIe video for the Phoenix: 560x192 in a 640x480 HDMI frame.
//
// The picture is made from the Apple's memory a line at a time, at the
// HDMI rate, rather than from the Apple's own video timing: Apple line y
// (0-191) is shown on HDMI lines 48+2y and 49+2y, columns 40-599.  During
// the HDMI line before (47+2y) its 40 main and 40 aux bytes are read from
// the SRAM into a line buffer, and the display switches are latched.  The
// Apple's CPU runs locked to the HDMI frame (a2_phoenix.v), so this is
// close to the time the Apple's own beam reads the line.
//
// Each Apple column (one byte time) is 14 dots.  The dots of a column are
// made from its bytes and the mode (text through the character ROM,
// lores, hires with the bit-7 half-dot delay, and the double-width 80
// column modes), then shifted out one dot per pixel.
//
// Colour: like an NTSC monitor, the colour of a dot is the pattern of the
// last four dots at their position in the colour cycle, through the 16
// lores colours.  A lores block of colour c is the pattern c repeated, so
// it comes out as c; hires and double hires come out with their usual
// colours and fringes.  Text lines are shown without colour (as on a real
// IIe, which turns the colour burst off in text).
//
// The on-screen display (the loader's menus) replaces the picture when it
// is on: 40x30 characters of 16x16 pixels (an 8x8 font doubled), from a
// 2K RAM that the loader writes.  Bit 7 of a character inverts it.

`timescale 1ns / 1ps

module a2_video
   ( input             clk           // 25MHz pixel clock
   , input       [9:0] hx            // HDMI position (0-799, visible 0-639)
   , input       [9:0] hy            // (0-524, visible 0-479)
   , input             hsync_n_in
   , input             vsync_n_in
   , input             blank_in

   // Display switches
   , input             text_mode
   , input             mixed_mode
   , input             page2
   , input             hires_mode
   , input             col80
   , input             store80
   , input             an3
   , input             altchar
   , input             flash
   , input       [1:0] monitor       // 0 colour, 1 white, 2 green, 3 amber

   // SRAM read port
   , output reg        m_req = 0
   , output reg [18:0] m_addr = 0
   , input             m_ack
   , input       [7:0] m_data

   // Character ROM loading (the loader)
   , input             cr_we
   , input      [10:0] cr_addr
   , input       [7:0] cr_data

   // On-screen display
   , input             osd_on
   , input             osd_we
   , input      [10:0] osd_addr      // CPU port
   , input       [7:0] osd_wdata
   , output reg  [7:0] osd_rdata

   , output reg  [7:0] vid_r = 0
   , output reg  [7:0] vid_g = 0
   , output reg  [7:0] vid_b = 0
   , output reg        vid_hsync_n = 1
   , output reg        vid_vsync_n = 1
   , output reg        vid_blank = 1
   );

// ---------------------------------------------------------------------------
// Line fetch

reg  [7:0] lb_main [0:127];       // two lines of 40 bytes, index {line&1, col}
reg  [7:0] lb_aux  [0:127];
reg  [1:0] l_text, l_hires, l_80, l_dh;   // per buffer: the line's mode

reg        f_busy = 0;
reg  [6:0] f_i = 0;               // 0-39 main, 40-79 aux
reg  [7:0] f_y = 0;
reg        f_buf = 0;
reg        f_text, f_hires;
reg        f_page2;

wire [5:0] f_col = (f_i >= 7'd40) ? f_i - 7'd40 : f_i[5:0];

// The Apple's video address for line f_y, column f_col (Sather; the same
// formula as the IIe timing generator, with H = $58 + column, V = $100 + y)
wire [6:0] vh = 7'h58 + f_col;
wire [8:0] vv = {1'b1, f_y};
wire [3:0] vsum = {~vh[5], vv[6], vh[4], vh[3]} + {vv[7], ~vh[5], vv[7], 1'b1} + {3'b000, vv[6]};
wire [15:0] vaddr = f_hires ? {1'b0, f_page2, ~f_page2, vv[2:0], vv[5:3], vsum, vh[2:0]}
                            : {5'b00000, f_page2, ~f_page2, vv[5:3], vsum, vh[2:0]};

always @(posedge clk) begin
  if (!f_busy) begin
    // HDMI line 47+2y: fetch Apple line y
    if (hx == 10'd0 && hy[0] && hy >= 10'd47 && hy <= 10'd429) begin
      f_busy  <= 1;
      f_i     <= 0;
      f_y     <= hy[8:1] - 8'd23;          // (hy - 47) / 2
      f_buf   <= hy[1] ^ 1'b1;             // y & 1  (hy = 47 + 2y)
      f_text  <= text_mode | (mixed_mode && (hy[8:1] - 8'd23) >= 8'd160);
      f_hires <= hires_mode & ~(text_mode | (mixed_mode && (hy[8:1] - 8'd23) >= 8'd160));
      f_page2 <= page2 & ~store80;
    end
  end else if (!m_req) begin
    m_req  <= 1;
    m_addr <= {2'b00, f_i >= 7'd40, vaddr};
  end else if (m_ack) begin
    m_req <= 0;
    if (f_i >= 7'd40) lb_aux[{f_buf, f_col}]  <= m_data;
    else              lb_main[{f_buf, f_col}] <= m_data;
    if (f_i == 7'd79) begin
      f_busy <= 0;
      l_text[f_buf]  <= f_text;
      l_hires[f_buf] <= f_hires;
      l_80[f_buf]    <= col80;
      l_dh[f_buf]    <= col80 & ~an3;
    end
    f_i <= f_i + 1'd1;
  end
end

// ---------------------------------------------------------------------------
// Character ROM: 2K, the text half of the IIe video ROM.  Port A is the
// loader's write port and reads the aux character; port B the main one.

reg  [7:0] crom [0:2047];
reg  [7:0] cr_qx, cr_qm;
reg [10:0] cra_x, cra_m;

always @(posedge clk) begin
  if (cr_we)
    crom[cr_addr] <= cr_data;
  cr_qx <= crom[cr_we ? cr_addr : cra_x];
end
always @(posedge clk)
  cr_qm <= crom[cra_m];

// ---------------------------------------------------------------------------
// Dot generation

wire       in_lines = (hy >= 10'd48 && hy < 10'd432);
wire [7:0] dy = hy[8:1] - 8'd24;           // Apple line on this HDMI line
wire       d_buf = dy[0];
wire [2:0] row = dy[2:0];

// Column preparation: column k is prepared at hx = 26+14k .. 39+14k
reg  [5:0] p_col = 0;
reg  [3:0] p_sub = 0;
reg        p_on = 0;
reg  [7:0] pm, px;                // the column's main and aux bytes
reg [13:0] p_next;                // its dots, dot 0 first
reg        p_last = 0;            // last dot of the previous column (hires delay)
reg [13:0] sh = 0;                // dots being shown
reg        line_mono = 1;
reg        line_dhr = 0;

wire       c_text  = l_text[d_buf];
wire       c_hires = l_hires[d_buf];
wire       c_80    = l_80[d_buf];
wire       c_dh    = l_dh[d_buf];

function [10:0] cr_addr_of(input [7:0] d, input [2:0] r, input fl, input alt);
  cr_addr_of = {d[7] | (d[6] & fl & ~alt), d[6] & (alt | d[7]), d[5:0], r};
endfunction

function [3:0] rol_nib(input [3:0] n);
  rol_nib = {n[2:0], n[3]};
endfunction

reg [13:0] dots;
reg  [3:0] nm, nx;
integer i;
always @* begin
  dots = 14'd0;
  nm = row[2] ? pm[7:4] : pm[3:0];
  nx = rol_nib(row[2] ? px[7:4] : px[3:0]);
  if (c_text) begin
    if (c_80)
      for (i = 0; i < 7; i = i + 1) begin
        dots[i]     = ~cr_qx[i];
        dots[7 + i] = ~cr_qm[i];
      end
    else
      for (i = 0; i < 7; i = i + 1) begin
        dots[2*i]     = ~cr_qm[i];
        dots[2*i + 1] = ~cr_qm[i];
      end
  end else if (c_hires) begin
    if (c_dh)
      for (i = 0; i < 7; i = i + 1) begin
        dots[i]     = px[i];
        dots[7 + i] = pm[i];
      end
    else if (pm[7]) begin                // half-dot (one dot) late
      dots[0] = p_last;
      for (i = 0; i < 6; i = i + 1) begin
        dots[2*i + 1] = pm[i];
        dots[2*i + 2] = pm[i];
      end
      dots[13] = pm[6];
    end else
      for (i = 0; i < 7; i = i + 1) begin
        dots[2*i]     = pm[i];
        dots[2*i + 1] = pm[i];
      end
  end else begin                         // lores: the colour's pattern
    if (c_dh)
      for (i = 0; i < 7; i = i + 1) begin
        dots[i]     = nx[(2*p_col + i) & 3];
        dots[7 + i] = nm[(2*p_col + 7 + i) & 3];
      end
    else
      for (i = 0; i < 14; i = i + 1)
        dots[i] = nm[(2*p_col + i) & 3];
  end
end

always @(posedge clk) begin
  sh <= {1'b0, sh[13:1]};

  if (hx == 10'd26) begin
    p_on  <= in_lines;
    p_col <= 0;
    p_sub <= 0;
    p_last <= 0;
    line_mono <= c_text;
    line_dhr  <= c_hires & c_dh;
  end else if (p_on) begin
    case (p_sub)
    4'd1: begin
      pm <= lb_main[{d_buf, p_col}];
      px <= lb_aux[{d_buf, p_col}];
    end
    4'd2: begin
      cra_m <= cr_addr_of(pm, row, flash, altchar);
      cra_x <= cr_addr_of(px, row, flash, altchar);
    end
    4'd4: begin
      p_next <= dots;
      p_last <= (c_hires && !c_dh) ? pm[6] : dots[13];
    end
    4'd13:
      sh <= p_next;
    default: ;
    endcase

    if (p_sub == 4'd13) begin
      p_sub <= 0;
      if (p_col == 6'd39) p_on <= 0;
      p_col <= p_col + 1'd1;
    end else
      p_sub <= p_sub + 1'd1;
  end
end

// The line buffer read happens at p_sub 0 -> 1 (registered arrays).  The
// character ROM address is set at p_sub 2 and read at 3, the dots are
// computed at 4: all inside the 14 clocks.

// ---------------------------------------------------------------------------
// Colour

reg  [3:0] w = 0;                 // the last four dots, w[0] newest
reg  [1:0] ph = 0;                // colour phase of the newest dot
reg        mono_d = 1;

// Lores colours (the IIgs palette)
function [23:0] pal(input [3:0] c);
  case (c)
  4'h0: pal = 24'h000000;  4'h1: pal = 24'hDD0033;
  4'h2: pal = 24'h000099;  4'h3: pal = 24'hDD22DD;
  4'h4: pal = 24'h007722;  4'h5: pal = 24'h555555;
  4'h6: pal = 24'h2222FF;  4'h7: pal = 24'h66AAFF;
  4'h8: pal = 24'h885500;  4'h9: pal = 24'hFF6600;
  4'hA: pal = 24'hAAAAAA;  4'hB: pal = 24'hFF9988;
  4'hC: pal = 24'h11DD00;  4'hD: pal = 24'hFFFF00;
  4'hE: pal = 24'h44FF99;  default: pal = 24'hFFFFFF;
  endcase
endfunction

// nibble bit (position mod 4) = the dot at that position
reg [3:0] cnib;
always @* begin
  case (ph)
  2'd0: cnib = {w[1], w[2], w[3], w[0]};
  2'd1: cnib = {w[2], w[3], w[0], w[1]};
  2'd2: cnib = {w[3], w[0], w[1], w[2]};
  default: cnib = {w[0], w[1], w[2], w[3]};
  endcase
end

wire [23:0] mono_rgb = (monitor == 2'd2) ? 24'h33FF33 :
                       (monitor == 2'd3) ? 24'hFFB000 : 24'hFFFFFF;

// ---------------------------------------------------------------------------
// On-screen display

reg  [7:0] osd [0:2047];
reg  [7:0] osd_q;
reg  [7:0] fnt [0:1023];          // 128 chars x 8 rows, MSB = left pixel
reg  [7:0] fnt_q;
initial $readmemh("a2_font.hex", fnt);

always @(posedge clk) begin
  if (osd_we)
    osd[osd_addr] <= osd_wdata;
  osd_rdata <= osd[osd_addr];
end

wire       owrap = hx == 10'd799;   // the first pixel of the next line
wire [9:0] ox = owrap ? 10'd0 : hx + 10'd1;
wire [9:0] oy = owrap ? hy + 10'd1 : hy;
wire [5:0] ocol = ox[9:4];
wire [4:0] orow = oy[8:4];
wire [10:0] oaddr = {orow, 5'b0} + {orow, 3'b0} + ocol;   // row*40 + col
reg        oinv;
always @(posedge clk) begin
  osd_q <= osd[oaddr];
  fnt_q <= fnt[{osd_q[6:0], hy[3:1]}];
  oinv  <= osd_q[7];
end
wire [9:0] obx = hx - 10'd1;
wire       obit = fnt_q[~obx[3:1]] ^ oinv;

// ---------------------------------------------------------------------------
// Output: two clocks behind hx

reg        hs_d = 1, vs_d = 1, bl_d = 1;
reg        in_pic1 = 0;

always @(posedge clk) begin
  w      <= {w[2:0], sh[0]};
  // colour phase of dot hx-40: (hx-40)&3, less one so that the lores
  // colours come out by their numbers.  A real IIe shows double hires 7
  // dots (one colour step) earlier than the 40-column modes; here it is
  // in the same place, so its phase is one step on.
  ph     <= hx[1:0] - (line_dhr ? 2'd0 : 2'd1);
  mono_d <= line_mono | (monitor != 2'd0);
  in_pic1 <= in_lines && hx >= 10'd40 && hx < 10'd600;

  hs_d <= hsync_n_in;
  vs_d <= vsync_n_in;
  bl_d <= blank_in;
  vid_hsync_n <= hs_d;
  vid_vsync_n <= vs_d;
  vid_blank   <= bl_d;

  if (osd_on) begin
    {vid_r, vid_g, vid_b} <= obit ? 24'hFFFFFF : 24'h102060;
  end else if (!in_pic1) begin
    {vid_r, vid_g, vid_b} <= 24'h000000;
  end else if (mono_d) begin
    {vid_r, vid_g, vid_b} <= w[0] ? mono_rgb : 24'h000000;
  end else begin
    {vid_r, vid_g, vid_b} <= pal(cnib);
  end
end

endmodule
