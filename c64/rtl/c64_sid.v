// MOS 6581 / 8580 SID for the Phoenix C64 core.
//
// One set of logic does the three voices in turn in every C64 cycle (at
// least 50 clocks): their registers are in a small RAM, their state in a ring
// of registers that turns once a voice.  The filter, the usual two-integrator
// loop, runs beside it with its own multiplier, a cycle behind.
//
// Not exact: combined waveforms are the AND of their parts (the real chips'
// depend on analogue effects), and the 6581's cutoff curve is an average one.

`timescale 1ns / 1ps

module c64_sid
   ( input             clk
   , input             reset                     // hold for 32 clocks or more
   , input             tick                      // once a C64 cycle
   , input             cs, we                    // with tick
   , input       [4:0] a
   , input       [7:0] di
   , output reg  [7:0] dout
   , input             m8580
   , output reg signed [15:0] audio = 0
   );

// ---------------------------------------------------------------------------
// Registers: the voices' in a RAM, the filter's as registers

reg  [7:0] regs [0:31];
reg  [4:0] clr = 0;
reg  [4:0] ra;
wire       rwe = reset | (tick & cs & we);
wire [4:0] rwa = reset ? clr : a;
wire [7:0] rwd = reset ? 8'd0 : di;
wire [7:0] rq  = regs[ra];
always @(posedge clk) if (rwe) regs[rwa] <= rwd;

reg [10:0] fc = 0;
reg  [7:0] resfilt = 0, modevol = 0;
reg  [7:0] osc3 = 0, env3 = 0, bus = 0;

always @(posedge clk) begin
  clr <= clr + 1'd1;
  if (reset) begin
    fc <= 0; resfilt <= 0; modevol <= 0; bus <= 0;
  end else if (tick && cs) begin
    if (we) begin
      bus <= di;
      case (a)
      5'h15: fc[2:0]  <= di[2:0];
      5'h16: fc[10:3] <= di;
      5'h17: resfilt  <= di;
      5'h18: modevol  <= di;
      default: ;
      endcase
    end
  end
end

always @* begin
  case (a)
  5'h19, 5'h1A: dout = 8'hFF;                    // no paddles
  5'h1B: dout = osc3;
  5'h1C: dout = env3;
  default: dout = bus;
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

reg  [15:0] freq = 0;
reg  [11:0] pw = 0;
reg   [7:0] ctl = 0, ad = 0, sr = 0;

reg   [1:0] v = 3;                                // 3 = done
reg   [3:0] s = 0;
reg         src_msb = 0, src_rise = 0;            // the voice before this one
reg         msb_d = 0;
reg  [11:0] wave = 0;
reg signed [12:0] ampa = 0;
reg signed  [8:0] ampb = 0;
reg signed [21:0] ampp = 0;
// (19 bits: three loud voices of the 6581, with its offset, add up to 153,000)
reg signed [18:0] sumf = 0, sumd = 0, fin = 0, fdir = 0;

wire [4:0] base = (v == 0) ? 5'd0 : (v == 1) ? 5'd7 : 5'd14;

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
    4'd0: begin {acc, lfsr, env, rate, exp, st, gate, hold} <= v0; ra <= base; end
    4'd1: begin freq[7:0]  <= rq; ra <= ra + 1'd1; end
    4'd2: begin freq[15:8] <= rq; ra <= ra + 1'd1; end
    4'd3: begin pw[7:0]    <= rq; ra <= ra + 1'd1; end
    4'd4: begin pw[11:8]   <= rq[3:0]; ra <= ra + 1'd1; end
    4'd5: begin ctl <= rq; ra <= ra + 1'd1; end
    4'd6: begin ad  <= rq; ra <= ra + 1'd1; end
    4'd7: begin
      sr    <= rq;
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
    4'd8: begin
      per <= period(st == E_ATT ? ad[7:4] : st == E_DEC ? ad[3:0] : sr[3:0]);
      src_rise <= acc[23] & ~msb_d;               // for the next voice, before its sync
      if (ctl[1] && src_rise) acc <= 0;
    end
    4'd9: begin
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
    4'd10: begin
      ampa <= $signed({1'b0, wave}) - (m8580 ? 13'sd2048 : 13'sd896);
      ampb <= $signed({1'b0, env});
      if (v == 2) begin
        osc3 <= wave[11:4];
        env3 <= env;
      end
    end
    4'd12: begin
      if (resfilt[v])                sumf <= sumf + (ampp >>> 4);
      else if (v != 2 || !modevol[7]) sumd <= sumd + (ampp >>> 4);
    end
    4'd13: begin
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

reg  [12:0] cutoff [0:1023];
initial $readmemh("c64_sidfc.hex", cutoff);
reg  [12:0] w = 0;
always @(posedge clk) w <= cutoff[{m8580, fc[10:2]}];

reg [8:0] q;
always @* begin
  case (resfilt[7:4])
  4'd0: q = 9'd362;  4'd1: q = 9'd332;  4'd2: q = 9'd304;  4'd3: q = 9'd279;
  4'd4: q = 9'd256;  4'd5: q = 9'd235;  4'd6: q = 9'd215;  4'd7: q = 9'd197;
  4'd8: q = 9'd181;  4'd9: q = 9'd166;  4'd10: q = 9'd152; 4'd11: q = 9'd140;
  4'd12: q = 9'd128; 4'd13: q = 9'd117; 4'd14: q = 9'd108; default: q = 9'd99;
  endcase
end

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
  // to play samples; the 6581's level is much bigger
  4'd7: mix <= fdir + (m8580 ? 22'sd1500 : 22'sd24000) + (modevol[4] ? $signed(lp[31:10]) : 22'sd0);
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

endmodule
