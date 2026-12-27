-- Simulation stand-in for rtl/f18a/f18a_tile_linebuf.vhd, which uses a
-- Xilinx RAMB16 primitive that GHDL can't synthesize: the same two
-- 512 x 8 read-first single-port buffers, inferred.
library ieee;
use ieee.std_logic_1164.all;
use ieee.numeric_std.all;

entity f18a_tile_linebuf is
   generic (
      ADDR_WIDTH : integer := 9;
      DATA_WIDTH : integer := 8
   );
   port (
      clk      : in std_logic;
      we1      : in std_logic;
      addr1    : in std_logic_vector(0 to ADDR_WIDTH - 1);
      din1     : in std_logic_vector(0 to DATA_WIDTH - 1);
      dout1    : out std_logic_vector(0 to DATA_WIDTH - 1);
      we2      : in std_logic;
      addr2    : in std_logic_vector(0 to ADDR_WIDTH - 1);
      din2     : in std_logic_vector(0 to DATA_WIDTH - 1);
      dout2    : out std_logic_vector(0 to DATA_WIDTH - 1)
   );
end f18a_tile_linebuf;

architecture sim of f18a_tile_linebuf is
   type ram_t is array (0 to 2**ADDR_WIDTH - 1) of std_logic_vector(0 to DATA_WIDTH - 1);
   signal ram1 : ram_t := (others => (others => '0'));
   signal ram2 : ram_t := (others => (others => '0'));
begin
   process (clk)
   begin
      if rising_edge(clk) then
         dout1 <= ram1(to_integer(unsigned(addr1)));
         if we1 = '1' then
            ram1(to_integer(unsigned(addr1))) <= din1;
         end if;
         dout2 <= ram2(to_integer(unsigned(addr2)));
         if we2 = '1' then
            ram2(to_integer(unsigned(addr2))) <= din2;
         end if;
      end if;
   end process;
end sim;
