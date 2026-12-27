//
// pcxt_mem.v - SRAM controller for the Phoenix PC/XT core.
//
// Runs at 100MHz and owns the 512Kx8 10ns SRAM.  Four clients, all in the
// 25MHz domain, each with a request toggle (fields held stable until the
// matching ack toggle comes back):
//
//  - cache:  write back one 256-byte line (optional) and fill one line,
//            through port A (byte wide) of the CPU cache RAM.
//  - uncached CPU access (the video window): one 32-bit word, read all four
//            bytes or write the bytes set in the mask.
//  - pages:  move 256 bytes between the SRAM and an SD card buffer.
//  - video:  read a run of bytes into the video line buffer.
//
// Priority video > uncached > cache > pages, decided between jobs.  A worst case
// cache job (write back + fill) is 256*4 + 256*2 cycles = 15.4us.
//
// SRAM timing (100MHz, all pins registered):
//   read  - address out, sample the data two clocks later (20ns): one byte
//           every two clocks.
//   write - address and data out with OE high, WE low for two clocks, WE
//           high, then the address may change: four clocks a byte.
//

`timescale 1ns / 1ps

module pcxt_mem (
    input             clk,          // 100MHz

    // SRAM
    output reg [18:0] sram_addr = 0,
    output reg  [7:0] sram_dout = 0,
    input       [7:0] sram_din,
    output reg        sram_doe = 0,
    output reg        sram_we_n = 1,
    output reg        sram_oe_n = 0,

    // cache job
    input             c_req,        // toggle
    output reg        c_ack = 0,    // toggle
    input             c_flush,      // write the old line back first
    input      [10:0] c_flush_line, // SRAM address [18:8] of the old line
    input      [10:0] c_fill_line,  // SRAM address [18:8] of the new line
    input       [2:0] c_blk,        // cache line slot
    output     [10:0] ca_addr,      // cache RAM port A (byte wide)
    output reg        ca_we = 0,
    output reg  [7:0] ca_din = 0,
    input       [7:0] ca_dout,

    // page job
    input             x_req,        // toggle
    output reg        x_ack = 0,    // toggle
    input             x_we,         // from the buffer to the SRAM
    input      [10:0] x_line,       // SRAM address [18:8]
    input       [2:0] x_blk,        // 256-byte block of the buffer RAM
    output reg        xa_we = 0,    // its port A (address: ca_addr)
    input       [7:0] xa_dout,

    // uncached word
    input             u_req,        // toggle
    output reg        u_ack = 0,    // toggle
    input      [18:2] u_addr,
    input       [3:0] u_wmask,      // 0 = read
    input      [31:0] u_wdata,
    output reg [31:0] u_rdata = 0,

    // video run
    input             v_req,        // toggle
    output reg        v_ack = 0,    // toggle
    input      [18:0] v_base,       // window base, ORed with the offset
    input      [15:0] v_off,        // first byte
    input      [15:0] v_mask,       // offset wrap mask
    input       [9:0] v_len,        // bytes
    input             v_half,       // line buffer half
    output reg  [9:0] lb_addr = 0,  // line buffer write port
    output reg        lb_we = 0,
    output reg  [7:0] lb_din = 0
);

    // request synchronizers (the clients are in the related 25MHz domain)
    reg [2:0] c_s = 0, u_s = 0, v_s = 0, x_s = 0;
    always @(posedge clk) begin
        c_s <= {c_s[1:0], c_req};
        u_s <= {u_s[1:0], u_req};
        v_s <= {v_s[1:0], v_req};
        x_s <= {x_s[1:0], x_req};
    end
    wire c_pend = c_s[2] != c_ack;
    wire u_pend = u_s[2] != u_ack;
    wire v_pend = v_s[2] != v_ack;
    wire x_pend = x_s[2] != x_ack;

    // data from the SRAM, registered in the IOB
    (* IOB = "TRUE" *) reg [7:0] din_r = 0;
    always @(posedge clk) din_r <= sram_din;

    localparam S_IDLE  = 0,
               S_PRE   = 1,     // one clock for the cache RAM read
               S_WR    = 2,     // write sequence, ph = 0..3
               S_RD    = 3,     // read sequence, ph = 0..1
               S_DONE  = 4,
               S_PRE2  = 5;     // and one for wr_q

    localparam J_FLUSH = 0, J_FILL = 1, J_UNC = 2, J_VID = 3, J_PWR = 4, J_PRD = 5;

    reg  [2:0] state = S_IDLE;
    reg  [2:0] job = 0;
    reg  [1:0] ph = 0;
    reg  [9:0] cnt = 0;         // next byte to issue
    reg  [9:0] len = 0;
    reg        p1v = 0, p2v = 0;// read pipeline: issued one / two phases ago
    reg  [9:0] p1i = 0, p2i = 0;
    reg  [2:0] blk = 0;
    reg  [7:0] ca_lo = 0;       // cache RAM byte address
    reg [15:0] voff = 0;
    reg [18:0] vbase = 0;
    reg [15:0] vmask = 0;
    reg        vhalf = 0;
    reg [10:0] fill_line = 0;
    reg [10:0] flush_line = 0;
    reg [18:2] uaddr = 0;
    reg  [3:0] umask = 0;
    reg [31:0] uwdata = 0;

    assign ca_addr = {blk, ca_lo};
    reg  [7:0] wr_q = 0;        // from there, for the SRAM
    always @(posedge clk) wr_q <= job[2] ? xa_dout : ca_dout;

    // next uncached byte to write at or after i (4 = none)
    function [2:0] next_wb;
        input [3:0] m;
        input [2:0] i;
        begin
            if      (i == 0 && m[0])           next_wb = 0;
            else if (i <= 1 && m[1])           next_wb = 1;
            else if (i <= 2 && m[2])           next_wb = 2;
            else if (i <= 3 && m[3])           next_wb = 3;
            else                               next_wb = 4;
        end
    endfunction

    reg [18:0] cur_addr;
    always @(*) begin
        case (job)
            J_FLUSH, J_PRD, J_PWR: cur_addr = {flush_line, cnt[7:0]};
            J_FILL:  cur_addr = {fill_line, cnt[7:0]};
            J_UNC:   cur_addr = {uaddr, cnt[1:0]};
            default: cur_addr = vbase | {3'b000, (voff + {6'd0, cnt}) & vmask};
        endcase
    end

    wire [2:0] wb_next = next_wb(umask, cnt[2:0] + 3'd1);

    always @(posedge clk) begin
        ca_we <= 1'b0;
        xa_we <= 1'b0;
        lb_we <= 1'b0;

        case (state)
        S_IDLE: begin
            sram_we_n <= 1'b1;
            sram_doe <= 1'b0;
            sram_oe_n <= 1'b0;
            cnt <= 0;
            ph <= 0;
            p1v <= 1'b0;
            p2v <= 1'b0;
            if (v_pend) begin
                job <= J_VID;
                vbase <= v_base;
                voff <= v_off;
                vmask <= v_mask;
                vhalf <= v_half;
                len <= v_len;
                state <= S_RD;
            end else if (u_pend) begin
                job <= J_UNC;
                uaddr <= u_addr;
                umask <= u_wmask;
                uwdata <= u_wdata;
                if (u_wmask == 4'b0000) begin
                    len <= 4;
                    state <= S_RD;
                end else begin
                    cnt <= {7'd0, next_wb(u_wmask, 3'd0)};
                    state <= S_WR;
                end
            end else if (c_pend) begin
                blk <= c_blk;
                fill_line <= c_fill_line;
                flush_line <= c_flush_line;
                len <= 256;
                ca_lo <= 0;             // first byte for the write back
                if (c_flush) begin
                    job <= J_FLUSH;
                    state <= S_PRE;
                end else begin
                    job <= J_FILL;
                    state <= S_RD;
                end
            end else if (x_pend) begin
                blk <= x_blk;
                flush_line <= x_line;
                len <= 256;
                ca_lo <= 0;
                job <= x_we ? J_PWR : J_PRD;
                state <= x_we ? S_PRE : S_RD;
            end
        end

        S_PRE:  state <= S_PRE2;
        S_PRE2: state <= S_WR;

        S_WR: begin
            ph <= ph + 1'b1;
            case (ph)
            2'd0: begin
                sram_oe_n <= 1'b1;
                sram_addr <= cur_addr;
                sram_doe <= 1'b1;
                if (job != J_UNC)
                    sram_dout <= wr_q;
                else case (cnt[1:0])
                    2'd0: sram_dout <= uwdata[7:0];
                    2'd1: sram_dout <= uwdata[15:8];
                    2'd2: sram_dout <= uwdata[23:16];
                    2'd3: sram_dout <= uwdata[31:24];
                endcase
            end
            2'd1: begin
                sram_we_n <= 1'b0;
                ca_lo <= cnt[7:0] + 1'b1;   // fetch the next byte to write back
            end
            2'd2: sram_we_n <= 1'b0;
            2'd3: begin
                sram_we_n <= 1'b1;
                if (job != J_UNC) begin
                    if (cnt == 255 && job[2])
                        state <= S_DONE;
                    else if (cnt == 255) begin
                        // write back done, now fill the line
                        job <= J_FILL;
                        cnt <= 0;
                        ph <= 0;
                        state <= S_RD;
                    end else
                        cnt <= cnt + 1'b1;
                end else if (wb_next == 3'd4)
                    state <= S_DONE;
                else
                    cnt <= {7'd0, wb_next};
            end
            endcase
        end

        // Reads: phase 0 puts byte cnt's address out; din_r holds the byte
        // put out two phases (20ns) earlier, which is stored in phase 1.
        S_RD: begin
            sram_doe <= 1'b0;
            sram_oe_n <= 1'b0;
            sram_we_n <= 1'b1;
            ph <= {1'b0, ~ph[0]};
            if (ph[0] == 1'b0) begin
                p2v <= p1v;
                p2i <= p1i;
                if (cnt != len) begin
                    sram_addr <= cur_addr;
                    p1v <= 1'b1;
                    p1i <= cnt;
                    cnt <= cnt + 1'b1;
                end else begin
                    p1v <= 1'b0;
                    if (!p1v) state <= S_DONE;
                end
            end else if (p2v) begin
                case (job)
                    J_FILL: begin
                        ca_we <= 1'b1;
                        ca_lo <= p2i[7:0];
                        ca_din <= din_r;
                    end
                    J_PRD: begin
                        xa_we <= 1'b1;
                        ca_lo <= p2i[7:0];
                        ca_din <= din_r;
                    end
                    J_UNC: case (p2i[1:0])
                        2'd0: u_rdata[7:0]   <= din_r;
                        2'd1: u_rdata[15:8]  <= din_r;
                        2'd2: u_rdata[23:16] <= din_r;
                        2'd3: u_rdata[31:24] <= din_r;
                    endcase
                    default: begin
                        lb_we <= 1'b1;
                        lb_addr <= {vhalf, p2i[8:0]};
                        lb_din <= din_r;
                    end
                endcase
            end
        end

        default: begin  // S_DONE
            sram_doe <= 1'b0;
            sram_oe_n <= 1'b0;
            sram_we_n <= 1'b1;
            state <= S_IDLE;
            case (job)
                J_FILL:  c_ack <= ~c_ack;
                J_UNC:   u_ack <= ~u_ack;
                J_VID:   v_ack <= ~v_ack;
                J_PWR, J_PRD: x_ack <= ~x_ack;
                default: ;
            endcase
        end
        endcase
    end

endmodule
