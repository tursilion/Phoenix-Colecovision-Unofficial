// 6522 VIA for the Vectrex.
//
// Everything that steers the beam comes from this chip, so its output timing
// is modelled to the half cycle:
//   PB7 (/RAMP)  low from the end of the T1C-H write, high N+1.5 cycles later
//   CB2 (/BLANK) from the shift register (one bit per two cycles) or the PCR
//   CA2 (/ZERO)  from the PCR
// ce_fall is the end of a CPU cycle (phi2 falls: registers are written, the
// timers count), ce_half its middle (phi2 rises: the timers' flags appear).
// Not modelled (no Vectrex use known): shifting in, T2 counting PB6 pulses,
// port latching, the handshake and pulse modes of CA2/CB2.

`timescale 1ns / 1ps

module via6522
   ( input             clk
   , input             reset
   , input             ce_fall
   , input             ce_half
   , input             cs            // level, for the whole CPU cycle
   , input             we
   , input       [3:0] rs
   , input       [7:0] wd
   , output reg  [7:0] rd
   , input       [7:0] pa_in
   , output      [7:0] pa_out        // undriven bits read as 1
   , output      [7:0] pa_oe
   , input       [7:0] pb_in
   , output      [7:0] pb_out
   , input             ca1
   , output            ca2
   , output            cb2
   , output            irq
   );

reg  [7:0] ora = 0, orb = 0, ddra = 0, ddrb = 0, acr = 0, pcr = 0;
reg [15:0] t1c = 16'hFFFF, t1l = 16'hFFFF, t2c = 16'hFFFF;
reg  [7:0] t2ll = 8'hFF;
reg        t1_armed = 0, t1_under = 0, t1_pb7 = 1;
reg        t2_armed = 0, t2_under = 0;
reg  [7:0] sr = 0;
reg        sr_run = 0, sr_cb1 = 1, sr_out = 0;
reg  [2:0] sr_bit = 0;
reg  [8:0] sr_div = 0;
reg  [6:0] ifr = 0, ier = 0;
reg        ca1_d = 1;

wire       t1_free  = acr[6];
wire       sr_drive = acr[4];                      // the shift-out modes own CB2
wire       sr_phi2  = acr[4:2] == 3'b110;
wire       sr_freer = acr[4:2] == 3'b100;
wire       sr_step  = sr_phi2 | (sr_div == 0);

wire [7:0] pb_drv = {acr[7] ? t1_pb7 : orb[7], orb[6:0]};
wire [7:0] pb_oe  = {ddrb[7] | acr[7], ddrb[6:0]};
assign pa_out = ora | ~ddra;
assign pa_oe  = ddra;
assign pb_out = pb_drv | ~pb_oe;

// 110 = low, 111 = high; as an input the pin floats high
assign ca2 = ~(pcr[3:1] == 3'b110);
assign cb2 = sr_drive ? sr_out : ~(pcr[7:5] == 3'b110);

wire   irq_any = |(ifr & ier);
assign irq = irq_any;

always @* begin
  case (rs)
  4'h0: rd = (pb_drv & pb_oe) | (pb_in & ~pb_oe);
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

always @(posedge clk) begin
  if (reset) begin
    ora <= 0; orb <= 0; ddra <= 0; ddrb <= 0; acr <= 0; pcr <= 0;
    ifr <= 0; ier <= 0;
    t1_armed <= 0; t1_under <= 0; t1_pb7 <= 1;
    t2_armed <= 0; t2_under <= 0;
    sr_run <= 0; sr_cb1 <= 1; sr_out <= 0; sr_bit <= 0;
  end else begin
    if (ce_half) begin
      if (t1_under & t1_armed) begin
        ifr[6] <= 1;
        t1_pb7 <= t1_free ? ~t1_pb7 : 1'b1;
        if (!t1_free) t1_armed <= 0;
      end
      if (t2_under & t2_armed) begin
        ifr[5]   <= 1;
        t2_armed <= 0;
      end
    end

    if (ce_fall) begin
      // Timers
      t1_under <= t1c == 0;
      t1c      <= (t1_under & t1_free) ? t1l : t1c - 1'd1;
      t2_under <= t2c == 0;
      t2c      <= t2c - 1'd1;

      // Shift register, out only: data changes as CB1 falls
      sr_div <= (sr_div == 0) ? {1'b0, t2ll} + 1'd1 : sr_div - 1'd1;
      if (sr_drive & (sr_run | sr_freer) & sr_step) begin
        sr_cb1 <= ~sr_cb1;
        if (sr_cb1) begin
          sr_out <= sr[7];
          sr     <= {sr[6:0], sr[7]};
        end else begin
          sr_bit <= sr_bit + 1'd1;
          if (sr_bit == 3'd7 & ~sr_freer) begin
            sr_run <= 0;
            ifr[2] <= 1;
          end
        end
      end

      ca1_d <= ca1;
      if (ca1 != ca1_d && ca1 == pcr[0]) ifr[1] <= 1;

      // CPU access (last, so that a write wins)
      if (cs) begin
        case (rs)
        4'h0: ifr[4:3] <= 0;
        4'h1: ifr[1:0] <= 0;
        4'hA: begin
          ifr[2] <= 0;
          sr_run <= 1; sr_cb1 <= 1; sr_bit <= 0;
        end
        default: ;
        endcase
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
            t1_under  <= 0;
            t1_armed  <= 1;
            t1_pb7    <= 0;
            ifr[6]    <= 0;
          end
          4'h7: begin
            t1l[15:8] <= wd;
            ifr[6]    <= 0;
          end
          4'h8: t2ll <= wd;
          4'h9: begin
            t2c      <= {wd, t2ll};
            t2_under <= 0;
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
end

endmodule
