-- Disk activity on the RGB LED (D6), for the computer cores.
--
-- The LED is steady yellow, as in the ColecoVision core.  While active_i comes, it
-- goes off and on six times a second, starting with off, so that even one short
-- access shows.  Off and on rather than another colour: not everybody can tell
-- the colours apart.

library ieee;
use ieee.std_logic_1164.all;
use ieee.numeric_std.all;

entity activity_led is
   generic
   ( bits_g    : integer := 22          -- a period is 2 ** bits_g clocks: 168ms at 25MHz
   );
   port
   ( clk_i     : in  std_logic
   ; active_i  : in  std_logic
   ; rgb_led_o : out std_logic_vector(2 downto 0)     -- red, green, blue; 0 = lit
   );
end entity;

architecture rtl of activity_led is
   signal cnt_r   : unsigned(bits_g - 1 downto 0) := (others => '0');
   signal busy_r  : std_logic := '0';                 -- in a period
   signal again_r : std_logic := '0';                 -- there was something in this one
   signal off_r   : std_logic := '0';
begin

   process (clk_i)
   begin
      if rising_edge(clk_i) then
         off_r <= busy_r and not cnt_r(bits_g - 1);
         if busy_r = '0' then
            cnt_r   <= (others => '0');
            again_r <= '0';
            busy_r  <= active_i;
         else
            cnt_r   <= cnt_r + 1;
            again_r <= again_r or active_i;
            if cnt_r = (cnt_r'range => '1') then
               busy_r  <= again_r or active_i;
               again_r <= '0';
            end if;
         end if;
      end if;
   end process;

   rgb_led_o <= "111" when off_r = '1' else "001";

end architecture;
