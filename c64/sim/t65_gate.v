// Simulation only: c64_t65 with its clock stopped between its cycles, so that
// the simulator doesn't work out the CPUs' logic in every clock.  It runs on
// for some clocks after a reset, as T65 takes two to come out of it.
module c64_t65
   ( input Clk, Res_n, Enable, Rdy, IRQ_n, NMI_n, SO_n, output R_W_n, Sync, output [15:0] A
   , input [7:0] DI, output [7:0] \DO  );
reg on = 1, so = 1;
reg [2:0] settle = 7;
always @(negedge Clk) begin
  settle <= !Res_n ? 3'd7 : settle - (settle != 0);
  on <= Enable | !Res_n | settle != 0 | (SO_n != so);     // (the T65 looks at SO_n in every clock)
  so <= SO_n;
end
c64_t65_core core (.Clk(Clk & on), .Res_n(Res_n), .Enable(Enable), .Rdy(Rdy), .IRQ_n(IRQ_n), .NMI_n(NMI_n)
  , .SO_n(SO_n), .R_W_n(R_W_n), .Sync(Sync), .A(A), .DI(DI), .\DO (\DO ));
endmodule
