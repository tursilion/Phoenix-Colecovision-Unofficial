//
// pcxt_video.v - MCGA-style video for the Phoenix PC/XT core.
//
// Renders the PC's video memory straight to 640x480 at 60Hz (HDMI timing at
// 25MHz) - no frame buffer, no CRT timing emulation.  The video memory is
// the 64K window at SRAM 70000-7FFFF (CPU A0000-AFFFF; B8000-BFFFF is the
// upper 32K).  Each displayed source line is read into a line buffer by
// pcxt_mem ahead of time, then turned into pixels on the fly.
//
// Modes:
//   CGA text 40/80 columns (8x8 font, 200-line modes doubled to 400),
//   CGA 320x200x4 and 640x200x2, Tandy-style 320x200x16 (3D8 bit 6),
//   MCGA 320x200x256 (mode 13h) and 640x480x2 (mode 11h).
// Every pixel goes through the 256-entry DAC, like on the MCGA: the CGA
// colours are DAC entries 0-15.
//
// Ports (only the ones software uses):
//   3D4/3D5  CRTC index/data: R1 chars per row, R6 rows, R9 scan lines - 1,
//            R10/R11 cursor shape, R12/R13 start, R14/R15 cursor,
//            R16 (10h) MCGA mode control: bit 0 = 320x200x256,
//            bit 1 = 640x480x2.  Word writes (OUT DX,AX) set index and data.
//   3D8      CGA mode control, 3D9 colour select, 3DA status (read)
//   3C6      DAC pixel mask, 3C7 read index / state, 3C8 write index,
//   3C9      DAC data (R, G, B, 6 bits each)
//
// The text and CGA lines displayed are R6 * (R9 + 1) (at most 240), doubled
// and centred.  The vertical retrace bit follows the HDMI frame.
//

