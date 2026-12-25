// The 1541's disk mechanism for the Phoenix C64 core: the head, the motor and
// the read/write electronics, on a .D64 image that stays whole in the SRAM.
//
// Reading, the GCR bits of the track are made from the image as the disk
// turns: sync, header, gap, sync, data, gap for every sector, at the bit rate
// the drive's software selects.  Writing, the bits the drive sends are decoded
// again: a data block goes into the sector whose header was last read or
// written, so SAVE, sector writes and formatting all work.
//
// To format, the DOS first writes a long sync and then a long run of $55, and
// reads them back to measure the track.  So there is also a memory with a bit
// for every byte of the track, sync or not, as last written; after a long
// write without a header that is what the head reads, until there is one.

`timescale 1ns / 1ps

module c64_gcr
   ( input             clk                       // 54MHz
   , input             reset
   , input             run                       // 0 = everything stands still
   , input             motor
   , input       [1:0] stp                       // stepper motor phase
   , input       [1:0] dens
   , input             writing
   , input       [7:0] din                       // from the drive's port
   , output reg  [7:0] dout = 0
   , output            sync_n
   , output reg        byte_n = 1                // low for 2us at a byte
   , input             loaded, wprot
   , input             id_we                     // disk ID from the loader
   , input             id_sel
   , input       [7:0] id_d
   , input             dirty_clr
   , output reg [39:0] dirty = 0
   // SRAM: offset in the image
   , output reg        d_req = 0
   , output reg        d_we = 0
   , output reg [17:0] d_addr = 0
   , output reg  [7:0] d_wd = 0
   , input       [7:0] d_rd
   , input             d_ack
   );

// ---------------------------------------------------------------------------
// The head: half tracks from 0 (track 1) to 83

reg [6:0] ht = 7'd34;
wire [1:0] sd = stp - ht[1:0];
always @(posedge clk)
  if (reset) ht <= 7'd34;                        // track 18
  else if (motor && run) begin
    if (sd == 2'd1 && ht != 7'd83) ht <= ht + 1'd1;
    if (sd == 2'd3 && ht != 7'd0)  ht <= ht - 1'd1;
  end

reg  [6:0] ht_d = 0;
wire [5:0] trk = ht[6:1] + 1'd1;
reg  [4:0] nsec = 21;                            // sectors in the track
reg  [9:0] tbase = 0;                            // sectors before it
reg  [4:0] gap2 = 12;
reg  [9:0] tb0 = 0;
reg  [4:0] tn = 0;
always @(posedge clk) begin
  if (trk < 6'd18)      begin nsec <= 5'd21; gap2 <= 5'd12; tb0 <= 10'd0;   tn <= trk - 6'd1;  end
  else if (trk < 6'd25) begin nsec <= 5'd19; gap2 <= 5'd21; tb0 <= 10'd357; tn <= trk - 6'd18; end
  else if (trk < 6'd31) begin nsec <= 5'd18; gap2 <= 5'd16; tb0 <= 10'd490; tn <= trk - 6'd25; end
  else                  begin nsec <= 5'd17; gap2 <= 5'd13; tb0 <= 10'd598; tn <= trk - 6'd31; end
  tbase <= tb0 + tn * nsec;
end
wire on_disk = loaded && trk <= 6'd40;

// ---------------------------------------------------------------------------
// Bit clock: 3.25, 3.5, 3.75 or 4us

reg  [8:0] bdiv = 0;
wire [8:0] bper = (dens == 2'd3) ? 9'd351 : (dens == 2'd2) ? 9'd378 : (dens == 2'd1) ? 9'd405 : 9'd432;
reg        bit_ce = 0;
always @(posedge clk) begin
  bit_ce <= 0;
  if (run && motor) begin
    if (bdiv + 2'd2 >= bper) begin bdiv <= bdiv + 2'd2 - bper; bit_ce <= 1; end
    else bdiv <= bdiv + 2'd2;
  end
end

function [4:0] enc(input [3:0] n);
  case (n)
  4'h0: enc = 5'b01010; 4'h1: enc = 5'b01011; 4'h2: enc = 5'b10010; 4'h3: enc = 5'b10011;
  4'h4: enc = 5'b01110; 4'h5: enc = 5'b01111; 4'h6: enc = 5'b10110; 4'h7: enc = 5'b10111;
  4'h8: enc = 5'b01001; 4'h9: enc = 5'b11001; 4'hA: enc = 5'b11010; 4'hB: enc = 5'b11011;
  4'hC: enc = 5'b01101; 4'hD: enc = 5'b11101; 4'hE: enc = 5'b11110; default: enc = 5'b10101;
  endcase
endfunction

function [3:0] dec(input [4:0] c);
  case (c)
  5'b01010: dec = 4'h0; 5'b01011: dec = 4'h1; 5'b10010: dec = 4'h2; 5'b10011: dec = 4'h3;
  5'b01110: dec = 4'h4; 5'b01111: dec = 4'h5; 5'b10110: dec = 4'h6; 5'b10111: dec = 4'h7;
  5'b01001: dec = 4'h8; 5'b11001: dec = 4'h9; 5'b11010: dec = 4'hA; 5'b11011: dec = 4'hB;
  5'b01101: dec = 4'hC; 5'b11101: dec = 4'hD; 5'b11110: dec = 4'hE; default: dec = 4'hF;
  endcase
endfunction

// ---------------------------------------------------------------------------
// The track's bits

localparam P_SYNC1 = 3'd0, P_HDR = 3'd1, P_GAP1 = 3'd2, P_SYNC2 = 3'd3, P_DATA = 3'd4, P_GAP2 = 3'd5;
reg  [2:0] ph = P_SYNC1;
reg  [7:0] cnt = 0;                              // bits left in a sync or gap
reg  [8:0] bn = 0;                               // byte of the block
reg        nib = 0;                              // low nibble
reg  [2:0] b5 = 0;                               // bit of the nibble
reg  [4:0] sec = 0;
reg  [7:0] id1 = 8'h30, id2 = 8'h30;
reg  [7:0] cks = 0, rbyte = 0;
reg        rd_pend = 0;

wire [7:0] hbyte = (bn[2:0] == 3'd0) ? 8'h08 :
                   (bn[2:0] == 3'd1) ? {3'd0, sec} ^ {2'd0, trk} ^ id1 ^ id2 :
                   (bn[2:0] == 3'd2) ? {3'd0, sec} : (bn[2:0] == 3'd3) ? {2'd0, trk} :
                   (bn[2:0] == 3'd4) ? id2 : (bn[2:0] == 3'd5) ? id1 : 8'h0F;
wire [7:0] dbyte = (bn == 9'd0) ? 8'h07 : (bn <= 9'd256) ? rbyte : (bn == 9'd257) ? cks : 8'h00;
wire [7:0] cbyte = (ph == P_HDR) ? hbyte : dbyte;
reg  [4:0] code = 0;
always @(posedge clk) code <= enc(nib ? cbyte[3:0] : cbyte[7:4]);

wire gbit = (ph == P_SYNC1 || ph == P_SYNC2) ? 1'b1 :
            (ph == P_GAP1 || ph == P_GAP2)   ? cnt[0] : code[3'd4 - b5];

// ---------------------------------------------------------------------------
// The track as written without sectors

wire        rbit;

reg   [9:0] sh = 0;
wire  [9:0] sh_n = {sh[8:0], rbit};
reg         marks [0:8191];
reg  [12:0] pos = 0;                             // byte of the turn
reg   [2:0] pbit = 0;
reg         raw = 0;                             // the head reads this
wire        wok;
reg   [9:0] wlen = 0;                            // bytes written without a header
reg         mark_q = 0;
wire [12:0] turn = (dens == 2'd3) ? 13'd7691 : (dens == 2'd2) ? 13'd7141 : (dens == 2'd1) ? 13'd6665 : 13'd6249;
wire        mark_we = bit_ce && writing && pbit == 3'd7;
always @(posedge clk) begin
  if (mark_we) marks[pos] <= &sh_n;
  mark_q <= marks[pos];
end

// ---------------------------------------------------------------------------
// Read and write shift registers

reg  [2:0] bc = 0;
reg  [7:0] wsh = 0;
reg  [6:0] bl = 0;
assign     rbit = writing ? wsh[7] : on_disk & (raw ? mark_q | pbit[0] : gbit);
assign sync_n = !(&sh && !writing && motor);

// Decoder of the written bits
reg        dact = 0;                             // in a block, after a sync
reg  [2:0] db5 = 0;
reg  [3:0] dhi = 0;
reg        dnib = 0;
reg  [8:0] dbn = 0;
reg  [1:0] dkind = 0;                            // 1 header, 2 data
reg  [4:0] wsec = 0;                             // the sector of the last header
wire [3:0] dn = dec(sh_n[4:0]);
wire [7:0] dbyte_w = {dhi, dn};
assign     wok = writing && on_disk && !wprot;

always @(posedge clk) begin
  if (bl != 0) begin
    bl <= bl - 1'd1;
    if (bl == 1) byte_n <= 1;
  end

  if (d_ack) begin
    d_req <= 0;
    if (!d_we) begin rbyte <= d_rd; cks <= cks ^ d_rd; end
  end

  if (bit_ce) begin
    // The disk turns
    case (ph)
    P_SYNC1, P_GAP1, P_SYNC2, P_GAP2: begin
      cnt <= cnt - 1'd1;
      if (cnt == 8'd1) begin
        ph  <= ph + 1'd1;
        bn  <= 0;
        nib <= 0;
        b5  <= 0;
        if (ph == P_GAP1) cnt <= 8'd40;
        if (ph == P_SYNC2) cks <= 0;
        if (ph == P_GAP2) begin
          ph  <= P_SYNC1;
          cnt <= 8'd40;
          sec <= (sec + 1'd1 >= nsec) ? 5'd0 : sec + 1'd1;
        end
      end
    end
    default: begin
      b5 <= b5 + 1'd1;
      if (b5 == 3'd4) begin
        b5  <= 0;
        nib <= ~nib;
        if (nib) begin
          bn <= bn + 1'd1;
          if (ph == P_HDR && bn == 9'd7) begin
            ph  <= P_GAP1;
            cnt <= 8'd72;
            if (!writing) wsec <= sec;
          end
          if (ph == P_DATA && bn == 9'd259) begin
            ph  <= P_GAP2;
            cnt <= {gap2, 3'd0};
          end
          // the next data byte
          if (ph == P_DATA && bn < 9'd256 && !writing && on_disk) begin
            d_req  <= 1;
            d_we   <= 0;
            d_addr <= {tbase + sec, bn[7:0]};
          end
        end
      end
    end
    endcase

    pbit <= pbit + 1'd1;
    if (pbit == 3'd7) begin
      pos <= (pos >= turn) ? 13'd0 : pos + 1'd1;
      if (writing && wok) begin
        if (&wlen) raw <= 1;
        else wlen <= wlen + 1'd1;
      end
    end
    if (!writing) wlen <= 0;

    // The electronics
    sh <= sh_n;
    if (!writing && &sh_n)
      bc <= 0;
    else begin
      bc <= bc + 1'd1;
      if (bc == 3'd7) begin
        if (!writing) dout <= sh_n[7:0];
        byte_n <= 0;
        bl     <= 7'd108;
      end
    end
    wsh <= (bc == 3'd7) ? din : {wsh[6:0], 1'b0};

    // Decode what is written
    if (!writing || &sh_n) begin
      dact  <= writing;
      db5   <= 0;
      dnib  <= 0;
      dbn   <= 0;
      dkind <= 0;
    end else if (dact && !(db5 == 0 && dbn == 0 && !dnib && rbit)) begin
      // (the block starts with the first 0 after the sync)
      db5 <= db5 + 1'd1;
      if (db5 == 3'd4) begin
        db5  <= 0;
        dnib <= ~dnib;
        if (!dnib) dhi <= dn;
        else begin
          dbn <= dbn + 1'd1;
          if (dbn == 0)
            dkind <= (dbyte_w == 8'h08) ? 2'd1 : (dbyte_w == 8'h07) ? 2'd2 : 2'd0;
          if (dkind == 2'd1 && wok) begin
            raw  <= 0;
            wlen <= 0;
            if (dbn == 9'd2) wsec <= dbyte_w[4:0];
            if (dbn == 9'd4) id2  <= dbyte_w;
            if (dbn == 9'd5) id1  <= dbyte_w;
          end
          if (dkind == 2'd2 && dbn >= 9'd1 && dbn <= 9'd256 && wok && wsec < nsec) begin
            d_req  <= 1;
            d_we   <= 1;
            d_addr <= {tbase + wsec, dbn[7:0] - 8'd1};
            d_wd   <= dbyte_w;
            dirty[trk - 6'd1] <= 1;
          end
          if (dbn == 9'd257) dact <= 0;
        end
      end
    end
  end

  if (id_we) begin
    if (id_sel) id2 <= id_d; else id1 <= id_d;
  end
  if (dirty_clr) dirty <= 0;
  ht_d <= ht;
  if (ht != ht_d || !loaded || reset) begin raw <= 0; wlen <= 0; end
  if (reset) begin
    ph <= P_SYNC1; cnt <= 8'd40; sec <= 0; d_req <= 0; dact <= 0; bl <= 0; byte_n <= 1;
  end
end

endmodule
