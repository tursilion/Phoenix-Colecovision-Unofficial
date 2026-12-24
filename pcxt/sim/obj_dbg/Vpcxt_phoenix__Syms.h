// Verilated -*- C++ -*-
// DESCRIPTION: Verilator output: Symbol table internal header
//
// Internal details; most calling programs do not need this header,
// unless using verilator public meta comments.

#ifndef VERILATED_VPCXT_PHOENIX__SYMS_H_
#define VERILATED_VPCXT_PHOENIX__SYMS_H_  // guard

#include "verilated.h"

// INCLUDE MODEL CLASS

#include "Vpcxt_phoenix.h"

// INCLUDE MODULE CLASSES
#include "Vpcxt_phoenix___024root.h"

// DPI TYPES for DPI Export callbacks (Internal use)

// SYMS CLASS (contains all model state)
class alignas(VL_CACHE_LINE_BYTES)Vpcxt_phoenix__Syms final : public VerilatedSyms {
  public:
    // INTERNAL STATE
    Vpcxt_phoenix* const __Vm_modelp;
    VlDeleter __Vm_deleter;
    bool __Vm_didInit = false;

    // MODULE INSTANCE STATE
    Vpcxt_phoenix___024root        TOP;

    // SCOPE NAMES
    VerilatedScope __Vscope_TOP;
    VerilatedScope __Vscope_pcxt_phoenix;
    VerilatedScope __Vscope_pcxt_phoenix__cache;
    VerilatedScope __Vscope_pcxt_phoenix__cache__ram;
    VerilatedScope __Vscope_pcxt_phoenix__cpu_unit;
    VerilatedScope __Vscope_pcxt_phoenix__cpu_unit__BIU;
    VerilatedScope __Vscope_pcxt_phoenix__cpu_unit__cpu;
    VerilatedScope __Vscope_pcxt_phoenix__cpu_unit__cpu__ALU16;
    VerilatedScope __Vscope_pcxt_phoenix__cpu_unit__cpu__EA;
    VerilatedScope __Vscope_pcxt_phoenix__cpu_unit__cpu__REGS;
    VerilatedScope __Vscope_pcxt_phoenix__kbc;
    VerilatedScope __Vscope_pcxt_phoenix__kbc__Keyboard;
    VerilatedScope __Vscope_pcxt_phoenix__mem;
    VerilatedScope __Vscope_pcxt_phoenix__opl2;
    VerilatedScope __Vscope_pcxt_phoenix__opl2__u_base;
    VerilatedScope __Vscope_pcxt_phoenix__opl2__u_base__u_acc;
    VerilatedScope __Vscope_pcxt_phoenix__opl2__u_base__u_acc__u_acc;
    VerilatedScope __Vscope_pcxt_phoenix__opl2__u_base__u_eg;
    VerilatedScope __Vscope_pcxt_phoenix__opl2__u_base__u_eg__u_blocksh;
    VerilatedScope __Vscope_pcxt_phoenix__opl2__u_base__u_eg__u_cntsh;
    VerilatedScope __Vscope_pcxt_phoenix__opl2__u_base__u_eg__u_comb;
    VerilatedScope __Vscope_pcxt_phoenix__opl2__u_base__u_eg__u_comb__u_ctrl;
    VerilatedScope __Vscope_pcxt_phoenix__opl2__u_base__u_eg__u_comb__u_final;
    VerilatedScope __Vscope_pcxt_phoenix__opl2__u_base__u_eg__u_comb__u_pure;
    VerilatedScope __Vscope_pcxt_phoenix__opl2__u_base__u_eg__u_comb__u_step;
    VerilatedScope __Vscope_pcxt_phoenix__opl2__u_base__u_eg__u_egcnt;
    VerilatedScope __Vscope_pcxt_phoenix__opl2__u_base__u_eg__u_egsh;
    VerilatedScope __Vscope_pcxt_phoenix__opl2__u_base__u_eg__u_egstate;
    VerilatedScope __Vscope_pcxt_phoenix__opl2__u_base__u_eg__u_fnumsh;
    VerilatedScope __Vscope_pcxt_phoenix__opl2__u_base__u_eg__u_konsh;
    VerilatedScope __Vscope_pcxt_phoenix__opl2__u_base__u_lfo;
    VerilatedScope __Vscope_pcxt_phoenix__opl2__u_base__u_mmr;
    VerilatedScope __Vscope_pcxt_phoenix__opl2__u_base__u_mmr__u_div;
    VerilatedScope __Vscope_pcxt_phoenix__opl2__u_base__u_mmr__u_reg;
    VerilatedScope __Vscope_pcxt_phoenix__opl2__u_base__u_mmr__u_reg__u_csr;
    VerilatedScope __Vscope_pcxt_phoenix__opl2__u_base__u_mmr__u_reg__u_csr__u_regch;
    VerilatedScope __Vscope_pcxt_phoenix__opl2__u_base__u_mmr__u_reg__u_group0;
    VerilatedScope __Vscope_pcxt_phoenix__opl2__u_base__u_mmr__u_reg__u_group1;
    VerilatedScope __Vscope_pcxt_phoenix__opl2__u_base__u_mmr__u_reg__u_group2;
    VerilatedScope __Vscope_pcxt_phoenix__opl2__u_base__u_op;
    VerilatedScope __Vscope_pcxt_phoenix__opl2__u_base__u_op__u_condly;
    VerilatedScope __Vscope_pcxt_phoenix__opl2__u_base__u_op__u_csr0;
    VerilatedScope __Vscope_pcxt_phoenix__opl2__u_base__u_op__u_csr1;
    VerilatedScope __Vscope_pcxt_phoenix__opl2__u_base__u_op__u_csr2;
    VerilatedScope __Vscope_pcxt_phoenix__opl2__u_base__u_op__u_delay;
    VerilatedScope __Vscope_pcxt_phoenix__opl2__u_base__u_op__u_exprom;
    VerilatedScope __Vscope_pcxt_phoenix__opl2__u_base__u_op__u_logsin;
    VerilatedScope __Vscope_pcxt_phoenix__opl2__u_base__u_pg;
    VerilatedScope __Vscope_pcxt_phoenix__opl2__u_base__u_pg__u_comb;
    VerilatedScope __Vscope_pcxt_phoenix__opl2__u_base__u_pg__u_comb__u_inc;
    VerilatedScope __Vscope_pcxt_phoenix__opl2__u_base__u_pg__u_comb__u_pm;
    VerilatedScope __Vscope_pcxt_phoenix__opl2__u_base__u_pg__u_comb__u_rhy;
    VerilatedScope __Vscope_pcxt_phoenix__opl2__u_base__u_pg__u_comb__u_sum;
    VerilatedScope __Vscope_pcxt_phoenix__opl2__u_base__u_pg__u_noise;
    VerilatedScope __Vscope_pcxt_phoenix__opl2__u_base__u_pg__u_pad;
    VerilatedScope __Vscope_pcxt_phoenix__opl2__u_base__u_pg__u_phsh;
    VerilatedScope __Vscope_pcxt_phoenix__opl2__u_base__u_timers;
    VerilatedScope __Vscope_pcxt_phoenix__opl2__u_base__u_timers__timer_A;
    VerilatedScope __Vscope_pcxt_phoenix__opl2__u_base__u_timers__timer_B;
    VerilatedScope __Vscope_pcxt_phoenix__pic;
    VerilatedScope __Vscope_pcxt_phoenix__pit;
    VerilatedScope __Vscope_pcxt_phoenix__pit__counter0;
    VerilatedScope __Vscope_pcxt_phoenix__pit__counter2;
    VerilatedScope __Vscope_pcxt_phoenix__video;

    // CONSTRUCTORS
    Vpcxt_phoenix__Syms(VerilatedContext* contextp, const char* namep, Vpcxt_phoenix* modelp);
    ~Vpcxt_phoenix__Syms();

    // METHODS
    const char* name() { return TOP.name(); }
};

#endif  // guard
