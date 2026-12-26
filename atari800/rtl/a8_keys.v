// PS/2 keyboard for the Phoenix Atari 800XL core: a PS/2 receiver, the Atari's
// keys as POKEY scans them (map in a8_keymap.hex, made by gen_tables.py), the
// console keys, and the raw scan codes for the menu.

`timescale 1ns / 1ps

module a8_keys
   ( input             clk           // 54MHz
   , input             reset
   , input             ps2_clk
   , input             ps2_data
   , input             hold          // the Atari stands still: take no new keys
   , input             atari_keys    // the symbols are where the Atari has them
   , input             space         // the controllers' second button
   // POKEY's scan
   , input       [5:0] scan
   , output reg  [1:0] resp = 2'b11
   , output reg        start = 0, select = 0, option = 0
   , output     [15:0] keypad        // a 5200's, by POKEY's codes: 1-3 START 4-6 PAUSE 7-9 RESET * 0 # -
   , output reg        k_menu = 0    // one clock each
   , output reg        k_swap = 0
   // Scan codes, for the menu
   , output reg        ev = 0
   , output reg  [7:0] ev_code = 0
   , output reg  [1:0] ev_flags = 0  // released, E0
   );

// PS/2 receiver

reg  [7:0] cf = 8'hFF;            // clock filter
reg        pclk = 1, pclk_d = 1;
reg  [1:0] pdat = 2'b11;
reg  [3:0] bits = 0;
reg [10:0] sr = 0;
reg [16:0] tmo = 0;               // frame time-out
reg        code_stb = 0;
reg  [7:0] code = 0;

always @(posedge clk) begin
  cf   <= {cf[6:0], ps2_clk};
  pdat <= {pdat[0], ps2_data};
  if (cf == 8'hFF) pclk <= 1;
  else if (cf == 8'h00) pclk <= 0;
  pclk_d   <= pclk;
  code_stb <= 0;

  if (pclk_d && !pclk) begin      // falling edge: a bit
    tmo <= 0;
    sr  <= {pdat[1], sr[10:1]};
    if (bits == 4'd10) begin
      bits <= 0;
      if (!sr[1] && pdat[1]) begin   // start bit 0 (now in sr[1]), stop bit 1
        code     <= sr[9:2];
        code_stb <= 1;
      end
    end else
      bits <= bits + 1'd1;
  end else if (tmo != 17'h1FFFF)
    tmo <= tmo + 1'd1;
  else
    bits <= 0;                    // 2.4ms without a clock: start again

  if (reset) bits <= 0;
end

// ---------------------------------------------------------------------------
// The map has four rows of 512 ({E0, scan code}): 0 the Atari's layout; 1-3 the
// symbols where a PC has them: 1 plain, 2 with Shift, 3 with Control.  Its
// values: bit 7 a key (5:0); bit 6 the Atari must see Shift, bit 8 it must not,
// both: it must see Control and no Shift.
//
// POKEY takes a key when it finds it in two scans, and looks at Shift and
// Control in each, so they may change together with the key.

reg  [8:0] map [0:2047];
initial $readmemh("a8_keymap.hex", map);
reg  [8:0] mq = 0;
reg        e0 = 0, brk = 0, brk_l = 0;
reg  [8:0] code_l = 0;
reg  [1:0] row = 0;
reg        v1 = 0, v2 = 0;          // the map's address, its output are valid
reg        last_v = 0;              // code_l is held down: the keyboard repeats it
reg        ctrl = 0, shift = 0, k_break = 0;
reg [63:0] key = 0;
reg  [1:0] force_m = 0;             // {bit 8, bit 6} of the key
reg  [5:0] fkey = 0;                // the key they are for

wire repeated = last_v && !brk && code_l == {e0, code};

always @(posedge clk) begin
  k_menu <= 0; k_swap <= 0; ev <= 0;
  mq <= map[{row, code_l}];
  v1 <= 0;
  v2 <= v1;
  if (code_stb) begin
    if (code == 8'hE0) e0 <= 1;
    else if (code == 8'hF0) brk <= 1;
    else begin
      code_l   <= {e0, code};
      brk_l    <= brk;
      e0       <= 0;
      brk      <= 0;
      last_v   <= !brk;
      v1       <= !repeated;
      // (a release goes through all rows: Shift may have changed since)
      row      <= (brk || atari_keys) ? 2'd0 : ctrl ? 2'd3 : shift ? 2'd2 : 2'd1;
      ev_code  <= code;
      ev_flags <= {brk, e0};
      ev       <= 1;
    end
  end
  if (v1 && brk_l && row != 2'd3) begin
    row <= row + 1'd1;
    v1  <= 1;
  end
  if (v2) begin
    if (mq[7]) begin
      if (brk_l) begin
        key[mq[5:0]] <= 0;
        if (fkey == mq[5:0]) force_m <= 0;
      end else if (!hold) begin
        key[mq[5:0]] <= 1;
        fkey         <= mq[5:0];
        force_m      <= {mq[8], mq[6]};
      end
    end else
      case (mq[3:0])
      4'd1:  k_break <= !brk_l && !hold;
      4'd2:  k_menu  <= !brk_l;
      4'd3:  k_swap  <= !brk_l && !hold;
      4'd6:  start   <= !brk_l && !hold;
      4'd7:  select  <= !brk_l && !hold;
      4'd8:  option  <= !brk_l && !hold;
      4'd9:  shift   <= !brk_l;
      4'd10: ctrl    <= !brk_l;
      default: ;
      endcase
  end
  if (reset) begin
    key <= 0; force_m <= 0; e0 <= 0; brk <= 0; last_v <= 0;
    ctrl <= 0; shift <= 0; k_break <= 0; start <= 0; select <= 0; option <= 0;
  end
end

// (* is also the comma, # the full stop and Return)
assign keypad = {key[31], key[30], key[26], start, key[24], key[29], key[27], select, key[51], key[53], key[48], option
               , key[7] | key[32], key[50], key[34] | key[12], 1'b0};

wire [5:0] n    = ~scan;
wire       sh_o = force_m == 2'b01 || (shift && force_m == 2'b00);
wire       ct_o = ctrl || force_m == 2'b11;
always @(posedge clk) begin
  resp[0] <= !(key[n] || (space && n == 6'd33));
  resp[1] <= !(scan[5:4] == 2'b00 ? k_break : scan[5:4] == 2'b10 ? sh_o : scan[5:4] == 2'b11 ? ct_o : 1'b0);
end

endmodule
