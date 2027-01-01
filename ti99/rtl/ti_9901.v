// The TI-99/4A's TMS9901: the interrupts, the timer and the I/O pins that
// the console uses.  The timer's behaviour follows Classic99's.

`timescale 1ns / 1ps

module ti_9901
   ( input             clk
   , input             reset
   , input             tick          // 3MHz
   , input       [4:0] bit_a         // CRU bit
   , input             we            // one clock: d is written
   , input             re            // one clock: q is read
   , input             d
   , output reg        q
   , input             vdp_int_n     // INT2
   , input       [7:0] rows          // INT3-INT10
   , output reg  [2:0] col = 3'b111  // P2-P4
   , output reg        alpha_n = 1   // P5
   , output            int_req
   );

   reg         mode = 0;             // 1: clock mode
   reg   [3:1] mask = 0;
   reg         treq = 0;
   reg   [5:0] pre = 0;
   reg  [13:0] load = 0, dec = 0, rdr = 0;
   assign      int_req = (treq && mask[3]) || (!vdp_int_n && mask[2]);

   // What was last written to P0-P15 reads back.  It is in LUT RAM, so a
   // reset takes 16 clocks: all 1 but P9 (cassette out), as in Classic99.
   // P11 is the cassette input: always 1, writes are lost.
   (* ram_style = "distributed" *)
   reg         pins [0:15];
   reg   [4:0] clr = 0;              // the pin to be reset, 16: done
   wire        pin_we = we && bit_a[4] && bit_a[3:0] != 4'd11;
   wire  [3:0] pin_wa = clr[4] ? bit_a[3:0] : clr[3:0];
   always @(posedge clk)
     if (!clr[4] || pin_we) pins[pin_wa] <= clr[4] ? d : clr[3:0] != 4'd9;

   reg  [13:0] nload;
   always @* begin
      nload = load;
      nload[bit_a[3:0] - 4'd1] = d;
   end

   always @*
     if (bit_a[4])            q = pins[bit_a[3:0]];
     else if (bit_a == 0)     q = mode;
     else if (mode)           q = bit_a == 15 ? int_req : rdr[bit_a[3:0] - 4'd1];
     else if (bit_a == 2)     q = vdp_int_n;
     else if (bit_a >= 3 && bit_a <= 10) q = rows[bit_a[2:0] - 3'd3];
     else                     q = 1;

   always @(posedge clk) begin
      if (tick) begin
         pre <= pre + 6'd1;
         if (pre == 6'h3F && dec != 0) begin
            dec <= dec - 14'd1;
            if (dec == 1) begin dec <= load; treq <= 1; end
         end
      end
      if (!mode) rdr <= dec;
      if (!clr[4]) clr <= clr + 5'd1;

      // Reading a pin leaves the clock mode, too
      if (re && bit_a[4]) begin
         mode <= 0;
         if (mode) pre <= 0;
      end

      if (we) begin
         if (bit_a[4]) begin
            mode <= 0;
            if (mode) pre <= 0;
            case (bit_a[3:0])
              4'd2: col[0] <= d;
              4'd3: col[1] <= d;
              4'd4: col[2] <= d;
              4'd5: alpha_n <= d;
              default: ;
            endcase
         end else if (bit_a == 0) begin
            mode <= d;
            if (mode && !d) pre <= 0;
         end else if (mode) begin
            if (bit_a != 15) begin
               load <= nload;
               if (nload != 0) begin dec <= nload; pre <= 0; end
            end else if (!d) begin           // RST2
               mode <= 0;
               mask <= 0;
               col <= 3'b111;
               alpha_n <= 1;
               clr <= 0;
            end
         end else begin
            if (bit_a <= 3) mask[bit_a[1:0]] <= d;
            if (bit_a == 3) treq <= 0;
         end
      end
      if (reset) begin
         mode <= 0; mask <= 0; treq <= 0; load <= 0; dec <= 0;
         col <= 3'b111; alpha_n <= 1; clr <= 0;
      end
   end
endmodule
