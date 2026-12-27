//
// pcxt_pager.v - 640K of RAM in 448K of SRAM and a page file on the SD card.
//
// Between the CPU cache and the SRAM controller: every cache line that is
// filled or written back is looked up here.  The 640K are 160 pages of 4K,
// the SRAM's 448K are 112 frames.  A page that isn't in a frame is read from
// the page file while the CPU waits for its cache line.
//
// One frame is kept free for the next page to come in: the frame's page is
// saved first if it was written to, while the CPU goes on.  It is found with
// a clock hand and used bits (a page is used when a line of it goes into the
// cache).  A frame with a line in the cache is never taken, nor is page 0
// (vectors, BIOS data): it is always in frame 0.
//
// A page that was never written has nothing to save or to read.
//
// With paging off, pages 0-111 are in their own frames and the others can't
// be asked for (see a_ram in pcxt_phoenix.v).  "init" makes it so again; the
// BIOS fills the cache with lines of page 0 first.
//
// GPLv3, like the core as a whole.
//

`timescale 1ns / 1ps

module pcxt_pager (
    input             clk,          // 25MHz
    input             on,
    input             hold,         // don't start with the card
    input             init,
    input             bytes,
    input      [31:0] base,         // the page file's first sector (or byte)
    output            busy,         // with the card
    output reg        lost = 0,     // a page couldn't be read or saved

    // cache
    input             c_req,        // toggle
    input             c_busy,
    input             c_flush,
    input      [11:8] c_flush_line,
    input      [19:8] c_fill_line,
    input       [2:0] c_blk,

    // SRAM controller: the cache's lines
    output reg        t_req = 0,    // toggle
    output reg        t_flush = 0,
    output reg [10:0] t_flush_line = 0,
    output reg [10:0] t_fill_line = 0,

    // and the pages', to and from the SD buffers
    output reg        x_req = 0,    // toggle
    input             x_ack,
    output            x_we,         // to the SRAM
    output     [10:0] x_line,
    output      [2:0] x_blk,

    // SD card
    output            p_req,
    output            p_we,
    output            p_cont,
    output            p_last,
    output            p_buf,
    output reg [31:0] p_arg = 0,
    input             p_done,
    input             p_err
);

    localparam [6:0] LAST = 7'd111;     // frame

    // ------------------------------------------------------------------
    // Tables, in one block RAM:
    //   {0, page}   {saved, there, frame}
    //   {2, frame}  {saved, written, used, page}
    // ------------------------------------------------------------------
    (* ram_style = "block" *) reg [10:0] tab [0:511];
    reg  [10:0] tq = 0;
    reg   [8:0] ta;
    reg         tw;
    reg  [10:0] td;
    always @(posedge clk) begin
        if (tw) tab[ta] <= td;
        tq <= tab[ta];
    end

    // the frames of the cache's lines
    reg   [6:0] lf [0:7];
    integer i;
    initial for (i = 0; i < 8; i = i + 1) lf[i] = 7'd0;
    reg   [2:0] k = 0;
    wire  [2:0] lf_a;
    wire  [6:0] lf_q = lf[lf_a];

    localparam [3:0] T_INIT = 0, T_IDLE = 1, T_LOOK = 2, T_READ = 3, T_MAP = 4, T_MAP2 = 5,
                     T_FIRE = 6, T_U0 = 7, T_U1 = 8, T_U2 = 9, T_U3 = 10,
                     T_V0 = 11, T_V1 = 12, T_V2 = 13;
    reg   [3:0] t = T_INIT;
    reg   [8:0] ic = 0;
    reg         init_p = 0;
    reg   [6:0] fr = 0, fo = 0;         // the new line's frame, the old one's
    reg         sv = 0;
    reg   [6:0] hand = 7'd1;
    reg         kept = 0;               // that frame can't go
    reg         sp_v = 0, sp_s = 0;     // the free frame; its page was saved
    reg   [6:0] sp_f = 0;
    reg   [7:0] sp_p = 0;               // the page that is still in it

    wire  [7:0] page = c_fill_line[19:12];
    assign lf_a = t == T_V1 ? k : c_blk;

    always @(*) begin
        ta = {1'b0, page};
        tw = 1'b0;
        td = {2'b00, sv, 1'b1, fr};
        case (t)
        T_INIT: begin
            ta = ic;
            tw = 1'b1;
            td = ic[8] ? {3'b000, ic[7:0]} : {3'b000, ic[7:0] <= {1'b0, LAST}, ic[6:0]};
        end
        T_MAP:  tw = 1'b1;
        T_MAP2: begin
            ta = {2'b10, fr};
            tw = 1'b1;
            td = {sv, 2'b01, page};
        end
        T_U0: ta = {2'b10, fr};
        T_U1: begin
            ta = {2'b10, fr};
            tw = 1'b1;
            td = {tq[10:9], 1'b1, tq[7:0]};
        end
        T_U2: ta = {2'b10, fo};
        T_U3: begin
            ta = {2'b10, fo};
            tw = 1'b1;
            td = {tq[10], 1'b1, tq[8:0]};
        end
        T_V0: ta = {2'b10, hand};
        T_V1: begin
            ta = {2'b10, hand};
            tw = k == 7 && tq[8];       // (used: not any more)
            td = {tq[10:9], 1'b0, tq[7:0]};
        end
        T_V2: begin
            ta = {1'b0, tq[7:0]};
            tw = 1'b1;
            td = {2'b00, tq[10] | tq[9], 8'd0};
        end
        default: ;
        endcase
    end

    // the page on its way
    reg         m_go = 0, m_we = 0;
    reg   [6:0] m_f = 0;
    reg   [7:0] m_p = 0;
    wire        m_busy;
    assign busy = m_busy;

    always @(posedge clk) begin
        m_go <= 0;
        if (init) init_p <= 1;

        case (t)
        T_INIT: begin
            sp_v <= 0;
            hand <= 7'd1;
            init_p <= 0;
            ic <= ic + 1'b1;
            if (&ic) t <= T_IDLE;
        end

        T_IDLE:
            if (c_req != t_req) t <= T_LOOK;
            else if (init_p) begin
                if (!m_busy) t <= T_INIT;
            end else if (on && !hold && !sp_v && !c_busy && !m_busy) t <= T_V0;

        T_LOOK: begin
            fr <= tq[6:0];
            sv <= tq[8];
            if (tq[7]) t <= T_FIRE;
            else if (!m_busy) begin
                fr <= sp_f;
                if (!sp_v) t <= T_V0;
                else if (sp_p == page) begin        // its page never left
                    sv <= sp_s;
                    t <= T_MAP;
                end else if (tq[8]) begin
                    m_go <= 1;
                    m_we <= 0;
                    m_f <= sp_f;
                    m_p <= page;
                    t <= T_READ;
                end else
                    t <= T_MAP;
            end
        end

        T_READ: if (!m_busy) t <= T_MAP;

        T_MAP: begin
            sp_v <= 0;
            t <= T_MAP2;
        end
        T_MAP2: t <= T_FIRE;

        T_FIRE: begin
            t_flush <= c_flush;
            t_flush_line <= {lf_q, c_flush_line};
            t_fill_line <= {fr, c_fill_line[11:8]};
            fo <= lf_q;
            lf[c_blk] <= fr;
            t_req <= ~t_req;
            t <= T_U0;
        end

        // the new line's frame is used, the old one's was written
        T_U0: t <= T_U1;
        T_U1: t <= t_flush ? T_U2 : T_IDLE;
        T_U2: t <= T_U3;
        T_U3: t <= T_IDLE;

        // a frame to free: this one?
        T_V0: begin
            k <= 0;
            kept <= hand == 0;
            t <= T_V1;
        end
        T_V1: begin
            k <= k + 1'b1;
            if (lf_q == hand) kept <= 1;
            if (k == 7) begin
                if (kept || lf_q == hand || tq[8]) begin
                    hand <= hand == LAST ? 7'd0 : hand + 1'b1;
                    t <= T_IDLE;
                end else
                    t <= T_V2;
            end
        end
        T_V2: begin
            sp_v <= 1;
            sp_f <= hand;
            sp_p <= tq[7:0];
            sp_s <= tq[10] | tq[9];
            m_go <= tq[9];
            m_we <= 1;
            m_f <= hand;
            m_p <= tq[7:0];
            hand <= hand == LAST ? 7'd0 : hand + 1'b1;
            t <= T_IDLE;
        end
        default: t <= T_IDLE;
        endcase
    end

    // ------------------------------------------------------------------
    // Move a page: eight sectors, each of two 256-byte lines
    // ------------------------------------------------------------------
    localparam [1:0] M_IDLE = 0, M_ARG = 1, M_SD = 2, M_MEM = 3;
    reg   [1:0] m = M_IDLE;
    reg   [2:0] sec = 0;
    reg         half = 0, asked = 0, again = 0;
    reg   [2:0] tries = 0;
    reg   [2:0] xa = 0;
    assign m_busy = m != M_IDLE || m_go;
    assign p_req  = m == M_SD;
    assign p_we   = m_we;
    assign p_cont = sec != 0 && !again;
    assign p_last = &sec;
    assign p_buf  = 1'b0;
    assign x_we   = !m_we;
    assign x_line = {m_f, sec, half};
    assign x_blk  = {2'b00, half};

    always @(posedge clk) begin
        xa <= {xa[1:0], x_ack};
        p_arg <= base + (bytes ? {12'd0, m_p, sec, 9'd0} : {21'd0, m_p, sec});
        if (init) lost <= 0;
        case (m)
        M_IDLE: begin
            sec <= 0;
            half <= 0;
            asked <= 0;
            again <= 0;
            tries <= 0;
            if (m_go) m <= m_we ? M_MEM : M_ARG;
        end
        M_ARG: m <= lost ? M_MEM : M_SD;        // (p_arg takes a clock)
        M_SD: if (p_done) begin
            again <= p_err;
            m <= M_ARG;
            if (p_err && !(&tries)) tries <= tries + 1'b1;
            else begin
                if (p_err) lost <= 1;
                tries <= 0;
                if (!m_we) m <= M_MEM;
                else begin
                    sec <= sec + 1'b1;
                    m <= &sec ? M_IDLE : M_MEM;
                end
            end
        end
        M_MEM: if (!asked) begin
            x_req <= ~x_req;
            asked <= 1;
        end else if (xa[2] == x_req) begin
            asked <= 0;
            half <= ~half;
            if (half) begin
                if (m_we && !lost) m <= M_ARG;
                else begin
                    sec <= sec + 1'b1;
                    m <= &sec ? M_IDLE : m_we ? M_MEM : M_ARG;
                end
            end
        end
        endcase
    end

endmodule
