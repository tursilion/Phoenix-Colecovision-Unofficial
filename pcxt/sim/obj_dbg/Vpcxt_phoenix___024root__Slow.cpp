// Verilated -*- C++ -*-
// DESCRIPTION: Verilator output: Design implementation internals
// See Vpcxt_phoenix.h for the primary calling header

#include "verilated.h"
#include "verilated_dpi.h"

#include "Vpcxt_phoenix__Syms.h"
#include "Vpcxt_phoenix__Syms.h"
#include "Vpcxt_phoenix___024root.h"

// Parameter definitions for Vpcxt_phoenix___024root
constexpr CData/*1:0*/ Vpcxt_phoenix___024root::pcxt_phoenix__DOT__U_IDLE;
constexpr CData/*1:0*/ Vpcxt_phoenix___024root::pcxt_phoenix__DOT__U_PEND;
constexpr CData/*1:0*/ Vpcxt_phoenix___024root::pcxt_phoenix__DOT__U_DONE;
constexpr CData/*1:0*/ Vpcxt_phoenix___024root::pcxt_phoenix__DOT__D_CACHE;
constexpr CData/*1:0*/ Vpcxt_phoenix___024root::pcxt_phoenix__DOT__D_UNC;
constexpr CData/*1:0*/ Vpcxt_phoenix___024root::pcxt_phoenix__DOT__D_BIOS;
constexpr CData/*1:0*/ Vpcxt_phoenix___024root::pcxt_phoenix__DOT__D_NONE;
constexpr CData/*7:0*/ Vpcxt_phoenix___024root::pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_mmr__DOT__REG_TESTYM;
constexpr CData/*7:0*/ Vpcxt_phoenix___024root::pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_mmr__DOT__REG_CLKA;
constexpr CData/*7:0*/ Vpcxt_phoenix___024root::pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_mmr__DOT__REG_CLKB;
constexpr CData/*7:0*/ Vpcxt_phoenix___024root::pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_mmr__DOT__REG_TIMER;
constexpr CData/*7:0*/ Vpcxt_phoenix___024root::pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_mmr__DOT__REG_CSM;
constexpr CData/*7:0*/ Vpcxt_phoenix___024root::pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_mmr__DOT__REG_RYTHM;
constexpr CData/*0:0*/ Vpcxt_phoenix___024root::pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_mmr__DOT__u_reg__DOT__u_csr__DOT__u_regch__DOT__rstval;
constexpr CData/*0:0*/ Vpcxt_phoenix___024root::pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_mmr__DOT__u_reg__DOT__u_group0__DOT__rstval;
constexpr CData/*0:0*/ Vpcxt_phoenix___024root::pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_mmr__DOT__u_reg__DOT__u_group1__DOT__rstval;
constexpr CData/*0:0*/ Vpcxt_phoenix___024root::pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_mmr__DOT__u_reg__DOT__u_group2__DOT__rstval;
constexpr CData/*6:0*/ Vpcxt_phoenix___024root::pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_lfo__DOT__LIM;
constexpr CData/*0:0*/ Vpcxt_phoenix___024root::pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_pg__DOT__u_phsh__DOT__rstval;
constexpr CData/*0:0*/ Vpcxt_phoenix___024root::pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_pg__DOT__u_pad__DOT__rstval;
constexpr CData/*2:0*/ Vpcxt_phoenix___024root::pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_eg__DOT__u_comb__DOT__u_ctrl__DOT__ATTACK;
constexpr CData/*2:0*/ Vpcxt_phoenix___024root::pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_eg__DOT__u_comb__DOT__u_ctrl__DOT__DECAY;
constexpr CData/*2:0*/ Vpcxt_phoenix___024root::pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_eg__DOT__u_comb__DOT__u_ctrl__DOT__HOLD;
constexpr CData/*2:0*/ Vpcxt_phoenix___024root::pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_eg__DOT__u_comb__DOT__u_ctrl__DOT__RELEASE;
constexpr CData/*0:0*/ Vpcxt_phoenix___024root::pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_eg__DOT__u_egsh__DOT__rstval;
constexpr CData/*0:0*/ Vpcxt_phoenix___024root::pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_eg__DOT__u_egstate__DOT__rstval;
constexpr CData/*0:0*/ Vpcxt_phoenix___024root::pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_eg__DOT__u_konsh__DOT__rstval;
constexpr VlWide<3>/*71:0*/ Vpcxt_phoenix___024root::pcxt_phoenix__DOT__BIOS_FILE0;
constexpr VlWide<3>/*71:0*/ Vpcxt_phoenix___024root::pcxt_phoenix__DOT__BIOS_FILE1;
constexpr VlWide<3>/*71:0*/ Vpcxt_phoenix___024root::pcxt_phoenix__DOT__BIOS_FILE2;
constexpr VlWide<3>/*71:0*/ Vpcxt_phoenix___024root::pcxt_phoenix__DOT__BIOS_FILE3;
constexpr IData/*31:0*/ Vpcxt_phoenix___024root::pcxt_phoenix__DOT__mem__DOT__S_IDLE;
constexpr IData/*31:0*/ Vpcxt_phoenix___024root::pcxt_phoenix__DOT__mem__DOT__S_PRE;
constexpr IData/*31:0*/ Vpcxt_phoenix___024root::pcxt_phoenix__DOT__mem__DOT__S_WR;
constexpr IData/*31:0*/ Vpcxt_phoenix___024root::pcxt_phoenix__DOT__mem__DOT__S_RD;
constexpr IData/*31:0*/ Vpcxt_phoenix___024root::pcxt_phoenix__DOT__mem__DOT__S_DONE;
constexpr IData/*31:0*/ Vpcxt_phoenix___024root::pcxt_phoenix__DOT__mem__DOT__J_FLUSH;
constexpr IData/*31:0*/ Vpcxt_phoenix___024root::pcxt_phoenix__DOT__mem__DOT__J_FILL;
constexpr IData/*31:0*/ Vpcxt_phoenix___024root::pcxt_phoenix__DOT__mem__DOT__J_UNC;
constexpr IData/*31:0*/ Vpcxt_phoenix___024root::pcxt_phoenix__DOT__mem__DOT__J_VID;
constexpr VlWide<3>/*87:0*/ Vpcxt_phoenix___024root::pcxt_phoenix__DOT__video__DOT__FONT_FILE;
constexpr VlWide<4>/*119:0*/ Vpcxt_phoenix___024root::pcxt_phoenix__DOT__video__DOT__DAC_FILE;
constexpr IData/*31:0*/ Vpcxt_phoenix___024root::pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__OPL_TYPE;
constexpr IData/*31:0*/ Vpcxt_phoenix___024root::pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_mmr__DOT__OPL_TYPE;
constexpr IData/*31:0*/ Vpcxt_phoenix___024root::pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_mmr__DOT__u_div__DOT__OPL_TYPE;
constexpr IData/*31:0*/ Vpcxt_phoenix___024root::pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_mmr__DOT__u_div__DOT__W;
constexpr IData/*31:0*/ Vpcxt_phoenix___024root::pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_mmr__DOT__u_reg__DOT__OPL_TYPE;
constexpr IData/*31:0*/ Vpcxt_phoenix___024root::pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_mmr__DOT__u_reg__DOT__CH;
constexpr IData/*31:0*/ Vpcxt_phoenix___024root::pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_mmr__DOT__u_reg__DOT__OPCFGW;
constexpr IData/*31:0*/ Vpcxt_phoenix___024root::pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_mmr__DOT__u_reg__DOT__KONW;
constexpr IData/*31:0*/ Vpcxt_phoenix___024root::pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_mmr__DOT__u_reg__DOT__FNUMW;
constexpr IData/*31:0*/ Vpcxt_phoenix___024root::pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_mmr__DOT__u_reg__DOT__BLOCKW;
constexpr IData/*31:0*/ Vpcxt_phoenix___024root::pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_mmr__DOT__u_reg__DOT__FBW;
constexpr IData/*31:0*/ Vpcxt_phoenix___024root::pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_mmr__DOT__u_reg__DOT__CONW;
constexpr IData/*31:0*/ Vpcxt_phoenix___024root::pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_mmr__DOT__u_reg__DOT__CHCSRW;
constexpr IData/*31:0*/ Vpcxt_phoenix___024root::pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_mmr__DOT__u_reg__DOT__BD;
constexpr IData/*31:0*/ Vpcxt_phoenix___024root::pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_mmr__DOT__u_reg__DOT__SD;
constexpr IData/*31:0*/ Vpcxt_phoenix___024root::pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_mmr__DOT__u_reg__DOT__TOM;
constexpr IData/*31:0*/ Vpcxt_phoenix___024root::pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_mmr__DOT__u_reg__DOT__TC;
constexpr IData/*31:0*/ Vpcxt_phoenix___024root::pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_mmr__DOT__u_reg__DOT__HH;
constexpr IData/*31:0*/ Vpcxt_phoenix___024root::pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_mmr__DOT__u_reg__DOT__u_csr__DOT__LEN;
constexpr IData/*31:0*/ Vpcxt_phoenix___024root::pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_mmr__DOT__u_reg__DOT__u_csr__DOT__W;
constexpr IData/*31:0*/ Vpcxt_phoenix___024root::pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_mmr__DOT__u_reg__DOT__u_csr__DOT__u_regch__DOT__width;
constexpr IData/*31:0*/ Vpcxt_phoenix___024root::pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_mmr__DOT__u_reg__DOT__u_csr__DOT__u_regch__DOT__stages;
constexpr IData/*31:0*/ Vpcxt_phoenix___024root::pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_mmr__DOT__u_reg__DOT__u_group0__DOT__width;
constexpr IData/*31:0*/ Vpcxt_phoenix___024root::pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_mmr__DOT__u_reg__DOT__u_group0__DOT__stages;
constexpr IData/*31:0*/ Vpcxt_phoenix___024root::pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_mmr__DOT__u_reg__DOT__u_group1__DOT__width;
constexpr IData/*31:0*/ Vpcxt_phoenix___024root::pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_mmr__DOT__u_reg__DOT__u_group1__DOT__stages;
constexpr IData/*31:0*/ Vpcxt_phoenix___024root::pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_mmr__DOT__u_reg__DOT__u_group2__DOT__width;
constexpr IData/*31:0*/ Vpcxt_phoenix___024root::pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_mmr__DOT__u_reg__DOT__u_group2__DOT__stages;
constexpr IData/*31:0*/ Vpcxt_phoenix___024root::pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_timers__DOT__timer_A__DOT__MW;
constexpr IData/*31:0*/ Vpcxt_phoenix___024root::pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_timers__DOT__timer_B__DOT__MW;
constexpr IData/*31:0*/ Vpcxt_phoenix___024root::pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_pg__DOT__CH;
constexpr IData/*31:0*/ Vpcxt_phoenix___024root::pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_pg__DOT__u_phsh__DOT__width;
constexpr IData/*31:0*/ Vpcxt_phoenix___024root::pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_pg__DOT__u_phsh__DOT__stages;
constexpr IData/*31:0*/ Vpcxt_phoenix___024root::pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_pg__DOT__u_pad__DOT__width;
constexpr IData/*31:0*/ Vpcxt_phoenix___024root::pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_pg__DOT__u_pad__DOT__stages;
constexpr IData/*31:0*/ Vpcxt_phoenix___024root::pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_eg__DOT__SLOTS;
constexpr IData/*31:0*/ Vpcxt_phoenix___024root::pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_eg__DOT__u_cntsh__DOT__width;
constexpr IData/*31:0*/ Vpcxt_phoenix___024root::pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_eg__DOT__u_cntsh__DOT__stages;
constexpr IData/*31:0*/ Vpcxt_phoenix___024root::pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_eg__DOT__u_fnumsh__DOT__width;
constexpr IData/*31:0*/ Vpcxt_phoenix___024root::pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_eg__DOT__u_fnumsh__DOT__stages;
constexpr IData/*31:0*/ Vpcxt_phoenix___024root::pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_eg__DOT__u_blocksh__DOT__width;
constexpr IData/*31:0*/ Vpcxt_phoenix___024root::pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_eg__DOT__u_blocksh__DOT__stages;
constexpr IData/*31:0*/ Vpcxt_phoenix___024root::pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_eg__DOT__u_egsh__DOT__width;
constexpr IData/*31:0*/ Vpcxt_phoenix___024root::pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_eg__DOT__u_egsh__DOT__stages;
constexpr IData/*31:0*/ Vpcxt_phoenix___024root::pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_eg__DOT__u_egstate__DOT__width;
constexpr IData/*31:0*/ Vpcxt_phoenix___024root::pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_eg__DOT__u_egstate__DOT__stages;
constexpr IData/*31:0*/ Vpcxt_phoenix___024root::pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_eg__DOT__u_konsh__DOT__width;
constexpr IData/*31:0*/ Vpcxt_phoenix___024root::pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_eg__DOT__u_konsh__DOT__stages;
constexpr IData/*31:0*/ Vpcxt_phoenix___024root::pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_op__DOT__OPL_TYPE;
constexpr IData/*31:0*/ Vpcxt_phoenix___024root::pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_op__DOT__OPW;
constexpr IData/*31:0*/ Vpcxt_phoenix___024root::pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_op__DOT__PW;
constexpr IData/*31:0*/ Vpcxt_phoenix___024root::pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_op__DOT__u_delay__DOT__width;
constexpr IData/*31:0*/ Vpcxt_phoenix___024root::pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_op__DOT__u_delay__DOT__stages;
constexpr IData/*31:0*/ Vpcxt_phoenix___024root::pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_op__DOT__u_condly__DOT__width;
constexpr IData/*31:0*/ Vpcxt_phoenix___024root::pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_op__DOT__u_condly__DOT__stages;
constexpr IData/*31:0*/ Vpcxt_phoenix___024root::pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_op__DOT__u_csr0__DOT__width;
constexpr IData/*31:0*/ Vpcxt_phoenix___024root::pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_op__DOT__u_csr0__DOT__stages;
constexpr IData/*31:0*/ Vpcxt_phoenix___024root::pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_op__DOT__u_csr1__DOT__width;
constexpr IData/*31:0*/ Vpcxt_phoenix___024root::pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_op__DOT__u_csr1__DOT__stages;
constexpr IData/*31:0*/ Vpcxt_phoenix___024root::pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_op__DOT__u_csr2__DOT__width;
constexpr IData/*31:0*/ Vpcxt_phoenix___024root::pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_op__DOT__u_csr2__DOT__stages;
constexpr IData/*31:0*/ Vpcxt_phoenix___024root::pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_acc__DOT__u_acc__DOT__INW;
constexpr IData/*31:0*/ Vpcxt_phoenix___024root::pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_acc__DOT__u_acc__DOT__OUTW;


void Vpcxt_phoenix___024root___ctor_var_reset(Vpcxt_phoenix___024root* vlSelf);

Vpcxt_phoenix___024root::Vpcxt_phoenix___024root(Vpcxt_phoenix__Syms* symsp, const char* v__name)
    : VerilatedModule{v__name}
    , vlSymsp{symsp}
 {
    // Reset structure values
    Vpcxt_phoenix___024root___ctor_var_reset(this);
}

void Vpcxt_phoenix___024root::__Vconfigure(bool first) {
    if (false && first) {}  // Prevent unused
}

Vpcxt_phoenix___024root::~Vpcxt_phoenix___024root() {
}
