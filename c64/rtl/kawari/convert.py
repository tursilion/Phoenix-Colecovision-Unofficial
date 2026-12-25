#!/usr/bin/env python3
"""Make the C64 core's VIC-II from VIC-II Kawari (github.com/randyrossi/vicii-kawari).

    convert.py <vicii-kawari/hdl> <output folder>

Takes the plain VIC-II (all of Kawari's options off) and changes it for use inside
one FPGA: a clock enable (ena) in every process, a chip input and a synchronous
reset from outside, whole 14-bit addresses instead of the multiplexed ones, and no
video output stage (the colour index comes out).
"""
import os
import re
import sys

src, dst = sys.argv[1:3]
FILES = ['common.vh', 'registers_common.vi', 'vicii.v', 'addressgen.v', 'border.v', 'bus_access.v',
         'cycles.v', 'lightpen.v', 'matrix.v', 'pixel_sequencer.v', 'raster.v', 'sprites.v']


def strip(text):
    """Resolve `ifdef etc. with only the file's own defines."""
    defs, out, st = set(), [], []
    for l in text.splitlines():
        m = re.match(r'\s*`(ifdef|ifndef|else|elsif|endif)\b\s*(\w+)?', l)
        on = all(a for a, _ in st)
        if m:
            k, n = m.groups()
            if k in ('ifdef', 'ifndef'):
                v = (n in defs) == (k == 'ifdef')
                st.append((v, v))
            elif k == 'else':
                a, t = st.pop()
                st.append((not t, True))
            elif k == 'elsif':
                a, t = st.pop()
                v = n in defs and not t
                st.append((v, t or v))
            else:
                st.pop()
        elif on:
            m = re.match(r'\s*`define\s+(\w+)', l)
            if m:
                defs.add(m.group(1))
            out.append(l)
    return '\n'.join(out) + '\n'


def sub(t, a, b, n=1, flags=re.S):
    r, c = re.subn(a, lambda m: b, t, flags=flags)
    assert c == n if n else c, (a, c)
    return r


for f in FILES:
    t = strip(open(os.path.join(src, f), errors='replace').read())
    if f == 'common.vh':
        t = t.replace('`include "config.vh"\n', '').replace('`define common_vh_\n', '')
        # no include guard is left: every file includes it, redefining the same values
    # the clock enable
    t = re.sub(r'always @\(posedge clk_dot4x\)', 'always @(posedge clk_dot4x) if (ena)', t)
    t = re.sub(r'input clk_dot4x,', 'input clk_dot4x,\n           input ena,', t)
    t = re.sub(r'\.clk_dot4x\(clk_dot4x\),', '.clk_dot4x(clk_dot4x), .ena(ena),', t)

    if f == 'registers_common.vi':
        f = 'registers.v'
        t = sub(t, r'output reg rst = 1\'b1,', 'input rst,')
        t = sub(t, r'input standard_sw,\n', '')
        t = sub(t, r'output reg \[1:0\] chip', 'input [1:0] chip')
        t = sub(t, r'output reg rw_ctl = 1\'b0,\n', '')
        t = sub(t, r'`include "registers_no_eeprom.v[hi]"', '', 2)
        t = sub(t, r'    handle_persist\(rst\);\n', '')
        t = sub(t, r'wire is_port_2[^\n]*\n', '')
        t = sub(t, r'input clk_dvi,\n', '')
    if f == 'addressgen.v':
        t = sub(t, r'           input clk_col16x,\n', '')
        t = sub(t, r'output reg \[11:0\] ado,\s*output ras,\s*output ras_registers,\s*output cas',
                'output reg [13:0] va,          // address (lower 8 bits: also the ROM\'s)\n'
                '           output reg [5:0] va_rom_hi,   // bits 13:8 after CAS: what a ROM sees\n'
                '           output reg ras_registers')
        i, j = t.index('    // Address out\n'), t.index('endmodule')
        t = t[:i] + '''    // Address out: the row, then the column, then the 6569's change after
    // CAS, which only ROMs see
    if (phi_phase_start[`D4X_MUX_ROW_P])
        va[7:0] <= vic_addr[7:0];
    if (phi_phase_start[`PAL_D4X_MUX_COL_P])
        va[13:8] <= vic_addr[13:8];
    if (phi_phase_start[`D4X_CAS_GLITCH_P])
        va_rom_hi <= vic_addr_now[13:8];

    if (phi_phase_start[`PAL_D4X_RAS_RISE_P])
        ras_registers <= 1'b1;
    else if (phi_phase_start[`PAL_D4X_RAS_FALL_P])
        ras_registers <= 1'b0;
end

''' + t[j:]
    if f == 'raster.v':
        t = sub(t, r'        //raster_x <= 10\'b0;\n', '        raster_x <= 10\'b0;\n')
        t = sub(t, r'        //raster_line <= 9\'b0;\n        //raster_line_d <= 9\'b0;\n        //start_of_line = 0;\n',
                '        raster_line <= 9\'b0;\n        raster_line_d <= 9\'b0;\n        start_of_line = 0;\n')
    if f == 'vicii.v':
        i, j = t.index('module vicii'), t.index('wire [9:0] xpos;')
        t = t[:i] + '''module vicii
       (
           input clk_dot4x,
           input ena,                    // the dot4x clock's rate
           input rst,
           input [1:0] chip,
           output clk_phi,
           output [15:0] phase,          // one-hot: tick of the half cycle
           output [13:0] va,
           output [5:0] va_rom_hi,
           input [5:0] adi,
           output [7:0] dbo,
           input [11:0] dbi,
           input ce,
           input rw,
           output irq,
           input lp,
           output reg aec,
           output reg ba_d2,
           output [9:0] x,               // pixel of the line, 0-519
           output [8:0] y,
           output pixel_ce,
           output [3:0] pixel
       );

assign phase = phi_phase_start;
assign x = raster_x;
assign y = raster_line;
assign pixel_ce = dot_rising[0];
assign pixel = pixel_color3;

''' + t[j:]
        t = sub(t, r'comp_sync vic_comp_sync\(.*?\);\n', '')
        # nothing drives a real bus here
        i, j = t.index('// For reference, on LS245'), t.index('// Handle cycles that perform data bus')
        t = t[:i] + t[j:]
        t = sub(t, r'reg aec2;\n', '')
        t = sub(t, r'    aec2 <= aec;\n', '')
        t = sub(t, r'               \.clk_col16x\(clk_col16x_4tm\),\n', '')
        t = sub(t, r'               \.ras\(ras\),\n', '')
        t = sub(t, r'               \.cas\(cas\),\n', '')
        t = sub(t, r'\.ado\(ado\)', '.va(va), .va_rom_hi(va_rom_hi)')
        t = sub(t, r'              \.standard_sw\(standard_sw\),\n', '')
        t = sub(t, r'              \.clk_dvi\(clk_dot4x\),\n', '')
        t = sub(t, r'              \.rw_ctl\(rw_ctl\),\n', '')
        # declared after its use in the header's assigns
    open(os.path.join(dst, f), 'w').write(t)
