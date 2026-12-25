// Simulation only: c64_t65 with its clock stopped between its cycles, so that
// the simulator doesn't work out the CPUs' logic in every clock.
module c64_t65
   ( input Clk, Res_n, Enable, Rdy, IRQ_n, NMI_n, SO_n, output R_W_n, Sync, output [15:0] A
   , input [7:0] DI, output [7:0] \DO  );
reg on = 1, so = 1;
always @(negedge Clk) begin
  on <= Enable | !Res_n | (SO_n != so);     // (the T65 looks at SO_n in every clock)
  so <= SO_n;
end
c64_t65_core core (.Clk(Clk & on), .Res_n(Res_n), .Enable(Enable), .Rdy(Rdy), .IRQ_n(IRQ_n), .NMI_n(NMI_n)
  , .SO_n(SO_n), .R_W_n(R_W_n), .Sync(Sync), .A(A), .DI(DI), .\DO (\DO ));
endmodule
