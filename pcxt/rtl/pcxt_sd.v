//
// pcxt_sd.v - the SD card: whole sectors for the BIOS and for the pager.
//
// Both ask for one sector at a time; the pager goes first.  A sector goes
// through a 2K buffer RAM: 512-byte buffers 0 and 1 are the pager's, 2 and 3
// the BIOS's.  Sectors that follow on ("cont") stay in one CMD18 or CMD25;
// that is closed after a sector marked "last", or when something else is
// asked for.  So a page can come in between two sectors of a disk transfer.
//
// The BIOS sets the card up byte by byte ("raw", with the pager on hold).
//
// Ports (words, except where noted):
//   300 W byte: send it (raw; the CPU waits until it is done)
//       W word: raw control: bit 8 chip select on; if bit 15 is set, bit 9
//               fast clock (12.5MHz, else 390kHz) and the end of raw, bit 10
//               the card counts bytes, not sectors
//       R       the byte received (raw)
//   304 W       command argument, low word    306 W  high word
//   308 W       a sector: bit 0 write, bit 1 follows the last one, bit 2 the
//               last one, bit 3 buffer (0/1 = 2/3)
//       R       bit 0 busy, bit 1 it failed, bit 2 the pager is at work,
//               bit 3 a page was lost, bit 4 paging is on
//   30A W       bit 0 paging on, bit 1 hold the pager, bit 2 set its tables
//               up again (and forget a lost page), bit 3 the page file is at
//               304/306
//   30C W       word address in the BIOS's buffers (0-511)
//   30E RW      the word there, then the next
//
// GPLv3, like the core as a whole.
//

