// The PS/2 keyboard as the TI-99/4A's: what Tursi's PS/2 keyboard adapter
// (KeyboardGCC, used with permission) does, in logic.  The tables are its
// own; the decoder follows its decode() step by step: the reference counts
// of FCTN, SHIFT and CTRL, the shift or function key of the last character
// that is let go early, the repeats that are ignored, the arrows with
// Scroll Lock, Num Lock, and = with FCTN only if CTRL is down (QUIT).
// Caps Lock and Num Lock start on.
//
// Different from the adapter: the lock keys' lights are not driven, the
// cheat code is not there, and Alt-F11 and Alt-F12 (its external outputs)
// are Overdrive and the menu.

`timescale 1ns / 1ps

module ti_keys
   ( input             clk
   , input             reset
   , input             stb            // a scan code came
   , input       [7:0] code
   , input             menu           // the menu is on: no key is down
   , input       [2:0] col            // the 9901's P2-P4 (keyboard column)
   , input             alpha_n        // P5: Alpha Lock is looked at
   , output      [7:0] rows           // INT3-INT10, 0 = down
   , output reg        altf11 = 0     // one clock
   , output reg        altf12 = 0
   );

   reg [13:0] map [0:511];
   reg [13:0] mq = 0;
   initial $readmemh("ti_keymap.hex", map);

   reg        up = 0, ext = 0, shift = 0, lshift = 0;
   reg        caps = 1, num = 1, scroll = 0;
   reg  [1:0] ignore = 0;
   reg  [3:0] nf = 0, ns = 0, nc = 0;       // the reference counts
   reg        lastv = 0;                    // the last key pressed
   reg  [7:0] last = 0;
   reg        meta = 0;                     // it needed a key that wasn't
   reg  [1:0] metak = 0;                    // pressed: 0 FCTN 1 SHIFT 2 CTRL
   reg  [5:0] lastrc = 0;
   reg  [3:0] extkey = 0;                   // Alt-F9 to F12 are held

   reg  [7:0] m [0:7];                      // the matrix: m[column][row]
   integer    k;
   initial for (k = 0; k < 8; k = k + 1) m[k] = 8'hFF;

   // The console's column numbers to the tables'
   reg  [2:0] tc;
   always @* case (col)
     3'd0:    tc = 3'd7;
     3'd1:    tc = 3'd3;
     3'd2:    tc = 3'd5;
     3'd3:    tc = 3'd1;
     3'd4:    tc = 3'd6;
     3'd5:    tc = 3'd2;
     default: tc = 3'd0;                    // the joysticks: no keys there
   endcase
   assign rows = !alpha_n ? (caps ? 8'hEF : 8'hFF) : m[tc];

   reg  [7:0] sc = 0;
   localparam S_IDLE = 0, S_CODE = 1, S_MAP = 2, S_MAP2 = 3, S_META = 4,
              S_META2 = 5, S_K1 = 6, S_K2 = 7, S_END = 8;
   reg  [3:0] st = S_IDLE;

   // Num Lock off: the keypad's keys are the extended ones.  Scroll Lock:
   // the arrows are E S D X.
   wire       isnum = sc == 8'h69 || sc == 8'h6B || sc == 8'h6C || sc == 8'h70
                   || sc == 8'h71 || sc == 8'h72 || sc == 8'h74 || sc == 8'h75
                   || sc == 8'h7A || sc == 8'h7D;
   wire       e1 = ext || (!num && isnum);
   wire       arrow = scroll && e1 && (sc == 8'h75 || sc == 8'h6B || sc == 8'h72 || sc == 8'h74);
   wire [6:0] sc2 = !arrow ? sc[6:0] : sc == 8'h75 ? 7'h24 : sc == 8'h6B ? 7'h1B
                  : sc == 8'h72 ? 7'h22 : 7'h23;
   reg        e2 = 0;
   reg  [6:0] sc3 = 0;
   wire       shifted = shift || lshift;
   wire [3:0] fkey = {sc == 8'h07, sc == 8'h78, sc == 8'h09, sc == 8'h01};

   wire       v1 = mq[13], v2 = mq[6];
   wire [2:0] r1 = mq[12:10], c1 = mq[9:7], r2 = mq[5:3], c2 = mq[2:0];
   wire       m1 = v1 && c1 == 7 && r1 >= 4 && r1 <= 6;
   wire       m2 = v2 && c2 == 7 && r2 >= 4 && r2 <= 6;
   wire [2:0] metar = {1'b1, metak};

   // One key: {row, column}, up or down
   reg        p_go, p_up;
   reg  [5:0] p_rc;
   always @* begin
      p_go = 0;
      p_up = up;
      p_rc = mq[12:7];
      case (st)
        S_META:  begin p_go = 1; p_up = 1; p_rc = {metar, 3'd7}; end
        S_META2: begin p_go = 1; p_up = 1; p_rc = lastrc; end
        S_K1:    p_go = v1;
        S_K2:    begin p_go = v2; p_rc = mq[5:0]; end
        default: ;
      endcase
   end
   wire       p_ref = p_rc[2:0] == 7 && p_rc[5] && p_rc[4:3] != 3;
   wire [3:0] p_n = p_rc[4:3] == 0 ? nf : p_rc[4:3] == 1 ? ns : nc;
   wire [3:0] p_n2 = p_up ? (p_n != 0 ? p_n - 4'd1 : 4'd0)
                          : (p_n != 15 ? p_n + 4'd1 : p_n);

   always @(posedge clk) begin
      altf11 <= 0;
      altf12 <= 0;
      mq <= map[{e2, !e2 && shifted, sc3}];

      if (p_go) begin
         if (p_ref) begin
            case (p_rc[4:3])
              2'd0:    nf <= p_n2;
              2'd1:    ns <= p_n2;
              default: nc <= p_n2;
            endcase
            m[7][p_rc[5:3]] <= p_n2 == 0;
         end else
           m[p_rc[2:0]][p_rc[5:3]] <= p_up;
      end

      case (st)
        S_IDLE:
           if (stb) begin sc <= code == 8'h83 ? 8'h7F : code; st <= S_CODE; end
        S_CODE: begin
           st <= S_IDLE;
           if (sc == 8'h55 && nc == 0 && nf != 0) begin   // no QUIT
              up <= 0;
              ext <= 0;
           end else if (ignore != 0) begin
              if (sc != 8'hF0) ignore <= ignore - 2'd1;
           end else
             case (sc)
               8'hFA, 8'hEE, 8'hFE, 8'hFC, 8'h00, 8'hFF: ;
               8'hAA: begin nf <= 0; ns <= 0; nc <= 0; m[7][6:4] <= 3'b111; end
               8'hF0: up <= 1;
               8'hE0: ext <= 1;
               8'hE1: ignore <= 2;
               8'h12, 8'h59: begin
                  if (!ext) shift <= !up;
                  ext <= 0;
                  up <= 0;
               end
               8'h58, 8'h77: begin
                  if (!ext && !up) begin
                     if (sc[5]) num <= !num; else caps <= !caps;
                     nf <= 0; ns <= 0; nc <= 0; m[7][6:4] <= 3'b111;
                  end
                  ext <= 0;
                  up <= 0;
               end
               default:
                  if (sc == 8'h7E && !ext) begin
                     if (!up) begin
                        scroll <= !scroll;
                        nf <= 0; ns <= 0; nc <= 0; m[7][6:4] <= 3'b111;
                     end
                     up <= 0;
                  end else if (fkey != 0 && (up ? extkey != 0 : nf != 0)) begin
                     if (up) begin lshift <= 0; lastv <= 0; end
                     else begin           // (not its repeats)
                        altf11 <= fkey[2] && !extkey[2];
                        altf12 <= fkey[3] && !extkey[3];
                     end
                     extkey <= up ? extkey & ~fkey : extkey | fkey;
                     up <= 0;
                     ext <= 0;
                  end else if (!sc[7]) begin
                     e2 <= e1 && !arrow;
                     sc3 <= sc2;
                     st <= S_MAP;
                  end else begin
                     if (up) begin lshift <= 0; lastv <= 0; end
                     up <= 0;
                     ext <= 0;
                  end
             endcase
        end
        S_MAP: st <= S_MAP2;                // the table's entry is read
        S_MAP2: begin
           if (!e2 && shifted) lshift <= 1;
           if (up || !lastv || last != {e2, sc3}) begin
              lastv <= 1;
              last <= {e2, sc3};
              st <= S_K1;
              if (!up) begin
                 meta <= 0;
                 if (meta && !(v1 && c1 == 7) && !(v2 && c2 == 7)
                     && !(v1 && r1 == metar) && !(v2 && r2 == metar))
                   st <= S_META;
              end
           end else
             st <= S_END;
        end
        S_META:  st <= S_META2;
        S_META2: st <= S_K1;
        S_K1:    st <= S_K2;
        S_K2: begin
           if (v2 && !up) begin
              if (v1 && c1 == 7) begin
                 meta <= m1; metak <= r1[1:0]; lastrc <= mq[5:0];
              end else if (c2 == 7) begin
                 meta <= m2; metak <= r2[1:0]; lastrc <= mq[12:7];
              end
           end
           st <= S_END;
        end
        S_END: begin
           if (up) begin lshift <= 0; lastv <= 0; end
           up <= 0;
           ext <= 0;
           st <= S_IDLE;
        end
        default: st <= S_IDLE;
      endcase

      if (reset || menu) begin
         for (k = 0; k < 8; k = k + 1) m[k] <= 8'hFF;
         nf <= 0; ns <= 0; nc <= 0;
         meta <= 0;
         lastv <= 0;
         lshift <= 0;
         extkey <= 0;
      end
      if (reset) begin
         st <= S_IDLE;
         up <= 0; ext <= 0; shift <= 0; ignore <= 0;
      end
   end
endmodule
