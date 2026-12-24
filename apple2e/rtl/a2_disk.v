// Disk II controller and two drives, from 140K disk images in the SRAM.
//
// The images are sector images (.dsk/.do in DOS 3.3 order, .po in ProDOS
// order), 35 tracks of 16 sectors of 256 bytes, kept whole in the SRAM.
// The drive makes the disk's nibble stream from them as the disk turns,
// the way dsk2nib lays out a track: for each of the 16 physical sectors,
// 38 sync bytes, the address field (volume 254), 8 sync bytes and the
// 6-and-2 data field.  A track is 16 x 409 = 6544 nibbles, one every 32
// CPU cycles (about 4us per bit, 209ms a turn).
//
// The CPU sees the controller at the byte level, like most emulators:
// a new nibble appears in the data latch every 32 cycles with bit 7 set;
// once the CPU has read it, bit 7 reads as 0 until the next one.  In
// write mode each byte the CPU stores into the latch is one nibble.  The
// written stream is decoded: an address field sets the sector, a data
// field is decoded back into 256 bytes, which go straight into the image
// in the SRAM (the sector the head is over when no address field was
// written, as when DOS rewrites a sector).  Each track written is marked
// dirty for the loader, which writes it back to the SD card.
//
// $C0E0-$C0E7 stepper phases 0-3 off/on, $C0E8/9 motor off/on (off after
// a second), $C0EA/B drive 1/2, $C0EC/D Q6, $C0EE/F Q7.

