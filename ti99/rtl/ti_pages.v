// Cartridge pages from the SD card.
//
// SRAM pages (slots) 25-61 hold 8K pages of a cartridge's ROM and of an
// UberGROM's GROM (25-59 with one, "to59"); or only 30-61 (the GROM is all
// there) or 25-29 (the ROM is).  A page that isn't there is read from the card
// while the CPU waits, and then the page after it, while the CPU runs.
//
// A page's number, its tag: bit 16 GROM, 15-0 the page of the file.  The
// files must be in one piece on the card.
//
// tag[slot] says what is in a slot (bit 17: valid).  The slots that the CPU
// used last, one of ROM and one of GROM, are remembered; any other page is
// looked for, one slot a clock (1.6us at most).  The slot to give up is
// found with a clock hand and used bits.
//
// While "stop" is high (the overlay has the card and the SRAM) nothing
// goes on; "busy" says when that is so.  While "on" is low the slots are
// emptied (64 clocks).

`timescale 1ns / 1ps

module ti_pages
   ( input             clk
   , input             on
   , input             stop
   , output            busy
   , input             card_out
   , output reg        err = 0       // a page couldn't be read

   , input             from30, to29, to59
   , input             bytes         // the card counts bytes, not sectors
   , input      [31:0] rom_at        // the files' first sector (or byte)
   , input      [31:0] grom_at
   , input      [15:0] rom_mask

   // What the CPU wants
   , input             rom_on
   , input      [15:0] rom_page
   , output            rom_ok
   , output reg  [5:0] rom_slot = 0
   , input             grom_need     // until grom_ok
   , input       [3:0] grom_page
   , output            grom_ok
   , output reg  [5:0] grom_slot = 0

   // The SPI's byte engine
   , output reg        sel = 0
   , output reg        go = 0
   , output reg  [7:0] txd = 8'hFF
   , input       [7:0] rxd
   , input             spi_busy

   // Bytes for the SRAM: wr until wr_ack
   , output reg        wr = 0
   , output reg [18:0] wr_a = 0
   , output reg  [7:0] wr_d = 0
   , input             wr_ack
   );

localparam [3:0] S_IDLE = 0, S_FIND = 1, S_VICT = 2, S_CMD = 3, S_R1 = 4, S_TOK = 5,
                 S_DATA = 6, S_CRC = 7, S_CHK = 8, S_MAP = 9, S_STOP = 10, S_STR1 = 11,
                 S_BUSY = 12, S_END = 13;
reg  [3:0] s = S_IDLE;
assign busy = s != S_IDLE || wr;

wire [5:0] first = from30 ? 6'd30 : 6'd25;
wire [5:0] last  = to29 ? 6'd29 : to59 ? 6'd59 : 6'd61;

// One write port each
reg [17:0] tag [0:63];
reg        used [0:63];
reg        t_we = 0, u_we = 0, u_d = 0;
reg  [5:0] t_a = 0, u_a = 0;
reg [17:0] t_d = 0;
always @(posedge clk) if (t_we) tag[t_a] <= t_d;
always @(posedge clk) if (u_we) used[u_a] <= u_d;

reg  [5:0] at = 0, hand = 0, slot = 0;
wire [5:0] ra = s == S_VICT ? hand : at;
wire [17:0] rt = tag[ra];
wire       ru = used[hand];

// The last pages used
reg        r_v = 0, g_v = 0;
reg [15:0] r_t = 0;
reg  [3:0] g_t = 0;
assign rom_ok  = r_v && r_t == rom_page;
assign grom_ok = g_v && g_t == grom_page;

// The job
reg [16:0] job = 0;
reg        ahead = 0;             // nobody waits for it
reg        pf = 0;                // a page to fetch ahead
reg [16:0] pf_t = 0;
reg        open = 0;              // the card is sending a file,
reg [16:0] next = 0;              // and this page comes next
reg        bad = 0;
reg  [1:0] tries = 0;

wire       g_want = grom_need && !grom_ok;
wire       r_want = rom_on && !rom_ok;
wire       leave  = stop || !on ||
                    (job[16] ? r_want && !(g_want && job[3:0] == grom_page)
                             : g_want || (r_want && job[15:0] != rom_page));

function [15:0] crc8(input [15:0] c, input [7:0] d);
  integer i;
  begin
    crc8 = c;
    for (i = 7; i >= 0; i = i - 1)
      crc8 = {crc8[14:0], 1'b0} ^ ((crc8[15] ^ d[i]) ? 16'h1021 : 16'h0000);
  end
endfunction

reg [15:0] crc = 0;
reg  [8:0] cnt = 0;
reg  [3:0] n = 0;
reg [21:0] late = 0;              // 168ms
wire       rdy = !spi_busy && !go;

wire [31:0] page_at = bytes ? {3'd0, job[15:0], 13'd0} : {12'd0, job[15:0], 4'd0};
wire [31:0] arg     = (job[16] ? grom_at : rom_at) + page_at;
reg  [31:0] arg_r = 0;

always @(posedge clk) begin
  go    <= 0;
  t_we  <= 0;
  u_we  <= 0;
  arg_r <= arg;
  late  <= late + 1'd1;
  if (wr_ack) wr <= 0;

  case (s)
  S_IDLE: begin
    bad <= 0;
    at  <= first;
    if (stop || !on) begin
      if (open) begin s <= S_STOP; n <= 0; end
    end else if (g_want) begin
      job <= {13'h1000, grom_page}; ahead <= 0; s <= S_FIND;
    end else if (r_want) begin
      job <= {1'b0, rom_page}; ahead <= 0; s <= S_FIND;
    end else if (pf) begin
      job <= pf_t; ahead <= 1; s <= S_FIND;
    end else if (open) begin
      s <= S_STOP; n <= 0;
    end
    if (!on) begin
      r_v <= 0; g_v <= 0; pf <= 0; err <= 0; tries <= 0;
      hand <= first;
      at   <= at + 1'd1;
      t_we <= 1; t_a <= at; t_d <= 0;
    end
  end

  S_FIND: begin
    at <= at + 1'd1;
    n  <= 0;
    if (rt == {1'b1, job}) begin
      slot <= at;
      s    <= S_MAP;
    end else if (at == last)
      s <= open && next != job ? S_STOP : S_VICT;
  end

  S_VICT: begin
    n    <= 0;
    late <= 0;
    hand <= hand == last ? first : hand + 1'd1;
    if (!rt[17] || !(ru || (r_v && hand == rom_slot) || (g_v && hand == grom_slot))) begin
      slot <= hand;
      t_we <= 1; t_a <= hand; t_d <= 0;
      wr_a <= {hand, 13'h1FFF};
      s    <= open ? S_TOK : S_CMD;
    end else begin
      u_we <= 1; u_a <= hand; u_d <= 0;
    end
  end

  S_CMD:                               // CMD18
    if (rdy) begin
      sel <= 1;
      go  <= 1;
      n   <= n + 1'd1;
      case (n)
      4'd1:    txd <= 8'h52;
      4'd2:    txd <= arg_r[31:24];
      4'd3:    txd <= arg_r[23:16];
      4'd4:    txd <= arg_r[15:8];
      4'd5:    txd <= arg_r[7:0];
      4'd6:    txd <= 8'h01;
      default: txd <= 8'hFF;
      endcase
      if (n == 7) begin n <= 0; s <= S_R1; end
    end

  S_R1:
    if (rdy) begin
      go <= 1;
      n  <= n + 1'd1;
      open <= 1;
      if (rxd == 8'h00) s <= S_TOK;
      else if (!rxd[7] || n == 15) begin go <= 0; bad <= 1; n <= 0; s <= S_STOP; end
    end

  S_TOK:
    if (rdy) begin
      cnt <= 0;
      crc <= 0;
      n   <= 0;
      if (leave) s <= S_STOP;
      else if (rxd == 8'hFE) begin go <= 1; s <= S_DATA; end
      else if (rxd != 8'hFF || &late[21:4]) begin bad <= 1; s <= S_STOP; end
      else go <= 1;
    end

  S_DATA:
    if (rdy && !wr) begin
      late <= 0;
      if (leave) s <= S_STOP;
      else begin
        go   <= 1;
        crc  <= crc8(crc, rxd);
        cnt  <= cnt + 1'd1;
        wr   <= 1;
        wr_d <= rxd;
        wr_a[12:0] <= wr_a[12:0] + 1'd1;
        if (&cnt) s <= S_CRC;
      end
    end

  S_CRC:
    if (rdy) begin
      go  <= 1;                        // (the second is the next token's)
      crc <= crc8(crc, rxd);
      n   <= n + 1'd1;
      if (n[0]) s <= S_CHK;
    end

  S_CHK: begin
    n <= 0;
    if (crc != 0) begin bad <= 1; s <= S_STOP; end
    else if (&wr_a[12:0]) begin
      if (!wr) begin next <= job + 1'd1; tries <= 0; s <= S_MAP; end
    end else s <= S_TOK;
  end

  S_MAP: begin                         // slot has the page
    t_we <= 1; t_a <= slot; t_d <= {1'b1, job};
    if (ahead) begin
      pf <= 0;
    end else begin
      u_we <= 1; u_a <= slot; u_d <= 1;
      if (job[16]) begin
        g_v <= 1; g_t <= job[3:0]; grom_slot <= slot;
        pf  <= job[3:0] < 14;
      end else begin
        r_v <= 1; r_t <= job[15:0]; rom_slot <= slot;
        pf  <= ((job[15:0] + 1'd1) & rom_mask) != 0;
      end
      pf_t <= job + 1'd1;
    end
    s <= S_IDLE;
  end

  S_STOP:                              // CMD12
    if (rdy && !wr) begin
      go   <= 1;
      n    <= n + 1'd1;
      late <= 0;
      case (n)
      4'd0:    txd <= 8'h4C;
      4'd1, 4'd2, 4'd3, 4'd4: txd <= 8'h00;
      4'd5:    txd <= 8'h01;
      default: txd <= 8'hFF;
      endcase
      if (n == 7) begin n <= 0; s <= S_STR1; end
    end

  S_STR1:
    if (rdy) begin
      go <= 1;
      n  <= n + 1'd1;
      if (!rxd[7] || n == 10) s <= S_BUSY;
    end

  S_BUSY:
    if (rdy) begin
      go <= 1;
      if (rxd == 8'hFF || &late[21:4]) begin sel <= 0; open <= 0; s <= S_END; end
    end

  S_END:
    if (rdy) begin
      s <= S_IDLE;
      if (bad) begin
        tries <= tries + 1'd1;
        if (tries == 2 || card_out) begin
          tries <= 0;
          if (ahead) pf <= 0;
          else begin err <= 1; s <= S_MAP; end     // go on with what there is
        end
      end
    end

  default: s <= S_IDLE;
  endcase
end

integer i;
initial for (i = 0; i < 64; i = i + 1) begin tag[i] = 0; used[i] = 0; end

endmodule
