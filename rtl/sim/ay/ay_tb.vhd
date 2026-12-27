-- ym2149_audio's mixing: which channels are heard with which tone and noise
-- settings, on each channel (see the Makefile)
library ieee;
use ieee.std_logic_1164.all;
use ieee.numeric_std.all;
use std.env.all;

entity ay_tb is end;

architecture sim of ay_tb is
   signal clk, rst_n, bc, bdir : std_logic := '0';
   signal d   : std_logic_vector(7 downto 0) := x"00";
   signal pcm : unsigned(13 downto 0);
begin
   clk <= not clk after 139 ns;     -- 3.58MHz, enabled always

   dut: entity work.ym2149_audio
   port map ( clk_i => clk, en_clk_psg_i => '1', sel_n_i => '0', reset_n_i => rst_n
            , bc_i => bc, bdir_i => bdir, data_i => d, data_r_o => open
            , ch_a_o => open, ch_b_o => open, ch_c_o => open, mix_audio_o => open, pcm14s_o => pcm );

   process
      variable bad : natural := 0;

      procedure wr(r, v : natural) is begin
         d <= std_logic_vector(to_unsigned(r, 8)); bdir <= '1'; bc <= '1';
         for i in 1 to 4 loop wait until rising_edge(clk); end loop;
         bdir <= '0'; bc <= '0';
         for i in 1 to 4 loop wait until rising_edge(clk); end loop;
         d <= std_logic_vector(to_unsigned(v, 8)); bdir <= '1';
         for i in 1 to 4 loop wait until rising_edge(clk); end loop;
         bdir <= '0';
         for i in 1 to 4 loop wait until rising_edge(clk); end loop;
      end;

      procedure test(name : string; tone, noise : boolean; tper, nper : natural; heard : boolean) is
         variable mix, n : natural;
         variable last : unsigned(13 downto 0);
      begin
         for ch in 0 to 2 loop
            rst_n <= '0';
            for i in 1 to 20 loop wait until rising_edge(clk); end loop;
            rst_n <= '1';
            mix := 63;
            if tone  then mix := mix - 2**ch; end if;
            if noise then mix := mix - 8 * 2**ch; end if;
            wr(ch * 2, tper); wr(6, nper); wr(7, mix); wr(8 + ch, 15);
            for i in 1 to 500 loop wait until rising_edge(clk); end loop;
            n := 0; last := pcm;
            for i in 1 to 60000 loop            -- 17ms
               wait until rising_edge(clk);
               if pcm /= last then n := n + 1; end if;
               last := pcm;
            end loop;
            if (n > 8) /= heard then
               bad := bad + 1;
               report name & ", channel " & integer'image(ch) & ": " & integer'image(n) & " changes  WRONG" severity note;
            else
               report name & ", channel " & integer'image(ch) & ": " & integer'image(n) & " changes  ok" severity note;
            end if;
         end loop;
      end;
   begin
      --                                tone   noise  periods  heard
      test("noise, tone period 0",      false, true,  0,  16,  true);
      test("noise, tone period 5",      false, true,  5,  16,  true);
      test("noise, tone period 200",    false, true,  200, 16, true);
      test("tone 0 and noise",          true,  true,  0,  16,  true);
      test("tone 200 and noise",        true,  true,  200, 16, true);
      test("tone 200",                  true,  false, 200, 16, true);
      -- the clips above 20kHz, and nothing on
      test("tone 0 (clipped)",          true,  false, 0,  16,  false);
      test("tone 5 (clipped)",          true,  false, 5,  16,  false);
      test("noise period 4 (clipped)",  false, true,  200, 4,  false);
      test("nothing",                   false, false, 200, 16, false);
      if bad = 0 then report "ALL OK"; else report integer'image(bad) & " WRONG"; end if;
      finish;
   end process;
end;