`timescale 1ns / 1ps

module a2_disk
   ( input             clk
   , input             reset
   , input             tick          // one CPU cycle

   // CPU access to $C0E0-$C0EF, one clock per CPU cycle
   , input             io_stb
   , input       [3:0] io_a
   , input             io_we
   , input       [7:0] io_wd
   , output      [7:0] io_rd         // valid with io_stb

   // Drives (bit 0 = drive 1)
   , input       [1:0] loaded
   , input       [1:0] wprot
   , input       [1:0] po_order      // ProDOS sector order
   , output reg [34:0] dirty0 = 0
   , output reg [34:0] dirty1 = 0
   , input             clr0
   , input             clr1
   , output            spinning
   , output reg        drive = 0

   // SRAM
   , output reg        d_req = 0
   , output reg [18:0] d_addr = 0
   , output reg        d_we = 0
   , output reg  [7:0] d_wd = 0
   , input             d_ack
   , input       [7:0] d_rd
   );

localparam [18:0] BASE0 = 19'h28000;
localparam [18:0] BASE1 = 19'h4B000;

// ---------------------------------------------------------------------------
// Tables

function [7:0] gcr(input [5:0] v);
  case (v)
  6'h00: gcr = 8'h96; 6'h01: gcr = 8'h97; 6'h02: gcr = 8'h9A; 6'h03: gcr = 8'h9B;
  6'h04: gcr = 8'h9D; 6'h05: gcr = 8'h9E; 6'h06: gcr = 8'h9F; 6'h07: gcr = 8'hA6;
  6'h08: gcr = 8'hA7; 6'h09: gcr = 8'hAB; 6'h0A: gcr = 8'hAC; 6'h0B: gcr = 8'hAD;
  6'h0C: gcr = 8'hAE; 6'h0D: gcr = 8'hAF; 6'h0E: gcr = 8'hB2; 6'h0F: gcr = 8'hB3;
  6'h10: gcr = 8'hB4; 6'h11: gcr = 8'hB5; 6'h12: gcr = 8'hB6; 6'h13: gcr = 8'hB7;
  6'h14: gcr = 8'hB9; 6'h15: gcr = 8'hBA; 6'h16: gcr = 8'hBB; 6'h17: gcr = 8'hBC;
  6'h18: gcr = 8'hBD; 6'h19: gcr = 8'hBE; 6'h1A: gcr = 8'hBF; 6'h1B: gcr = 8'hCB;
  6'h1C: gcr = 8'hCD; 6'h1D: gcr = 8'hCE; 6'h1E: gcr = 8'hCF; 6'h1F: gcr = 8'hD3;
  6'h20: gcr = 8'hD6; 6'h21: gcr = 8'hD7; 6'h22: gcr = 8'hD9; 6'h23: gcr = 8'hDA;
  6'h24: gcr = 8'hDB; 6'h25: gcr = 8'hDC; 6'h26: gcr = 8'hDD; 6'h27: gcr = 8'hDE;
  6'h28: gcr = 8'hDF; 6'h29: gcr = 8'hE5; 6'h2A: gcr = 8'hE6; 6'h2B: gcr = 8'hE7;
  6'h2C: gcr = 8'hE9; 6'h2D: gcr = 8'hEA; 6'h2E: gcr = 8'hEB; 6'h2F: gcr = 8'hEC;
  6'h30: gcr = 8'hED; 6'h31: gcr = 8'hEE; 6'h32: gcr = 8'hEF; 6'h33: gcr = 8'hF2;
  6'h34: gcr = 8'hF3; 6'h35: gcr = 8'hF4; 6'h36: gcr = 8'hF5; 6'h37: gcr = 8'hF6;
  6'h38: gcr = 8'hF7; 6'h39: gcr = 8'hF9; 6'h3A: gcr = 8'hFA; 6'h3B: gcr = 8'hFB;
  6'h3C: gcr = 8'hFC; 6'h3D: gcr = 8'hFD; 6'h3E: gcr = 8'hFE; default: gcr = 8'hFF;
  endcase
endfunction

// Inverse: {valid, value}
function [6:0] ungcr(input [7:0] n);
  case (n)
  8'h96: ungcr = 7'h40; 8'h97: ungcr = 7'h41; 8'h9A: ungcr = 7'h42; 8'h9B: ungcr = 7'h43;
  8'h9D: ungcr = 7'h44; 8'h9E: ungcr = 7'h45; 8'h9F: ungcr = 7'h46; 8'hA6: ungcr = 7'h47;
  8'hA7: ungcr = 7'h48; 8'hAB: ungcr = 7'h49; 8'hAC: ungcr = 7'h4A; 8'hAD: ungcr = 7'h4B;
  8'hAE: ungcr = 7'h4C; 8'hAF: ungcr = 7'h4D; 8'hB2: ungcr = 7'h4E; 8'hB3: ungcr = 7'h4F;
  8'hB4: ungcr = 7'h50; 8'hB5: ungcr = 7'h51; 8'hB6: ungcr = 7'h52; 8'hB7: ungcr = 7'h53;
  8'hB9: ungcr = 7'h54; 8'hBA: ungcr = 7'h55; 8'hBB: ungcr = 7'h56; 8'hBC: ungcr = 7'h57;
  8'hBD: ungcr = 7'h58; 8'hBE: ungcr = 7'h59; 8'hBF: ungcr = 7'h5A; 8'hCB: ungcr = 7'h5B;
  8'hCD: ungcr = 7'h5C; 8'hCE: ungcr = 7'h5D; 8'hCF: ungcr = 7'h5E; 8'hD3: ungcr = 7'h5F;
  8'hD6: ungcr = 7'h60; 8'hD7: ungcr = 7'h61; 8'hD9: ungcr = 7'h62; 8'hDA: ungcr = 7'h63;
  8'hDB: ungcr = 7'h64; 8'hDC: ungcr = 7'h65; 8'hDD: ungcr = 7'h66; 8'hDE: ungcr = 7'h67;
  8'hDF: ungcr = 7'h68; 8'hE5: ungcr = 7'h69; 8'hE6: ungcr = 7'h6A; 8'hE7: ungcr = 7'h6B;
  8'hE9: ungcr = 7'h6C; 8'hEA: ungcr = 7'h6D; 8'hEB: ungcr = 7'h6E; 8'hEC: ungcr = 7'h6F;
  8'hED: ungcr = 7'h70; 8'hEE: ungcr = 7'h71; 8'hEF: ungcr = 7'h72; 8'hF2: ungcr = 7'h73;
  8'hF3: ungcr = 7'h74; 8'hF4: ungcr = 7'h75; 8'hF5: ungcr = 7'h76; 8'hF6: ungcr = 7'h77;
  8'hF7: ungcr = 7'h78; 8'hF9: ungcr = 7'h79; 8'hFA: ungcr = 7'h7A; 8'hFB: ungcr = 7'h7B;
  8'hFC: ungcr = 7'h7C; 8'hFD: ungcr = 7'h7D; 8'hFE: ungcr = 7'h7E; 8'hFF: ungcr = 7'h7F;
  default: ungcr = 7'h00;
  endcase
endfunction

// Physical sector -> sector in the image
function [3:0] lsec(input [3:0] p, input po);
  if (po)
    case (p)
    4'h0: lsec = 4'h0; 4'h1: lsec = 4'h8; 4'h2: lsec = 4'h1; 4'h3: lsec = 4'h9;
    4'h4: lsec = 4'h2; 4'h5: lsec = 4'hA; 4'h6: lsec = 4'h3; 4'h7: lsec = 4'hB;
    4'h8: lsec = 4'h4; 4'h9: lsec = 4'hC; 4'hA: lsec = 4'h5; 4'hB: lsec = 4'hD;
    4'hC: lsec = 4'h6; 4'hD: lsec = 4'hE; 4'hE: lsec = 4'h7; default: lsec = 4'hF;
    endcase
  else
    case (p)
    4'h0: lsec = 4'h0; 4'h1: lsec = 4'h7; 4'h2: lsec = 4'hE; 4'h3: lsec = 4'h6;
    4'h4: lsec = 4'hD; 4'h5: lsec = 4'h5; 4'h6: lsec = 4'hC; 4'h7: lsec = 4'h4;
    4'h8: lsec = 4'hB; 4'h9: lsec = 4'h3; 4'hA: lsec = 4'hA; 4'hB: lsec = 4'h2;
    4'hC: lsec = 4'h9; 4'hD: lsec = 4'h1; 4'hE: lsec = 4'h8; default: lsec = 4'hF;
    endcase
endfunction

function [1:0] swap2(input [1:0] b);
  swap2 = {b[0], b[1]};
endfunction

// ---------------------------------------------------------------------------
// Controller state

reg  [3:0] phases = 0;
reg  [6:0] ht0 = 0, ht1 = 0;      // head position in half tracks (0-69)
reg        motor_on = 0;
reg [19:0] spin = 0;              // spin-down after motor off
reg        q6 = 0, q7 = 0;
reg  [7:0] latch = 0;
reg        latch_new = 0;

assign spinning = motor_on || spin != 20'd0;

wire [6:0] ht    = drive ? ht1 : ht0;
wire [5:0] track = ht[6:1];
wire       dl    = drive ? loaded[1] : loaded[0];
wire       dwp   = drive ? wprot[1] : wprot[0];
wire       dpo   = drive ? po_order[1] : po_order[0];
wire [18:0] dbase = drive ? BASE1 : BASE0;

// State after this access
wire q6n = (io_a[3:1] == 3'd6) ? io_a[0] : q6;
wire q7n = (io_a[3:1] == 3'd7) ? io_a[0] : q7;

assign io_rd = io_a[0] ? 8'hFF :
               (q6n && !q7n) ? {dwp, 7'd0} :
               latch_new ? latch : {1'b0, latch[6:0]};

// Stepping: the magnet next to the head pulls it
function [6:0] step(input [6:0] h, input [3:0] ph);
  reg fwd, back;
  begin
    fwd  = ph[(h[1:0] + 2'd1) & 2'd3];
    back = ph[(h[1:0] + 2'd3) & 2'd3];
    if (fwd && !back && h < 7'd69)
      step = h + 1'd1;
    else if (back && !fwd && h != 7'd0)
      step = h - 1'd1;
    else
      step = h;
  end
endfunction

wire [3:0] phases_n = (io_a[3] == 1'b0) ?
                      ((phases & ~(4'd1 << io_a[2:1])) | ({3'd0, io_a[0]} << io_a[2:1])) : phases;

// Written nibble
wire       wr_nib = io_stb && io_we && io_a[0] && q7n && q6n;

// ---------------------------------------------------------------------------
// Rotation and nibble generation

reg  [4:0] ncnt = 0;              // CPU cycles into this nibble
reg  [3:0] gs = 0;                // physical sector of the next nibble
reg  [8:0] go = 0;                // its offset in the sector (0-408)
reg  [7:0] gen = 8'hFF;           // the next nibble
reg  [5:0] gprev = 0;             // 6-and-2 running value
reg        g_busy = 0;
reg  [1:0] g_rd = 0;              // bytes read for this nibble
reg  [7:0] g_b0, g_b1;

wire [8:0] gk = go - 9'd63;       // data field index
wire [18:0] g_sec = dbase + {track[5:0], 12'd0} + {lsec(gs, dpo), 8'd0};

function [7:0] fm_hi(input [7:0] v); fm_hi = {1'b1, v[7:1]} | 8'hAA; endfunction
function [7:0] fm_lo(input [7:0] v); fm_lo = v | 8'hAA; endfunction

wire [7:0] chk = 8'd254 ^ {2'b00, track} ^ {4'd0, gs};

// The non-data part of the sector
reg [7:0] g_const;
always @* begin
  case (go)
  9'd38: g_const = 8'hD5;  9'd39: g_const = 8'hAA;  9'd40: g_const = 8'h96;
  9'd41: g_const = fm_hi(8'd254);           9'd42: g_const = fm_lo(8'd254);
  9'd43: g_const = fm_hi({2'b00, track});   9'd44: g_const = fm_lo({2'b00, track});
  9'd45: g_const = fm_hi({4'd0, gs});       9'd46: g_const = fm_lo({4'd0, gs});
  9'd47: g_const = fm_hi(chk);              9'd48: g_const = fm_lo(chk);
  9'd49: g_const = 8'hDE;  9'd50: g_const = 8'hAA;  9'd51: g_const = 8'hEB;
  9'd60: g_const = 8'hD5;  9'd61: g_const = 8'hAA;  9'd62: g_const = 8'hAD;
  9'd406: g_const = 8'hDE; 9'd407: g_const = 8'hAA; 9'd408: g_const = 8'hEB;
  default: g_const = 8'hFF;
  endcase
end

wire g_data = go >= 9'd63 && go < 9'd406;

// ---------------------------------------------------------------------------
// Write decoding

localparam W_IDLE = 3'd0, W_D5 = 3'd1, W_AA = 3'd2, W_ADDR = 3'd3, W_DATA = 3'd4;
reg  [2:0] ws = W_IDLE;
reg  [8:0] wk = 0;
reg  [7:0] wn4 = 0;
reg  [3:0] wsec = 0;
reg        wsec_ok = 0;
reg  [5:0] wprev = 0;
reg  [5:0] waux [0:85];
reg  [6:0] wm86 = 0;
reg  [1:0] wfld = 0;
reg        wdrv = 0;
reg  [5:0] wtrk = 0;
reg  [3:0] wps = 0;               // physical sector being written
reg        wpo = 0;

reg        wq = 0;                // a decoded byte waiting for the SRAM
reg [18:0] wq_addr;
reg  [7:0] wq_data;

wire [6:0] wun = ungcr(io_wd);
wire [5:0] wv  = wun[5:0] ^ wprev;
wire [5:0] wa  = waux[wm86];
wire [1:0] wlo = (wfld == 2'd0) ? wa[1:0] : (wfld == 2'd1) ? wa[3:2] : wa[5:4];
wire [18:0] w_sec = (wdrv ? BASE1 : BASE0) + {wtrk, 12'd0} + {lsec(wps, wpo), 8'd0};

// ---------------------------------------------------------------------------

always @(posedge clk) begin
  if (reset) begin
    phases    <= 0;
    motor_on  <= 0;
    spin      <= 0;
    q6        <= 0;
    q7        <= 0;
    drive     <= 0;
    latch_new <= 0;
    ws        <= W_IDLE;
    wq        <= 0;
    g_busy    <= 0;
    d_req     <= 0;
  end else begin
    // CPU access
    if (io_stb) begin
      case (io_a[3:1])
      3'd0, 3'd1, 3'd2, 3'd3: begin
        phases <= phases_n;
        if (drive) ht1 <= step(ht1, phases_n);
        else       ht0 <= step(ht0, phases_n);
      end
      3'd4: begin
        motor_on <= io_a[0];
        if (!io_a[0] && motor_on) spin <= 20'd1015000;
      end
      3'd5: drive <= io_a[0];
      3'd6: q6 <= io_a[0];
      3'd7: q7 <= io_a[0];
      endcase
      if (!io_a[0] && !q6n && !q7n)
        latch_new <= 0;
    end

    if (tick && !motor_on && spin != 20'd0)
      spin <= spin - 1'd1;

    // The disk turns
    if (tick && spinning) begin
      ncnt <= ncnt + 1'd1;
      if (ncnt == 5'd31) begin
        if (!q7 && dl && track < 6'd35) begin
          latch     <= gen;
          latch_new <= 1;
        end
        if (go == 9'd408) begin
          go <= 0;
          gs <= gs + 1'd1;
        end else
          go <= go + 1'd1;
        g_busy <= 1;
        g_rd   <= 0;
      end
    end

    // Make the next nibble (one SRAM read for a data byte, three for the
    // first 86 data nibbles; plenty of time in 32 CPU cycles)
    if (g_busy && !wq && !d_req) begin
      if (!g_data) begin
        gen    <= g_const;
        gprev  <= 0;
        g_busy <= 0;
      end else if (gk == 9'd342) begin
        gen    <= gcr(gprev);
        g_busy <= 0;
      end else begin
        d_req  <= 1;
        d_we   <= 0;
        if (gk < 9'd86)
          d_addr <= g_sec + (g_rd == 2'd0 ? {11'd0, gk[7:0]} :
                             g_rd == 2'd1 ? {11'd0, gk[7:0] + 8'd86} :
                                            {11'd0, gk[7:0] + 8'd172});
        else
          d_addr <= g_sec + {11'd0, gk[7:0] - 8'd86};
      end
    end

    if (d_req && d_ack) begin
      d_req <= 0;
      if (d_we)
        wq <= 0;
      else if (gk >= 9'd86) begin
        gen    <= gcr(d_rd[7:2] ^ gprev);
        gprev  <= d_rd[7:2];
        g_busy <= 0;
      end else begin
        case (g_rd)
        2'd0: g_b0 <= d_rd;
        2'd1: g_b1 <= d_rd;
        default: begin
          gen    <= gcr({swap2(d_rd[1:0]), swap2(g_b1[1:0]), swap2(g_b0[1:0])} ^ gprev);
          gprev  <= {swap2(d_rd[1:0]), swap2(g_b1[1:0]), swap2(g_b0[1:0])};
          g_busy <= 0;
        end
        endcase
        g_rd <= g_rd + 1'd1;
      end
    end

    // Decoded bytes go to the SRAM first
    if (wq && !d_req) begin
      d_req  <= 1;
      d_we   <= 1;
      d_addr <= wq_addr;
      d_wd   <= wq_data;
    end

    // Written nibbles
    if (wr_nib && dl && !dwp) begin
      case (ws)
      W_IDLE: if (io_wd == 8'hD5) ws <= W_D5;
      W_D5:   ws <= (io_wd == 8'hAA) ? W_AA : (io_wd == 8'hD5) ? W_D5 : W_IDLE;
      W_AA: begin
        wk    <= 0;
        wprev <= 0;
        wm86  <= 0;
        wfld  <= 0;
        wdrv  <= drive;
        wtrk  <= track;
        wps   <= wsec_ok ? wsec : gs;
        wpo   <= dpo;
        ws    <= (io_wd == 8'h96) ? W_ADDR : (io_wd == 8'hAD && track < 6'd35) ? W_DATA : W_IDLE;
        wsec_ok <= 0;
      end
      W_ADDR: begin
        wk <= wk + 1'd1;
        if (wk == 9'd4) wn4 <= io_wd;
        if (wk == 9'd5) begin
          wsec    <= ((wn4[3:0] << 1) | 4'd1) & io_wd[3:0];
          wsec_ok <= 1;
          ws      <= W_IDLE;
        end
      end
      W_DATA: begin
        if (!wun[6])
          ws <= W_IDLE;
        else begin
          wk    <= wk + 1'd1;
          wprev <= wv;
          if (wk < 9'd86)
            waux[wk[6:0]] <= wv;
          else if (wk < 9'd342) begin
            wq      <= 1;
            wq_addr <= w_sec + {11'd0, wk[7:0] - 8'd86};
            wq_data <= {wv, swap2(wlo)};
            if (wdrv) dirty1[wtrk] <= 1'b1;
            else      dirty0[wtrk] <= 1'b1;
            if (wm86 == 7'd85) begin
              wm86 <= 0;
              wfld <= wfld + 1'd1;
            end else
              wm86 <= wm86 + 1'd1;
          end else
            ws <= W_IDLE;
        end
      end
      default: ws <= W_IDLE;
      endcase
    end
  end

  if (clr0) dirty0 <= 0;
  if (clr1) dirty1 <= 0;
end

endmodule
