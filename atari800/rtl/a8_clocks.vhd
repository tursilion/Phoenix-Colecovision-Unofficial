--
-- Clocks for the Phoenix Atari 800XL core: a PLL (50MHz x 27 / 2 = 675MHz) makes the HDMI's
-- 27 and 135MHz, and a DCM doubles the 27 to the system's 54MHz, in phase.
--
-- The HDMI clocks must come from the oscillator through nothing but the PLL.  With a DCM
-- before it (50 x 27 / 25 = 54MHz) the TV lost the picture for a moment when the SD card
-- was at work.
--

library ieee;
use ieee.std_logic_1164.all;

library unisim;
use unisim.vcomponents.all;

entity a8_clocks is
port
   ( clk_50m0_i     : in  std_logic
   ; clk_27m0_o     : out std_logic   -- HDMI pixels
   ; clk_54m0_o     : out std_logic   -- the system
   ; clk_135m0_o    : out std_logic   -- TMDS
   ; clk_135m0_n_o  : out std_logic   -- and its inverse
   ; locked_o       : out std_logic
   );
end entity;

architecture rtl of a8_clocks is
   signal clkin_s, clk27_s, clk54_s, clk2x_s  : std_logic;
   signal pll_lock_s, dcm_lock_s, dcm_rst_s   : std_logic;
   signal fb_s, c0_s, c2_s, c3_s              : std_logic;
begin

   in_buf : IBUFG port map (O => clkin_s, I => clk_50m0_i);

   pll : PLL_BASE
   generic map
   ( BANDWIDTH          => "OPTIMIZED"
   , CLK_FEEDBACK       => "CLKFBOUT"
   , COMPENSATION       => "INTERNAL"
   , DIVCLK_DIVIDE      => 2
   , CLKFBOUT_MULT      => 27
   , CLKOUT0_DIVIDE     => 25
   , CLKOUT2_DIVIDE     => 5
   , CLKOUT3_DIVIDE     => 5
   , CLKOUT3_PHASE      => 180.0
   , CLKIN_PERIOD       => 20.0
   , REF_JITTER         => 0.010
   )
   port map
   ( CLKFBOUT => fb_s, CLKFBIN => fb_s, CLKIN => clkin_s, RST => '0'
   , CLKOUT0 => c0_s, CLKOUT2 => c2_s, CLKOUT3 => c3_s
   , LOCKED => pll_lock_s
   );

   buf0 : BUFG port map (O => clk27_s,       I => c0_s);
   buf2 : BUFG port map (O => clk_135m0_o,   I => c2_s);
   buf3 : BUFG port map (O => clk_135m0_n_o, I => c3_s);
   clk_27m0_o <= clk27_s;

   dcm_rst_s <= not pll_lock_s;

   dcm : DCM_SP
   generic map
   ( CLKIN_PERIOD       => 37.037
   , CLK_FEEDBACK       => "2X"
   , CLKOUT_PHASE_SHIFT => "NONE"
   , STARTUP_WAIT       => FALSE
   )
   port map
   ( CLKIN => clk27_s, CLKFB => clk54_s, RST => dcm_rst_s, DSSEN => '0'
   , PSCLK => '0', PSEN => '0', PSINCDEC => '0'
   , CLK2X => clk2x_s, LOCKED => dcm_lock_s
   );

   buf1 : BUFG port map (O => clk54_s, I => clk2x_s);
   clk_54m0_o <= clk54_s;

   locked_o <= pll_lock_s and dcm_lock_s;

end architecture;
