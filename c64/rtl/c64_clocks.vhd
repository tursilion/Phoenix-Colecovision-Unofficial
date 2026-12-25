--
-- Clocks for the Phoenix C64 core: 50MHz x 27 / 25 = 54MHz in a DCM, and from
-- that a PLL (540MHz) makes 27, 54 and 135MHz, all in phase.
--

library ieee;
use ieee.std_logic_1164.all;

library unisim;
use unisim.vcomponents.all;

entity c64_clocks is
port
   ( clk_50m0_i     : in  std_logic
   ; clk_27m0_o     : out std_logic   -- HDMI pixels
   ; clk_54m0_o     : out std_logic   -- the system
   ; clk_135m0_o    : out std_logic   -- TMDS
   ; clk_135m0_n_o  : out std_logic   -- and its inverse
   ; locked_o       : out std_logic
   );
end entity;

architecture rtl of c64_clocks is
   signal clkin_s, clkfx_s, clk54_s           : std_logic;
   signal dcm_lock_s, pll_rst_s               : std_logic;
   signal fb_s, c0_s, c1_s, c2_s, c3_s        : std_logic;
begin

   in_buf : IBUFG port map (O => clkin_s, I => clk_50m0_i);

   dcm : DCM_SP
   generic map
   ( CLKFX_MULTIPLY     => 27
   , CLKFX_DIVIDE       => 25
   , CLKIN_PERIOD       => 20.0
   , CLK_FEEDBACK       => "NONE"
   , CLKOUT_PHASE_SHIFT => "NONE"
   , STARTUP_WAIT       => FALSE
   )
   port map
   ( CLKIN => clkin_s, CLKFB => '0', RST => '0', DSSEN => '0'
   , PSCLK => '0', PSEN => '0', PSINCDEC => '0'
   , CLKFX => clkfx_s, LOCKED => dcm_lock_s
   );
   pll_rst_s <= not dcm_lock_s;

   mid_buf : BUFG port map (O => clk54_s, I => clkfx_s);

   pll : PLL_BASE
   generic map
   ( BANDWIDTH          => "OPTIMIZED"
   , CLK_FEEDBACK       => "CLKFBOUT"
   , COMPENSATION       => "INTERNAL"
   , DIVCLK_DIVIDE      => 1
   , CLKFBOUT_MULT      => 10
   , CLKOUT0_DIVIDE     => 20
   , CLKOUT1_DIVIDE     => 10
   , CLKOUT2_DIVIDE     => 4
   , CLKOUT3_DIVIDE     => 4
   , CLKOUT3_PHASE      => 180.0
   , CLKIN_PERIOD       => 18.518
   , REF_JITTER         => 0.020
   )
   port map
   ( CLKFBOUT => fb_s, CLKFBIN => fb_s, CLKIN => clk54_s, RST => pll_rst_s
   , CLKOUT0 => c0_s, CLKOUT1 => c1_s, CLKOUT2 => c2_s, CLKOUT3 => c3_s
   , LOCKED => locked_o
   );

   buf0 : BUFG port map (O => clk_27m0_o,    I => c0_s);
   buf1 : BUFG port map (O => clk_54m0_o,    I => c1_s);
   buf2 : BUFG port map (O => clk_135m0_o,   I => c2_s);
   buf3 : BUFG port map (O => clk_135m0_n_o, I => c3_s);

end architecture;