`timescale 1ns / 1ps

module pcxt_video (
    input             clk,          // 25MHz
    input             reset,

    // CPU I/O
    input      [15:0] io_addr,
    input      [15:0] io_wdata,
    input             io_word,
    input             io_wr,        // write strobe (one clock)
    input             io_rd,        // read strobe (one clock, after the data is taken)
    output            io_sel,       // io_addr is a video port
    output reg  [7:0] io_rdata,

    // pcxt_mem video client
    output reg        v_req = 0,
    input             v_ack,
    output reg [18:0] v_base = 0,
    output reg [15:0] v_off = 0,
    output reg [15:0] v_mask = 0,
    output reg  [9:0] v_len = 0,
    output reg        v_half = 0,
    input             mclk,
    input       [9:0] lb_waddr,
    input             lb_we,
    input       [7:0] lb_wdata,

    // video out
    output reg  [7:0] vid_r = 0,
    output reg  [7:0] vid_g = 0,
    output reg  [7:0] vid_b = 0,
    output reg        vid_hsync_n = 1,
    output reg        vid_vsync_n = 1,
    output reg        vid_blank = 1,
    output            vblank
);

    parameter FONT_FILE = "font8x8.hex";
    parameter DAC_FILE  = "dac_default.hex";

    // ------------------------------------------------------------------
    // Registers
    // ------------------------------------------------------------------
    reg  [4:0] crtc_idx = 0;
    reg  [7:0] r1  = 8'd80;     // chars per row
    reg  [6:0] r6  = 7'd25;     // rows
    reg  [4:0] r9  = 5'd7;      // scan lines per row - 1
    reg  [6:0] r10 = 7'h06;     // cursor start, blink mode
    reg  [4:0] r11 = 5'd7;      // cursor end
    reg [13:0] start = 0;       // R12/R13
    reg [13:0] cursor = 0;      // R14/R15
    reg  [1:0] mcga = 0;        // R16: {640x480x2, 320x200x256}
    reg  [7:0] mode = 8'h29;    // 3D8: 80x25 text, video on, blink
    reg  [7:0] color = 0;       // 3D9
    reg  [7:0] pel_mask = 8'hff;
    reg  [7:0] dac_widx = 0, dac_ridx = 0;
    reg  [1:0] dac_wsub = 0, dac_rsub = 0;
    reg        dac_rmode = 0;   // last index write was 3C7
    reg  [5:0] dac_r = 0, dac_g = 0;

    wire crtc_cs   = io_addr[15:1] == (16'h3d4 >> 1);
    wire mode_cs   = io_addr == 16'h3d8;
    wire color_cs  = io_addr == 16'h3d9;
    wire status_cs = io_addr == 16'h3da;
    wire dac_cs    = io_addr[15:2] == (16'h3c4 >> 2) && io_addr[1] ||   // 3C6, 3C7
                     io_addr[15:1] == (16'h3c8 >> 1);                  // 3C8, 3C9
    assign io_sel = crtc_cs | mode_cs | color_cs | status_cs | dac_cs;

    // CRTC data write (index from io_wdata[7:0] for word writes)
    wire       crtc_dwr  = io_wr && crtc_cs && (io_addr[0] || io_word);
    wire [4:0] crtc_widx = io_addr[0] ? crtc_idx : io_wdata[4:0];
    wire [7:0] crtc_wdat = io_addr[0] ? io_wdata[7:0] : io_wdata[15:8];

    // DAC RAM: port A for the CPU, port B for the display
    reg  [17:0] dac [0:255];
    initial $readmemh(DAC_FILE, dac);
    wire        dac_we = io_wr && io_addr == 16'h3c9 && dac_wsub == 2'd2;
    reg  [17:0] dac_qa = 0;
    always @(posedge clk) begin
        if (dac_we) dac[dac_widx] <= {dac_r, dac_g, io_wdata[5:0]};
        dac_qa <= dac[dac_ridx];
    end

    // status bits (see the timing section)
    reg  vretrace = 0, dispoff = 0;

    always @(*) begin
        io_rdata = 8'h00;
        case (io_addr[3:0])
            4'h5: case (crtc_idx)
                      5'h0a: io_rdata = {1'b0, r10};
                      5'h0b: io_rdata = {3'b000, r11};
                      5'h0c: io_rdata = {2'b00, start[13:8]};
                      5'h0d: io_rdata = start[7:0];
                      5'h0e: io_rdata = {2'b00, cursor[13:8]};
                      5'h0f: io_rdata = cursor[7:0];
                      5'h10: io_rdata = {6'd0, mcga};
                      default: io_rdata = 8'h00;
                  endcase
            4'h4: io_rdata = {3'b000, crtc_idx};
            4'h8: io_rdata = io_addr[4] ? mode : dac_widx;      // 3D8 / 3C8
            4'h9: io_rdata = io_addr[4] ? color :              // 3D9 / 3C9
                             {2'b00, dac_rsub == 2'd0 ? dac_qa[17:12] :
                                     dac_rsub == 2'd1 ? dac_qa[11:6] : dac_qa[5:0]};
            4'ha: io_rdata = {4'b1111, vretrace, 2'b00, dispoff};   // 3DA
            4'h6: io_rdata = pel_mask;                           // 3C6
            4'h7: io_rdata = {6'd0, dac_rmode ? 2'b00 : 2'b11};  // 3C7
            default: io_rdata = 8'h00;
        endcase
    end

    always @(posedge clk) begin
        if (reset) begin
            mcga <= 2'b00;
            mode <= 8'h29;
        end else begin
            if (io_wr) begin
                if (crtc_cs && !io_addr[0]) crtc_idx <= io_wdata[4:0];
                if (mode_cs)  mode  <= io_wdata[7:0];
                if (color_cs) color <= io_wdata[7:0];
                case (io_addr)
                    16'h3c6: pel_mask <= io_wdata[7:0];
                    16'h3c7: begin dac_ridx <= io_wdata[7:0]; dac_rsub <= 0; dac_rmode <= 1'b1; end
                    16'h3c8: begin dac_widx <= io_wdata[7:0]; dac_wsub <= 0; dac_rmode <= 1'b0; end
                    16'h3c9: begin
                        case (dac_wsub)
                            2'd0: dac_r <= io_wdata[5:0];
                            2'd1: dac_g <= io_wdata[5:0];
                            default: dac_widx <= dac_widx + 1'b1;
                        endcase
                        dac_wsub <= dac_wsub == 2'd2 ? 2'd0 : dac_wsub + 1'b1;
                    end
                    default: ;
                endcase
            end
            if (io_rd && io_addr == 16'h3c9) begin
                if (dac_rsub == 2'd2) begin
                    dac_rsub <= 0;
                    dac_ridx <= dac_ridx + 1'b1;
                end else
                    dac_rsub <= dac_rsub + 1'b1;
            end
            if (crtc_dwr) case (crtc_widx)
                5'h01: r1 <= crtc_wdat;
                5'h06: r6 <= crtc_wdat[6:0];
                5'h09: r9 <= crtc_wdat[4:0];
                5'h0a: r10 <= crtc_wdat[6:0];
                5'h0b: r11 <= crtc_wdat[4:0];
                5'h0c: start[13:8] <= crtc_wdat[5:0];
                5'h0d: start[7:0] <= crtc_wdat;
                5'h0e: cursor[13:8] <= crtc_wdat[5:0];
                5'h0f: cursor[7:0] <= crtc_wdat;
                5'h10: mcga <= crtc_wdat[1:0];
                default: ;
            endcase
        end
    end

    // ------------------------------------------------------------------
    // Mode decode
    // ------------------------------------------------------------------
    wire m13    = mcga[0];
    wire m11    = mcga[1] & ~mcga[0];
    wire cga    = ~m13 & ~m11;
    wire gfx    = mode[1];
    wire hres   = mode[0];          // 80 column text
    wire m640   = mode[4];
    wire tandy  = mode[6] & gfx;
    wire text   = cga & ~gfx;
    wire text40 = text & ~hres;

    // bytes per CGA line: 2 * R1, at most 200
    wire [8:0] r1x2 = {r1, 1'b0};
    wire [9:0] cga_len = r1x2 > 9'd200 ? 10'd200 : {1'b0, r1x2};

    // source lines, doubling and the first displayed HDMI line
    reg  [8:0] src_h = 200;         // source lines
    reg        dbl = 1;
    reg  [8:0] top = 40;
    wire [12:0] cga_h = r6 * ({1'b0, r9} + 6'd1);
    always @(posedge clk) begin
        if (m13)      begin src_h <= 9'd200; dbl <= 1'b1; top <= 9'd40; end
        else if (m11) begin src_h <= 9'd480; dbl <= 1'b0; top <= 9'd0;  end
        else begin
            src_h <= cga_h == 0 ? 9'd1 : cga_h > 240 ? 9'd240 : cga_h[8:0];
            dbl <= 1'b1;
            top <= 9'd240 - (cga_h == 0 ? 9'd1 : cga_h > 240 ? 9'd240 : cga_h[8:0]);
        end
    end

    // ------------------------------------------------------------------
    // HDMI timing: 800 x 525, visible 640 x 480
    // ------------------------------------------------------------------
    reg  [9:0] hc = 0, vc = 0;
    reg  [5:0] frame = 0;
    always @(posedge clk) begin
        if (hc == 799) begin
            hc <= 0;
            if (vc == 524) begin
                vc <= 0;
                frame <= frame + 1'b1;
            end else
                vc <= vc + 1'b1;
        end else
            hc <= hc + 1'b1;
        vretrace <= vc >= 480;
        dispoff <= hc >= 640 || vc >= 480;
    end
    assign vblank = vretrace;

    // HDMI line as a signed number: the last lines of the frame are negative
    wire signed [10:0] vs = vc >= 500 ? $signed({1'b0, vc}) - 11'sd525 : $signed({1'b0, vc});
    wire signed [10:0] vd = vs - $signed({2'b00, top});     // line within the picture

    // ------------------------------------------------------------------
    // Line fetch: at the end of each HDMI line, read the next source line
    // that will use the line buffer half that was just shown.
    // ------------------------------------------------------------------
    wire signed [10:0] fd  = vd + 11'sd1;
    wire signed [10:0] fsn = dbl ? (fd >>> 1) + 11'sd1 : fd + 11'sd1;    // source line to fetch
    wire fetch_now = hc == 656 && (!dbl || !fd[0]) && fsn >= 0 && fsn < $signed({2'b00, src_h});

    reg  [2:0] ack_s = 0;
    reg  [4:0] f_scan = 0;          // CGA row scan line of the fetched line
    reg [13:0] f_ma = 0;            // CGA row start (words)
    reg [15:0] f_lin = 0;           // MCGA line offset
    reg  [4:0] meta_scan [0:1];     // per line buffer half
    reg [13:0] meta_ma [0:1];
    always @(posedge clk) begin
        ack_s <= {ack_s[1:0], v_ack};
        if (fetch_now && ack_s[2] == v_req) begin
            // counters for this line: line 0 restarts them
            if (fsn == 0) begin
                f_scan = 0;
                f_ma = start;
                f_lin = 0;
            end else begin
                if (f_scan == r9) begin
                    f_scan = 0;
                    f_ma = f_ma + {6'd0, r1};
                end else
                    f_scan = f_scan + 1'b1;
                f_lin = f_lin + (m13 ? 16'd320 : 16'd80);
            end
            v_half <= fsn[0];
            meta_scan[fsn[0]] <= f_scan;
            meta_ma[fsn[0]] <= f_ma;
            if (m13 | m11) begin
                v_base <= 19'h70000;
                v_off <= f_lin;
                v_mask <= 16'hffff;
                v_len <= m13 ? 10'd320 : 10'd80;
            end else if (text) begin
                v_base <= 19'h78000;
                v_off <= {1'b0, f_ma, 1'b0};
                v_mask <= 16'h3fff;
                v_len <= cga_len;
            end else begin
                v_base <= {4'b1111, tandy ? f_scan[1] : 1'b0, f_scan[0], 13'd0};
                v_off <= {2'b00, f_ma[11:0], 1'b0};
                v_mask <= 16'h1fff;
                v_len <= cga_len;
            end
            v_req <= ~v_req;
        end
    end

    // ------------------------------------------------------------------
    // Line buffer
    // ------------------------------------------------------------------
    reg [7:0] lbuf [0:1023];
    reg [7:0] lb_q = 0;
    reg [9:0] lb_raddr;
    always @(posedge mclk) if (lb_we) lbuf[lb_waddr] <= lb_wdata;
    always @(posedge clk) lb_q <= lbuf[lb_raddr];

    // Font ROM
    reg [7:0] font [0:2047];
    initial $readmemh(FONT_FILE, font);
    reg [7:0] font_q = 0;
    reg [10:0] font_addr;
    always @(posedge clk) font_q <= font[font_addr];

    // ------------------------------------------------------------------
    // Pixel pipeline.  Pixels come in groups of 8 clocks (16 for 40-column
    // text).  During group g the line buffer bytes of group g+1 are read
    // (clocks 0-3), the font byte is read (clock 2) and everything is
    // loaded into the display registers on the group's last clock.
    // ------------------------------------------------------------------
    wire       g16   = text40;
    wire [3:0] sub   = g16 ? hc[3:0] : {1'b0, hc[2:0]};
    wire       glast = g16 ? hc[3:0] == 4'hf : hc[2:0] == 3'h7;
    wire [6:0] gcur  = g16 ? {1'b0, hc[9:4]} : hc[9:3];
    wire [6:0] gnext = hc >= 784 ? 7'd0 : gcur + 1'b1;

    // line being shown, and the line the groups are prepared for (the
    // next one at the end of the line)
    wire signed [10:0] sl = dbl ? vd >>> 1 : vd;
    wire line_on = vd >= 0 && sl < $signed({2'b00, src_h});
    wire signed [10:0] pd = hc >= 784 ? vd + 11'sd1 : vd;
    wire signed [10:0] psl = dbl ? pd >>> 1 : pd;
    wire pline_on = pd >= 0 && psl < $signed({2'b00, src_h});
    wire half = psl[0];
    wire [4:0] scan = meta_scan[half];
    wire [13:0] row_ma = meta_ma[half];

    // line buffer byte address of group n
    reg [8:0] gaddr;
    always @(*) begin
        if (m13)                  gaddr = {gnext, 2'b00};
        else if (text || tandy)   gaddr = {1'b0, gnext, 1'b0};
        else                      gaddr = {2'b00, gnext};
        lb_raddr = {half, gaddr + {5'd0, sub[1:0]}};
    end

    reg [7:0] d0 = 0, d1 = 0, d2 = 0, d3 = 0;
    always @(posedge clk) begin
        case (sub)
            4'd1: d0 <= lb_q;
            4'd2: d1 <= lb_q;
            4'd3: d2 <= lb_q;
            4'd4: d3 <= lb_q;
            default: ;
        endcase
    end
    always @(*) font_addr = {d0, scan[2:0]};

    // group fully inside the fetched bytes
    wire [9:0] nbytes = m13 ? 10'd4 : (text || tandy) ? 10'd2 : 10'd1;
    wire [9:0] gend   = (gnext + 1'b1) * nbytes;

    // display registers
    reg [7:0] s0 = 0, s1 = 0, s2 = 0, s3 = 0, sf = 0;
    reg       s_on = 0;
    reg       s_cur = 0;
    always @(posedge clk) begin
        if (glast) begin
            s0 <= d0; s1 <= d1; s2 <= d2; s3 <= d3;
            sf <= scan[4:3] == 2'b00 ? font_q : 8'h00;
            s_on <= pline_on && gend <= v_len_disp && (g16 ? gnext < 40 : gnext < 80);
            s_cur <= text && (row_ma + {7'd0, gnext}) == cursor &&
                     scan >= r10[4:0] && scan <= r11 && r10[6:5] != 2'b01 && frame[3];
        end
    end

    // number of bytes of the lines being shown (the mode's fetch length)
    reg [9:0] v_len_disp;
    always @(*) begin
        if (m13) v_len_disp = 10'd320;
        else if (m11) v_len_disp = 10'd80;
        else v_len_disp = cga_len;
    end

    // pixel colour index
    wire [2:0] px = g16 ? sub[3:1] : sub[2:0];
    reg  [7:0] ci;
    reg  [1:0] c2;
    reg  [3:0] c4;
    reg        bit1;
    always @(*) begin
        ci = 8'd0;
        c2 = 2'd0;
        c4 = 4'd0;
        bit1 = 1'b0;
        if (!s_on) begin
            // border: the CGA overscan colour in text and 320 modes
            ci = (cga && !m640 && line_on) ? {4'd0, color[3:0]} : 8'd0;
        end else if (m13) begin
            case (px[2:1])
                2'd0: ci = s0;
                2'd1: ci = s1;
                2'd2: ci = s2;
                default: ci = s3;
            endcase
        end else if (m11) begin
            ci = s0[3'd7 - px] ? 8'd15 : 8'd0;
        end else if (text) begin
            bit1 = sf[3'd7 - px] | s_cur;
            if (mode[5] && s1[7] && frame[4]) bit1 = 1'b0;  // blinking character
            ci = bit1 ? {4'd0, s1[3:0]} : {4'd0, mode[5] ? 1'b0 : s1[7], s1[6:4]};
        end else if (tandy) begin
            c4 = px[2] ? (px[1] ? s1[3:0] : s1[7:4]) : (px[1] ? s0[3:0] : s0[7:4]);
            ci = {4'd0, c4};
        end else if (m640) begin
            ci = s0[3'd7 - px] ? {4'd0, color[3:0]} : 8'd0;
        end else begin
            case (px[2:1])
                2'd0: c2 = s0[7:6];
                2'd1: c2 = s0[5:4];
                2'd2: c2 = s0[3:2];
                default: c2 = s0[1:0];
            endcase
            if (c2 == 2'd0) ci = {4'd0, color[3:0]};
            else if (mode[2]) ci = {4'd0, color[4], c2 == 2'd1 ? 3'd3 : c2 == 2'd2 ? 3'd4 : 3'd7};
            else ci = {4'd0, color[4], color[5] ? {c2, 1'b1} : {c2, 1'b0}};
        end
    end

    // DAC lookup, then out with the delayed syncs
    reg  [17:0] dac_qb = 0;
    always @(posedge clk) dac_qb <= dac[ci & pel_mask];

    reg [1:0] hs_d = 2'b11, vs_d = 2'b11, bl_d = 2'b11;
    always @(posedge clk) begin
        hs_d <= {hs_d[0], ~(hc >= 656 && hc < 752)};
        vs_d <= {vs_d[0], ~(vc >= 490 && vc < 492)};
        bl_d <= {bl_d[0], hc >= 640 || vc >= 480};
        vid_hsync_n <= hs_d[0];
        vid_vsync_n <= vs_d[0];
        vid_blank <= bl_d[0];
        vid_r <= bl_d[0] ? 8'd0 : {dac_qb[17:12], dac_qb[17:16]};
        vid_g <= bl_d[0] ? 8'd0 : {dac_qb[11:6], dac_qb[11:10]};
        vid_b <= bl_d[0] ? 8'd0 : {dac_qb[5:0], dac_qb[5:4]};
    end

endmodule
