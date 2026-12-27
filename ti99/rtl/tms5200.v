// TMS5200 (CD2501E) speech synthesizer for the Phoenix TI-99/4A core.
//
// Written for this project.  Its samples are checked against the BSD
// licensed MAME model as ported to Classic99 (sim/speech).  Only one thing
// differs on purpose: MAME's model starts to talk one frame early
// (FAST_START_HACK); this follows the patent, as the real chip.
//
// Everything runs from one sequencer, so one multiplier, one adder and
// two small RAMs do.  A sample takes about 100 of the 3125 clocks.
//
// Host: pulse wr or rd for one clock and hold the CPU while ready is low;
// dout is valid when it is high again.  The hold every access has on the
// real machine (48 CPU cycles for a read, 64 for a write, measured) is the
// job of the logic around this; ready only adds to it: a full FIFO, or a
// byte that is on its way from the ROM.  Bit 7 is the TI's D0.
// Speech ROM: rom_req stays up until rom_ack, however long that takes.

`timescale 1ns / 1ps

module tms5200
  ( input             clk
  , input             reset
  , input             tick              // 8kHz, one clock
  , input             wr
  , input             rd
  , input       [7:0] din
  , output reg  [7:0] dout = 0
  , output            ready
  , output reg        rom_req = 0
  , output     [17:0] rom_addr
  , input             rom_ack
  , input       [7:0] rom_data          // bit 7 is spoken first
  , output reg signed [7:0] sample = 0
  );

   // ---- host side -------------------------------------------------------
   reg       wpend = 0, rpend = 0, has = 0;
   reg [7:0] wlatch = 0;
   reg [6:4] cmd = 0;
   reg [3:0] cmdn = 0;
   assign ready = !wpend && !rpend;

   reg [7:0] fifo [0:15];
   reg [3:0] fhead = 0, ftail = 0;
   reg [4:0] fcount = 0;
   wire      be = fcount == 0;
   wire      bl = fcount <= 8;
   wire      fpush = wpend && ddis && !fcount[4];
   reg       fpop;
   always @(posedge clk) if (fpush) fifo[ftail] <= wlatch;
   wire [7:0] fq = fifo[fhead];

   reg spen = 0, ddis = 0, talk = 0, talkd = 0, was = 0, rdb = 0;
   reg [7:0] dreg = 0;
   wire      ts = spen | talkd;

   // ---- frame state -----------------------------------------------------
   reg [2:0] ip = 0;                    // interpolation period
   reg [3:0] pc = 0;                    // parameter
   reg [1:0] sub = 0;                   // 1: A cycle, 2: B cycle
   reg       inhibit = 1, pzero = 0, zpar = 0, uvzpar = 0;
   reg       olde = 1, oldp = 1, newe = 1, newp = 1, stop = 0;
   reg [8:0] pcount = 0;
   reg [12:0] rng = 13'h1FFF;
   reg [6:0] prev_e = 0;

   // ---- tables: 0 pitch, 64 K1, 96 K2, 128 K3-K7, 208 energy,
   //      224 K8-K10, 256 chirp ------------------------------------------
   (* rom_style = "block" *) reg [9:0] tab [0:511];
   initial $readmemh("tms5200_tab.hex", tab);
   reg [8:0] ta;
   reg signed [9:0] tq = 0;
   always @(posedge clk) tq <= tab[ta];

   // The current frame's indexes: energy, pitch, K1-K10
   reg [5:0] idx [0:15];
   reg       idx_we;
   reg [3:0] idx_wa;
   reg [5:0] idx_wd;
   always @(posedge clk) if (idx_we) idx[idx_wa] <= idx_wd;
   wire [5:0] ix = idx[pc];

   // 0-11 current energy, pitch, K1-K10; 16-25 the lattice's delays
   reg signed [17:0] s [0:31];
   reg        s_we;
   reg  [4:0] s_wa, s_ra;
   reg signed [17:0] s_wd;
   always @(posedge clk) if (s_we) s[s_wa] <= s_wd;
   wire signed [17:0] sq = s[s_ra];

   // ---- datapath --------------------------------------------------------
   reg signed  [9:0] ma = 0;
   reg signed [14:0] mb = 0;
   reg signed [24:0] p = 0;
   always @(posedge clk) p <= ma * mb;
   reg signed [17:0] acc = 0, xq = 0;
   reg signed [17:0] a, b;
   reg        minus;
   wire signed [17:0] sum = minus ? a - b : a + b;
   wire signed [17:0] ph = {{2{p[24]}}, p[24:9]};

   reg [3:0] i = 0;                     // lattice stage, field, init count
   reg       hi = 0;
   reg [4:0] ini = 0;
   reg       ini_s = 0;                 // clear s as well (reset)

   // bits of speech data
   reg [17:0] raddr = 0;
   reg [2:0] rbit = 0, fbit = 0;
   reg [7:0] rbyte = 0;
   reg       rvalid = 0;
   reg [2:0] nib = 0;
   reg [3:0] nbits = 0;
   reg [7:0] val = 0;
   assign rom_addr = raddr;
   wire      dbit = ddis ? fq[fbit] && !be : rbyte[7];

   localparam [4:0] IDLE = 0, INIT = 1, BITS = 2, PARSE = 3, FIELD = 4,
     PEND = 5, INT0 = 6, INT1 = 7, INT2 = 8, EXC0 = 9, EXC1 = 10, EXC2 = 11,
     EXC3 = 12, LAT0 = 13, LAT1 = 14, LAT2 = 15, LAT3 = 16, LAT4 = 17,
     LAT5 = 18, LAT6 = 19, OUT = 20, COUNT = 21, RDBYTE = 22, BR1 = 23,
     BR2 = 24, ROMW = 25;
   reg [4:0] state = INIT, ret = 0;
   reg       due = 0;                   // a sample is due

   wire      last = pc == 12;           // the only one without a B cycle
   wire      pz = pzero || (talkd && last && ip == 7 && inhibit);
   wire [8:0] pnext = pcount + 9'd1;
   wire      hold_off = inhibit && ip != 0;

   always @* begin
      case (pc)
        4'd0:    ta = {5'b0_1101, ix[3:0]};
        4'd1:    ta = {3'b0_00, ix};
        4'd2:    ta = {4'b0_010, ix[4:0]};
        4'd3:    ta = {4'b0_011, ix[4:0]};
        4'd9, 4'd10, 4'd11: ta = {4'b0_111, pc[1:0] - 2'd1, ix[2:0]};
        default: ta = {1'b0, pc + 4'd4, ix[3:0]};
      endcase
      if (state == EXC0) ta = {4'b1_000, pcount[4:0]};

      s_ra = {1'b0, pc};
      if (state == LAT0) s_ra = {1'b0, i + 4'd2};
      if (state == LAT1) s_ra = {1'b1, i};
      if (state == EXC1) s_ra = 0;
      if (state == COUNT) s_ra = 1;

      a = xq; b = ph; minus = 0;
      case (state)
        INT1: begin a = {{8{tq[9]}}, tq}; b = xq; minus = 1; end
        INT2: case (ip)
                3'd0:       b = acc;
                3'd6, 3'd7: b = acc >>> 1;
                3'd4, 3'd5: b = acc >>> 2;
                default:    b = acc >>> 3;
              endcase
        EXC3: a = 0;
        LAT3: begin a = acc; minus = 1; end
        default: ;
      endcase

      s_we = 0; s_wa = {1'b1, i + 4'd1}; s_wd = sum;
      case (state)
        INIT: begin s_we = ini_s; s_wa = ini; s_wd = 0; end
        INT2: begin
           s_we = 1;
           s_wa = {1'b0, pc};
           if (pc < 6 ? zpar : uvzpar) s_wd = 0;
           else if (hold_off) s_wd = xq;
        end
        LAT6: s_we = i != 9;
        OUT:  begin s_we = 1; s_wa = 5'h10; s_wd = acc; end
        default: ;
      endcase

      idx_we = 0; idx_wa = i; idx_wd = val[5:0];
      if (state == INIT) begin
         idx_we = !ini[4];
         idx_wa = ini[3:0];
         idx_wd = ini_s || ini[3:0] < 6 ? 6'd0 : ini[3:0] < 9 ? 6'hF : 6'h7;
      end else if (state == FIELD) idx_we = 1;
   end

   // bits in each field; the pitch comes with the repeat flag before it
   function [3:0] width(input [3:0] f);
      width = f == 1 ? 4'd7 : f == 2 || f == 3 ? 4'd5 : f > 8 ? 4'd3 : 4'd4;
   endfunction

   task start;                          // silence before the first frame
      begin
         zpar <= 1; uvzpar <= 1; olde <= 1; oldp <= 1; newe <= 1; newp <= 1;
         stop <= 0; ini <= 0; ini_s <= 0;
         state <= INIT;
      end
   endtask
   task noise;
      rng <= {rng[11:0], rng[12] ^ rng[3] ^ rng[2] ^ rng[0]};
   endtask

   always @(posedge clk) begin
      fpop = 0;
      if (tick) due <= 1;

      // ---- host ---------------------------------------------------------
      if (wr) begin wlatch <= din; wpend <= 1; end
      if (rd) rpend <= 1;
      if (wpend && !ddis && !has) begin
         {cmd, cmdn} <= wlatch[6:0];
         has <= 1;
         wpend <= 0;
      end
      if (fpush) begin wpend <= 0; ftail <= ftail + 4'd1; end
      // a Read Byte that can run is waited for: its byte may be on the SD
      if (rpend && !(has && (cmd == 1 && !(ts || talk)))) begin
         rpend <= 0;
         dout <= rdb ? dreg : {ts, bl, be, 5'd0};
         rdb <= 0;
      end

      case (state)
        IDLE:
           if (has && (cmd == 0 || cmd == 2 || cmd >= 5 || !ts)) begin
              has <= 0;
              case (cmd)
                3'd1: begin                        // Read Byte
                   has <= 1;
                   nib <= 0;
                   nbits <= 8;
                   ret <= RDBYTE;
                   state <= BITS;
                end
                3'd3: begin                        // Read and Branch
                   rdb <= 0;
                   nib <= 0;
                   rvalid <= 0;
                   rbit <= 0;
                   nbits <= 8;
                   ret <= BR1;
                   state <= BITS;
                end
                3'd4: begin                        // Load Address
                   case (nib)
                     3'd0:    raddr[3:0] <= cmdn;
                     3'd1:    raddr[7:4] <= cmdn;
                     3'd2:    raddr[11:8] <= cmdn;
                     3'd3:    raddr[15:12] <= cmdn;
                     3'd4:    raddr[17:16] <= cmdn[1:0];
                     default: ;
                   endcase
                   if (nib != 5) nib <= nib + 3'd1;
                   rvalid <= 0;
                   rbit <= 0;
                end
                3'd5: if (!ts) begin               // Speak
                   nib <= 0;
                   spen <= 1;
                   ddis <= 0;
                   start;
                end
                3'd6: begin                        // Speak External
                   ddis <= 1;
                   fhead <= 0; ftail <= 0; fcount <= 0; fbit <= 0;
                   rdb <= 0;
                   start;
                end
                3'd7: begin                        // Reset
                   ini <= 0;
                   ini_s <= 1;
                   state <= INIT;
                end
                default: ;
              endcase
           end else if (due) begin
              due <= 0;
              if (!talkd) begin sample <= 0; state <= COUNT; end
              else if (last && ip == 0) state <= PARSE;
              else if (sub == 2) state <= INT0;
              else state <= EXC0;
           end

        INIT: begin
           ini <= ini + 5'd1;
           if (ini_s) begin
              spen <= 0; ddis <= 0; talk <= 0; talkd <= 0; was <= 0;
              rdb <= 0; has <= 0;
              fhead <= 0; ftail <= 0; fcount <= 0; fbit <= 0;
              zpar <= 0; uvzpar <= 0; olde <= 1; oldp <= 1; newe <= 1;
              newp <= 1; stop <= 0; inhibit <= 1;
              ip <= 0; pc <= 0; sub <= 0; pcount <= 0; prev_e <= 0;
              rng <= 13'h1FFF;
              nib <= 0; raddr[3:0] <= 0; rvalid <= 0; rbit <= 0;
              sample <= 0;
           end
           if (ini == 5'h1F) state <= IDLE;
        end

        // ---- nbits of speech data into val ------------------------------
        BITS:
           if (!ddis && !rvalid) begin rom_req <= 1; state <= ROMW; end
           else begin
              val <= {val[6:0], dbit};
              nbits <= nbits - 4'd1;
              if (nbits == 1) state <= ret;
              if (ddis) begin
                 fbit <= fbit + 3'd1;
                 if (fbit == 7 && !be) begin fpop = 1; fhead <= fhead + 4'd1; end
              end else begin
                 rbyte <= {rbyte[6:0], 1'b0};
                 rbit <= rbit + 3'd1;
                 if (rbit == 7) begin rvalid <= 0; raddr <= raddr + 18'd1; end
              end
           end
        ROMW: if (rom_ack) begin
           rom_req <= 0;
           rbyte <= rom_data;
           rvalid <= 1;
           state <= BITS;
        end
        RDBYTE: begin dreg <= val; rdb <= 1; has <= 0; state <= IDLE; end
        BR1: begin dreg <= val; nbits <= 8; ret <= BR2; state <= BITS; end
        BR2: begin raddr[13:0] <= {dreg[5:0], val}; state <= IDLE; end

        // ---- a new frame ------------------------------------------------
        PARSE: begin
           zpar <= 0;
           uvzpar <= 0;
           i <= 0;
           val <= 0;
           nbits <= 4;
           ret <= FIELD;
           state <= ddis && be ? PEND : BITS;
        end
        FIELD: begin
           i <= i + 4'd1;
           val <= 0;
           nbits <= width(i + 4'd1);
           state <= BITS;
           if (i == 0) begin newe <= val == 0; stop <= val == 15; end
           if (i == 1) begin newp <= val[5:0] == 0; uvzpar <= val[5:0] == 0; end
           if (ddis && be || i == 0 && (val == 0 || val == 15)
               || i == 1 && val[6] || i == 5 && newp || i == 11)
             state <= PEND;
        end
        PEND: begin
           if (stop) begin talk <= 0; spen <= 0; end
           inhibit <= oldp != newp || olde && !newe || oldp && newe;
           state <= EXC0;
        end

        // ---- move one parameter towards the frame's value ---------------
        INT0: begin xq <= sq; state <= INT1; end
        INT1: begin acc <= sum; state <= INT2; end
        INT2: begin
           if (pc == 0 && ip == 0) pzero <= 0;
           state <= EXC0;
        end

        // ---- excitation and lattice filter ------------------------------
        EXC0: state <= EXC1;
        EXC1: begin
           ma <= {3'd0, prev_e};
           prev_e <= sq[6:0];
           mb <= oldp ? {{2{rng[0]}}, 7'h40, 6'd0}
               : pcount[8:5] != 0 ? 15'd0 : {tq[7], tq[7:0], 6'd0};
           i <= 9;
           state <= EXC2;
        end
        EXC2: state <= EXC3;
        EXC3: begin acc <= sum; state <= LAT0; end
        LAT0: begin ma <= sq[9:0]; state <= LAT1; end
        LAT1: begin mb <= sq[14:0]; xq <= sq; state <= LAT2; end
        LAT2: state <= LAT3;
        LAT3: begin acc <= sum; noise; state <= LAT4; end
        LAT4: begin mb <= acc[14:0]; state <= LAT5; end
        LAT5: state <= LAT6;
        LAT6: begin
           noise;
           i <= i - 4'd1;
           state <= i == 0 ? OUT : LAT0;
        end
        OUT: begin                                 // clip to 8 bits
           sample <= acc[17:11] == {7{acc[17]}} ? acc[11:4]
                   : {acc[17], {7{!acc[17]}}};
           state <= COUNT;
        end

        COUNT: begin
           state <= IDLE;
           sub <= sub + 2'd1;
           if (last && sub == 1) begin
              sub <= 1;
              pc <= 0;
              ip <= ip + 3'd1;
              if (ip == 7) begin
                 if (talkd) begin olde <= newe; oldp <= newp; end
                 talkd <= talk;
                 if (!talk && spen) talk <= 1;
              end
           end else if (sub == 2) begin sub <= 1; pc <= pc + 4'd1; end
           if (talkd) begin
              pzero <= pz;
              pcount <= pz || pnext >= sq[8:0] ? 9'd0 : pnext;
           end
        end
        default: state <= IDLE;
      endcase

      // ---- FIFO and talk status -------------------------------------------
      if (state != INIT || !ini_s) begin
         if (fpush != fpop) fcount <= fpush ? fcount + 5'd1 : fcount - 5'd1;
         if (fpush && !fpop && fcount == 8 && !spen) begin
            spen <= 1;
            zpar <= 1; uvzpar <= 1; olde <= 1; oldp <= 1;
         end
         if (ddis && be) begin talk <= 0; spen <= 0; end
         was <= ts;
         if (was && !ts) ddis <= 0;
      end

      if (reset) begin
         state <= INIT; ini <= 0; ini_s <= 1; pzero <= 0;
         rom_req <= 0; wpend <= 0; rpend <= 0; due <= 0;
      end
   end
endmodule
