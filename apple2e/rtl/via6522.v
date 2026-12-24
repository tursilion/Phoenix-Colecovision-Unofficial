// 6522 VIA, the parts a Mockingboard uses: the two ports, timer 1 (one
// shot or free running), timer 2 (one shot) and the interrupt registers.
// No shift register, no handshake lines (CA/CB).  The timers count CPU
// cycles (tick); a free-running timer 1 has a period of latch + 2 cycles,
// as on the real chip.

`timescale 1ns / 1ps

module via6522
   ( input             clk
   , input             reset
   , input             tick          // one CPU cycle (phi2)
   , input             cs            // one clock per CPU access
   , input             we
   , input       [3:0] rs
   , input       [7:0] wd
   , output reg  [7:0] rd            // valid with cs (before the access's effects)
   , input       [7:0] pa_in
   , output      [7:0] pa_out
   , output      [7:0] pb_out
   , output            irq
   );

reg  [7:0] ora = 0, orb = 0, ddra = 0, ddrb = 0;
reg [15:0] t1c = 16'hFFFF, t1l = 16'hFFFF, t2c = 16'hFFFF;
reg  [7:0] t2ll = 8'hFF;
reg        t1_armed = 0, t1_reload = 0, t2_armed = 0;
reg  [7:0] sr = 0, acr = 0, pcr = 0;
reg  [6:0] ifr = 0, ier = 0;

assign pa_out = (ora & ddra) | ~ddra;
assign pb_out = (orb & ddrb) | ~ddrb;
wire   irq_any = |(ifr & ier);
assign irq = irq_any;

always @* begin
  case (rs)
  4'h0: rd = (orb & ddrb) | ~ddrb;
  4'h1, 4'hF: rd = (ora & ddra) | (pa_in & ~ddra);
  4'h2: rd = ddrb;
  4'h3: rd = ddra;
  4'h4: rd = t1c[7:0];
  4'h5: rd = t1c[15:8];
  4'h6: rd = t1l[7:0];
  4'h7: rd = t1l[15:8];
  4'h8: rd = t2c[7:0];
  4'h9: rd = t2c[15:8];
  4'hA: rd = sr;
  4'hB: rd = acr;
  4'hC: rd = pcr;
  4'hD: rd = {irq_any, ifr};
  default: rd = {1'b1, ier};
  endcase
end

wire t1_free = acr[6];

always @(posedge clk) begin
  if (reset) begin
    ora <= 0; orb <= 0; ddra <= 0; ddrb <= 0;
    acr <= 0; pcr <= 0; ifr <= 0; ier <= 0;
    t1_armed <= 0; t1_reload <= 0; t2_armed <= 0;
  end else begin
    // Timers
    if (tick) begin
      if (t1_reload) begin
        t1c <= t1l;
        t1_reload <= 0;
      end else if (t1c == 16'd0) begin
        t1c <= 16'hFFFF;
        if (t1_armed) begin
          ifr[6] <= 1;
          if (!t1_free) t1_armed <= 0;
        end
        if (t1_free) t1_reload <= 1;
      end else
        t1c <= t1c - 1'd1;

      if (t2c == 16'd0 && t2_armed) begin
        ifr[5]   <= 1;
        t2_armed <= 0;
      end
      t2c <= t2c - 1'd1;
    end

    // CPU access (after the timers, so a load wins)
    if (cs) begin
      if (we)
        case (rs)
        4'h0: orb <= wd;
        4'h1, 4'hF: ora <= wd;
        4'h2: ddrb <= wd;
        4'h3: ddra <= wd;
        4'h4, 4'h6: t1l[7:0] <= wd;
        4'h5: begin
          t1l[15:8] <= wd;
          t1c       <= {wd, t1l[7:0]};
          t1_reload <= 0;
          t1_armed  <= 1;
          ifr[6]    <= 0;
        end
        4'h7: begin
          t1l[15:8] <= wd;
          ifr[6]    <= 0;
        end
        4'h8: t2ll <= wd;
        4'h9: begin
          t2c      <= {wd, t2ll};
          t2_armed <= 1;
          ifr[5]   <= 0;
        end
        4'hA: sr  <= wd;
        4'hB: acr <= wd;
        4'hC: pcr <= wd;
        4'hD: ifr <= ifr & ~wd[6:0];
        4'hE: ier <= wd[7] ? (ier | wd[6:0]) : (ier & ~wd[6:0]);
        endcase
      else
        case (rs)
        4'h4: ifr[6] <= 0;
        4'h8: ifr[5] <= 0;
        default: ;
        endcase
    end
  end
end

endmodule
