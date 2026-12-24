// PS/2 keyboard for the Apple IIe.
//
// Receives scan codes (set 2) and turns them into Apple key codes:
// ASCII with Shift, Ctrl and Caps Lock (on at power-up, like most IIe
// users kept it; it only affects letters), the arrows as $08/$15/$0B/$0A,
// Backspace as the left arrow ($08), Delete as $7F.  key_stb pulses with
// each key (the keyboard's own auto-repeat repeats it).
//
// Left Alt / left Windows key = Open Apple, right Alt / right Windows /
// menu key = Closed Apple (the IIe's buttons 0 and 1).
//
// Other keys give codes for the loader's menus (special, >= $80):
// F1-F12 = $81-$8C, Page Up/Down = $8D/$8E, Home/End = $8F/$90,
// Ctrl+Alt+Del = $91, Ctrl+Alt+Backspace = $92.  The core
// uses F12 (disk menu), F9 (monitor type), Ctrl+Alt+Del (Ctrl+Reset) and
// Ctrl+Alt+Backspace (restart).

`timescale 1ns / 1ps

module a2_keyboard
   ( input             clk           // 25MHz
   , input             reset
   , input             ps2_clk
   , input             ps2_data

   , output reg  [7:0] key = 0       // the last key's code
   , output reg        key_stb = 0   // one clock per key press
   , output reg        akd = 0       // a key is down
   , output reg        open_apple = 0
   , output reg        closed_apple = 0
   , output            ctrl
   , output            alt
   );

// ---------------------------------------------------------------------------
// PS/2 receiver

reg  [7:0] cf = 8'hFF;            // clock filter
reg        pclk = 1, pclk_d = 1;
reg  [1:0] pdat = 2'b11;
reg  [3:0] bits = 0;
reg [10:0] sr = 0;
reg [15:0] tmo = 0;               // frame time-out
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
  end else if (tmo != 16'hFFFF)
    tmo <= tmo + 1'd1;
  else
    bits <= 0;                    // 2.6ms without a clock: start again

  if (reset) bits <= 0;
end

// ---------------------------------------------------------------------------
// Scan codes

reg e0 = 0, brk = 0;
reg lshift = 0, rshift = 0, lctrl = 0, rctrl = 0, lalt = 0, ralt = 0;
reg caps = 1;
reg [7:0] down_code = 0;          // the key that set akd

assign ctrl = lctrl | rctrl;
assign alt  = lalt | ralt;
wire   shift = lshift | rshift;

// Unshifted / shifted ASCII of the main keys (0 = none)
reg [7:0] a_lo, a_hi;
always @* begin
  a_lo = 8'h00; a_hi = 8'h00;
  case (code)
  8'h1C: begin a_lo = "a"; a_hi = "A"; end
  8'h32: begin a_lo = "b"; a_hi = "B"; end
  8'h21: begin a_lo = "c"; a_hi = "C"; end
  8'h23: begin a_lo = "d"; a_hi = "D"; end
  8'h24: begin a_lo = "e"; a_hi = "E"; end
  8'h2B: begin a_lo = "f"; a_hi = "F"; end
  8'h34: begin a_lo = "g"; a_hi = "G"; end
  8'h33: begin a_lo = "h"; a_hi = "H"; end
  8'h43: begin a_lo = "i"; a_hi = "I"; end
  8'h3B: begin a_lo = "j"; a_hi = "J"; end
  8'h42: begin a_lo = "k"; a_hi = "K"; end
  8'h4B: begin a_lo = "l"; a_hi = "L"; end
  8'h3A: begin a_lo = "m"; a_hi = "M"; end
  8'h31: begin a_lo = "n"; a_hi = "N"; end
  8'h44: begin a_lo = "o"; a_hi = "O"; end
  8'h4D: begin a_lo = "p"; a_hi = "P"; end
  8'h15: begin a_lo = "q"; a_hi = "Q"; end
  8'h2D: begin a_lo = "r"; a_hi = "R"; end
  8'h1B: begin a_lo = "s"; a_hi = "S"; end
  8'h2C: begin a_lo = "t"; a_hi = "T"; end
  8'h3C: begin a_lo = "u"; a_hi = "U"; end
  8'h2A: begin a_lo = "v"; a_hi = "V"; end
  8'h1D: begin a_lo = "w"; a_hi = "W"; end
  8'h22: begin a_lo = "x"; a_hi = "X"; end
  8'h35: begin a_lo = "y"; a_hi = "Y"; end
  8'h1A: begin a_lo = "z"; a_hi = "Z"; end
  8'h16: begin a_lo = "1"; a_hi = "!"; end
  8'h1E: begin a_lo = "2"; a_hi = "@"; end
  8'h26: begin a_lo = "3"; a_hi = "#"; end
  8'h25: begin a_lo = "4"; a_hi = "$"; end
  8'h2E: begin a_lo = "5"; a_hi = "%"; end
  8'h36: begin a_lo = "6"; a_hi = "^"; end
  8'h3D: begin a_lo = "7"; a_hi = "&"; end
  8'h3E: begin a_lo = "8"; a_hi = "*"; end
  8'h46: begin a_lo = "9"; a_hi = "("; end
  8'h45: begin a_lo = "0"; a_hi = ")"; end
  8'h4E: begin a_lo = "-"; a_hi = "_"; end
  8'h55: begin a_lo = "="; a_hi = "+"; end
  8'h54: begin a_lo = "["; a_hi = "{"; end
  8'h5B: begin a_lo = "]"; a_hi = "}"; end
  8'h5D: begin a_lo = "\\"; a_hi = "|"; end
  8'h4C: begin a_lo = ";"; a_hi = ":"; end
  8'h52: begin a_lo = "'"; a_hi = "\""; end
  8'h0E: begin a_lo = "`"; a_hi = "~"; end
  8'h41: begin a_lo = ","; a_hi = "<"; end
  8'h49: begin a_lo = "."; a_hi = ">"; end
  8'h4A: begin a_lo = "/"; a_hi = "?"; end
  8'h29: begin a_lo = " "; a_hi = " "; end
  8'h5A: begin a_lo = 8'h0D; a_hi = 8'h0D; end   // Enter
  8'h66: begin a_lo = 8'h08; a_hi = 8'h08; end   // Backspace = left arrow
  8'h0D: begin a_lo = 8'h09; a_hi = 8'h09; end   // Tab
  8'h76: begin a_lo = 8'h1B; a_hi = 8'h1B; end   // Esc
  // keypad (Num Lock ignored: digits)
  8'h70: begin a_lo = "0"; a_hi = "0"; end
  8'h69: begin a_lo = "1"; a_hi = "1"; end
  8'h72: begin a_lo = "2"; a_hi = "2"; end
  8'h7A: begin a_lo = "3"; a_hi = "3"; end
  8'h6B: begin a_lo = "4"; a_hi = "4"; end
  8'h73: begin a_lo = "5"; a_hi = "5"; end
  8'h74: begin a_lo = "6"; a_hi = "6"; end
  8'h6C: begin a_lo = "7"; a_hi = "7"; end
  8'h75: begin a_lo = "8"; a_hi = "8"; end
  8'h7D: begin a_lo = "9"; a_hi = "9"; end
  8'h71: begin a_lo = "."; a_hi = "."; end
  8'h79: begin a_lo = "+"; a_hi = "+"; end
  8'h7B: begin a_lo = "-"; a_hi = "-"; end
  8'h7C: begin a_lo = "*"; a_hi = "*"; end
  // function keys
  8'h05: begin a_lo = 8'h81; a_hi = 8'h81; end
  8'h06: begin a_lo = 8'h82; a_hi = 8'h82; end
  8'h04: begin a_lo = 8'h83; a_hi = 8'h83; end
  8'h0C: begin a_lo = 8'h84; a_hi = 8'h84; end
  8'h03: begin a_lo = 8'h85; a_hi = 8'h85; end
  8'h0B: begin a_lo = 8'h86; a_hi = 8'h86; end
  8'h83: begin a_lo = 8'h87; a_hi = 8'h87; end
  8'h0A: begin a_lo = 8'h88; a_hi = 8'h88; end
  8'h01: begin a_lo = 8'h89; a_hi = 8'h89; end
  8'h09: begin a_lo = 8'h8A; a_hi = 8'h8A; end
  8'h78: begin a_lo = 8'h8B; a_hi = 8'h8B; end
  8'h07: begin a_lo = 8'h8C; a_hi = 8'h8C; end
  default: ;
  endcase
