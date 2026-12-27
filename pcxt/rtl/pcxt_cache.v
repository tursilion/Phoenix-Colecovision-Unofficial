//
// pcxt_cache.v - CPU cache for the Phoenix PC/XT core.
//
// The Next186 SoC cache (cache_controller.v by Nicolae Dumitrache, LGPL):
// 8 fully associative lines of 256 bytes, write back, LRU.  The tag and
// replacement logic is the original; the memory side is new.  Instead of
// the SDRAM burst handshake, a miss raises a request toggle for pcxt_mem
// (write the old line back if dirty, then fill) and waits for the ack.
// The cache RAM is one RAMB16: port B 512x32 for the CPU (25MHz), port A
// 2048x8 for pcxt_mem (100MHz).
//
// Copyright (C) 2012 Nicolae Dumitrache (original cache controller)
// This source file is free software; you can redistribute it and/or modify
// it under the terms of the GNU Lesser General Public License as published
// by the Free Software Foundation; either version 2.1 of the License, or
// (at your option) any later version.
//

`timescale 1ns / 1ps

module pcxt_cache (
    input             clk,          // CPU clock (25MHz)
    input      [20:0] addr,
    output     [31:0] dout,
    input      [31:0] din,
    input             mreq,
    input       [3:0] wmask,
    output            ce,           // clock enable for the CPU
    output            c_busy,       // a line is on its way

    // pcxt_pager, and from there pcxt_mem
    output reg        c_req = 0,
    input             c_ack,
    output reg        c_flush = 0,
    output reg [10:0] c_flush_line = 0,
    output reg [11:0] c_fill_line = 0,  // address [19:8]
    output reg  [2:0] c_blk = 0,
    input             mclk,         // 100MHz
    input      [10:0] ca_addr,
    input             ca_we,
    input       [7:0] ca_din,
    output      [7:0] ca_dout
);

    wire [7:0] fit;
    wire [7:0] free;
    wire wr = |wmask;
    // 13'b:addr, 3'b:count, 1'b:dirty
    reg [16:0] cache0 = 17'h00000;
    reg [16:0] cache1 = 17'h00012;
    reg [16:0] cache2 = 17'h00024;
    reg [16:0] cache3 = 17'h00036;
    reg [16:0] cache4 = 17'h0ffc8;
    reg [16:0] cache5 = 17'h0ffda;
    reg [16:0] cache6 = 17'h0ffec;
    reg [16:0] cache7 = 17'h0fffe;

    reg dirty;
    reg busy = 0;
    reg [2:0] ack_s = 0;
    wire ack = ack_s[2] == c_req;

    assign fit[0] = cache0[16:4] == addr[20:8];
    assign fit[1] = cache1[16:4] == addr[20:8];
    assign fit[2] = cache2[16:4] == addr[20:8];
    assign fit[3] = cache3[16:4] == addr[20:8];
    assign fit[4] = cache4[16:4] == addr[20:8];
    assign fit[5] = cache5[16:4] == addr[20:8];
    assign fit[6] = cache6[16:4] == addr[20:8];
    assign fit[7] = cache7[16:4] == addr[20:8];

    assign free[0] = cache0[3:1] == 3'b000;
    assign free[1] = cache1[3:1] == 3'b000;
    assign free[2] = cache2[3:1] == 3'b000;
    assign free[3] = cache3[3:1] == 3'b000;
    assign free[4] = cache4[3:1] == 3'b000;
    assign free[5] = cache5[3:1] == 3'b000;
    assign free[6] = cache6[3:1] == 3'b000;
    assign free[7] = cache7[3:1] == 3'b000;

    wire hit = |fit;
    wire st0 = !busy;
    assign c_busy = busy;
    assign ce = st0 && (~mreq || hit);

    wire [2:0] blk  = {fit[4] | fit[5] | fit[6] | fit[7], fit[2] | fit[3] | fit[6] | fit[7], fit[1] | fit[3] | fit[5] | fit[7]};
    wire [2:0] fblk = {free[4] | free[5] | free[6] | free[7], free[2] | free[3] | free[6] | free[7], free[1] | free[3] | free[5] | free[7]};
    wire [2:0] csblk = ({3{fit[0]}} & cache0[3:1]) | ({3{fit[1]}} & cache1[3:1]) |
                       ({3{fit[2]}} & cache2[3:1]) | ({3{fit[3]}} & cache3[3:1]) |
                       ({3{fit[4]}} & cache4[3:1]) | ({3{fit[5]}} & cache5[3:1]) |
                       ({3{fit[6]}} & cache6[3:1]) | ({3{fit[7]}} & cache7[3:1]);

    wire en_b = mreq & hit & st0;

    pcxt_cache_ram ram (
        .clka  (mclk),
        .addra (ca_addr),
        .wea   (ca_we),
        .dina  (ca_din),
        .douta (ca_dout),
        .clkb  (clk),
        .enb   (en_b),
        .web   ({4{en_b & wr}} & wmask),
        .addrb ({blk, addr[7:2]}),
        .dinb  (din),
        .doutb (dout)
    );

    always @(*) begin
        dirty = 1'bx;
        case (1)
            free[0]: dirty = cache0[0];
            free[1]: dirty = cache1[0];
            free[2]: dirty = cache2[0];
            free[3]: dirty = cache3[0];
            free[4]: dirty = cache4[0];
            free[5]: dirty = cache5[0];
            free[6]: dirty = cache6[0];
            free[7]: dirty = cache7[0];
        endcase
    end

    always @(posedge clk) begin
        ack_s <= {ack_s[1:0], c_ack};
        if (busy) begin
            if (ack) busy <= 1'b0;
        end else if (mreq) begin
            if (hit) begin  // cache hit
                cache0[3:1] <= fit[0] ? 3'b111 : cache0[3:1] - (cache0[3:1] > csblk);
                cache1[3:1] <= fit[1] ? 3'b111 : cache1[3:1] - (cache1[3:1] > csblk);
                cache2[3:1] <= fit[2] ? 3'b111 : cache2[3:1] - (cache2[3:1] > csblk);
                cache3[3:1] <= fit[3] ? 3'b111 : cache3[3:1] - (cache3[3:1] > csblk);
                cache4[3:1] <= fit[4] ? 3'b111 : cache4[3:1] - (cache4[3:1] > csblk);
                cache5[3:1] <= fit[5] ? 3'b111 : cache5[3:1] - (cache5[3:1] > csblk);
                cache6[3:1] <= fit[6] ? 3'b111 : cache6[3:1] - (cache6[3:1] > csblk);
                cache7[3:1] <= fit[7] ? 3'b111 : cache7[3:1] - (cache7[3:1] > csblk);
                case (1)
                    fit[0]: cache0[0] <= cache0[0] | wr;
                    fit[1]: cache1[0] <= cache1[0] | wr;
                    fit[2]: cache2[0] <= cache2[0] | wr;
                    fit[3]: cache3[0] <= cache3[0] | wr;
                    fit[4]: cache4[0] <= cache4[0] | wr;
                    fit[5]: cache5[0] <= cache5[0] | wr;
                    fit[6]: cache6[0] <= cache6[0] | wr;
                    fit[7]: cache7[0] <= cache7[0] | wr;
                endcase
            end else begin  // cache miss: replace the least recently used line
                case (fblk)
                    0: begin c_flush_line <= cache0[14:4]; cache0[16:4] <= addr[20:8]; cache0[0] <= 1'b0; end
                    1: begin c_flush_line <= cache1[14:4]; cache1[16:4] <= addr[20:8]; cache1[0] <= 1'b0; end
                    2: begin c_flush_line <= cache2[14:4]; cache2[16:4] <= addr[20:8]; cache2[0] <= 1'b0; end
                    3: begin c_flush_line <= cache3[14:4]; cache3[16:4] <= addr[20:8]; cache3[0] <= 1'b0; end
                    4: begin c_flush_line <= cache4[14:4]; cache4[16:4] <= addr[20:8]; cache4[0] <= 1'b0; end
                    5: begin c_flush_line <= cache5[14:4]; cache5[16:4] <= addr[20:8]; cache5[0] <= 1'b0; end
                    6: begin c_flush_line <= cache6[14:4]; cache6[16:4] <= addr[20:8]; cache6[0] <= 1'b0; end
                    7: begin c_flush_line <= cache7[14:4]; cache7[16:4] <= addr[20:8]; cache7[0] <= 1'b0; end
                endcase
                c_flush <= dirty;
                c_fill_line <= addr[19:8];
                c_blk <= fblk;
                c_req <= ~c_req;
                busy <= 1'b1;
            end
        end
    end

endmodule


//
// Cache RAM: port A 2048x8 (memory side), port B 512x32 with byte writes
// (CPU side).  A RAMB16BWER with asymmetric ports, so XST doesn't have to
// infer two write ports.
//
module pcxt_cache_ram (
    input         clka,
    input  [10:0] addra,
    input         wea,
    input   [7:0] dina,
    output  [7:0] douta,
    input         clkb,
    input         enb,
    input   [3:0] web,
    input   [8:0] addrb,
    input  [31:0] dinb,
    output [31:0] doutb
);
`ifdef VERILATOR
    reg [7:0] mem [0:2047];
    reg [7:0] qa = 0;
    reg [31:0] qb = 0;
    assign douta = qa;
    assign doutb = qb;
    always @(posedge clka) begin
        if (wea) mem[addra] <= dina;
        qa <= mem[addra];
    end
    always @(posedge clkb) if (enb) begin
        if (web[0]) mem[{addrb, 2'd0}] <= dinb[7:0];
        if (web[1]) mem[{addrb, 2'd1}] <= dinb[15:8];
        if (web[2]) mem[{addrb, 2'd2}] <= dinb[23:16];
        if (web[3]) mem[{addrb, 2'd3}] <= dinb[31:24];
        qb <= {mem[{addrb, 2'd3}], mem[{addrb, 2'd2}], mem[{addrb, 2'd1}], mem[{addrb, 2'd0}]};
    end
`else
    wire [31:0] da;
    assign douta = da[7:0];
    RAMB16BWER #(
        .DATA_WIDTH_A (9),
        .DATA_WIDTH_B (36),
        .DOA_REG (0),
        .DOB_REG (0),
        .EN_RSTRAM_A ("FALSE"),
        .EN_RSTRAM_B ("FALSE"),
        .SIM_DEVICE ("SPARTAN6"),
        .WRITE_MODE_A ("WRITE_FIRST"),
        .WRITE_MODE_B ("WRITE_FIRST")
    ) ram (
        .CLKA   (clka),
        .ENA    (1'b1),
        .REGCEA (1'b0),
        .RSTA   (1'b0),
        .WEA    ({4{wea}}),
        .ADDRA  ({addra, 3'b000}),
        .DIA    ({24'd0, dina}),
        .DIPA   (4'd0),
        .DOA    (da),
        .DOPA   (),
        .CLKB   (clkb),
        .ENB    (enb),
        .REGCEB (1'b0),
        .RSTB   (1'b0),
        .WEB    (web),
        .ADDRB  ({addrb, 5'b00000}),
        .DIB    (dinb),
        .DIPB   (4'd0),
        .DOB    (doutb),
        .DOPB   ()
    );
`endif
endmodule