`timescale 1ns / 1ps

module pcxt_sd (
    input             clk,          // 25MHz

    // CPU
    input             sel,          // IORQ and port 300-30F
    input       [3:1] a,
    input             wr,           // for one clock
    input             rd,
    input             word,
    input      [15:0] d,
    output reg [15:0] q,
    output            stall,

    // pager
    output reg        pg_on = 0,
    output reg        pg_hold = 0,
    output reg        pg_init = 0,
    output reg        bytes = 0,    // the card counts bytes, not sectors
    output reg [31:0] pg_base = 0,
    input             pg_busy,
    input             pg_lost,
    input             p_req,        // until p_done
    input             p_we,
    input             p_cont,
    input             p_last,
    input             p_buf,
    input      [31:0] p_arg,
    output reg        p_done = 0,
    output reg        p_err = 0,    // with p_done

    // buffer RAM, SRAM side
    input             mclk,         // 100MHz
    input      [10:0] ba_addr,
    input             ba_we,
    input       [7:0] ba_din,
    output      [7:0] ba_dout,

    output reg        cs_n = 1,
    output reg        sclk = 0,
    output            mosi,
    input             miso
);

    // ------------------------------------------------------------------
    // Bytes: SPI mode 0
    // ------------------------------------------------------------------
    reg        go = 0;
    reg  [7:0] txd = 8'hff;
    reg        fast = 0;
    reg  [7:0] tx = 8'hff, rxd = 8'hff;
    reg  [3:0] bits = 0;
    reg  [4:0] div = 0;
    reg        phase = 0;
    reg [15:0] crc = 0;
    reg        crc_clr = 0;
    assign mosi = tx[7];
    wire rdy = bits == 0 && !go;
    always @(posedge clk) begin
        if (go) begin
            tx <= txd;
            bits <= 4'd8;
            div <= 0;
            phase <= 0;
        end else if (bits != 0) begin
            if (fast || &div) begin
                phase <= ~phase;
                sclk <= ~phase;
                if (!phase) begin
                    rxd <= {rxd[6:0], miso};
                    crc <= {crc[14:0], 1'b0} ^ ((crc[15] ^ miso) ? 16'h1021 : 16'h0000);
                end else begin
                    tx <= {tx[6:0], 1'b1};
                    bits <= bits - 1'b1;
                end
            end
            div <= div + 1'b1;
        end
        if (crc_clr) crc <= 0;
    end

    // ------------------------------------------------------------------
    // Sectors
    // ------------------------------------------------------------------
    localparam [3:0] S_IDLE = 0, S_CMD = 1, S_R1 = 2, S_TOK = 3, S_DATA = 4, S_CRC = 5,
                     S_WTOK = 6, S_WDAT = 7, S_WCRC = 8, S_WRSP = 9, S_BUSY = 10,
                     S_STOPT = 11, S_END = 12;
    reg  [3:0] s = S_IDLE;
    reg        open = 0;        // a CMD18 or CMD25 is on,
    reg        open_we = 0;     // which
    reg        open_p = 0;      // and whose
    reg        closing = 0;
    reg        own_p = 0, we = 0, last = 0, bad = 0;
    reg        owed = 0;        // done, to be said when it is closed
    reg  [1:0] buf_n = 0;
    reg [31:0] arg = 0;
    reg  [3:0] n = 0;
    reg  [8:0] cnt = 0;
    reg [23:0] late = 0;        // 0.67s

    reg [31:0] b_arg = 0;
    reg        b_req = 0, b_we = 0, b_cont = 0, b_last = 0, b_buf = 0, b_err = 0;
    reg        raw = 1;

    // the sector asked for
    wire       r_we   = p_req ? p_we : b_we;
    wire       r_cont = p_req ? p_cont : b_cont;
    wire       r_any  = p_req || b_req;

    // buffer RAM, this side: 16 bits
    reg  [1:0] wf = 0;          // the byte to write: asked for, there
    reg  [7:0] wbyte = 0;
    wire       e_wr = s == S_DATA && rdy;
    wire       e_rd = s == S_WDAT && wf == 0;
    wire       e_use = e_wr || e_rd;
    reg  [8:0] ptr = 0;
    reg        c_v = 0, c_go = 0, c_wp = 0;
    reg [15:0] c_q = 0, c_wd = 0;
    wire [15:0] bdo;
    wire       c_wr = c_wp && !e_use;
    pcxt_sd_ram ram (
        .clka  (mclk),
        .addra (ba_addr),
        .wea   (ba_we),
        .dina  (ba_din),
        .douta (ba_dout),
        .clkb  (clk),
        .addrb (e_use ? {buf_n, cnt[8:1]} : {1'b1, ptr}),
        .web   (e_wr ? {cnt[0], ~cnt[0]} : {2{c_wr}}),
        .dinb  (e_wr ? {rxd, rxd} : c_wd),
        .doutb (bdo)
    );

    task fin(input e);
        begin
            if (own_p) begin p_done <= 1; p_err <= e; end
            else begin b_req <= 0; b_err <= e; end
        end
    endtask

    always @(posedge clk) begin
        go <= 0;
        crc_clr <= 0;
        p_done <= 0;
        pg_init <= 0;
        late <= late + 1'b1;

        case (s)
        S_IDLE: begin
            n <= 0;
            cnt <= 0;
            wf <= 0;
            bad <= 0;
            late <= 0;
            closing <= 0;
            owed <= 0;
            if (r_any && !p_done && !raw) begin
                if (open && !(r_cont && open_p == p_req && open_we == r_we)) begin
                    closing <= 1;
                    s <= open_we ? S_STOPT : S_CMD;
                end else begin
                    own_p <= p_req;
                    we    <= r_we;
                    last  <= p_req ? p_last : b_last;
                    buf_n <= p_req ? {1'b0, p_buf} : {1'b1, b_buf};
                    arg   <= p_req ? p_arg : b_arg;
                    s     <= !open ? S_CMD : r_we ? S_WTOK : S_TOK;
                end
            end
        end

        S_CMD: if (rdy) begin       // CMD18, CMD25 or CMD12
            cs_n <= 0;
            go <= 1;
            n <= n + 1'b1;
            late <= 0;
            case (n)
                4'd0:    txd <= 8'hff;
                4'd1:    txd <= closing ? 8'h4c : we ? 8'h59 : 8'h52;
                4'd2:    txd <= closing ? 8'h00 : arg[31:24];
                4'd3:    txd <= closing ? 8'h00 : arg[23:16];
                4'd4:    txd <= closing ? 8'h00 : arg[15:8];
                4'd5:    txd <= closing ? 8'h00 : arg[7:0];
                default: txd <= 8'hff;
            endcase
            if (n == 7) begin n <= 0; s <= S_R1; end
        end

        S_R1: if (rdy) begin
            go <= 1;
            n <= n + 1'b1;
            if (closing) begin
                if (!rxd[7] || n == 10) s <= S_BUSY;
            end else if (rxd == 8'h00) begin
                n <= we ? 4'd0 : 4'd1;
                open <= 1;
                open_we <= we;
                open_p <= own_p;
                s <= we ? S_WTOK : S_TOK;
            end else if (!rxd[7] || &n) begin
                bad <= 1;
                owed <= 1;
                go <= 0;
                s <= S_END;
            end
        end

        S_TOK: if (rdy) begin
            // n = 0: the byte there is an old one
            go <= 1;
            n <= 1;
            if (n != 0) begin
                if (rxd == 8'hfe) begin crc_clr <= 1; s <= S_DATA; end
                else if (rxd != 8'hff || &late[23:4]) begin
                    go <= 0;
                    bad <= 1;
                    owed <= 1;
                    n <= 0;
                    closing <= 1;
                    s <= S_CMD;
                end
            end
        end

        S_DATA: if (rdy) begin      // e_wr stores the byte
            go <= 1;
            n <= 0;
            cnt <= cnt + 1'b1;
            if (&cnt) s <= S_CRC;
        end

        S_CRC: if (rdy) begin
            n <= 1;
            if (n == 0) go <= 1;
            else begin
                n <= 0;
                fin(crc != 0);
                if (last || crc != 0) begin closing <= 1; s <= S_CMD; end
                else s <= S_IDLE;
            end
        end

        S_WTOK: if (rdy) begin
            go <= 1;
            n <= 1;
            txd <= n == 0 ? 8'hff : 8'hfc;
            if (n != 0) s <= S_WDAT;
        end

        S_WDAT: begin
            case (wf)
                2'd0: wf <= 2'd1;
                2'd1: begin wbyte <= cnt[0] ? bdo[15:8] : bdo[7:0]; wf <= 2'd2; end
                default: if (rdy) begin
                    go <= 1;
                    txd <= wbyte;
                    cnt <= cnt + 1'b1;
                    wf <= 0;
                    n <= 0;
                    if (&cnt) s <= S_WCRC;
                end
            endcase
        end

        S_WCRC: if (rdy) begin      // two CRC bytes, and one for the answer
            go <= 1;
            txd <= 8'hff;
            n <= n + 1'b1;
            if (n == 2) begin n <= 0; s <= S_WRSP; end
        end

        S_WRSP: if (rdy) begin
            go <= 1;
            n <= n + 1'b1;
            late <= 0;
            if (!rxd[4] && rxd[0]) begin
                bad <= rxd[3:1] != 3'b010;
                s <= S_BUSY;
            end else if (&n) begin
                bad <= 1;
                s <= S_BUSY;
            end
        end

        S_BUSY: if (rdy) begin
            n <= 0;
            if (rxd == 8'hff || &late[23:4]) begin
                if (rxd != 8'hff) bad <= 1;
                if (closing) s <= S_END;
                else if (last || bad || rxd != 8'hff) begin
                    owed <= 1;
                    closing <= 1;
                    s <= S_STOPT;
                end else begin
                    fin(1'b0);
                    s <= S_IDLE;
                end
            end else
                go <= 1;
        end

        S_STOPT: if (rdy) begin     // the end of a CMD25
            go <= 1;
            n <= n + 1'b1;
            late <= 0;
            txd <= n == 1 ? 8'hfd : 8'hff;
            if (n == 3) s <= S_BUSY;
        end

        S_END: if (rdy) begin
            open <= 0;
            cs_n <= 1;
            n <= 1;
            txd <= 8'hff;
            if (n == 0 || !cs_n) go <= 1;       // eight clocks more
            else begin
                if (owed) fin(bad);
                s <= S_IDLE;
            end
        end

        default: s <= S_IDLE;
        endcase

        // ports
        if (wr && sel) begin
            case (a)
            3'd0: if (word) begin
                raw <= !(d[15] && d[9]);
                open <= 0;
                cs_n <= ~d[8];
                if (d[15]) begin
                    fast <= d[9];
                    bytes <= d[10];
                end
            end else begin
                go <= 1;
                txd <= d[7:0];
            end
            3'd2: b_arg[15:0] <= d;
            3'd3: b_arg[31:16] <= d;
            3'd4: begin
                b_req <= 1;
                b_err <= 0;
                {b_buf, b_last, b_cont, b_we} <= d[3:0];
            end
            3'd5: begin
                {pg_init, pg_hold, pg_on} <= d[2:0];
                if (d[3]) pg_base <= b_arg;
            end
            default: ;
            endcase
        end

        // the BIOS's side of the buffer RAM
        c_go <= !c_v && !c_go && !c_wp && !e_use;
        if (c_go) begin c_q <= bdo; c_v <= 1; end
        if (c_wr) begin c_wp <= 0; ptr <= ptr + 1'b1; end
        if (sel && wr && a == 3'd6) begin ptr <= d[8:0]; c_v <= 0; c_go <= 0; end
        if (sel && a == 3'd7 && (rd || wr)) begin
            c_v <= 0;
            c_go <= 0;
            if (rd) ptr <= ptr + 1'b1;
            else begin c_wp <= 1; c_wd <= d; end
        end
    end

    // raw bytes; the buffer's word not read yet, or not written yet
    assign stall = sel && ((a == 3'd0 && !rdy) || (a[3:2] == 2'b11 && (c_wp || (a[1] && !c_v))));

    always @(*) begin
        case (a)
            3'd4:    q = {11'd0, pg_on, pg_lost, pg_busy, b_err, b_req};
            3'd7:    q = c_q;
            default: q = {rxd, rxd};
        endcase
    end

endmodule


//
// Port A 2048x8 (SRAM side), port B 1024x16
//
module pcxt_sd_ram (
    input         clka,
    input  [10:0] addra,
    input         wea,
    input   [7:0] dina,
    output  [7:0] douta,
    input         clkb,
    input   [9:0] addrb,
    input   [1:0] web,
    input  [15:0] dinb,
    output [15:0] doutb
);
`ifdef VERILATOR
    reg  [7:0] mem [0:2047];
    reg  [7:0] qa = 0;
    reg [15:0] qb = 0;
    assign douta = qa;
    assign doutb = qb;
    always @(posedge clka) begin
        if (wea) mem[addra] <= dina;
        qa <= mem[addra];
    end
    always @(posedge clkb) begin
        if (web[0]) mem[{addrb, 1'b0}] <= dinb[7:0];
        if (web[1]) mem[{addrb, 1'b1}] <= dinb[15:8];
        qb <= {mem[{addrb, 1'b1}], mem[{addrb, 1'b0}]};
    end
`else
    wire [31:0] da, db;
    assign douta = da[7:0];
    assign doutb = db[15:0];
    RAMB16BWER #(
        .DATA_WIDTH_A (9),
        .DATA_WIDTH_B (18),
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
        .ENB    (1'b1),
        .REGCEB (1'b0),
        .RSTB   (1'b0),
        .WEB    ({2{web}}),
        .ADDRB  ({addrb, 4'b0000}),
        .DIB    ({16'd0, dinb}),
        .DIPB   (4'd0),
        .DOB    (db),
        .DOPB   ()
    );
`endif
endmodule
