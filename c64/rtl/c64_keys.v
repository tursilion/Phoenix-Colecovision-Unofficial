// PS/2 keyboard for the Phoenix C64 core: a PS/2 receiver, the C64's 8x8 key
// matrix (map in c64_keymap.hex, made by gen_tables.py), and the raw scan
// codes for the loader's menu.

`timescale 1ns / 1ps

module c64_keys
   ( input             clk           // 54MHz
   , input             reset
   , input             ps2_clk
   , input             ps2_data
   , input             hold          // the menu is open: take no new keys
   , input             pc_keys       // the symbols are where a PC has them
   , input             space         // the controllers' second button
   // Matrix: columns driven low (by port A), rows read, and the other way
   , input       [7:0] col_n, row_n
   , output reg  [7:0] row_o, col_o  // 0 = pulled low through a key
   , output reg        k_restore = 0
   , output reg        k_menu = 0    // one clock each
   , output reg        k_swap = 0
   , output reg        k_reset = 0
   // Scan codes, for the loader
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
// Matrix
//
// The map has four rows of 512 ({E0, scan code}): 0 the C64's layout; 1-3 the
// symbols where a PC has them: 1 without Shift, 2 with it, 3 with the Commodore
// key.  Its values: bit 7 a key (5:0), with bit 6 the C64 must see Shift, with
// bit 8 it must not.  When Shift changes like that, the key follows 2.4ms later,
// so that a program that is just reading the matrix can't get the old Shift with
// the new key.

reg  [8:0] map [0:2047];
initial $readmemh("c64_keymap.hex", map);
reg  [8:0] mq = 0;
reg        e0 = 0, brk = 0, brk_l = 0;
reg  [8:0] code_l = 0;
reg  [1:0] row = 0;
reg        v1 = 0, v2 = 0;          // the map's address, its output are valid
reg        last_v = 0;              // code_l is held down: the keyboard repeats it
reg        ctrl = 0, alt = 0;
reg [63:0] key = 0;                 // column x 8 + row
reg        fshift = 0, unshift = 0;
reg  [5:0] fkey = 0;                // the key they are for
reg        pend = 0;
reg  [5:0] pkey = 0;
reg [16:0] ptime = 0;

wire       shift = key[15] | key[52];
wire       repeated = last_v && !brk && code_l == {e0, code};

always @(posedge clk) begin
  k_menu <= 0; k_swap <= 0; k_reset <= 0; ev <= 0;
  mq <= map[{row, code_l}];
  v1 <= 0;
  v2 <= v1;
  ptime <= ptime + 1'd1;
  if (pend && &ptime) begin
    pend      <= 0;
    key[pkey] <= 1;
  end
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
      row      <= (brk || !pc_keys) ? 2'd0 : key[61] ? 2'd3 : shift ? 2'd2 : 2'd1;
      ev_code  <= code;
      ev_flags <= {brk, e0};
      ev       <= 1;
      if (code == 8'h14) ctrl <= !brk;
      if (code == 8'h11) alt  <= !brk;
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
        if (fkey == mq[5:0]) begin fshift <= 0; unshift <= 0; end
        if (pkey == mq[5:0]) pend <= 0;
      end else if (!hold) begin
        if (pend) key[pkey] <= 1;
        fkey    <= mq[5:0];
        fshift  <= mq[6];
        unshift <= mq[8];
        pkey    <= mq[5:0];
        ptime   <= 0;
        pend    <= {unshift, fshift} != {mq[8], mq[6]};
        if ({unshift, fshift} == {mq[8], mq[6]}) key[mq[5:0]] <= 1;
      end
    end else
      case (mq[2:0])
      3'd1: k_restore <= !brk_l && !hold;
      3'd2: k_menu    <= !brk_l;
      3'd3: k_swap    <= !brk_l && !hold;
      3'd4: if (ctrl && alt && !hold) k_reset <= !brk_l;
            else if (!hold || brk_l) key[54] <= !brk_l;       // up arrow
      default: ;
      endcase
  end
  if (reset) begin
    key <= 0; fshift <= 0; unshift <= 0; pend <= 0; e0 <= 0; brk <= 0; last_v <= 0;
    k_restore <= 0; ctrl <= 0; alt <= 0;
  end
end

wire [63:0] k = {key[63:61], key[60] | space, key[59:53], key[52] & !unshift, key[51:16],
                 (key[15] & !unshift) | fshift, key[14:0]};
integer c, r;
always @(posedge clk)
  for (r = 0; r < 8; r = r + 1) begin
    row_o[r] <= !((k[r]      & ~col_n[0]) | (k[8 + r]  & ~col_n[1]) | (k[16 + r] & ~col_n[2]) |
                  (k[24 + r] & ~col_n[3]) | (k[32 + r] & ~col_n[4]) | (k[40 + r] & ~col_n[5]) |
                  (k[48 + r] & ~col_n[6]) | (k[56 + r] & ~col_n[7]));
    col_o[r] <= !(|(k[r * 8 +: 8] & ~row_n));
  end

endmodule
