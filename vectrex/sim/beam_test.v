// The analog board and the beam alone, for replaying recorded pins (tb -rec)
`timescale 1ns / 1ps
module beam_test
   ( input clk, input reset, input [1:0] look, input cpu_on, input rot_want, input show, input [7:0] pa, input [7:0] pb, input zero_n, input blank_n
   , output [18:0] sram_addr, output [7:0] sram_dout, input [7:0] sram_din, output sram_doe, sram_we_n, sram_oe_n
   , output [7:0] vid, output vid_hsync_n, vid_vsync_n, vid_blank, output overflow );
reg cr = 0; wire ca; reg [5:0] cc = 0; always @(posedge clk) begin cc <= (cc == 35) ? 0 : cc + 1; if (cc == 10) cr <= cpu_on; else if (ca) cr <= 0; end
wire rot, busy; wire signed [14:0] px, py; wire [10:0] e;
vectrex_analog a (.clk(clk), .dac(pa), .mux_n(pb[0]), .sel(pb[2:1]), .ramp_n(pb[7]), .zero_n(zero_n), .blank_n(blank_n)
   , .pot(8'd0), .compare(), .sound(), .show(show && !busy), .rot(rot), .px(px), .py(py), .e(e));
vectrex_beam b (.clk(clk), .reset(reset), .look(look), .rot_want(rot_want), .rot(rot), .px(px), .py(py), .e(e), .cpu_req(cr), .cpu_we(1'b0), .cpu_d(8'd0), .cpu_addr(19'h60000), .cpu_ack(ca), .cpu_q()
   , .sram_addr(sram_addr), .sram_dout(sram_dout), .sram_din(sram_din), .sram_doe(sram_doe), .sram_we_n(sram_we_n), .sram_oe_n(sram_oe_n)
   , .vid(vid), .vid_hsync_n(vid_hsync_n), .vid_vsync_n(vid_vsync_n), .vid_blank(vid_blank), .overflow(overflow), .busy(busy));
endmodule
