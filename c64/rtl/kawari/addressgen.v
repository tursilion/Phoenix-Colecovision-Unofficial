// This file is part of the vicii-kawari distribution
// (https://github.com/randyrossi/vicii-kawari)
// Copyright (c) 2022 Randy Rossi.
// 
// This program is free software: you can redistribute it and/or modify  
// it under the terms of the GNU General Public License as published by  
// the Free Software Foundation, version 3.
//
// This program is distributed in the hope that it will be useful, but 
// WITHOUT ANY WARRANTY; without even the implied warranty of 
// MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE. See the GNU 
// General Public License for more details.
//
// You should have received a copy of the GNU General Public License 
// along with this program. If not, see <http://www.gnu.org/licenses/>.

`timescale 1ns / 1ps

`include "common.vh"

// The 6569 has a glitch whereby a bmm change on the CPU's half cycle
// prior to a bitmap fetch will result in the wrong address put to
// the address bus for a CHARROM address. This implementation is my best
// guess as to what is really going in in the VIC, as opposed to
// VICE implementation which simulates the eventual outcome but
// not the actual cause.  Since we don't have 'global' information
// like an emulator, we have to glitch in the same way the actual
// hardware does.  What's interesting is that the glitch only happens
// when a BMM transition would result in a CHARROM read.  It does
// not affect RAM reads.
//
// U26 is a 74LS373 which will latch the lower 8 bits of the address
// bus multiplexed by the VIC. Its output pins are wired to the lower
// 8 bits of ROM chips.  When RAS falls, the outputs of this chip
// latch the address pins A0/A8->A5/A13 and A6, A7 from
// the VIC. At the same time, the RAM chips will also latch the
// same lower 8 bts as the row address.
//
// After RAS falls, the address lines change to the upper 8 bits
// of the address (6 come from the VIC, the other 2 from the CIA
// chip), Then CAS falls and the RAM chips latch the column
// address.
//
// The glitch happens because after CAS falls, the VIC changes
// its address to the what the new value of BMM would dictate for
// the cycle. That instantly affects the memory the ROM chips
// are addressing, but remember that the lower 8 bits have already
// been latched to the 'previous bmm' address values.  So we get
// a mix of lower 8 bits = old and upper 4 bits (ROMs only have
// 12 bits address) being the new bmm value.
//
// The reason this glitch doesn't affect RAM is because RAM has
// already latched the old bmm generated address value.  The
// address change happens after CAS so RAM always delivers the
// first (old bmm) address. (The glitch can't happen too soon after
// CAS falls because it is delayed to RAM.)

// PAL CAS/RAS rise/fall times based on PAL clocks
`define PAL_D4X_RAS_RISE_P 0
`define PAL_D4X_CAS_RISE_P 0
`define PAL_D4X_CAS_RISE_N 1
`define PAL_D4X_RAS_FALL_P 4
`define PAL_D4X_CAS_FALL_P 6
`define PAL_D4X_CAS_FALL_N 7

`define PAL_C16X_RAS_RISE_N 1
`define PAL_C16X_RAS_FALL_N 3
`define PAL_C16X_CAS_RISE_P 0
`define PAL_C16X_CAS_FALL_P 2

`define PAL_D4X_MUX_COL_P 5

// NTSC CAS/RAS rise/fall times based on NTSC clocks
`define NTSC_D4X_RAS_RISE_P 0
`define NTSC_D4X_CAS_RISE_P 0
`define NTSC_D4X_CAS_RISE_N 1
`define NTSC_D4X_RAS_FALL_P 4
`define NTSC_D4X_CAS_FALL_P 6
`define NTSC_D4X_CAS_FALL_N 7

`define NTSC_C16X_RAS_RISE_N 1
`define NTSC_C16X_RAS_FALL_N 3
`define NTSC_C16X_CAS_RISE_P 0
`define NTSC_C16X_CAS_FALL_P 2

`define NTSC_D4X_MUX_COL_P 5

// Other:
// NOTE: CAS_GLITCH [9] has worked the best for emulamer demos. Works well on
// both DRAM and static RAM. [10] starts to miss pixels on static RAM.  With
// [11] the characters will completely disappear.
`define D4X_CAS_GLITCH_P 9
// This can be this early because we calculate vic_addr in the same process
// block as where ado is set.  cycle_type and vc/rc are now updated on
// phi_phase_start[0] and are therefore valid at [1].
`define D4X_MUX_ROW_P 1

