// MOS 6581 SID for the TI-99/4A core: the SID Master 99 ("SID Blaster")
// card's chip, write-only.
//
// The C64 core's (c64/rtl/c64_sid.v) in fewer clocks: 25 a cycle at 1MHz.
// The voices' registers are in seven small RAMs, so that a voice has all of
// its own at once, and takes 7 clocks.  sim/sid checks that both give the
// same samples; keep them the same.
//
// The output is filtered for HDMI's 48kHz, and without the 6581's DC.

`timescale 1ns / 1ps

module ti_sid
   ( input             clk                       // 25MHz
   , input             reset                     // hold for 4 clocks or more
   , input             tick                      // once a SID cycle, 25 clocks
   , input             we
   , input       [4:0] a
   , input       [7:0] di
   , output reg signed [15:0] pcm = 0
   );

// ---------------------------------------------------------------------------
// Registers: a voice's seven in a RAM each, the filter's as registers

reg  [1:0] clr = 0;
reg  [1:0] wv;
reg  [2:0] wr;
always @* begin
  if (a < 7)       begin wv = 0; wr = a[2:0]; end
  else if (a < 14) begin wv = 1; wr = a[2:0] - 3'd7; end
  else             begin wv = 2; wr = a[2:0] - 3'd6; end
end
wire       vwe = we && a < 21;
wire [1:0] wa  = reset ? clr : wv;
wire [7:0] wd  = reset ? 8'd0 : di;
reg  [1:0] v = 3;                                // the voice; 3 = done
reg  [7:0] r0 [0:3], r1 [0:3], r2 [0:3], r3 [0:3], r4 [0:3], r5 [0:3], r6 [0:3];
always @(posedge clk) begin
  if (reset || (vwe && wr == 0)) r0[wa] <= wd;
  if (reset || (vwe && wr == 1)) r1[wa] <= wd;
  if (reset || (vwe && wr == 2)) r2[wa] <= wd;
  if (reset || (vwe && wr == 3)) r3[wa] <= wd;
  if (reset || (vwe && wr == 4)) r4[wa] <= wd;
  if (reset || (vwe && wr == 5)) r5[wa] <= wd;
  if (reset || (vwe && wr == 6)) r6[wa] <= wd;
end
wire [15:0] freq = {r1[v], r0[v]};
wire  [7:0] r3q  = r3[v];
wire [11:0] pw   = {r3q[3:0], r2[v]};
wire  [7:0] ctl  = r4[v];
wire  [7:0] ad   = r5[v];
wire  [7:0] sr   = r6[v];

reg [10:0] fc = 0;
reg  [7:0] resfilt = 0, modevol = 0;
always @(posedge clk) begin
  clr <= clr + 1'd1;
  if (reset) begin
    fc <= 0; resfilt <= 0; modevol <= 0;
  end else if (we)
    case (a)
    5'h15: fc[2:0]  <= di[2:0];
    5'h16: fc[10:3] <= di;
    5'h17: resfilt  <= di;
    5'h18: modevol  <= di;
    default: ;
    endcase
end

// ---------------------------------------------------------------------------
// Voices

localparam E_ATT = 2'd0, E_DEC = 2'd1, E_REL = 2'd2;

// {acc, lfsr, env, rate, exp, state, gate, hold}
localparam SW = 24 + 23 + 8 + 15 + 5 + 2 + 1 + 1;
localparam [SW-1:0] SINIT = {24'd0, 23'h7FFFF8, 8'd0, 15'd0, 5'd0, E_REL, 1'b0, 1'b1};
reg [SW-1:0] v0 = SINIT, v1 = SINIT, v2 = SINIT;

reg  [23:0] acc = 0;
reg  [22:0] lfsr = 0;
reg   [7:0] env = 0;
reg  [14:0] rate = 0;
reg   [4:0] exp = 0;
reg   [1:0] st = 0;
reg         gate = 0, hold = 0;

reg   [2:0] s = 0;
reg         src_msb = 0, src_rise = 0;            // the voice before this one
reg         msb_d = 0;
reg  [11:0] wave = 0;
reg signed [12:0] ampa = 0;
reg signed  [8:0] ampb = 0;
reg signed [21:0] ampp = 0;
// (19 bits: three loud voices with their offset add up to 153,000)
reg signed [18:0] sumf = 0, sumd = 0, fin = 0, fdir = 0;

function [14:0] period(input [3:0] n);
  case (n)
  4'd0: period = 15'd8;        4'd1: period = 15'd31;
  4'd2: period = 15'd62;       4'd3: period = 15'd94;
  4'd4: period = 15'd148;      4'd5: period = 15'd219;
  4'd6: period = 15'd266;      4'd7: period = 15'd312;
  4'd8: period = 15'd391;      4'd9: period = 15'd976;
  4'd10: period = 15'd1953;    4'd11: period = 15'd3125;
  4'd12: period = 15'd3906;    4'd13: period = 15'd11719;
  4'd14: period = 15'd19531;   default: period = 15'd31250;
  endcase
endfunction

// The decay and release get slower as the envelope falls
wire [4:0] exp_n = (env >= 8'h5E) ? 5'd0 : (env >= 8'h37) ? 5'd1 : (env >= 8'h1B) ? 5'd3 :
                   (env >= 8'h0F) ? 5'd7 : (env >= 8'h07) ? 5'd15 : 5'd29;
reg [14:0] per = 0;
wire       rate_hit = rate == per;

wire [23:0] acc_n = acc + freq;
wire [11:0] w_tri = {acc[22:12] ^ {11{acc[23] ^ (ctl[2] & src_msb)}}, 1'b0};
wire [11:0] w_saw = acc[23:12];
wire [11:0] w_pul = {12{(acc[23:12] >= pw) | ctl[3]}};
wire [11:0] w_noi = {lfsr[20], lfsr[18], lfsr[14], lfsr[11], lfsr[9], lfsr[5], lfsr[2], lfsr[0], 4'd0};

always @(posedge clk) begin
  ampp <= ampa * ampb;
  if (tick) begin
    v    <= 0;
    s    <= 0;
    // The sums of the last cycle go to the filter
    fin  <= sumf;
    fdir <= sumd;
    sumf <= 0;
    sumd <= 0;
  end else if (v != 2'd3) begin
    s <= s + 1'd1;
    case (s)
    3'd0: {acc, lfsr, env, rate, exp, st, gate, hold} <= v0;
    3'd1: begin
      msb_d <= acc[23];
      acc   <= ctl[3] ? 24'd0 : acc_n;
      if (ctl[3])
        lfsr <= 23'h7FFFFF;
      else if (acc_n[19] & ~acc[19])
        lfsr <= {lfsr[21:0], lfsr[22] ^ lfsr[17]};
      if (ctl[0] != gate) begin
        gate <= ctl[0];
        st   <= ctl[0] ? E_ATT : E_REL;
        if (ctl[0]) hold <= 0;
      end
    end
    3'd2: begin
      per <= period(st == E_ATT ? ad[7:4] : st == E_DEC ? ad[3:0] : sr[3:0]);
      src_rise <= acc[23] & ~msb_d;               // for the next voice, before its sync
      if (ctl[1] && src_rise) acc <= 0;
    end
    3'd3: begin
      // Envelope.  The rate counter runs on to its end when the new rate is
      // below it (the "ADSR bug").
      rate <= rate_hit ? 15'd0 : rate + 1'd1;
      if (rate_hit) begin
        exp <= exp + 1'd1;
        if (st == E_ATT || exp == exp_n) begin
          exp <= 0;
          if (!hold)
            case (st)
            E_ATT: begin
              env <= env + 1'd1;
              if (env == 8'hFE) st <= E_DEC;
            end
            E_DEC: if (env != {sr[7:4], sr[7:4]}) begin
              env <= env - 1'd1;
              if (env == 8'd1) hold <= 1;
            end
            default: begin
              env <= env - 1'd1;
              if (env <= 8'd1) begin hold <= 1; env <= 0; end
            end
            endcase
        end
      end
      wave <= (ctl[7:4] == 4'd0) ? 12'h800 :
              ({12{~ctl[4]}} | w_tri) & ({12{~ctl[5]}} | w_saw) &
              ({12{~ctl[6]}} | w_pul) & ({12{~ctl[7]}} | w_noi);
    end
    3'd4: begin
      ampa <= $signed({1'b0, wave}) - 13'sd896;
      ampb <= $signed({1'b0, env});
    end
    3'd6: begin
      if (resfilt[v])                 sumf <= sumf + (ampp >>> 4);
      else if (v != 2 || !modevol[7]) sumd <= sumd + (ampp >>> 4);
      src_msb <= acc[23];
      v0 <= v1;
      v1 <= v2;
      v2 <= {acc, lfsr, env, rate, exp, st, gate, hold};
      v  <= v + 1'd1;
      s  <= 0;
    end
    default: ;
    endcase
  end
  if (reset) begin
    v0 <= SINIT; v1 <= SINIT; v2 <= SINIT;
    v  <= 3;
    src_msb <= 0; src_rise <= 0;
  end
end

// ---------------------------------------------------------------------------
// Filter: w = 2 pi fc / 1MHz (16 fraction bits), q = 1/Q (8 fraction bits)

(* ram_style = "block" *)
reg  [12:0] cutoff [0:511];
initial $readmemh("ti_sidfc.hex", cutoff);
reg  [12:0] w = 0;
always @(posedge clk) w <= cutoff[fc[10:2]];

reg [8:0] q;
always @* begin
  case (resfilt[7:4])
  4'd0: q = 9'd362;  4'd1: q = 9'd332;  4'd2: q = 9'd304;  4'd3: q = 9'd279;
  4'd4: q = 9'd256;  4'd5: q = 9'd235;  4'd6: q = 9'd215;  4'd7: q = 9'd197;
  4'd8: q = 9'd181;  4'd9: q = 9'd166;  4'd10: q = 9'd152; 4'd11: q = 9'd140;
  4'd12: q = 9'd128; 4'd13: q = 9'd117; 4'd14: q = 9'd108; default: q = 9'd99;
  endcase
end

reg signed [15:0] audio /*verilator public_flat_rd*/ = 0;
reg signed [31:0] bp = 0, lp = 0;                 // 10 fraction bits
reg signed [21:0] hp = 0;
wire signed [17:0] bp18 = bp[29:12];
wire signed [17:0] hp18 = (hp[21:19] == {3{hp[19]}}) ? hp[19:2] : {hp[21], {17{~hp[21]}}};
reg  [3:0] f = 15;
reg signed [17:0] ma = 0;
reg signed [13:0] mb = 0;
reg signed [31:0] mp = 0;
reg signed [21:0] mix = 0;

function signed [17:0] sat18(input signed [21:0] x);
  sat18 = (x > 22'sd131071) ? 18'sd131071 : (x < -22'sd131072) ? -18'sd131072 : x[17:0];
endfunction

always @(posedge clk) begin
  mp <= ma * mb;
  if (f != 15) f <= f + 1'd1;
  case (f)
  4'd1: begin ma <= bp18; mb <= {5'd0, q}; end
  4'd2: begin ma <= bp18; mb <= {1'b0, w}; end
  4'd3: hp <= fin - $signed(lp[31:10]) - $signed(mp[27:6]);
  4'd4: begin lp <= lp + (mp >>> 4); ma <= hp18; mb <= {1'b0, w}; end
  4'd6: bp <= bp + (mp >>> 4);
  // the volume register also moves the output's level, which programs use
  // to play samples
  4'd7: mix <= fdir + 22'sd24000 + (modevol[4] ? $signed(lp[31:10]) : 22'sd0);
  4'd8: mix <= mix + (modevol[5] ? $signed(bp[31:10]) : 22'sd0);
  4'd9: mix <= mix + (modevol[6] ? hp : 22'sd0);
  4'd10: begin ma <= sat18(mix >>> 1); mb <= {10'd0, modevol[3:0]}; end
  4'd12: audio <= mp[21:6];
  default: ;
  endcase
  if (tick) f <= 0;
  if (reset) begin
    bp <= 0; lp <= 0; hp <= 0; audio <= 0;
  end
end

// ---------------------------------------------------------------------------
// Two low-pass stages at about 15kHz, then the DC is taken out

reg         [4:0] adiv = 0;
reg signed [23:0] l1 = 0, l2 = 0;
reg signed [35:0] ldc = 0;
wire signed [23:0] ax = $signed({audio, 1'b0});
wire signed [23:0] ay = l2 - ldc[35:12];
always @(posedge clk) begin
  adiv <= adiv + 1'd1;
  if (adiv == 0) begin
    l1  <= l1 + ((ax - l1) >>> 3);
    l2  <= l2 + ((l1 - l2) >>> 3);
    ldc <= ldc + $signed({{12{l2[23]}}, l2}) - (ldc >>> 12);
    pcm <= (ay > 24'sd32767) ? 16'h7FFF : (ay < -24'sd32768) ? 16'h8000 : ay[15:0];
  end
end

endmodule
