// MOS 6526 CIA for the Phoenix C64 core.
//
// Each C64 cycle has two strobes: phi, before phi2's end, when the timers
// count and the interrupts change, and tick, phi2's end, when a register
// access happens.  A started timer counts after two cycles, a forced load
// takes effect in the second one, and at an underflow the counter reloads
// and skips a count.
//
// The serial port only sends (nothing is connected to it): it shifts with
// timer A and gives its interrupt after eight bits.

`timescale 1ns / 1ps

module c64_cia_timer
   ( input             clk, phi, tick, reset
   , input             start_we, start_d          // control register written
   , input             oneshot, fload             // fload: with start_we
   , input             lo_we, hi_we
   , input       [7:0] d
   , input             count                      // what it counts, at phi
   , output reg        start = 0
   , output reg [15:0] cnt = 16'hFFFF
   , output            uf
   );

reg [15:0] latch = 16'hFFFF;
reg count2 = 0, count3 = 0, load0 = 0, load1 = 0, one0 = 0;

wire [15:0] cnt1 = cnt - count3;
assign uf = count2 && cnt1 == 16'd0;

always @(posedge clk)
  if (reset) begin
    latch  <= 16'hFFFF;
    cnt    <= 16'hFFFF;
    start  <= 0;
    count2 <= 0;
    count3 <= 0;
    load0  <= 0;
    load1  <= 0;
    one0   <= 0;
  end else begin
    if (phi) begin
      one0   <= oneshot;
      load0  <= 0;
      load1  <= load0;
      count2 <= start & count;
      count3 <= count2;
      cnt    <= cnt1;
      if (uf || load1) begin
        cnt    <= latch;
        count3 <= 0;
      end
      if (uf && (oneshot | one0)) begin
        start  <= 0;
        count2 <= 0;
      end
    end
    if (tick) begin
      if (start_we) begin
        start <= start_d;
        load0 <= fload;
      end
      if (lo_we) begin
        latch[7:0] <= d;
        if (uf) cnt <= {latch[15:8], d};
      end
      if (hi_we) begin
        latch[15:8] <= d;
        if (!start) begin
          cnt    <= {d, latch[7:0]};
          count3 <= 0;
        end
      end
    end
  end

endmodule


module c64_cia
   ( input             clk
   , input             reset
   , input             phi, tick
   , input             cs, we
   , input       [3:0] a
   , input       [7:0] di
   , output reg  [7:0] dout
   , input       [7:0] pa_i, pb_i                 // the pins
   , output      [7:0] pa_o, pb_o                 // 1 where not driven low
   , input             flag_n
   , input             tod_in                     // a pulse at 50 or 60Hz
   , output reg        irq = 0
   );

wire wr = cs & we & tick;
wire rd = cs & ~we & tick;

reg [7:0] pra = 0, prb = 0, ddra = 0, ddrb = 0;
reg [7:0] cra = 0, crb = 0;                       // bit 0 is in the timers
wire sta, stb, ufa, ufb;
wire [15:0] ta, tb;

c64_cia_timer tmra
  ( .clk(clk), .phi(phi), .tick(tick), .reset(reset)
  , .start_we(cs && we && a == 4'hE), .start_d(di[0]), .oneshot(cra[3]), .fload(di[4])
  , .lo_we(cs && we && a == 4'h4), .hi_we(cs && we && a == 4'h5), .d(di)
  , .count(~cra[5]), .start(sta), .cnt(ta), .uf(ufa) );

c64_cia_timer tmrb
  ( .clk(clk), .phi(phi), .tick(tick), .reset(reset)
  , .start_we(cs && we && a == 4'hF), .start_d(di[0]), .oneshot(crb[3]), .fload(di[4])
  , .lo_we(cs && we && a == 4'h6), .hi_we(cs && we && a == 4'h7), .d(di)
  , .count(crb[6] ? ufa : ~crb[5]), .start(stb), .cnt(tb), .uf(ufb) );

// Timer outputs on port B
reg tga = 0, tgb = 0, pla = 0, plb = 0;
wire pb6 = cra[2] ? tga : pla;
wire pb7 = crb[2] ? tgb : plb;
wire [7:0] pbd = {crb[1] ? pb7 : prb[7] | ~ddrb[7], cra[1] ? pb6 : prb[6] | ~ddrb[6], prb[5:0] | ~ddrb[5:0]};
assign pa_o = pra | ~ddra;
assign pb_o = pbd;

// Time of day, BCD
reg  [3:0] t10 = 0;
reg  [6:0] ts = 0, tm = 0;
reg  [5:0] th = 6'h01;                            // bit 5 = PM
reg [23:0] tl = 0, al = 0;                        // latch, alarm
reg        tlatched = 0, trun = 0, tsync = 0, alm_d = 0;
reg  [2:0] tdiv = 0;
wire [23:0] tnow = {th[5], 1'b0, 1'b0, th[4:0], 1'b0, tm, 1'b0, ts};
wire [31:0] tod_r = tlatched ? {tl, t10l, 4'd0} : {tnow, t10, 4'd0};
reg  [3:0] t10l = 0, al10 = 0;
wire       alm = {tnow, t10} == {al, al10};

// Serial port
reg  [7:0] sdr = 0;
reg  [3:0] sbits = 0;                             // bits left to send
reg        sfull = 0, shalf = 0;

// Interrupts
reg  [4:0] icr = 0, imr = 0, imr2 = 0;     // the mask counts a cycle later
reg        flag_d = 1, sp_int = 0, icr_rd = 0, tbint = 0;
wire [4:0] ev = {flag_d & ~flag_n, sp_int, alm & ~alm_d, ufb, ufa};

always @* begin
  case (a)
  4'h0: dout = pa_i & pa_o;
  4'h1: dout = {crb[1] ? pb7 : pb_i[7] & pbd[7], cra[1] ? pb6 : pb_i[6] & pbd[6], pb_i[5:0] & pbd[5:0]};
  4'h2: dout = ddra;
  4'h3: dout = ddrb;
  4'h4: dout = ta[7:0];
  4'h5: dout = ta[15:8];
  4'h6: dout = tb[7:0];
  4'h7: dout = tb[15:8];
  4'h8: dout = {4'd0, tod_r[7:4]};
  4'h9: dout = tod_r[15:8];
  4'hA: dout = tod_r[23:16];
  4'hB: dout = tod_r[31:24];
  4'hC: dout = sdr;
  4'hD: dout = {irq, 2'b00, icr};
  4'hE: dout = {cra[7:5], 1'b0, cra[3:1], sta};
  default: dout = {crb[7:5], 1'b0, crb[3:1], stb};
  endcase
end

always @(posedge clk)
  if (reset) begin
    pra <= 0; prb <= 0; ddra <= 0; ddrb <= 0; cra <= 0; crb <= 0;
    icr <= 0; imr <= 0; imr2 <= 0; irq <= 0; icr_rd <= 0; tbint <= 0;
    tga <= 0; tgb <= 0; pla <= 0; plb <= 0;
    sdr <= 0; sbits <= 0; sfull <= 0; shalf <= 0; sp_int <= 0;
    t10 <= 0; ts <= 0; tm <= 0; th <= 6'h01; al <= 0; al10 <= 0;
    trun <= 0; tlatched <= 0; tdiv <= 0;
    flag_d <= 1; alm_d <= 1;
  end else begin
    if (tod_in) tsync <= 1;
    if (phi) begin
      // Interrupts: the line follows the flag a cycle later (6526)
      flag_d <= flag_n;
      alm_d  <= alm;
      sp_int <= 0;
      icr    <= (icr_rd ? 5'd0 : icr) | ev;
      tbint  <= (tbint & ~icr_rd) | ufb;
      if (icr_rd) icr[1] <= 0;                    // the 6526's timer B bug
      if (|({icr[4:2], tbint, icr[0]} & imr2)) irq <= 1;
      if (icr_rd) irq <= 0;
      icr_rd <= 0;
      imr2   <= imr;

      pla <= ufa;
      plb <= ufb;
      if (ufa) tga <= ~tga;
      if (ufb) tgb <= ~tgb;

      // Serial port out: a bit takes two underflows
      if (cra[6]) begin
        if (ufa) begin
          if (sbits != 0) begin
            shalf <= ~shalf;
            if (shalf) begin
              sbits <= sbits - 1'd1;
              if (sbits == 4'd1) begin
                sp_int <= 1;
                if (sfull) begin sbits <= 4'd8; sfull <= 0; end
              end
            end
          end else if (sfull) begin
            sbits <= 4'd8;
            sfull <= 0;
            shalf <= 0;
          end
        end
      end else begin
        sbits <= 0; sfull <= 0; shalf <= 0;
      end

      // Time of day
      if (tsync) begin
        tsync <= 0;
        if (trun) begin
          if (tdiv >= (cra[7] ? 3'd4 : 3'd5)) begin
            tdiv <= 0;
            t10  <= t10 + 1'd1;
            if (t10 == 4'd9) begin
              t10     <= 0;
              ts[3:0] <= ts[3:0] + 1'd1;
              if (ts[3:0] == 4'd9) begin
                ts[3:0] <= 0;
                ts[6:4] <= ts[6:4] + 1'd1;
                if (ts[6:4] == 3'd5) begin
                  ts[6:4] <= 0;
                  tm[3:0] <= tm[3:0] + 1'd1;
                  if (tm[3:0] == 4'd9) begin
                    tm[3:0] <= 0;
                    tm[6:4] <= tm[6:4] + 1'd1;
                    if (tm[6:4] == 3'd5) begin
                      tm[6:4] <= 0;
                      if (th[4:0] == 5'h12)      th[4:0] <= 5'h01;
                      else if (th[3:0] == 4'd9)  th[4:0] <= 5'h10;
                      else                       th[3:0] <= th[3:0] + 1'd1;
                      if (th[4:0] == 5'h11)      th[5] <= ~th[5];
                    end
                  end
                end
              end
            end
          end else
            tdiv <= tdiv + 1'd1;
        end
      end
    end
    if (tick) begin
      if (rd && a == 4'hD) icr_rd <= 1;
      if (rd && a == 4'hB && !tlatched) begin
        tlatched <= 1; tl <= tnow; t10l <= t10;
      end
      if (rd && a == 4'h8) tlatched <= 0;

      if (wr)
        case (a)
        4'h0: pra <= di;
        4'h1: prb <= di;
        4'h2: ddra <= di;
        4'h3: ddrb <= di;
        4'h8: if (crb[7]) al10 <= di[3:0]; else begin t10 <= di[3:0]; trun <= 1; tdiv <= 0; end
        4'h9: if (crb[7]) al[7:0] <= {1'b0, di[6:0]}; else ts <= di[6:0];
        4'hA: if (crb[7]) al[15:8] <= {1'b0, di[6:0]}; else tm <= di[6:0];
        4'hB: if (crb[7]) al[23:16] <= {di[7], 2'b00, di[4:0]};
              else begin
                th   <= {di[7] ^ (di[4:0] == 5'h12), di[4:0]};
                trun <= 0;
              end
        4'hC: begin sdr <= di; sfull <= 1; end
        4'hD: imr <= di[7] ? imr | di[4:0] : imr & ~di[4:0];
        4'hE: begin cra <= di; if (di[0] & ~sta) tga <= 1; end
        4'hF: begin crb <= di; if (di[0] & ~stb) tgb <= 1; end
        default: ;
        endcase
    end
  end

endmodule
