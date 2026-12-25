// The MSX keyboard matrix from PS/2 scan codes.
//
// msx_keymap.hex (gen_keymap.py) gives each key's row and bit.  F12 asks
// for the menu, Ctrl+Alt+Del for a reset.  While "menu" is on, keys that
// go down are the menu's and don't reach the matrix, but keys that come up
// do.

`timescale 1ns / 1ps

module msx_keys
   ( input             clk
   , input             reset
   , input             stb           // a scan code
   , input       [7:0] code
   , input             menu
   , input       [3:0] row
   , output reg  [7:0] cols = 8'hFF  // the row's keys, 0 = down
   , output reg        f12 = 0       // pulses
   , output reg        cad = 0
   );

reg  [7:0] map [0:511];
reg  [7:0] map_q = 0;
initial $readmemh("msx_keymap.hex", map);

reg        e0 = 0, up = 0;        // prefixes seen
reg        s1 = 0, s2 = 0, up1 = 0, up2 = 0;
reg  [8:0] a = 0, a2 = 0;
reg [87:0] keys = 88'd0;          // 1 = down
integer    i;

always @(posedge clk) begin
  map_q <= map[a];
  s1 <= 0;
  s2 <= s1;
  up2 <= up1;
  a2  <= a;
  f12 <= 0;
  cad <= 0;

  if (stb) begin
    if (code == 8'hE0)      e0 <= 1;
    else if (code == 8'hF0) up <= 1;
    else begin
      a   <= {e0, code};
      up1 <= up;
      s1  <= 1;
      e0  <= 0;
      up  <= 0;
    end
  end

  if (s2) begin
    if (map_q[7] && (up2 || !menu))
      for (i = 0; i < 88; i = i + 1)
        if (map_q[6:0] == i) keys[i] <= !up2;
    if (a2 == 9'h007 && !up2) f12 <= 1;
    if (a2 == 9'h171 && !up2 && keys[49] && (keys[50] || keys[52])) cad <= 1;
  end

  case (row)
  4'd0:  cols <= ~keys[7:0];
  4'd1:  cols <= ~keys[15:8];
  4'd2:  cols <= ~keys[23:16];
  4'd3:  cols <= ~keys[31:24];
  4'd4:  cols <= ~keys[39:32];
  4'd5:  cols <= ~keys[47:40];
  4'd6:  cols <= ~keys[55:48];
  4'd7:  cols <= ~keys[63:56];
  4'd8:  cols <= ~keys[71:64];
  4'd9:  cols <= ~keys[79:72];
  4'd10: cols <= ~keys[87:80];
  default: cols <= 8'hFF;
  endcase

  if (reset) begin
    e0   <= 0;
    up   <= 0;
    keys <= 88'd0;
  end
end

endmodule
