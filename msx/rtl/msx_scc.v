// Konami SCC (051649) sound: five channels that play 32-byte waveforms.
//
// Registers (the cartridge's 9800-98FF):
//   00-1F, 20-3F, 40-5F  waveforms of channels 1-3 (signed)
//   60-7F                waveform of channels 4 and 5
//   80-89 (and 90-99)    frequencies, 12 bits: 3.58MHz / (32 x (f + 1))
//   8A-8E                volumes
//   8F                   channels on, bits 0-4
// Only the waveforms can be read back.  The test register (E0-FF) isn't
// there.  Written from the description of the chip in the MSX wiki.

`timescale 1ns / 1ps

module msx_scc
   ( input             clk           // 25MHz
   , input             en            // 3.58MHz enable
   , input             reset
   , input             we            // one clock
   , input       [7:0] a             // held for the whole bus cycle
   , input       [7:0] d
   , output      [7:0] q             // a clock after the address
   , output reg signed [14:0] pcm = 0
   );

reg  [11:0] freq [0:4];
reg   [3:0] vol  [0:4];
reg   [4:0] on = 0;
reg  [11:0] cnt  [0:4];
reg   [4:0] pos  [0:4];
reg  signed [7:0] wave [0:127];
reg   [7:0] wq = 0;
integer     i;

initial for (i = 0; i < 5; i = i + 1) begin
  freq[i] = 0; vol[i] = 0; cnt[i] = 0; pos[i] = 0;
end

assign q = a[7] ? 8'hFF : wq;

always @(posedge clk) begin
  if (we && !a[7]) wave[a[6:0]] <= d;
  wq <= wave[a[6:0]];
end

// Channel registers and counters
wire       reg_we = we && a[7:5] == 3'b100;
always @(posedge clk) begin
  for (i = 0; i < 5; i = i + 1) begin
    if (reg_we && a[3:0] == 2*i)     freq[i][7:0]  <= d;
    if (reg_we && a[3:0] == 2*i + 1) freq[i][11:8] <= d[3:0];
    if (reg_we && a[3:0] == 10 + i)  vol[i] <= d[3:0];
    // (a frequency below 9 stops the channel)
    if (en && freq[i][11:3] != 0) begin
      if (cnt[i] == 0) begin
        cnt[i] <= freq[i];
        pos[i] <= pos[i] + 1'd1;
      end else
        cnt[i] <= cnt[i] - 1'd1;
    end
    if (reset) begin
      freq[i] <= 0;
      vol[i]  <= 0;
    end
  end
  if (reg_we && a[3:0] == 4'hF) on <= d[4:0];
  if (reset) on <= 0;
end

// The mix: a channel per clock through one multiplier
reg   [2:0] ch = 0, ch1 = 0, ch2 = 0;
reg   [3:0] v1 = 0;
reg  signed [7:0]  w1 = 0;
reg  signed [12:0] m2 = 0;
reg  signed [14:0] acc = 0;
always @(posedge clk) begin
  ch  <= ch + 1'd1;
  ch1 <= ch;
  ch2 <= ch1;
  w1  <= wave[{ch == 3'd4 ? 2'd3 : ch[1:0], pos[ch > 3'd4 ? 0 : ch]}];
  v1  <= (ch <= 3'd4 && on[ch]) ? vol[ch] : 4'd0;
  m2  <= w1 * $signed({1'b0, v1});
  if (ch2 == 3'd7) begin          // (channels 5-7 are silent)
    pcm <= acc;
    acc <= 0;
  end else
    acc <= acc + m2;
end

endmodule
