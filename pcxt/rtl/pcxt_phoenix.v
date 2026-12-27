//
// pcxt_phoenix.v - the PC/XT system for the Phoenix.
//
// Based on the Next186 SoC (Nicolae Dumitrache, LGPL) and its ZX-Uno port
// with the Graphics Gremlin and JTOPL2 (DistWave, @spark2k06, GPLv3).  New
// here: the SRAM controller and memory map, the MCGA-style HDMI video, the
// SD card port, the pager, the audio filter and the throttle.
//
// Clocks: everything runs from the 25MHz pixel clock except the SRAM
// controller (pcxt_mem, 100MHz from the same PLL).
//
// Memory map (CPU address, A20 wraps like on an 8088):
//   00000-9FFFF  640K conventional RAM, through the cache: 4K pages of it in
//                SRAM 00000-6FFFF, the others in a file on the SD card
//                (pcxt_pager.v).  With no page file 448K, 00000-6FFFF
//   A0000-AFFFF  video window, SRAM 70000-7FFFF, uncached
//   B8000-BFFFF  video window, SRAM 78000-7FFFF (the upper half of A0000)
//   F8000-FFFFF  32K BIOS in block RAM (writable, it keeps variables there)
//   anything else reads FF
//
// I/O ports:
//   20/21, A0/A1 PIC     40-43 PIT      60/64 keyboard (8042)
//   61  speaker (bit 4 toggles every 15us like DRAM refresh, bit 5 = PIT 2)
//   70  Next186 RTC (word write = INT 70h period in us)
//   97  CPU speed: 0 = 25MHz, 1 = 1/3, 2 = 1/9, 3 = 1/36 (about an IBM XT)
//       (Ctrl+Alt+Keypad -/+)
//   98  memory size id (3 = Phoenix 448K + video window)
//   300-30F SD card and paging (pcxt_sd.v)
//   388/389 Adlib (with ISA-like wait states)
//   3C6-3C9, 3D4/3D5, 3D8-3DA video (pcxt_video.v)
//

