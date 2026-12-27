-- The sound chip as this core uses it: one-clock writes (ti_phoenix.v makes the
-- READY time), and tones above 6.6kHz kept steady.  (Verilog can't set the
-- std_logic generic.)
library ieee;
use ieee.std_logic_1164.all;
use ieee.numeric_std.all;

entity ti_sound is
port
   ( clk_i        : in  std_logic
   ; en_clk_psg_i : in  std_logic
   ; wr_n_i       : in  std_logic
   ; data_i       : in  std_logic_vector(7 downto 0)
   ; pcm14s_o     : out unsigned(13 downto 0)
);
end ti_sound;

architecture sim of ti_sound is
begin
   psg : entity work.sn76489_audio
   generic map ( FAST_IO_G => '1', MIN_PERIOD_CNT_G => 17 )
   port map
   ( clk_i => clk_i, en_clk_psg_i => en_clk_psg_i
   , ce_n_i => wr_n_i, wr_n_i => wr_n_i, ready_o => open, data_i => data_i
   , ch_a_o => open, ch_b_o => open, ch_c_o => open, noise_o => open
   , mix_audio_o => open, pcm14s_o => pcm14s_o
   );
end sim;