// Address generation
module addressgen(
           input rst,
           input [1:0] chip,
           input clk_dot4x,
           input ena,
           input [3:0] cycle_type,
           input [2:0] cb,
           input [9:0] vc,
           input [3:0] vm,
           input [2:0] rc,
           input bmm_now,
           input bmm_old,
           input ecm_now,
           input ecm_old,
           input idle,
           input refc_hold,
           input [7:0] char_ptr,
           input aec,
           input [2:0] sprite_cnt,
           input [63:0] sprite_ptr_o,
           input [47:0] sprite_mc_o,
           input [15:0] phi_phase_start,
           output reg [13:0] va,          // address (lower 8 bits: also the ROM's)
           output reg [5:0] va_rom_hi,   // bits 13:8 after CAS: what a ROM sees
           output reg ras_registers
       );

// Destinations for flattened inputs that need to be sliced back into an array
wire [7:0] sprite_ptr[0:`NUM_SPRITES - 1];
wire [5:0] sprite_mc[0:`NUM_SPRITES - 1];

// VIC read address
reg [13:0] vic_addr;
// Used to implement the post CAS bmm transition glitch. See above.
reg [13:0] vic_addr_now;


// Handle un-flattening inputs here
assign sprite_ptr[0] = sprite_ptr_o[63:56];
assign sprite_ptr[1] = sprite_ptr_o[55:48];
assign sprite_ptr[2] = sprite_ptr_o[47:40];
assign sprite_ptr[3] = sprite_ptr_o[39:32];
assign sprite_ptr[4] = sprite_ptr_o[31:24];
assign sprite_ptr[5] = sprite_ptr_o[23:16];
assign sprite_ptr[6] = sprite_ptr_o[15:8];
assign sprite_ptr[7] = sprite_ptr_o[7:0];

assign sprite_mc[0] = sprite_mc_o[47:42];
assign sprite_mc[1] = sprite_mc_o[41:36];
assign sprite_mc[2] = sprite_mc_o[35:30];
assign sprite_mc[3] = sprite_mc_o[29:24];
assign sprite_mc[4] = sprite_mc_o[23:18];
assign sprite_mc[5] = sprite_mc_o[17:12];
assign sprite_mc[6] = sprite_mc_o[11:6];
assign sprite_mc[7] = sprite_mc_o[5:0];

// s-access address of the current sprite
wire [13:0] s_addr;
assign s_addr = {sprite_ptr[sprite_cnt], sprite_mc[sprite_cnt]};

// DRAM refresh counter
reg [7:0] refc;

always @(posedge clk_dot4x) if (ena)
begin
    if (rst | refc_hold)
        refc <= 8'hff;
    case(cycle_type)
        `VIC_LR: begin

            vic_addr = {6'b111111, refc};
            vic_addr_now = vic_addr;

            if (phi_phase_start[0] && !refc_hold)
                refc <= refc - 8'h01; // about to leave this cycle
        end
        `VIC_LG: begin
            if (idle) begin
                  vic_addr = ecm_now ? 14'h39FF : 14'h3FFF;
                vic_addr_now = vic_addr;
            end else begin
                // This is a wierd calculation for the address using
                // old/new bmm value but that seems to be how things
                // work. I would have though this section should use
                // old exclusively. But then we don't match VICE addresses
                // in the sync and we're assuming VICE is right.
                if (bmm_old | bmm_now) // bmm at start of half cycle
                    vic_addr = {cb[2], vc, rc}; // bitmap data
                else
                    vic_addr = {cb, char_ptr, rc}; // character pixels
                if (ecm_now) // ecm at start of half cycle
                    vic_addr[10:9] = 2'b00;

                // This section determines the address that the new
                // bmm value (if it changed) determines and will be placed
                // on the address bus shortly after CAS falls.
                if (bmm_now) // bmm we transitioned to during the half cycle
                    vic_addr_now = {cb[2], vc, rc}; // bitmap data
                else
                    vic_addr_now = {cb, char_ptr, rc}; // character pixels
                if (ecm_now) // current ecm
                    vic_addr_now[10:9] = 2'b00;
            end
        end
        `VIC_HRC, `VIC_HGC: begin
            vic_addr = {vm, vc}; // video matrix c-access
            vic_addr_now = vic_addr;
        end `VIC_LP: begin
            vic_addr = {vm, 7'b1111111, sprite_cnt}; // p-access
            vic_addr_now = vic_addr;
        end `VIC_HS1, `VIC_LS2, `VIC_HS3:
            if (!aec) begin
                vic_addr = s_addr; // s-access
                vic_addr_now = vic_addr;
            end else begin
                if (ecm_old) begin// ecm
                    vic_addr = 14'h39FF;
                end else begin
                    vic_addr = 14'h3FFF;
                end
                vic_addr_now = vic_addr;
            end
        default: begin
               vic_addr = 14'h3FFF;
            vic_addr_now = vic_addr;
        end
    endcase

    // Address out: the row, then the column, then the 6569's change after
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

endmodule
