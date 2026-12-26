// Cartridges for the Phoenix Atari 800XL core: up to 256K in the SRAM.
//
// kind  0 none                          1 8K at A000 (2K, 4K: repeated)
//       2 16K                           3 OSS "M091"
//       4 OSS "043M" (the loader reorders "034M" ones to it)
//       5 8K banks at A000 by address, D5s0-D5sF (s = sel): bits 2:0 the bank (inverted
//         with inv), bit 3 off: Williams, Express, Diamond, SpartaDOS X
//       6 XEGS: bank at 8000, the last one at A000        7 the same with off (bit 7)
//       8 MegaCart: 16K banks, bit 7 off
//       9 8K banks at A000 by address, D500-D51F: bits 3:0, bit 4 off: AtariMax, Turbosoft
//      10 Atrax: 8K banks at A000, bit 7 off
//      11 8K, off with any access to D5xx                 12 the same with 16K
//      13 Bounty Bob Strikes Back: two 4K banks at 8000 and 9000, 8K fixed at A000
//      14 SIC!: 16K banks, bit 5 8000 on, bit 6 A000 off
//      15 8K at 8000
//
// In a 5200, at 4000-BFFF:
//       8 Super Cart: 32K banks               13 Bounty Bob: 4K banks at 4000 and 5000, 8K at 8000
//       others: 32K

`timescale 1ns / 1ps

module a8_cart
   ( input             clk
   , input             reset         // the machine's
   , input             is52
   , input       [3:0] kind
   , input       [4:0] mask          // the 8K banks there are, less one
   , input       [3:0] sel
   , input             inv
   // the bus: step at the end of a cycle of the CPU
   , input             step
   , input             we
   , input      [15:0] a
   , input       [7:0] d
   , output reg        rd4, rd5      // there is something at 8000, A000
   , output     [17:0] ca            // address in the cartridge for a
   , output            floats        // nothing drives the bus there
   , output      [7:0] d5q           // reading D5xx
   );

reg [4:0] bank = 0;
reg       off = 0;
reg       on8 = 0, offa = 0;         // SIC!
reg [2:0] oss = 1;
reg [1:0] b8 = 0, b9 = 0;
wire      d5 = a[15:8] == 8'hD5;

wire      sc52 = is52 && kind == 4'd8;
wire      bb52 = is52 && kind == 4'd13;

always @(posedge clk) begin
  if (step && d5 && !is52) begin
    case (kind)
    4'd3: oss <= {1'b0, a[0], !a[3]};
    4'd4: oss <= a[3] ? 3'd7 : a[1:0] == 2'd2 ? 3'd6 : a[1:0] == 2'd1 ? {2'b10, a[2]} : a[1:0] == 2'd0 ? {2'b00, a[2]} : 3'd2;
    4'd5: if (a[7:4] == sel) begin off <= a[3]; bank <= {2'b00, a[2:0] ^ {3{inv}}}; end
    4'd9: if (a[7:5] == 3'd0) begin off <= a[4]; if (!a[4]) bank <= {1'b0, a[3:0]}; end
    4'd11, 4'd12: off <= 1;
    default: ;
    endcase
    if (we)
      case (kind)
      4'd6: bank <= d[4:0];
      4'd7: begin bank <= d[4:0]; off <= d[7]; end
      4'd8: begin bank <= {d[3:0], 1'b0}; off <= d[7]; end
      4'd10: begin bank <= {1'b0, d[3:0]}; off <= d[7]; end
      4'd14: if (a[7:5] == 3'd0) begin bank <= {d[3:0], 1'b0}; on8 <= d[5]; offa <= d[6]; end
      default: ;
      endcase
  end
  if (step && kind == 4'd13 && a[15:13] == (is52 ? 3'b010 : 3'b100) && a[11:4] == 8'hFF && (a[3:0] >= 4'h6 && a[3:0] <= 4'h9)) begin
    // 6-9: banks 0-3
    if (a[12]) b9 <= a[1:0] ^ 2'b10; else b8 <= a[1:0] ^ 2'b10;
  end
  if (step && sc52 && a[15:6] == 10'b1011_1111_11) begin
    // BFCx, BFDx: two bits each; BFE0-BFFF: the last one
    if (a[5]) bank <= 5'h0F;
    else if (a[4]) bank[1:0] <= a[3:2];
    else bank[3:2] <= a[3:2];
  end
  if (reset) begin
    bank <= sc52 ? 5'h0F : 5'h00; off <= 0; on8 <= 0; offa <= 0; b8 <= 0; b9 <= 0;
    oss  <= (kind == 4'd4) ? 3'd0 : 3'd1;
  end
end

always @* begin
  rd5 = !off; rd4 = 0;
  case (kind)
  4'd0: rd5 = 0;
  4'd2, 4'd6, 4'd7, 4'd8, 4'd12, 4'd13: rd4 = !off;
  4'd3: rd5 = oss[1:0] != 2'd0;
  4'd4: rd5 = oss != 3'd7;
  4'd14: begin rd4 = on8; rd5 = !offa; end
  4'd15: begin rd4 = 1; rd5 = 0; end
  default: ;
  endcase
end

wire hi = a[13];                     // A000-BFFF
reg [5:0] pg;                        // 4K pages
always @* begin
  pg = {bank & mask, a[12]};
  case (kind)
  4'd2, 4'd12: pg = {4'd0, hi, a[12]};
  4'd3: pg = {4'd0, a[12] ? 2'd0 : oss[1:0]};
  4'd4: pg = {3'd0, a[12] ? 3'd3 : oss};
  4'd6, 4'd7: if (hi) pg = {mask, a[12]};
  4'd8, 4'd14: pg = {(bank & mask) | {4'd0, hi}, a[12]};
  4'd13: pg = hi ? {5'd4, a[12]} : {3'd0, a[12], a[12] ? b9 : b8};
  4'd1, 4'd11, 4'd15: pg = {5'd0, a[12]};
  default: ;
  endcase
  if (is52) begin
    pg = {3'd0, !a[14], a[13:12]};                         // (the address less 4000)
    if (sc52) pg[5:3] = bank[2:0] & mask[4:2];
    if (bb52) pg = a[15] ? {5'd4, a[12]} : {3'd0, a[12], a[12] ? b9 : b8};
  end
end
assign ca     = {pg, a[11:0]};
assign floats = is52 ? kind == 4'd0 : kind == 4'd4 && !a[12] && oss == 3'd6;
assign d5q    = (kind == 4'd14 && a[7:5] == 3'd0) ? {1'b0, offa, on8, 1'b0, bank[4:1]} : 8'hFF;

endmodule
