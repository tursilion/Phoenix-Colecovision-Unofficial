// Both SIDs side by side
module sid_cmp(input clk, clk_t, reset, tick_c, tick_t, we_c, we_t, input [4:0] a, input [7:0] di,
               output signed [15:0] out_c, out_t);
c64_sid c(.clk(clk), .reset(reset), .tick(tick_c), .cs(we_c), .we(we_c), .a(a), .di(di), .dout(), .m8580(1'b0), .audio(out_c));
ti_sid  t(.clk(clk_t), .reset(reset), .tick(tick_t), .we(we_t), .a(a), .di(di), .pcm());
assign out_t = t.audio;
endmodule