`timescale 1ns / 1ps

module pcxt_phoenix (
    input             clk,          // 25MHz
    input             mclk,         // 100MHz
    input             reset,        // power on / reset button

    // SRAM
    output     [18:0] sram_addr,
    output      [7:0] sram_dout,
    input       [7:0] sram_din,
    output            sram_doe,
    output            sram_we_n,
    output            sram_oe_n,

    // SD card
    output            sd_cs_n,
    output            sd_sclk,
    output            sd_mosi,
    input             sd_miso,

    // PS/2 keyboard (open collector: *_low pulls the line down)
    input             ps2_clk_i,
    input             ps2_data_i,
    output            ps2_clk_low,
    output            ps2_data_low,

    // joystick, active high: up, down, left, right, fire 1, fire 2
    input       [5:0] joy,
    input             disk_btn,     // change floppy (as Ctrl+Alt+F12)

    // video and audio
    output      [7:0] vid_r,
    output      [7:0] vid_g,
    output      [7:0] vid_b,
    output            vid_hsync_n,
    output            vid_vsync_n,
    output            vid_blank,
    output reg [15:0] audio = 0,

    output            led
);

    parameter BIOS_FILE0 = "bios0.hex";
    parameter BIOS_FILE1 = "bios1.hex";
    parameter BIOS_FILE2 = "bios2.hex";
    parameter BIOS_FILE3 = "bios3.hex";

    // ------------------------------------------------------------------
    // CPU
    // ------------------------------------------------------------------
    wire [15:0] CPU_DOUT;
    wire [15:0] PORT_ADDR;
    wire [31:0] DOUT;
    wire [20:0] ADDR;
    wire  [3:0] RAM_WMASK;
    wire        IORQ, MREQ, WR, WORD, INTA, LOCK, HALT, DATA_BOUND;
    wire        CPU_CE, CE_186;
    wire  [7:0] PIC_IVECT;
    wire        INT;
    reg  [15:0] PORT_IN;
    reg  [31:0] CPU_DIN;
    wire        CE;

    reg  [4:0] rstcount = 0;
    wire       nmi;
    wire       cpu_rst = !rstcount[4];

    unit186 cpu_unit (
        .INPORT   (INTA ? {8'h00, PIC_IVECT} : PORT_IN),
        .DIN      (CPU_DIN),
        .CPU_DOUT (CPU_DOUT),
        .PORT_ADDR(PORT_ADDR),
        .DOUT     (DOUT),
        .ADDR     (ADDR),
        .WMASK    (RAM_WMASK),
        .CLK      (clk),
        .CE       (CE),
        .CPU_CE   (CPU_CE),
        .CE_186   (CE_186),
        .INTR     (INT),
        .NMI      (nmi),
        .RST      (cpu_rst),
        .INTA     (INTA),
        .LOCK     (LOCK),
        .HALT     (HALT),
        .MREQ     (MREQ),
        .IORQ     (IORQ),
        .WR       (WR),
        .WORD     (WORD),
        .DATA_BOUND(DATA_BOUND),
        .FASTIO   (1'b1)
    );

    wire io_wr = IORQ & CPU_CE & WR;
    wire io_rd = IORQ & CPU_CE & ~WR;

    // ------------------------------------------------------------------
    // Memory decode
    // ------------------------------------------------------------------
    wire [19:0] A = ADDR[19:0];
    wire pg_on;                 // 640K: the SRAM holds pages of it
    wire a_ram   = A[19:16] < 4'h7 || (pg_on && A[19:17] < 3'd5);
    wire a_vid   = A[19:16] == 4'ha || A[19:15] == 5'b10111;
    wire a_bios  = A[19:15] == 5'b11111;
    wire [18:2] vid_phys = A[19:16] == 4'ha ? {3'b111, A[15:2]} : {4'b1111, A[14:2]};

    // things that hold the CPU (besides the cache)
    // throttle: the CPU runs one clock in thr_div
    reg  [5:0] thr_cnt = 0;
    reg  [1:0] speed = 0;
    wire [5:0] thr_div = speed == 2'd0 ? 6'd1 : speed == 2'd1 ? 6'd3 :
                         speed == 2'd2 ? 6'd9 : 6'd36;
    wire thr_ok = thr_cnt == 0;
    always @(posedge clk) thr_cnt <= thr_cnt + 1'b1 >= thr_div ? 6'd0 : thr_cnt + 1'b1;

    wire sd_stall;
    wire sd_port = PORT_ADDR[15:4] == 12'h030;
    wire adlib_port = PORT_ADDR[15:1] == (16'h0388 >> 1);
    reg  [5:0] io_wait = 0;         // ISA-like wait after an Adlib access
    wire io_stall = sd_stall || io_wait != 0;

    localparam U_IDLE = 2'd0, U_PEND = 2'd1, U_DONE = 2'd2;
    reg  [1:0] u_state = U_IDLE;
    wire unc = MREQ & a_vid;
    wire pre_ok = thr_ok & ~io_stall & (~unc | u_state == U_DONE);

    wire cache_ce;
    wire [31:0] cache_dout;
    assign CE = pre_ok & cache_ce;

    // the source of the data read on the last accepted cycle
    localparam D_CACHE = 2'd0, D_UNC = 2'd1, D_BIOS = 2'd2, D_NONE = 2'd3;
    reg  [1:0] dsrc = D_NONE;
    always @(posedge clk)
        if (CE && MREQ) dsrc <= a_ram ? D_CACHE : a_vid ? D_UNC : a_bios ? D_BIOS : D_NONE;

    // ------------------------------------------------------------------
    // Cache and SRAM
    // ------------------------------------------------------------------
    wire        c_req, c_ack, c_flush;
    wire [10:0] c_flush_line;
    wire [11:0] c_fill_line;
    wire        c_busy;
    wire  [2:0] c_blk;
    wire [10:0] ca_addr;
    wire        ca_we;
    wire  [7:0] ca_din, ca_dout;

    pcxt_cache cache (
        .clk          (clk),
        .addr         ({1'b0, A}),
        .dout         (cache_dout),
        .din          (DOUT),
        .mreq         (MREQ & a_ram & pre_ok),
        .wmask        (RAM_WMASK),
        .ce           (cache_ce),
        .c_busy       (c_busy),
        .c_req        (c_req),
        .c_ack        (c_ack),
        .c_flush      (c_flush),
        .c_flush_line (c_flush_line),
        .c_fill_line  (c_fill_line),
        .c_blk        (c_blk),
        .mclk         (mclk),
        .ca_addr      (ca_addr),
        .ca_we        (ca_we),
        .ca_din       (ca_din),
        .ca_dout      (ca_dout)
    );

    // where the lines are in the SRAM, and the page file
    wire        pg_hold, pg_init, sd_bytes, pg_busy, pg_lost;
    wire [31:0] pg_base, p_arg;
    wire        p_req, p_we, p_cont, p_last, p_buf, p_done, p_err;
    wire        t_req, t_flush;
    wire [10:0] t_flush_line, t_fill_line, x_line;
    wire        x_req, x_ack, x_we, xa_we;
    wire  [2:0] x_blk;
    wire  [7:0] xa_dout;
    pcxt_pager pager (
        .clk          (clk),
        .on           (pg_on),
        .hold         (pg_hold),
        .init         (pg_init),
        .bytes        (sd_bytes),
        .base         (pg_base),
        .busy         (pg_busy),
        .lost         (pg_lost),
        .c_req        (c_req),
        .c_busy       (c_busy),
        .c_flush      (c_flush),
        .c_flush_line (c_flush_line[3:0]),
        .c_fill_line  (c_fill_line),
        .c_blk        (c_blk),
        .t_req        (t_req),
        .t_flush      (t_flush),
        .t_flush_line (t_flush_line),
        .t_fill_line  (t_fill_line),
        .x_req        (x_req),
        .x_ack        (x_ack),
        .x_we         (x_we),
        .x_line       (x_line),
        .x_blk        (x_blk),
        .p_req        (p_req),
        .p_we         (p_we),
        .p_cont       (p_cont),
        .p_last       (p_last),
        .p_buf        (p_buf),
        .p_arg        (p_arg),
        .p_done       (p_done),
        .p_err        (p_err)
    );

    // uncached accesses to the video window
    reg         u_req = 0;
    wire        u_ack;
    reg  [18:2] u_addr = 0;
    reg   [3:0] u_wmask = 0;
    reg  [31:0] u_wdata = 0;
    wire [31:0] u_rdata;
    reg  [31:0] u_new = 0;
    reg  [31:0] u_data = 0;         // what the CPU sees
    reg         u_hold = 0;         // second read of a split word: the BIU
                                    // takes the first one's top byte at this
                                    // access's CE, so change u_data after it
    reg   [2:0] u_ack_s = 0;
    always @(posedge clk) begin
        u_ack_s <= {u_ack_s[1:0], u_ack};
        case (u_state)
            U_IDLE: if (unc && thr_ok && !io_stall) begin
                u_addr <= vid_phys;
                u_wmask <= RAM_WMASK;
                u_wdata <= DOUT;
                u_hold <= DATA_BOUND;
                u_req <= ~u_req;
                u_state <= U_PEND;
            end
            U_PEND: if (u_ack_s[2] == u_req) begin
                if (u_hold) u_new <= u_rdata;
                else u_data <= u_rdata;
                u_state <= U_DONE;
            end
            default: if (CE) begin
                if (u_hold) u_data <= u_new;
                u_state <= U_IDLE;
            end
        endcase
    end

    // video fetches
    wire        v_req, v_ack, v_half;
    wire [18:0] v_base;
    wire [15:0] v_off, v_mask;
    wire  [9:0] v_len;
    wire  [9:0] lb_addr;
    wire        lb_we;
    wire  [7:0] lb_din;

    pcxt_mem mem (
        .clk          (mclk),
        .sram_addr    (sram_addr),
        .sram_dout    (sram_dout),
        .sram_din     (sram_din),
        .sram_doe     (sram_doe),
        .sram_we_n    (sram_we_n),
        .sram_oe_n    (sram_oe_n),
        .c_req        (t_req),
        .c_ack        (c_ack),
        .c_flush      (t_flush),
        .c_flush_line (t_flush_line),
        .c_fill_line  (t_fill_line),
        .c_blk        (c_blk),
        .x_req        (x_req),
        .x_ack        (x_ack),
        .x_we         (x_we),
        .x_line       (x_line),
        .x_blk        (x_blk),
        .xa_we        (xa_we),
        .xa_dout      (xa_dout),
        .ca_addr      (ca_addr),
        .ca_we        (ca_we),
        .ca_din       (ca_din),
        .ca_dout      (ca_dout),
        .u_req        (u_req),
        .u_ack        (u_ack),
        .u_addr       (u_addr),
        .u_wmask      (u_wmask),
        .u_wdata      (u_wdata),
        .u_rdata      (u_rdata),
        .v_req        (v_req),
        .v_ack        (v_ack),
        .v_base       (v_base),
        .v_off        (v_off),
        .v_mask       (v_mask),
        .v_len        (v_len),
        .v_half       (v_half),
        .lb_addr      (lb_addr),
        .lb_we        (lb_we),
        .lb_din       (lb_din)
    );

    // ------------------------------------------------------------------
    // BIOS: 32K of block RAM in four byte lanes
    // ------------------------------------------------------------------
    reg [7:0] bios0 [0:8191];
    reg [7:0] bios1 [0:8191];
    reg [7:0] bios2 [0:8191];
    reg [7:0] bios3 [0:8191];
    initial begin
        $readmemh(BIOS_FILE0, bios0);
        $readmemh(BIOS_FILE1, bios1);
        $readmemh(BIOS_FILE2, bios2);
        $readmemh(BIOS_FILE3, bios3);
    end
    reg  [31:0] bios_q = 0;
    wire        bios_en = MREQ & a_bios & CE;
    wire [12:0] bios_a = A[14:2];
    always @(posedge clk) if (bios_en) begin
        if (RAM_WMASK[0]) bios0[bios_a] <= DOUT[7:0];
        bios_q[7:0] <= bios0[bios_a];
    end
    always @(posedge clk) if (bios_en) begin
        if (RAM_WMASK[1]) bios1[bios_a] <= DOUT[15:8];
        bios_q[15:8] <= bios1[bios_a];
    end
    always @(posedge clk) if (bios_en) begin
        if (RAM_WMASK[2]) bios2[bios_a] <= DOUT[23:16];
        bios_q[23:16] <= bios2[bios_a];
    end
    always @(posedge clk) if (bios_en) begin
        if (RAM_WMASK[3]) bios3[bios_a] <= DOUT[31:24];
        bios_q[31:24] <= bios3[bios_a];
    end

    always @(*) begin
        case (dsrc)
            D_CACHE: CPU_DIN = cache_dout;
            D_UNC:   CPU_DIN = u_data;
            D_BIOS:  CPU_DIN = bios_q;
            default: CPU_DIN = 32'hffffffff;
        endcase
    end

    // ------------------------------------------------------------------
    // Peripherals
    // ------------------------------------------------------------------
    wire TIMER_OE   = PORT_ADDR[15:2] == 14'b00000000010000;    // 40-43
    wire SPEAKER_OE = PORT_ADDR == 16'h0061;
    wire SPEED_OE   = PORT_ADDR == 16'h0097;
    wire MEMSIZE_OE = PORT_ADDR == 16'h0098;
    wire RTC_OE     = PORT_ADDR == 16'h0070;
    wire PIC_OE     = PORT_ADDR[15:8] == 8'h00 && PORT_ADDR[6:1] == 6'b010000;  // 20, 21, A0, A1
    wire KB_OE      = PORT_ADDR[15:4] == 12'h006 && {PORT_ADDR[3], PORT_ADDR[1:0]} == 3'b000;  // 60, 64

    wire [7:0] TIMER_DOUT, KB_DOUT, PIC_DOUT, opl2_dout;
    wire       vid_sel;
    wire [7:0] vid_dout;
    wire [15:0] sd_q;
    reg  [1:0] speaker_on = 0;
    wire       timer_spk, timer_int;

    // DRAM refresh toggle for port 61 bit 4 (some programs time with it)
    reg  [8:0] refresh_cnt = 0;
    reg        refresh = 0;
    always @(posedge clk) begin
        if (refresh_cnt == 374) begin   // 15us
            refresh_cnt <= 0;
            refresh <= ~refresh;
        end else
            refresh_cnt <= refresh_cnt + 1'b1;
    end

    always @(*) begin
        PORT_IN = 16'h0000;
        if (sd_port)    PORT_IN = sd_q;
        if (KB_OE)      PORT_IN[7:0] = KB_DOUT;
        if (SPEAKER_OE) PORT_IN[7:0] = {2'b00, timer_spk, refresh, 2'b00, speaker_on};
        if (vid_sel)    PORT_IN[7:0] = vid_dout;
        if (MEMSIZE_OE) PORT_IN[7:0] = 8'd3;
        if (TIMER_OE)   PORT_IN[7:0] = TIMER_DOUT;
        if (PIC_OE)     PORT_IN[7:0] = PIC_DOUT;
        if (adlib_port) PORT_IN[7:0] = opl2_dout;
        if (PORT_ADDR[15:4] == 12'h020) PORT_IN[7:0] = 8'hff;  // no game port
        if (SPEED_OE)   PORT_IN[7:0] = {6'd0, speed};
    end

    // keyboard controller
    wire I_KB, I_MOUSE, KB_RST;
    wire kbd_mreset, kbd_creset, nmi_button;
    wire [1:0] mono_sw, speed_sw;
    KB_Mouse_8042 kbc (
        .CS                 (IORQ && CPU_CE && KB_OE),
        .WR                 (WR),
        .cmd                (PORT_ADDR[2]),
        .din                (CPU_DOUT[7:0]),
        .dout               (KB_DOUT),
        .clk                (clk),
        .I_KB               (I_KB),
        .I_MOUSE            (I_MOUSE),
        .CPU_RST            (KB_RST),
        .ps2_clk_i          (ps2_clk_i),
        .ps2_data_i         (ps2_data_i),
        .ps2_clk_low        (ps2_clk_low),
        .ps2_data_low       (ps2_data_low),
        .monochrome_switcher(mono_sw),
        .cpu_speed_switcher (speed_sw),
        .kbd_mreset         (kbd_mreset),
        .kbd_creset         (kbd_creset),
        .nmi_button         (nmi_button),
        .cpu_speed_io       (io_wr && !WORD && SPEED_OE),
        .cpu_speed          (CPU_DOUT[1:0]),
        .joy_up             (~joy[0]),
        .joy_down           (~joy[1]),
        .joy_left           (~joy[2]),
        .joy_right          (~joy[3]),
        .joy_fire1          (~joy[4]),
        .joy_fire2          (~joy[5]),
        .coreset            (1'b0)
    );
    always @(posedge clk) speed <= speed_sw;

    // NMI for the floppy change menu: Ctrl+Alt+F12 (seen by the keyboard
    // controller) or the pad button.  Held for 1000 clocks of the CPU (it may be waiting for a page): the CPU takes NMI on
    // the rising edge, on a cycle it runs.  Also when a page was lost.
    reg  [2:0] disk_s = 0;
    reg        lost_s = 0;
    reg  [9:0] nmi_cnt = 0;
    always @(posedge clk) begin
        disk_s <= {disk_s[1:0], disk_btn};
        lost_s <= pg_lost;
        if (cpu_rst) nmi_cnt <= 0;
        else if (nmi_button || disk_s[2:1] == 2'b01 || (pg_lost && !lost_s)) nmi_cnt <= 10'd1000;
        else if (nmi_cnt != 0 && CPU_CE) nmi_cnt <= nmi_cnt - 1'b1;
    end
    assign nmi = nmi_cnt != 0;

    // resets: power on, reset button and Ctrl+Alt+Backspace reset the whole
    // machine; the keyboard controller's reset command resets the CPU
    wire sys_reset = reset | ~kbd_mreset;
    always @(posedge clk) begin
        if (sys_reset || KB_RST) rstcount <= 0;
        else if (CPU_CE && !rstcount[4]) rstcount <= rstcount + 1'b1;
    end

    // Next186 RTC: INT 70h every RTCSET microseconds
    reg  [4:0]  rtc_div = 0;
    reg  [15:0] rtc = 0, rtc_set = 0;
    wire        rtc_end = rtc == rtc_set;
    always @(posedge clk) begin
        if (rtc_div == 24) rtc_div <= 0;
        else rtc_div <= rtc_div + 1'b1;
        if (io_wr && WORD && RTC_OE) begin
            rtc <= 0;
            rtc_set <= CPU_DOUT;
        end else if (rtc_div == 24) begin
            if (rtc_end) rtc <= 0;
            else rtc <= rtc + 1'b1;
        end
    end

    PIC_8259 pic (
        .RST    (cpu_rst),
        .CS     (PIC_OE && IORQ && CPU_CE),
        .A      (PORT_ADDR[0]),
        .WR     (WR),
        .din    (CPU_DOUT[7:0]),
        .slave  (PORT_ADDR[7]),
        .dout   (PIC_DOUT),
        .ivect  (PIC_IVECT),
        .clk    (clk),
        .INT    (INT),
        .IACK   (INTA & CPU_CE),
        .I      ({1'b0, I_MOUSE, rtc_end, I_KB, timer_int}),
        .dbg_slave(), .dbg_a(), .dbg_wr(), .dbg_din()
    );

    timer_8253 pit (
        .CS     (TIMER_OE && IORQ && CPU_CE),
        .WR     (WR),
        .addr   (PORT_ADDR[1:0]),
        .din    (CPU_DOUT[7:0]),
        .dout   (TIMER_DOUT),
        .CLK_25 (clk),
        .clk    (clk),
        .gate2  (speaker_on[0]),
        .out0   (timer_int),
        .out2   (timer_spk),
        .dbg_wr(), .dbg_addr(), .dbg_din()
    );

    always @(posedge clk) begin
        if (cpu_rst) speaker_on <= 2'b00;
        else if (io_wr && SPEAKER_OE) speaker_on <= CPU_DOUT[1:0];
    end

    // ------------------------------------------------------------------
    // SD card, for the BIOS (ports 300-30F) and the pager
    // ------------------------------------------------------------------
    pcxt_sd sd (
        .clk     (clk),
        .sel     (IORQ && sd_port),
        .a       (PORT_ADDR[3:1]),
        .wr      (io_wr),
        .rd      (io_rd),
        .word    (WORD),
        .d       (CPU_DOUT),
        .q       (sd_q),
        .stall   (sd_stall),
        .pg_on   (pg_on),
        .pg_hold (pg_hold),
        .pg_init (pg_init),
        .bytes   (sd_bytes),
        .pg_base (pg_base),
        .pg_busy (pg_busy),
        .pg_lost (pg_lost),
        .p_req   (p_req),
        .p_we    (p_we),
        .p_cont  (p_cont),
        .p_last  (p_last),
        .p_buf   (p_buf),
        .p_arg   (p_arg),
        .p_done  (p_done),
        .p_err   (p_err),
        .mclk    (mclk),
        .ba_addr (ca_addr),
        .ba_we   (xa_we),
        .ba_din  (ca_din),
        .ba_dout (xa_dout),
        .cs_n    (sd_cs_n),
        .sclk    (sd_sclk),
        .mosi    (sd_mosi),
        .miso    (sd_miso)
    );
    assign led = ~sd_cs_n;

    // Adlib access: about 1us of wait, like an ISA bus cycle
    always @(posedge clk) begin
        if (IORQ && CPU_CE && adlib_port) io_wait <= 6'd25;
        else if (io_wait != 0) io_wait <= io_wait - 1'b1;
    end

    // ------------------------------------------------------------------
    // Video
    // ------------------------------------------------------------------
    pcxt_video video (
        .clk        (clk),
        .reset      (sys_reset),
        .io_addr    (PORT_ADDR),
        .io_wdata   (CPU_DOUT),
        .io_word    (WORD),
        .io_wr      (io_wr),
        .io_rd      (io_rd),
        .io_sel     (vid_sel),
        .io_rdata   (vid_dout),
        .v_req      (v_req),
        .v_ack      (v_ack),
        .v_base     (v_base),
        .v_off      (v_off),
        .v_mask     (v_mask),
        .v_len      (v_len),
        .v_half     (v_half),
        .mclk       (mclk),
        .lb_waddr   (lb_addr),
        .lb_we      (lb_we),
        .lb_wdata   (lb_din),
        .vid_r      (vid_r),
        .vid_g      (vid_g),
        .vid_b      (vid_b),
        .vid_hsync_n(vid_hsync_n),
        .vid_vsync_n(vid_vsync_n),
        .vid_blank  (vid_blank),
        .vblank     ()
    );

    // ------------------------------------------------------------------
    // Sound: Adlib (JTOPL2 at 3.579545MHz) and the PC speaker
    // ------------------------------------------------------------------
    reg  [23:0] opl_acc = 0;
    reg         opl_cen = 0;
    always @(posedge clk) begin
        {opl_cen, opl_acc} <= {1'b0, opl_acc} + 25'd2402192;  // 3579545 / 25e6 * 2^24
    end

    // writes are registered (a long path from the CPU otherwise)
    reg        opl_wr = 0, opl_a = 0;
    reg  [7:0] opl_d = 0;
    always @(posedge clk) begin
        opl_wr <= io_wr & adlib_port;
        opl_a <= PORT_ADDR[0];
        opl_d <= CPU_DOUT[7:0];
    end

    wire signed [15:0] opl_snd;
    jtopl2 opl2 (
        .rst    (cpu_rst),
        .clk    (clk),
        .cen    (opl_cen),
        .din    (opl_d),
        .dout   (opl2_dout),
        .addr   (opl_a),
        .cs_n   (~opl_wr),
        .wr_n   (~opl_wr),
        .irq_n  (),
        .snd    (opl_snd),
        .sample ()
    );

    // mix (speaker at about a quarter of full scale), then two one-pole low
    // pass stages at about 15kHz so the HDMI 48kHz sampling doesn't alias
    // the speaker's square wave
    wire signed [17:0] spk = (timer_spk & speaker_on[1]) ? 18'sd12000 : -18'sd12000;
    wire signed [17:0] spk_mix = speaker_on[1] ? spk : 18'sd0;
    wire signed [17:0] mix = {{2{opl_snd[15]}}, opl_snd} + spk_mix;
    wire signed [27:0] mix8 = $signed({mix, 8'd0});
    reg  signed [27:0] lp1 = 0, lp2 = 0;   // 20.8 fixed point
    always @(posedge clk) begin
        lp1 <= lp1 + ((mix8 - lp1) >>> 8);
        lp2 <= lp2 + ((lp1 - lp2) >>> 8);
        audio <= (lp2 > 28'sd8388352) ? 16'sh7fff :
                 (lp2 < -28'sd8388608) ? 16'sh8000 : lp2[23:8];
    end

endmodule
