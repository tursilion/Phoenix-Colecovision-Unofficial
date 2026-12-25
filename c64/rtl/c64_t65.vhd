-- The T65 as an NMOS 6502, with plain ports for Verilog.
library ieee;
use ieee.std_logic_1164.all;
use work.T65_Pack.all;

entity c64_t65 is
port
   ( Clk     : in  std_logic
   ; Res_n   : in  std_logic
   ; Enable  : in  std_logic
   ; Rdy     : in  std_logic
   ; IRQ_n   : in  std_logic
   ; NMI_n   : in  std_logic
   ; SO_n    : in  std_logic
   ; R_W_n   : out std_logic
   ; Sync    : out std_logic
   ; A       : out std_logic_vector(15 downto 0)
   ; DI      : in  std_logic_vector(7 downto 0)
   ; DO      : out std_logic_vector(7 downto 0)
   );
end entity;

architecture rtl of c64_t65 is
   signal a_s : std_logic_vector(23 downto 0);
begin
   A <= a_s(15 downto 0);
   cpu : entity work.T65
   port map
   ( Mode => "00", BCD_en => '1', Res_n => Res_n, Enable => Enable, Clk => Clk, Rdy => Rdy, Abort_n => '1'
   , IRQ_n => IRQ_n, NMI_n => NMI_n, SO_n => SO_n, R_W_n => R_W_n, Sync => Sync, EF => open, MF => open
   , XF => open, ML_n => open, VP_n => open, VDA => open, VPA => open, A => a_s, DI => DI, DO => DO
   , Regs => open, DEBUG => open, NMI_ack => open
   );
end architecture;
