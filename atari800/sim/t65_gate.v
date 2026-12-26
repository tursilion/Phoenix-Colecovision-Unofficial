// Simulation only: a8_t65 with its clock stopped between its cycles, so that
// the simulator doesn't work out the CPUs' logic in every clock.  It runs on
// for some clocks after a reset: T65 takes two to come out of it, and with the
// clock stopped the CPU missed its first cycles (and a false NMI in them, which
// hung every start but the first on the board).
module a8_t65
   ( input Clk, Res_n, Enable, Rdy, IRQ_n, NMI_n, output R_W_n, Sync, output [15:0] A
   , input [7:0] DI, output [7:0] \DO  );
reg on = 1;
reg [2:0] settle = 7;
always @(negedge Clk) begin
  settle <= !Res_n ? 3'd7 : settle - (settle != 0);
  on <= Enable | !Res_n | settle != 0;
end
a8_t65_core core (.Clk(Clk & on), .Res_n(Res_n), .Enable(Enable), .Rdy(Rdy), .IRQ_n(IRQ_n), .NMI_n(NMI_n)
  , .R_W_n(R_W_n), .Sync(Sync), .A(A), .DI(DI), .\DO (\DO ));
endmodule
