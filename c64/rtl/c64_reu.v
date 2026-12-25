// Commodore 1700 RAM expansion (128K) for the Phoenix C64 core.
//
// slot starts the CPU's half of a C64 cycle, tick ends it.  While dma is on
// the CPU stands still and, in the cycles the VIC-II leaves free, the REU has
// the bus (bus_act).  Its own memory is read or written between the bus cycles.

`timescale 1ns / 1ps

module c64_reu
   ( input             clk, reset, slot, tick
   , input             cs, we                    // with tick: $DF00-$DFFF
   , input       [4:0] a
   , input       [7:0] di
   , output reg  [7:0] dout
   , input             ff00                      // with tick: a write to $FF00
   , input             ba                        // the bus is free
   , output reg        dma = 0
   , output reg        bus_act = 0
   , output reg        bus_we = 0
   , output reg [15:0] bus_a = 0
   , output      [7:0] bus_do
   , input       [7:0] bus_di                    // at tick
   , output            irq
   , output reg        m_req = 0
   , output reg        m_we = 0
   , output reg [16:0] m_a = 0
   , output reg  [7:0] m_wd = 0
   , input       [7:0] m_rd
   , input             m_ack
   );

reg  [7:0] cmd = 8'h10;
reg [15:0] ca = 0, ca0 = 0;
reg [18:0] ra = 0, ra0 = 0;                       // 128K wraps inside 512K
reg [15:0] len = 16'hFFFF, len0 = 16'hFFFF;
reg  [2:0] imr = 0;
reg  [1:0] acr = 0;
reg        eob = 0, fault = 0;
reg        rvalid = 0;                            // rbuf is the REU's byte at ra
reg  [7:0] rbuf = 0;
reg        half = 0;                              // swap: the C64's byte is read
reg  [7:0] cbuf = 0;

wire [1:0] kind = cmd[1:0];                       // to the REU, from it, swap, verify
assign bus_do = rbuf;
assign irq = imr[2] & ((eob & imr[1]) | (fault & imr[0]));

always @* begin
  case (a)
  5'h0: dout = {irq, eob, fault, 5'b00000};
  5'h1: dout = cmd;
  5'h2: dout = ca[7:0];
  5'h3: dout = ca[15:8];
  5'h4: dout = ra[7:0];
  5'h5: dout = ra[15:8];
  5'h6: dout = {5'b11111, ra[18:16]};
  5'h7: dout = len[7:0];
  5'h8: dout = len[15:8];
  5'h9: dout = {imr, 5'b11111};
  5'hA: dout = {acr, 6'b111111};
  default: dout = 8'hFF;
  endcase
end

wire last = len == 16'd1;
wire mism = kind == 2'd3 && bus_di != rbuf;

always @(posedge clk)
  if (reset) begin
    cmd <= 8'h10; dma <= 0; bus_act <= 0; m_req <= 0; rvalid <= 0; half <= 0;
    ca <= 0; ca0 <= 0; ra <= 0; ra0 <= 0; len <= 16'hFFFF; len0 <= 16'hFFFF;
    imr <= 0; acr <= 0; eob <= 0; fault <= 0;
  end else begin
    if (m_ack) begin
      m_req <= 0;
      if (!m_we) begin rbuf <= m_rd; rvalid <= 1; end
    end else if (dma && kind != 2'd0 && !rvalid && !m_req) begin
      m_req <= 1; m_we <= 0; m_a <= ra[16:0];
    end

    if (slot) begin
      bus_act <= dma && ba && (kind == 2'd0 ? !m_req : rvalid);
      bus_we  <= kind == 2'd1 || (kind == 2'd2 && half);
      bus_a   <= ca;
    end

    if (tick) begin
      bus_act <= 0;
      if (bus_act) begin
        if (kind == 2'd2 && !half) begin
          half <= 1;
          cbuf <= bus_di;
        end else begin
          half <= 0;
          if (kind == 2'd0 || kind == 2'd2) begin
            m_req <= 1; m_we <= 1; m_a <= ra[16:0];
            m_wd  <= (kind == 2'd0) ? bus_di : cbuf;
          end
          rvalid <= 0;
          if (!acr[1]) ca <= ca + 1'd1;
          if (!acr[0]) ra <= ra + 1'd1;
          if (mism) fault <= 1;
          if (last) eob <= 1;
          else      len <= len - 1'd1;
          if (last || mism) begin
            dma <= 0;
            cmd[7] <= 0; cmd[4] <= 1;
            if (cmd[5]) begin ca <= ca0; ra <= ra0; len <= len0; end
          end
        end
      end else if (cs && we)
        case (a)
        5'h1: begin
          cmd <= di;
          if (di[7] && di[4]) begin dma <= 1; rvalid <= 0; half <= 0; end
        end
        5'h2: begin ca0[7:0]  <= di; ca  <= {ca0[15:8], di}; end
        5'h3: begin ca0[15:8] <= di; ca  <= {di, ca0[7:0]}; end
        5'h4: begin ra0[7:0]  <= di; ra  <= {ra0[18:8], di}; end
        5'h5: begin ra0[15:8] <= di; ra  <= {ra0[18:16], di, ra0[7:0]}; end
        5'h6: begin ra0[18:16] <= di[2:0]; ra <= {di[2:0], ra0[15:0]}; end
        5'h7: begin len0[7:0]  <= di; len <= {len0[15:8], di}; end
        5'h8: begin len0[15:8] <= di; len <= {di, len0[7:0]}; end
        5'h9: imr <= di[7:5];
        5'hA: acr <= di[7:6];
        default: ;
        endcase
      else if (cs && a == 5'h0) begin
        eob <= 0; fault <= 0;
      end
      if (ff00 && cmd[7] && !cmd[4]) begin dma <= 1; rvalid <= 0; half <= 0; end
    end
  end

endmodule