end

// Extended (E0) keys
reg [7:0] a_e0;
always @* begin
  case (code)
  8'h6B: a_e0 = 8'h08;            // left
  8'h74: a_e0 = 8'h15;            // right
  8'h75: a_e0 = 8'h0B;            // up
  8'h72: a_e0 = 8'h0A;            // down
  8'h71: a_e0 = 8'h7F;            // Delete
  8'h5A: a_e0 = 8'h0D;            // keypad Enter
  8'h4A: a_e0 = "/";              // keypad /
  8'h7D: a_e0 = 8'h8D;            // Page Up
  8'h7A: a_e0 = 8'h8E;            // Page Down
  8'h6C: a_e0 = 8'h8F;            // Home
  8'h69: a_e0 = 8'h90;            // End
  default: a_e0 = 8'h00;
  endcase
end

wire is_letter = a_lo >= "a" && a_lo <= "z";
wire [7:0] asc0 = e0 ? a_e0 :
                  is_letter ? ((caps | shift) ? a_hi : a_lo) :
                  shift ? a_hi : a_lo;
// Ctrl: letters and @ [ \ ] ^ _ become control codes
wire ctrlable = (asc0 >= 8'h40 && asc0 <= 8'h7E && asc0 != 8'h60);
wire [7:0] asc1 = (ctrl && ctrlable && !asc0[7]) ? {3'b000, asc0[4:0]} : asc0;
// Ctrl+Alt+Del = $91, Ctrl+Alt+Backspace = $92
wire [7:0] asc = (ctrl && alt && e0 && code == 8'h71) ? 8'h91 :
                 (ctrl && alt && !e0 && code == 8'h66) ? 8'h92 : asc1;

always @(posedge clk) begin
  key_stb <= 0;
  if (reset) begin
    e0 <= 0; brk <= 0;
    lshift <= 0; rshift <= 0; lctrl <= 0; rctrl <= 0; lalt <= 0; ralt <= 0;
    open_apple <= 0; closed_apple <= 0; akd <= 0;
  end else if (code_stb) begin
    if (code == 8'hE0)
      e0 <= 1;
    else if (code == 8'hF0)
      brk <= 1;
    else begin
      e0  <= 0;
      brk <= 0;
      case ({e0, code})
      9'h012: lshift <= !brk;
      9'h059: rshift <= !brk;
      9'h014: lctrl  <= !brk;
      9'h114: rctrl  <= !brk;
      9'h011: begin lalt <= !brk; open_apple <= !brk; end
      9'h111: begin ralt <= !brk; closed_apple <= !brk; end
      9'h11F: open_apple <= !brk;          // left Windows
      9'h127, 9'h12F: closed_apple <= !brk; // right Windows, menu
      9'h058: if (!brk) caps <= !caps;
      default:
        if (asc != 8'h00) begin
          if (!brk) begin
            key       <= asc;
            key_stb   <= 1;
            akd       <= 1;
            down_code <= code;
          end else if (code == down_code)
            akd <= 0;
        end
      endcase
    end
  end
end

endmodule
