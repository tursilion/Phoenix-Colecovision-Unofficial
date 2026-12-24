// Verilated -*- C++ -*-
// DESCRIPTION: Verilator output: Design implementation internals
// See Vpcxt_phoenix.h for the primary calling header

#include "verilated.h"
#include "verilated_dpi.h"

#include "Vpcxt_phoenix__Syms.h"
#include "Vpcxt_phoenix___024root.h"

VL_INLINE_OPT void Vpcxt_phoenix___024root___ico_sequent__TOP__0(Vpcxt_phoenix___024root* vlSelf) {
    if (false && vlSelf) {}  // Prevent unused
    Vpcxt_phoenix__Syms* const __restrict vlSymsp VL_ATTR_UNUSED = vlSelf->vlSymsp;
    VL_DEBUG_IF(VL_DBG_MSGF("+    Vpcxt_phoenix___024root___ico_sequent__TOP__0\n"); );
    // Init
    CData/*0:0*/ pcxt_phoenix__DOT____VdfgExtracted_h2aae540c__0;
    pcxt_phoenix__DOT____VdfgExtracted_h2aae540c__0 = 0;
    CData/*0:0*/ pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT____VdfgTmp_h2c652285__0;
    pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT____VdfgTmp_h2c652285__0 = 0;
    CData/*0:0*/ pcxt_phoenix__DOT__cache__DOT____VdfgTmp_hda1712ab__0;
    pcxt_phoenix__DOT__cache__DOT____VdfgTmp_hda1712ab__0 = 0;
    CData/*0:0*/ pcxt_phoenix__DOT__video__DOT____VdfgTmp_h5ee35b53__0;
    pcxt_phoenix__DOT__video__DOT____VdfgTmp_h5ee35b53__0 = 0;
    CData/*6:0*/ pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_eg__DOT__u_comb__DOT__u_step__DOT____VdfgTmp_h244329c8__0;
    pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_eg__DOT__u_comb__DOT__u_step__DOT____VdfgTmp_h244329c8__0 = 0;
    CData/*0:0*/ __VdfgTmp_h0433c9c8__0;
    __VdfgTmp_h0433c9c8__0 = 0;
    CData/*2:0*/ __Vfunc_pcxt_phoenix__DOT__mem__DOT__next_wb__1__Vfuncout;
    __Vfunc_pcxt_phoenix__DOT__mem__DOT__next_wb__1__Vfuncout = 0;
    CData/*3:0*/ __Vfunc_pcxt_phoenix__DOT__mem__DOT__next_wb__1__m;
    __Vfunc_pcxt_phoenix__DOT__mem__DOT__next_wb__1__m = 0;
    CData/*2:0*/ __Vfunc_pcxt_phoenix__DOT__mem__DOT__next_wb__1__i;
    __Vfunc_pcxt_phoenix__DOT__mem__DOT__next_wb__1__i = 0;
    // Body
    vlSelf->pcxt_phoenix__DOT__reset = vlSelf->reset;
    vlSelf->pcxt_phoenix__DOT__sd_miso = vlSelf->sd_miso;
    vlSelf->pcxt_phoenix__DOT__joy = vlSelf->joy;
    vlSelf->pcxt_phoenix__DOT__disk_btn = vlSelf->disk_btn;
    vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__ALU16__DOT__EXOP 
        = (7U & (vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__FETCH
                 [1U] >> 3U));
    vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__ALU16__DOT__FLAGOP 
        = (0xfU & (vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__FETCH
                   [0U] >> 0U));
    vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__ALU16__DOT__STAGE 
        = (7U & ((IData)(vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__STAGE) 
                 >> 0U));
    vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__EA__DOT__AL 
        = (0xffU & ((IData)(vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__REGS__DOT__AX) 
                    >> 0U));
    vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__BIU__DOT__FASTIO 
        = vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__FASTIO;
    vlSelf->pcxt_phoenix__DOT__mem__DOT__u_req = vlSelf->pcxt_phoenix__DOT__u_req;
    vlSelf->pcxt_phoenix__DOT__mem__DOT__u_addr = vlSelf->pcxt_phoenix__DOT__u_addr;
    vlSelf->pcxt_phoenix__DOT__mem__DOT__u_wmask = vlSelf->pcxt_phoenix__DOT__u_wmask;
    vlSelf->pcxt_phoenix__DOT__mem__DOT__u_wdata = vlSelf->pcxt_phoenix__DOT__u_wdata;
    vlSelf->pcxt_phoenix__DOT__kbc__DOT__joy_up = (1U 
                                                   & (~ 
                                                      ((IData)(vlSelf->joy) 
                                                       >> 0U)));
    vlSelf->pcxt_phoenix__DOT__kbc__DOT__joy_down = 
        (1U & (~ ((IData)(vlSelf->joy) >> 1U)));
    vlSelf->pcxt_phoenix__DOT__kbc__DOT__joy_left = 
        (1U & (~ ((IData)(vlSelf->joy) >> 2U)));
    vlSelf->pcxt_phoenix__DOT__kbc__DOT__joy_right 
        = (1U & (~ ((IData)(vlSelf->joy) >> 3U)));
    vlSelf->pcxt_phoenix__DOT__kbc__DOT__joy_fire1 
        = (1U & (~ ((IData)(vlSelf->joy) >> 4U)));
    vlSelf->pcxt_phoenix__DOT__kbc__DOT__joy_fire2 
        = (1U & (~ ((IData)(vlSelf->joy) >> 5U)));
    vlSelf->pcxt_phoenix__DOT__kbc__DOT__Keyboard__DOT__rd 
        = vlSelf->pcxt_phoenix__DOT__kbc__DOT__rd_kb;
    vlSelf->pcxt_phoenix__DOT__kbc__DOT__Keyboard__DOT__wr 
        = vlSelf->pcxt_phoenix__DOT__kbc__DOT__wr_kb;
    vlSelf->pcxt_phoenix__DOT__kbc__DOT__Keyboard__DOT__data_in 
        = (1U & ((IData)(vlSelf->pcxt_phoenix__DOT__kbc__DOT__wr_data) 
                 >> 0U));
    vlSelf->pcxt_phoenix__DOT__kbc__DOT__Keyboard__DOT__delay100us 
        = (1U & ((IData)(vlSelf->pcxt_phoenix__DOT__kbc__DOT__cnt100us) 
                 >> 7U));
    vlSelf->pcxt_phoenix__DOT__kbc__DOT__Keyboard__DOT__clk_sample 
        = (1U & ((IData)(vlSelf->pcxt_phoenix__DOT__kbc__DOT__clkdiv128) 
                 >> 7U));
    vlSelf->pcxt_phoenix__DOT__pit__DOT__counter0__DOT__CE 
        = vlSelf->pcxt_phoenix__DOT__pit__DOT__cclk;
    vlSelf->pcxt_phoenix__DOT__pit__DOT__counter2__DOT__CE 
        = vlSelf->pcxt_phoenix__DOT__pit__DOT__cclk;
    vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_mmr__DOT__u_reg__DOT__sel_group 
        = vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_mmr__DOT__sel_group;
    vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_mmr__DOT__u_reg__DOT__sel_sub 
        = vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_mmr__DOT__sel_sub;
    vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_mmr__DOT__u_reg__DOT__rhy_en 
        = vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_mmr__DOT__rhy_en;
    vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_mmr__DOT__u_reg__DOT__rhy_kon 
        = vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_mmr__DOT__rhy_kon;
    vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_mmr__DOT__u_reg__DOT__up_fbcon 
        = vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_mmr__DOT__up_fbcon;
    vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_mmr__DOT__u_reg__DOT__up_fnumlo 
        = vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_mmr__DOT__up_fnumlo;
    vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_mmr__DOT__u_reg__DOT__up_fnumhi 
        = vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_mmr__DOT__up_fnumhi;
    vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_mmr__DOT__u_reg__DOT__wave_mode 
        = vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_mmr__DOT__wave_mode;
    vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_mmr__DOT__u_reg__DOT__u_csr__DOT__update_op_II 
        = vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_mmr__DOT__u_reg__DOT__update_op_II;
    vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_mmr__DOT__u_reg__DOT__u_csr__DOT__update_op_IV 
        = vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_mmr__DOT__u_reg__DOT__update_op_IV;
    vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_timers__DOT__timer_A__DOT__free_next 
        = (3U & ((IData)(1U) + (IData)(vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_timers__DOT__timer_A__DOT__free_cnt)));
    vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_timers__DOT__timer_B__DOT__free_next 
        = (0xfU & ((IData)(1U) + (IData)(vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_timers__DOT__timer_B__DOT__free_cnt)));
    vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_pg__DOT__u_noise__DOT__nbit 
        = (1U & (vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_pg__DOT__u_noise__DOT__no 
                 ^ (vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_pg__DOT__u_noise__DOT__no 
                    >> 0xeU)));
    vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_pg__DOT__u_noise__DOT__nbit 
        = ((IData)(vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_pg__DOT__u_noise__DOT__nbit) 
           | (0U == vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_pg__DOT__u_noise__DOT__no));
    vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_eg__DOT__eg_stop 
        = vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__eg_stop;
    vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_eg__DOT__u_egsh__DOT__din 
        = vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_eg__DOT__eg_in_IV;
    vlSelf->pcxt_phoenix__DOT__kbd_mreset = vlSelf->pcxt_phoenix__DOT__kbc__DOT__kbd_mreset;
    vlSelf->sd_cs_n = vlSelf->pcxt_phoenix__DOT__sd_cs_n;
    vlSelf->sd_sclk = vlSelf->pcxt_phoenix__DOT__sd_sclk;
    vlSelf->pcxt_phoenix__DOT__kbc__DOT__joy_map = 
        ((0x20U & ((~ (IData)(vlSelf->joy)) << 5U)) 
         | ((0x10U & ((~ ((IData)(vlSelf->joy) >> 1U)) 
                      << 4U)) | ((8U & ((~ ((IData)(vlSelf->joy) 
                                            >> 2U)) 
                                        << 3U)) | (
                                                   (4U 
                                                    & ((~ 
                                                        ((IData)(vlSelf->joy) 
                                                         >> 3U)) 
                                                       << 2U)) 
                                                   | ((2U 
                                                       & ((~ 
                                                           ((IData)(vlSelf->joy) 
                                                            >> 4U)) 
                                                          << 1U)) 
                                                      | (1U 
                                                         & (~ 
                                                            ((IData)(vlSelf->joy) 
                                                             >> 5U))))))));
    vlSelf->audio = vlSelf->pcxt_phoenix__DOT__audio;
    vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__DX 
        = vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__REGS__DOT__DX;
    vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__IP 
        = vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__REGS__DOT__IP;
    vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__REG 
        = (7U & (vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__FETCH
                 [1U] >> 3U));
    vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__REGS__DOT__CXM1 
        = (0xffffU & ((IData)(0xffffU) + (IData)(vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__REGS__DOT__CX)));
    vlSelf->pcxt_phoenix__DOT__kbc__DOT__kb_data_in_ready 
        = vlSelf->pcxt_phoenix__DOT__kbc__DOT__Keyboard__DOT__data_in_ready;
    vlSelf->pcxt_phoenix__DOT__pit__DOT__counter0__DOT__c1 
        = (1U == (IData)(vlSelf->pcxt_phoenix__DOT__pit__DOT__counter0__DOT__count));
    vlSelf->pcxt_phoenix__DOT__pit__DOT__counter0__DOT__c2 
        = (2U == (IData)(vlSelf->pcxt_phoenix__DOT__pit__DOT__counter0__DOT__count));
    vlSelf->pcxt_phoenix__DOT__pit__DOT__counter2__DOT__c1 
        = (1U == (IData)(vlSelf->pcxt_phoenix__DOT__pit__DOT__counter2__DOT__count));
    vlSelf->pcxt_phoenix__DOT__pit__DOT__counter2__DOT__c2 
        = (2U == (IData)(vlSelf->pcxt_phoenix__DOT__pit__DOT__counter2__DOT__count));
    vlSelf->pcxt_phoenix__DOT__thr_div = ((0U == (IData)(vlSelf->pcxt_phoenix__DOT__speed))
                                           ? 1U : (
                                                   (1U 
                                                    == (IData)(vlSelf->pcxt_phoenix__DOT__speed))
                                                    ? 3U
                                                    : 
                                                   ((2U 
                                                     == (IData)(vlSelf->pcxt_phoenix__DOT__speed))
                                                     ? 9U
                                                     : 0x24U)));
    vlSelf->pcxt_phoenix__DOT__u_ack = vlSelf->pcxt_phoenix__DOT__mem__DOT__u_ack;
    vlSelf->pcxt_phoenix__DOT__u_rdata = vlSelf->pcxt_phoenix__DOT__mem__DOT__u_rdata;
    vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_timers__DOT__pre_A 
        = vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_timers__DOT__timer_A__DOT__flag;
    vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_timers__DOT__pre_B 
        = vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_timers__DOT__timer_B__DOT__flag;
    vlSelf->pcxt_phoenix__DOT__speed_sw = vlSelf->pcxt_phoenix__DOT__kbc__DOT__cpu_speed_switcher;
    vlSelf->pcxt_phoenix__DOT__nmi_button = vlSelf->pcxt_phoenix__DOT__kbc__DOT__nmi_button;
    vlSelf->pcxt_phoenix__DOT__KB_RST = vlSelf->pcxt_phoenix__DOT__kbc__DOT__CPU_RST;
    if ((5U == (IData)(vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_mmr__DOT__u_reg__DOT__subslot))) {
        vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_mmr__DOT__u_reg__DOT__next_sub = 0U;
        vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_mmr__DOT__u_reg__DOT__next_group 
            = (3U & ((2U == (IData)(vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_mmr__DOT__u_reg__DOT__group))
                      ? 0U : ((IData)(1U) + (IData)(vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_mmr__DOT__u_reg__DOT__group))));
    } else {
        vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_mmr__DOT__u_reg__DOT__next_sub 
            = (7U & ((IData)(1U) + (IData)(vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_mmr__DOT__u_reg__DOT__subslot)));
        vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_mmr__DOT__u_reg__DOT__next_group 
            = (3U & (IData)(vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_mmr__DOT__u_reg__DOT__group));
    }
    vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_mmr__DOT__u_reg__DOT__fb_in 
        = (7U & ((IData)(vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_mmr__DOT__din_copy) 
                 >> 1U));
    vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_mmr__DOT__u_reg__DOT__con_in 
        = (1U & (IData)(vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_mmr__DOT__din_copy));
    vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__BP 
        = vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__REGS__DOT__BP;
    vlSelf->pcxt_phoenix__DOT__mono_sw = vlSelf->pcxt_phoenix__DOT__kbc__DOT__monochrome_switcher;
    vlSelf->pcxt_phoenix__DOT__kbd_creset = vlSelf->pcxt_phoenix__DOT__kbc__DOT__kbd_creset;
    vlSelf->pcxt_phoenix__DOT__kbc__DOT__kb_data_out_ready 
        = vlSelf->pcxt_phoenix__DOT__kbc__DOT__Keyboard__DOT__data_out_ready;
    vlSelf->pcxt_phoenix__DOT__pit__DOT__counter0__DOT__gate_r 
        = (1U & (~ (IData)(vlSelf->pcxt_phoenix__DOT__pit__DOT__counter0__DOT__gate_d)));
    vlSelf->pcxt_phoenix__DOT__video__DOT__vblank = vlSelf->pcxt_phoenix__DOT__video__DOT__vretrace;
    vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_lfo__DOT__next 
        = (0x1fffU & ((IData)(1U) + (IData)(vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_lfo__DOT__cnt)));
    vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_op__DOT__wavsel_d 
        = ((2U & (vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_op__DOT__u_delay__DOT__bits
                  [8U] >> 1U)) | (1U & (vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_op__DOT__u_delay__DOT__bits
                                        [7U] >> 2U)));
    vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_op__DOT__mantissa_III 
        = vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_op__DOT__u_exprom__DOT__exp;
    vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__REPINT = 0U;
    vlSelf->pcxt_phoenix__DOT__pit__DOT__counter2__DOT__gate_r 
        = (1U & ((~ (IData)(vlSelf->pcxt_phoenix__DOT__pit__DOT__counter2__DOT__gate_d)) 
                 & (IData)(vlSelf->pcxt_phoenix__DOT__speaker_on)));
    vlSelf->pcxt_phoenix__DOT__mem__DOT__u_pend = (
                                                   (1U 
                                                    & ((IData)(vlSelf->pcxt_phoenix__DOT__mem__DOT__u_s) 
                                                       >> 2U)) 
                                                   != (IData)(vlSelf->pcxt_phoenix__DOT__mem__DOT__u_ack));
    vlSelf->pcxt_phoenix__DOT__cache__DOT__ack = ((1U 
                                                   & ((IData)(vlSelf->pcxt_phoenix__DOT__cache__DOT__ack_s) 
                                                      >> 2U)) 
                                                  == (IData)(vlSelf->pcxt_phoenix__DOT__cache__DOT__c_req));
    vlSelf->pcxt_phoenix__DOT__mem__DOT__c_pend = (
                                                   (1U 
                                                    & ((IData)(vlSelf->pcxt_phoenix__DOT__mem__DOT__c_s) 
                                                       >> 2U)) 
                                                   != (IData)(vlSelf->pcxt_phoenix__DOT__mem__DOT__c_ack));
    vlSelf->pcxt_phoenix__DOT__mem__DOT__v_pend = (
                                                   (1U 
                                                    & ((IData)(vlSelf->pcxt_phoenix__DOT__mem__DOT__v_s) 
                                                       >> 2U)) 
                                                   != (IData)(vlSelf->pcxt_phoenix__DOT__mem__DOT__v_ack));
    vlSelf->pcxt_phoenix__DOT__video__DOT__cga_h = 
        (0x1fffU & ((IData)(vlSelf->pcxt_phoenix__DOT__video__DOT__r6) 
                    * (0x1fffU & ((IData)(1U) + (IData)(vlSelf->pcxt_phoenix__DOT__video__DOT__r9)))));
    vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_op__DOT__shifter 
        = (0x1fffU & ((0x800U | ((IData)(vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_op__DOT__u_exprom__DOT__exp) 
                                 << 1U)) >> (IData)(vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_op__DOT__exponent_III)));
    vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__IRQL = 6U;
    vlSelf->pcxt_phoenix__DOT__sram_din = vlSelf->sram_din;
    vlSelf->pcxt_phoenix__DOT__pit__DOT__gate2 = (1U 
                                                  & ((IData)(vlSelf->pcxt_phoenix__DOT__speaker_on) 
                                                     >> 0U));
    vlSelf->pcxt_phoenix__DOT__opl2__DOT__cs_n = (1U 
                                                  & (~ (IData)(vlSelf->pcxt_phoenix__DOT__opl_wr)));
    vlSelf->pcxt_phoenix__DOT__opl2__DOT__wr_n = (1U 
                                                  & (~ (IData)(vlSelf->pcxt_phoenix__DOT__opl_wr)));
    vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_mmr__DOT__u_reg__DOT__din 
        = vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_mmr__DOT__din_copy;
    vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_mmr__DOT__u_reg__DOT__up_mult 
        = vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_mmr__DOT__up_mult;
    vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_mmr__DOT__u_reg__DOT__up_ksl_tl 
        = vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_mmr__DOT__up_ksl_tl;
    vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_mmr__DOT__u_reg__DOT__up_ar_dr 
        = vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_mmr__DOT__up_ar_dr;
    vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_mmr__DOT__u_reg__DOT__up_sl_rr 
        = vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_mmr__DOT__up_sl_rr;
    vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_mmr__DOT__u_reg__DOT__up_wav 
        = vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_mmr__DOT__up_wav;
    vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_pg__DOT__u_comb__DOT__phinc_in 
        = vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_pg__DOT__phinc_II;
    vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_pg__DOT__u_comb__DOT__hh 
        = vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_pg__DOT__hh;
    vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_pg__DOT__u_comb__DOT__rm_xor 
        = vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_pg__DOT__rm_xor;
    vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_eg__DOT__u_comb__DOT__step_attack 
        = vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_eg__DOT__attack_II;
    vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_eg__DOT__u_comb__DOT__step_rate_in 
        = vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_eg__DOT__base_rate_II;
    vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_eg__DOT__u_comb__DOT__pure_attack 
        = vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_eg__DOT__attack_III;
    vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_eg__DOT__u_comb__DOT__pure_step 
        = vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_eg__DOT__step_III;
    vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_eg__DOT__u_comb__DOT__pure_rate 
        = vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_eg__DOT__rate_in_III;
    vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_eg__DOT__u_comb__DOT__pure_eg_in 
        = vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_eg__DOT__eg_in_III;
    vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_eg__DOT__u_comb__DOT__sum_up_in 
        = vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_eg__DOT__sum_in_III;
    vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_eg__DOT__u_comb__DOT__final_keycode 
        = vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_eg__DOT__keycode_IV;
    vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_eg__DOT__u_comb__DOT__final_eg_in 
        = vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_eg__DOT__eg_in_IV;
    vlSelf->sram_addr = vlSelf->pcxt_phoenix__DOT__mem__DOT__sram_addr;
    vlSelf->sram_dout = vlSelf->pcxt_phoenix__DOT__mem__DOT__sram_dout;
    vlSelf->sram_doe = vlSelf->pcxt_phoenix__DOT__mem__DOT__sram_doe;
    vlSelf->sram_we_n = vlSelf->pcxt_phoenix__DOT__mem__DOT__sram_we_n;
    vlSelf->sram_oe_n = vlSelf->pcxt_phoenix__DOT__mem__DOT__sram_oe_n;
    vlSelf->led = (1U & (~ (IData)(vlSelf->pcxt_phoenix__DOT__sd_cs_n)));
    vlSelf->sd_mosi = (1U & ((IData)(vlSelf->pcxt_phoenix__DOT__sd_tx) 
                             >> 7U));
    vlSelf->vid_r = vlSelf->pcxt_phoenix__DOT__video__DOT__vid_r;
    vlSelf->vid_g = vlSelf->pcxt_phoenix__DOT__video__DOT__vid_g;
    vlSelf->vid_b = vlSelf->pcxt_phoenix__DOT__video__DOT__vid_b;
    vlSelf->vid_hsync_n = vlSelf->pcxt_phoenix__DOT__video__DOT__vid_hsync_n;
    vlSelf->vid_vsync_n = vlSelf->pcxt_phoenix__DOT__video__DOT__vid_vsync_n;
    vlSelf->vid_blank = vlSelf->pcxt_phoenix__DOT__video__DOT__vid_blank;
    vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__CS 
        = vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__REGS__DOT__SREG
        [1U];
    vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__flagen_A 
        = vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_mmr__DOT__flagen_A;
    vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__flagen_B 
        = vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_mmr__DOT__flagen_B;
    vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__rhy_en 
        = vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_mmr__DOT__rhy_en;
    vlSelf->pcxt_phoenix__DOT__c_req = vlSelf->pcxt_phoenix__DOT__cache__DOT__c_req;
    vlSelf->pcxt_phoenix__DOT__c_ack = vlSelf->pcxt_phoenix__DOT__mem__DOT__c_ack;
    vlSelf->pcxt_phoenix__DOT__c_flush = vlSelf->pcxt_phoenix__DOT__cache__DOT__c_flush;
    vlSelf->pcxt_phoenix__DOT__c_flush_line = vlSelf->pcxt_phoenix__DOT__cache__DOT__c_flush_line;
    vlSelf->pcxt_phoenix__DOT__c_fill_line = vlSelf->pcxt_phoenix__DOT__cache__DOT__c_fill_line;
    vlSelf->pcxt_phoenix__DOT__c_blk = vlSelf->pcxt_phoenix__DOT__cache__DOT__c_blk;
    vlSelf->pcxt_phoenix__DOT__v_req = vlSelf->pcxt_phoenix__DOT__video__DOT__v_req;
    vlSelf->pcxt_phoenix__DOT__v_ack = vlSelf->pcxt_phoenix__DOT__mem__DOT__v_ack;
    vlSelf->pcxt_phoenix__DOT__v_base = vlSelf->pcxt_phoenix__DOT__video__DOT__v_base;
    vlSelf->pcxt_phoenix__DOT__v_off = vlSelf->pcxt_phoenix__DOT__video__DOT__v_off;
    vlSelf->pcxt_phoenix__DOT__v_mask = vlSelf->pcxt_phoenix__DOT__video__DOT__v_mask;
    vlSelf->pcxt_phoenix__DOT__v_len = vlSelf->pcxt_phoenix__DOT__video__DOT__v_len;
    vlSelf->pcxt_phoenix__DOT__v_half = vlSelf->pcxt_phoenix__DOT__video__DOT__v_half;
    vlSelf->pcxt_phoenix__DOT__lb_addr = vlSelf->pcxt_phoenix__DOT__mem__DOT__lb_addr;
    vlSelf->pcxt_phoenix__DOT__lb_we = vlSelf->pcxt_phoenix__DOT__mem__DOT__lb_we;
    vlSelf->pcxt_phoenix__DOT__lb_din = vlSelf->pcxt_phoenix__DOT__mem__DOT__lb_din;
    vlSelf->pcxt_phoenix__DOT__kbc__DOT__kb_data = 
        (0xffU & (IData)(vlSelf->pcxt_phoenix__DOT__kbc__DOT__Keyboard__DOT__data));
    vlSelf->pcxt_phoenix__DOT__sys_reset = (1U & ((~ (IData)(vlSelf->pcxt_phoenix__DOT__kbc__DOT__kbd_mreset)) 
                                                  | (IData)(vlSelf->reset)));
    vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_eg__DOT____Vcellinp__u_egcnt__cen 
        = ((~ (IData)(vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__eg_stop)) 
           & (IData)(vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_mmr__DOT__u_div__DOT__cenop));
    vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_timers__DOT__timer_B__DOT__free_ov 
        = (1U & (((IData)(1U) + (IData)(vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_timers__DOT__timer_B__DOT__free_cnt)) 
                 >> 4U));
    vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_timers__DOT__timer_B__DOT__overflow 
        = (1U & (((IData)(vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_timers__DOT__timer_B__DOT__cnt) 
                  + (IData)(vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_timers__DOT__timer_B__DOT__free_ov)) 
                 >> 8U));
    vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_timers__DOT__timer_B__DOT__next 
        = (0xffU & ((IData)(vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_timers__DOT__timer_B__DOT__cnt) 
                    + (IData)(vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_timers__DOT__timer_B__DOT__free_ov)));
    vlSelf->pcxt_phoenix__DOT__ps2_clk_i = vlSelf->ps2_clk_i;
    vlSelf->pcxt_phoenix__DOT__ps2_data_i = vlSelf->ps2_data_i;
    vlSelf->pcxt_phoenix__DOT__opl2__DOT__din = vlSelf->pcxt_phoenix__DOT__opl_d;
    vlSelf->pcxt_phoenix__DOT__opl2__DOT__addr = vlSelf->pcxt_phoenix__DOT__opl_a;
    vlSelf->pcxt_phoenix__DOT__LOCK = (1U & ((IData)(vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__CPUStatus) 
                                             >> 5U));
    vlSelf->pcxt_phoenix__DOT__nmi = (0U != (IData)(vlSelf->pcxt_phoenix__DOT__nmi_cnt));
    vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__write 
        = vlSelf->pcxt_phoenix__DOT__opl_wr;
    vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_mmr__DOT__group 
        = vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_mmr__DOT__u_reg__DOT__group;
    vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_mmr__DOT__op 
        = vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_mmr__DOT__u_reg__DOT__op;
    vlSelf->pcxt_phoenix__DOT__INT = vlSelf->pcxt_phoenix__DOT__pic__DOT__INT;
    vlSelf->pcxt_phoenix__DOT__ca_we = vlSelf->pcxt_phoenix__DOT__mem__DOT__ca_we;
    vlSelf->pcxt_phoenix__DOT__ca_din = vlSelf->pcxt_phoenix__DOT__mem__DOT__ca_din;
    vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__load_A 
        = vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_mmr__DOT__load_A;
    vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__load_B 
        = vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_mmr__DOT__load_B;
    vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__clr_flag_A 
        = vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_mmr__DOT__clr_flag_A;
    vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__clr_flag_B 
        = vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_mmr__DOT__clr_flag_B;
    vlSelf->pcxt_phoenix__DOT__mem__DOT__cur_addr = 
        ((0U == (IData)(vlSelf->pcxt_phoenix__DOT__mem__DOT__job))
          ? (((IData)(vlSelf->pcxt_phoenix__DOT__mem__DOT__flush_line) 
              << 8U) | (0xffU & (IData)(vlSelf->pcxt_phoenix__DOT__mem__DOT__cnt)))
          : ((1U == (IData)(vlSelf->pcxt_phoenix__DOT__mem__DOT__job))
              ? (((IData)(vlSelf->pcxt_phoenix__DOT__mem__DOT__fill_line) 
                  << 8U) | (0xffU & (IData)(vlSelf->pcxt_phoenix__DOT__mem__DOT__cnt)))
              : ((2U == (IData)(vlSelf->pcxt_phoenix__DOT__mem__DOT__job))
                  ? ((vlSelf->pcxt_phoenix__DOT__mem__DOT__uaddr 
                      << 2U) | (3U & (IData)(vlSelf->pcxt_phoenix__DOT__mem__DOT__cnt)))
                  : (vlSelf->pcxt_phoenix__DOT__mem__DOT__vbase 
                     | (((IData)(vlSelf->pcxt_phoenix__DOT__mem__DOT__voff) 
                         + (IData)(vlSelf->pcxt_phoenix__DOT__mem__DOT__cnt)) 
                        & (IData)(vlSelf->pcxt_phoenix__DOT__mem__DOT__vmask))))));
    __Vfunc_pcxt_phoenix__DOT__mem__DOT__next_wb__1__i 
        = (7U & ((IData)(1U) + (IData)(vlSelf->pcxt_phoenix__DOT__mem__DOT__cnt)));
    __Vfunc_pcxt_phoenix__DOT__mem__DOT__next_wb__1__m 
        = vlSelf->pcxt_phoenix__DOT__mem__DOT__umask;
    __Vfunc_pcxt_phoenix__DOT__mem__DOT__next_wb__1__Vfuncout 
        = (((0U == (IData)(__Vfunc_pcxt_phoenix__DOT__mem__DOT__next_wb__1__i)) 
            & (IData)(__Vfunc_pcxt_phoenix__DOT__mem__DOT__next_wb__1__m))
            ? 0U : (((1U >= (IData)(__Vfunc_pcxt_phoenix__DOT__mem__DOT__next_wb__1__i)) 
                     & ((IData)(__Vfunc_pcxt_phoenix__DOT__mem__DOT__next_wb__1__m) 
                        >> 1U)) ? 1U : (((2U >= (IData)(__Vfunc_pcxt_phoenix__DOT__mem__DOT__next_wb__1__i)) 
                                         & ((IData)(__Vfunc_pcxt_phoenix__DOT__mem__DOT__next_wb__1__m) 
                                            >> 2U))
                                         ? 2U : (((3U 
                                                   >= (IData)(__Vfunc_pcxt_phoenix__DOT__mem__DOT__next_wb__1__i)) 
                                                  & ((IData)(__Vfunc_pcxt_phoenix__DOT__mem__DOT__next_wb__1__m) 
                                                     >> 3U))
                                                  ? 3U
                                                  : 4U))));
    vlSelf->pcxt_phoenix__DOT__mem__DOT__wb_next = __Vfunc_pcxt_phoenix__DOT__mem__DOT__next_wb__1__Vfuncout;
    vlSelf->pcxt_phoenix__DOT__kbc__DOT__Keyboard__DOT__ps2_clk_fall 
        = (2U == (IData)(vlSelf->pcxt_phoenix__DOT__kbc__DOT__Keyboard__DOT__s_clk));
    vlSelf->pcxt_phoenix__DOT__video__DOT__r1x2 = ((IData)(vlSelf->pcxt_phoenix__DOT__video__DOT__r1) 
                                                   << 1U);
    vlSelf->pcxt_phoenix__DOT__opl2__DOT__cen = vlSelf->pcxt_phoenix__DOT__opl_cen;
    vlSelf->ps2_clk_low = (1U & (~ (IData)(vlSelf->pcxt_phoenix__DOT__kbc__DOT__Keyboard__DOT__rclk)));
    vlSelf->ps2_data_low = (1U & (~ (IData)(vlSelf->pcxt_phoenix__DOT__kbc__DOT__Keyboard__DOT__rdata)));
    vlSelf->pcxt_phoenix__DOT__opl_snd = vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_acc__DOT__u_acc__DOT__snd;
    vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__NMIACK 
        = ((~ (IData)(vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__FNMI)) 
           & (IData)(vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__SNMI));
    vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__keycode_II 
        = vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_pg__DOT__keycode_II;
    vlSelf->pcxt_phoenix__DOT__ca_dout = vlSelf->pcxt_phoenix__DOT__cache__DOT__ram__DOT__qa;
    vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__value_A 
        = vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_mmr__DOT__value_A;
    vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__value_B 
        = vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_mmr__DOT__value_B;
    vlSelf->pcxt_phoenix__DOT__rtc_end = ((IData)(vlSelf->pcxt_phoenix__DOT__rtc) 
                                          == (IData)(vlSelf->pcxt_phoenix__DOT__rtc_set));
    pcxt_phoenix__DOT__cache__DOT____VdfgTmp_hda1712ab__0 
        = ((0U == (7U & (vlSelf->pcxt_phoenix__DOT__cache__DOT__cache6 
                         >> 1U))) | (0U == (7U & (vlSelf->pcxt_phoenix__DOT__cache__DOT__cache7 
                                                  >> 1U))));
    vlSelf->pcxt_phoenix__DOT__ca_addr = (((IData)(vlSelf->pcxt_phoenix__DOT__mem__DOT__blk) 
                                           << 8U) | (IData)(vlSelf->pcxt_phoenix__DOT__mem__DOT__ca_lo));
    vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_op__DOT__logsin_II 
        = vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_op__DOT__u_logsin__DOT__logsin;
    vlSelf->pcxt_phoenix__DOT__mclk = vlSelf->mclk;
    vlSelf->pcxt_phoenix__DOT__I_MOUSE = (((IData)(vlSelf->pcxt_phoenix__DOT__kbc__DOT__cmdbyte) 
                                           >> 1U) & (IData)(vlSelf->pcxt_phoenix__DOT__kbc__DOT__MOBF));
    vlSelf->pcxt_phoenix__DOT__I_KB = ((IData)(vlSelf->pcxt_phoenix__DOT__kbc__DOT__cmdbyte) 
                                       & (IData)(vlSelf->pcxt_phoenix__DOT__kbc__DOT__OBF));
    vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__eg_V 
        = vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_eg__DOT__eg_V;
    vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__HALT = 0U;
    vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_timers__DOT__timer_A__DOT__free_ov 
        = (1U & (((IData)(1U) + (IData)(vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_timers__DOT__timer_A__DOT__free_cnt)) 
                 >> 2U));
    vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_timers__DOT__timer_A__DOT__overflow 
        = (1U & (((IData)(vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_timers__DOT__timer_A__DOT__cnt) 
                  + (IData)(vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_timers__DOT__timer_A__DOT__free_ov)) 
                 >> 8U));
    vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_timers__DOT__timer_A__DOT__next 
        = (0xffU & ((IData)(vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_timers__DOT__timer_A__DOT__cnt) 
                    + (IData)(vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_timers__DOT__timer_A__DOT__free_ov)));
    vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__status = 0U;
    vlSelf->pcxt_phoenix__DOT__timer_int = (1U & ((IData)(vlSelf->pcxt_phoenix__DOT__pit__DOT__counter0__DOT__mode) 
                                                  >> 6U));
    vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__op_result 
        = vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_op__DOT__op_result;
    vlSelf->pcxt_phoenix__DOT__cache__DOT__free = (
                                                   ((0U 
                                                     == 
                                                     (7U 
                                                      & (vlSelf->pcxt_phoenix__DOT__cache__DOT__cache7 
                                                         >> 1U))) 
                                                    << 7U) 
                                                   | (((0U 
                                                        == 
                                                        (7U 
                                                         & (vlSelf->pcxt_phoenix__DOT__cache__DOT__cache6 
                                                            >> 1U))) 
                                                       << 6U) 
                                                      | (((0U 
                                                           == 
                                                           (7U 
                                                            & (vlSelf->pcxt_phoenix__DOT__cache__DOT__cache5 
                                                               >> 1U))) 
                                                          << 5U) 
                                                         | (((0U 
                                                              == 
                                                              (7U 
                                                               & (vlSelf->pcxt_phoenix__DOT__cache__DOT__cache4 
                                                                  >> 1U))) 
                                                             << 4U) 
                                                            | (((0U 
                                                                 == 
                                                                 (7U 
                                                                  & (vlSelf->pcxt_phoenix__DOT__cache__DOT__cache3 
                                                                     >> 1U))) 
                                                                << 3U) 
                                                               | (((0U 
                                                                    == 
                                                                    (7U 
                                                                     & (vlSelf->pcxt_phoenix__DOT__cache__DOT__cache2 
                                                                        >> 1U))) 
                                                                   << 2U) 
                                                                  | (((0U 
                                                                       == 
                                                                       (7U 
                                                                        & (vlSelf->pcxt_phoenix__DOT__cache__DOT__cache1 
                                                                           >> 1U))) 
                                                                      << 1U) 
                                                                     | (0U 
                                                                        == 
                                                                        (7U 
                                                                         & (vlSelf->pcxt_phoenix__DOT__cache__DOT__cache0 
                                                                            >> 1U))))))))));
    vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_pg__DOT__phase_IV 
        = ((0x200U & (vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_pg__DOT__u_pad__DOT__bits
                      [9U] << 8U)) | ((0x100U & (vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_pg__DOT__u_pad__DOT__bits
                                                 [8U] 
                                                 << 7U)) 
                                      | ((0x80U & (
                                                   vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_pg__DOT__u_pad__DOT__bits
                                                   [7U] 
                                                   << 6U)) 
                                         | ((0x40U 
                                             & (vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_pg__DOT__u_pad__DOT__bits
                                                [6U] 
                                                << 5U)) 
                                            | ((0x20U 
                                                & (vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_pg__DOT__u_pad__DOT__bits
                                                   [5U] 
                                                   << 4U)) 
                                               | ((0x10U 
                                                   & (vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_pg__DOT__u_pad__DOT__bits
                                                      [4U] 
                                                      << 3U)) 
                                                  | ((8U 
                                                      & (vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_pg__DOT__u_pad__DOT__bits
                                                         [3U] 
                                                         << 2U)) 
                                                     | ((4U 
                                                         & (vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_pg__DOT__u_pad__DOT__bits
                                                            [2U] 
                                                            << 1U)) 
                                                        | ((2U 
                                                            & vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_pg__DOT__u_pad__DOT__bits
                                                            [1U]) 
                                                           | (1U 
                                                              & (vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_pg__DOT__u_pad__DOT__bits
                                                                 [0U] 
                                                                 >> 1U)))))))))));
    vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_mmr__DOT__slot 
        = vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_mmr__DOT__u_reg__DOT__slot;
    vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_eg__DOT__cnt_in_II 
        = (1U & (vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_eg__DOT__u_cntsh__DOT__bits
                 [0U] >> 0x11U));
    vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_eg__DOT__u_comb__DOT__u_pure__DOT__dr_sum 
        = ((0x10U & (IData)(vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_eg__DOT__rate_in_III))
            ? ((8U & (IData)(vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_eg__DOT__rate_in_III))
                ? ((4U & (IData)(vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_eg__DOT__rate_in_III))
                    ? ((2U & (IData)(vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_eg__DOT__rate_in_III))
                        ? 8U : (((IData)(vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_eg__DOT__step_III) 
                                 << 3U) | (4U & ((~ (IData)(vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_eg__DOT__step_III)) 
                                                 << 2U))))
                    : ((2U & (IData)(vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_eg__DOT__rate_in_III))
                        ? (((IData)(vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_eg__DOT__step_III) 
                            << 2U) | (2U & ((~ (IData)(vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_eg__DOT__step_III)) 
                                            << 1U)))
                        : (((IData)(vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_eg__DOT__step_III) 
                            << 1U) | (1U & (~ (IData)(vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_eg__DOT__step_III))))))
                : ((IData)(vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_eg__DOT__step_III) 
                   << 1U)) : ((IData)(vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_eg__DOT__step_III) 
                              << 1U));
    vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_eg__DOT__u_comb__DOT__u_pure__DOT__dr_adj 
        = vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_eg__DOT__u_comb__DOT__u_pure__DOT__dr_sum;
    vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_eg__DOT__u_comb__DOT__u_pure__DOT__dr_result 
        = (0x7ffU & ((IData)(vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_eg__DOT__u_comb__DOT__u_pure__DOT__dr_adj) 
                     + (IData)(vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_eg__DOT__eg_in_III)));
    vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_eg__DOT__u_comb__DOT__u_pure__DOT__ar_sum0 
        = (0xffU & ((0xdU == (0xfU & ((IData)(vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_eg__DOT__rate_in_III) 
                                      >> 1U))) ? (0x7fU 
                                                  & ((IData)(vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_eg__DOT__eg_in_III) 
                                                     >> 3U))
                     : ((0xeU == (0xeU & ((IData)(vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_eg__DOT__rate_in_III) 
                                          >> 1U))) ? 
                        ((IData)(vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_eg__DOT__eg_in_III) 
                         >> 2U) : (0x3fU & ((IData)(vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_eg__DOT__eg_in_III) 
                                            >> 4U)))));
    vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_eg__DOT__u_comb__DOT__u_pure__DOT__ar_sum1 
        = (0x1ffU & ((IData)(1U) + (IData)(vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_eg__DOT__u_comb__DOT__u_pure__DOT__ar_sum0)));
    vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_eg__DOT__u_comb__DOT__u_pure__DOT__ar_sum 
        = ((3U == (3U & ((IData)(vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_eg__DOT__rate_in_III) 
                         >> 3U))) ? ((IData)(vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_eg__DOT__step_III)
                                      ? ((IData)(vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_eg__DOT__u_comb__DOT__u_pure__DOT__ar_sum1) 
                                         << 1U) : (IData)(vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_eg__DOT__u_comb__DOT__u_pure__DOT__ar_sum1))
            : ((IData)(vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_eg__DOT__step_III)
                ? (IData)(vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_eg__DOT__u_comb__DOT__u_pure__DOT__ar_sum1)
                : 0U));
    vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_eg__DOT__u_comb__DOT__u_pure__DOT__ar_result 
        = (0x7ffU & ((IData)(vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_eg__DOT__eg_in_III) 
                     - (IData)(vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_eg__DOT__u_comb__DOT__u_pure__DOT__ar_sum)));
    vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_mmr__DOT__u_reg__DOT__u_csr__DOT__up_mult_IV 
        = ((IData)(vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_mmr__DOT__u_reg__DOT__update_op_IV) 
           & (IData)(vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_mmr__DOT__up_mult));
    vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_mmr__DOT__u_reg__DOT__u_csr__DOT__up_mult_II 
        = ((IData)(vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_mmr__DOT__u_reg__DOT__update_op_II) 
           & (IData)(vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_mmr__DOT__up_mult));
    vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_mmr__DOT__u_reg__DOT__u_csr__DOT__up_ksl_tl_IV 
        = ((IData)(vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_mmr__DOT__u_reg__DOT__update_op_IV) 
           & (IData)(vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_mmr__DOT__up_ksl_tl));
    vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_mmr__DOT__u_reg__DOT__disable_con 
        = ((~ (IData)((0U != (0x3000U & vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_mmr__DOT__u_reg__DOT__slot)))) 
           & (IData)(vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_mmr__DOT__u_reg__DOT__rhy_oen));
    vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_pg__DOT__hh_en 
        = ((IData)(vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_mmr__DOT__rhy_en) 
           & (vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_mmr__DOT__u_reg__DOT__slot 
              >> 0xeU));
    vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_pg__DOT__sd_en 
        = ((IData)(vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_mmr__DOT__rhy_en) 
           & (vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_mmr__DOT__u_reg__DOT__slot 
              >> 0x11U));
    vlSelf->pcxt_phoenix__DOT__video__DOT__m640 = (1U 
                                                   & ((IData)(vlSelf->pcxt_phoenix__DOT__video__DOT__mode) 
                                                      >> 4U));
    vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_pg__DOT__u_noise__DOT__noise 
        = (1U & vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_pg__DOT__u_noise__DOT__no);
    vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_op__DOT__op_out 
        = (1U & (vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_op__DOT__u_condly__DOT__bits
                 [1U] >> 2U));
    vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_op__DOT__con_out 
        = (1U & (vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_op__DOT__u_condly__DOT__bits
                 [0U] >> 2U));
    vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__am_dep 
        = vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_mmr__DOT__am_dep;
    vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__trem 
        = vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_lfo__DOT__trem;
    vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_mmr__DOT__arate_I 
        = ((8U & (vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_mmr__DOT__u_reg__DOT__u_csr__DOT__u_regch__DOT__bits
                  [0xfU] >> 0xeU)) | ((4U & (vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_mmr__DOT__u_reg__DOT__u_csr__DOT__u_regch__DOT__bits
                                             [0xeU] 
                                             >> 0xfU)) 
                                      | ((2U & (vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_mmr__DOT__u_reg__DOT__u_csr__DOT__u_regch__DOT__bits
                                                [0xdU] 
                                                >> 0x10U)) 
                                         | (1U & (vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_mmr__DOT__u_reg__DOT__u_csr__DOT__u_regch__DOT__bits
                                                  [0xcU] 
                                                  >> 0x11U)))));
    vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_op__DOT__con_I_d 
        = (1U & (vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_op__DOT__u_delay__DOT__bits
                 [3U] >> 2U));
    vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__vib_dep 
        = vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_mmr__DOT__vib_dep;
    vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_eg__DOT__fnum_IV 
        = ((8U & (vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_eg__DOT__u_fnumsh__DOT__bits
                  [3U] << 1U)) | ((4U & vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_eg__DOT__u_fnumsh__DOT__bits
                                   [2U]) | ((2U & (
                                                   vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_eg__DOT__u_fnumsh__DOT__bits
                                                   [1U] 
                                                   >> 1U)) 
                                            | (1U & 
                                               (vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_eg__DOT__u_fnumsh__DOT__bits
                                                [0U] 
                                                >> 2U)))));
    vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_eg__DOT__block_IV 
        = ((4U & vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_eg__DOT__u_blocksh__DOT__bits
            [2U]) | ((2U & (vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_eg__DOT__u_blocksh__DOT__bits
                            [1U] >> 1U)) | (1U & (vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_eg__DOT__u_blocksh__DOT__bits
                                                  [0U] 
                                                  >> 2U))));
    vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_lfo__DOT__vib_cnt 
        = (7U & ((IData)(vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_lfo__DOT__cnt) 
                 >> 0xaU));
    vlSelf->pcxt_phoenix__DOT__pic__DOT__IMR = ((0x10U 
                                                 & (IData)(vlSelf->pcxt_phoenix__DOT__pic__DOT__IMR_m)) 
                                                | ((8U 
                                                    & ((IData)(vlSelf->pcxt_phoenix__DOT__pic__DOT__IMR_s) 
                                                       >> 1U)) 
                                                   | ((4U 
                                                       & ((IData)(vlSelf->pcxt_phoenix__DOT__pic__DOT__IMR_s) 
                                                          << 2U)) 
                                                      | (3U 
                                                         & (IData)(vlSelf->pcxt_phoenix__DOT__pic__DOT__IMR_m)))));
    vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_eg__DOT__eg_in_I 
        = ((0x200U & (vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_eg__DOT__u_egsh__DOT__bits
                      [9U] >> 5U)) | ((0x100U & (vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_eg__DOT__u_egsh__DOT__bits
                                                 [8U] 
                                                 >> 6U)) 
                                      | ((0x80U & (
                                                   vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_eg__DOT__u_egsh__DOT__bits
                                                   [7U] 
                                                   >> 7U)) 
                                         | ((0x40U 
                                             & (vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_eg__DOT__u_egsh__DOT__bits
                                                [6U] 
                                                >> 8U)) 
                                            | ((0x20U 
                                                & (vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_eg__DOT__u_egsh__DOT__bits
                                                   [5U] 
                                                   >> 9U)) 
                                               | ((0x10U 
                                                   & (vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_eg__DOT__u_egsh__DOT__bits
                                                      [4U] 
                                                      >> 0xaU)) 
                                                  | ((8U 
                                                      & (vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_eg__DOT__u_egsh__DOT__bits
                                                         [3U] 
                                                         >> 0xbU)) 
                                                     | ((4U 
                                                         & (vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_eg__DOT__u_egsh__DOT__bits
                                                            [2U] 
                                                            >> 0xcU)) 
                                                        | ((2U 
                                                            & (vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_eg__DOT__u_egsh__DOT__bits
                                                               [1U] 
                                                               >> 0xdU)) 
                                                           | (1U 
                                                              & (vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_eg__DOT__u_egsh__DOT__bits
                                                                 [0U] 
                                                                 >> 0xeU)))))))))));
    vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_eg__DOT__state_in_I 
        = ((4U & (vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_eg__DOT__u_egstate__DOT__bits
                  [2U] >> 0xfU)) | ((2U & (vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_eg__DOT__u_egstate__DOT__bits
                                           [1U] >> 0x10U)) 
                                    | (1U & (vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_eg__DOT__u_egstate__DOT__bits
                                             [0U] >> 0x11U))));
    vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_mmr__DOT__ksl_IV 
        = ((2U & (vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_mmr__DOT__u_reg__DOT__u_csr__DOT__u_regch__DOT__bits
                  [0x17U] >> 0x10U)) | (1U & (vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_mmr__DOT__u_reg__DOT__u_csr__DOT__u_regch__DOT__bits
                                              [0x16U] 
                                              >> 0x11U)));
    vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_eg__DOT__eg_cnt 
        = vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_eg__DOT__u_egcnt__DOT__eg_cnt;
    vlSelf->__VdfgTmp_h1a01134a__0 = ((2U & (vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_mmr__DOT__u_reg__DOT__u_csr__DOT__u_regch__DOT__bits
                                             [0x21U] 
                                             >> 0x10U)) 
                                      | (1U & (vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_mmr__DOT__u_reg__DOT__u_csr__DOT__u_regch__DOT__bits
                                               [0x20U] 
                                               >> 0x11U)));
    vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_mmr__DOT__sl_I 
        = ((8U & (vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_mmr__DOT__u_reg__DOT__u_csr__DOT__u_regch__DOT__bits
                  [7U] >> 0xeU)) | ((4U & (vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_mmr__DOT__u_reg__DOT__u_csr__DOT__u_regch__DOT__bits
                                           [6U] >> 0xfU)) 
                                    | ((2U & (vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_mmr__DOT__u_reg__DOT__u_csr__DOT__u_regch__DOT__bits
                                              [5U] 
                                              >> 0x10U)) 
                                       | (1U & (vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_mmr__DOT__u_reg__DOT__u_csr__DOT__u_regch__DOT__bits
                                                [4U] 
                                                >> 0x11U)))));
    vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__pg_rst_II 
        = vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_eg__DOT__pg_rst_II;
    vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_pg__DOT__phase_drop 
        = ((0x40000U & (vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_pg__DOT__u_phsh__DOT__bits
                        [0x12U] << 1U)) | ((0x20000U 
                                            & vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_pg__DOT__u_phsh__DOT__bits
                                            [0x11U]) 
                                           | ((0x10000U 
                                               & (vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_pg__DOT__u_phsh__DOT__bits
                                                  [0x10U] 
                                                  >> 1U)) 
                                              | ((0x8000U 
                                                  & (vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_pg__DOT__u_phsh__DOT__bits
                                                     [0xfU] 
                                                     >> 2U)) 
                                                 | ((0x4000U 
                                                     & (vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_pg__DOT__u_phsh__DOT__bits
                                                        [0xeU] 
                                                        >> 3U)) 
                                                    | ((0x2000U 
                                                        & (vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_pg__DOT__u_phsh__DOT__bits
                                                           [0xdU] 
                                                           >> 4U)) 
                                                       | ((0x1000U 
                                                           & (vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_pg__DOT__u_phsh__DOT__bits
                                                              [0xcU] 
                                                              >> 5U)) 
                                                          | ((0x800U 
                                                              & (vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_pg__DOT__u_phsh__DOT__bits
                                                                 [0xbU] 
                                                                 >> 6U)) 
                                                             | ((0x400U 
                                                                 & (vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_pg__DOT__u_phsh__DOT__bits
                                                                    [0xaU] 
                                                                    >> 7U)) 
                                                                | ((0x200U 
                                                                    & (vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_pg__DOT__u_phsh__DOT__bits
                                                                       [9U] 
                                                                       >> 8U)) 
                                                                   | ((0x100U 
                                                                       & (vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_pg__DOT__u_phsh__DOT__bits
                                                                          [8U] 
                                                                          >> 9U)) 
                                                                      | ((0x80U 
                                                                          & (vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_pg__DOT__u_phsh__DOT__bits
                                                                             [7U] 
                                                                             >> 0xaU)) 
                                                                         | ((0x40U 
                                                                             & (vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_pg__DOT__u_phsh__DOT__bits
                                                                                [6U] 
                                                                                >> 0xbU)) 
                                                                            | ((0x20U 
                                                                                & (vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_pg__DOT__u_phsh__DOT__bits
                                                                                [5U] 
                                                                                >> 0xcU)) 
                                                                               | ((0x10U 
                                                                                & (vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_pg__DOT__u_phsh__DOT__bits
                                                                                [4U] 
                                                                                >> 0xdU)) 
                                                                                | ((8U 
                                                                                & (vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_pg__DOT__u_phsh__DOT__bits
                                                                                [3U] 
                                                                                >> 0xeU)) 
                                                                                | ((4U 
                                                                                & (vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_pg__DOT__u_phsh__DOT__bits
                                                                                [2U] 
                                                                                >> 0xfU)) 
                                                                                | ((2U 
                                                                                & (vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_pg__DOT__u_phsh__DOT__bits
                                                                                [1U] 
                                                                                >> 0x10U)) 
                                                                                | (1U 
                                                                                & (vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_pg__DOT__u_phsh__DOT__bits
                                                                                [0U] 
                                                                                >> 0x11U))))))))))))))))))));
    vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_mmr__DOT__drate_I 
        = ((8U & (vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_mmr__DOT__u_reg__DOT__u_csr__DOT__u_regch__DOT__bits
                  [0xbU] >> 0xeU)) | ((4U & (vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_mmr__DOT__u_reg__DOT__u_csr__DOT__u_regch__DOT__bits
                                             [0xaU] 
                                             >> 0xfU)) 
                                      | ((2U & (vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_mmr__DOT__u_reg__DOT__u_csr__DOT__u_regch__DOT__bits
                                                [9U] 
                                                >> 0x10U)) 
                                         | (1U & (vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_mmr__DOT__u_reg__DOT__u_csr__DOT__u_regch__DOT__bits
                                                  [8U] 
                                                  >> 0x11U)))));
    vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_mmr__DOT__tl_IV 
        = ((0x20U & (vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_mmr__DOT__u_reg__DOT__u_csr__DOT__u_regch__DOT__bits
                     [0x15U] >> 0xcU)) | ((0x10U & 
                                           (vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_mmr__DOT__u_reg__DOT__u_csr__DOT__u_regch__DOT__bits
                                            [0x14U] 
                                            >> 0xdU)) 
                                          | ((8U & 
                                              (vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_mmr__DOT__u_reg__DOT__u_csr__DOT__u_regch__DOT__bits
                                               [0x13U] 
                                               >> 0xeU)) 
                                             | ((4U 
                                                 & (vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_mmr__DOT__u_reg__DOT__u_csr__DOT__u_regch__DOT__bits
                                                    [0x12U] 
                                                    >> 0xfU)) 
                                                | ((2U 
                                                    & (vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_mmr__DOT__u_reg__DOT__u_csr__DOT__u_regch__DOT__bits
                                                       [0x11U] 
                                                       >> 0x10U)) 
                                                   | (1U 
                                                      & (vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_mmr__DOT__u_reg__DOT__u_csr__DOT__u_regch__DOT__bits
                                                         [0x10U] 
                                                         >> 0x11U)))))));
    vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__INTA = 0U;
    vlSelf->pcxt_phoenix__DOT__pit__DOT__dout0 = (0xffU 
                                                  & ((IData)(vlSelf->pcxt_phoenix__DOT__pit__DOT__counter0__DOT__latch)
                                                      ? 
                                                     ((IData)(vlSelf->pcxt_phoenix__DOT__pit__DOT__counter0__DOT__rd)
                                                       ? 
                                                      ((IData)(vlSelf->pcxt_phoenix__DOT__pit__DOT__counter0__DOT__latched) 
                                                       >> 8U)
                                                       : (IData)(vlSelf->pcxt_phoenix__DOT__pit__DOT__counter0__DOT__latched))
                                                      : 
                                                     ((1U 
                                                       & (((IData)(vlSelf->pcxt_phoenix__DOT__pit__DOT__counter0__DOT__mode) 
                                                           >> 5U) 
                                                          & ((~ 
                                                              ((IData)(vlSelf->pcxt_phoenix__DOT__pit__DOT__counter0__DOT__mode) 
                                                               >> 4U)) 
                                                             | (IData)(vlSelf->pcxt_phoenix__DOT__pit__DOT__counter0__DOT__rd))))
                                                       ? 
                                                      ((IData)(vlSelf->pcxt_phoenix__DOT__pit__DOT__counter0__DOT__count) 
                                                       >> 8U)
                                                       : (IData)(vlSelf->pcxt_phoenix__DOT__pit__DOT__counter0__DOT__count))));
    vlSelf->pcxt_phoenix__DOT__pit__DOT__dout2 = (0xffU 
                                                  & ((IData)(vlSelf->pcxt_phoenix__DOT__pit__DOT__counter2__DOT__latch)
                                                      ? 
                                                     ((IData)(vlSelf->pcxt_phoenix__DOT__pit__DOT__counter2__DOT__rd)
                                                       ? 
                                                      ((IData)(vlSelf->pcxt_phoenix__DOT__pit__DOT__counter2__DOT__latched) 
                                                       >> 8U)
                                                       : (IData)(vlSelf->pcxt_phoenix__DOT__pit__DOT__counter2__DOT__latched))
                                                      : 
                                                     ((1U 
                                                       & (((IData)(vlSelf->pcxt_phoenix__DOT__pit__DOT__counter2__DOT__mode) 
                                                           >> 5U) 
                                                          & ((~ 
                                                              ((IData)(vlSelf->pcxt_phoenix__DOT__pit__DOT__counter2__DOT__mode) 
                                                               >> 4U)) 
                                                             | (IData)(vlSelf->pcxt_phoenix__DOT__pit__DOT__counter2__DOT__rd))))
                                                       ? 
                                                      ((IData)(vlSelf->pcxt_phoenix__DOT__pit__DOT__counter2__DOT__count) 
                                                       >> 8U)
                                                       : (IData)(vlSelf->pcxt_phoenix__DOT__pit__DOT__counter2__DOT__count))));
    vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_op__DOT__fb_I_d 
        = ((4U & vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_op__DOT__u_delay__DOT__bits
            [2U]) | ((2U & (vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_op__DOT__u_delay__DOT__bits
                            [1U] >> 1U)) | (1U & (vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_op__DOT__u_delay__DOT__bits
                                                  [0U] 
                                                  >> 2U))));
    vlSelf->pcxt_phoenix__DOT__kbc__DOT__IBF = (1U 
                                                & (((~ 
                                                     ((IData)(vlSelf->pcxt_phoenix__DOT__kbc__DOT__cmdbyte) 
                                                      >> 2U)) 
                                                    & ((~ (IData)(vlSelf->pcxt_phoenix__DOT__kbc__DOT__Keyboard__DOT__data_in_ready)) 
                                                       | (IData)(vlSelf->pcxt_phoenix__DOT__kbc__DOT__wr_kb))) 
                                                   | ((~ 
                                                       ((IData)(vlSelf->pcxt_phoenix__DOT__kbc__DOT__cmdbyte) 
                                                        >> 3U)) 
                                                      & ((~ (IData)(vlSelf->pcxt_phoenix__DOT__kbc__DOT__mouse_data_in_ready)) 
                                                         | (IData)(vlSelf->pcxt_phoenix__DOT__kbc__DOT__wr_mouse)))));
    vlSelf->pcxt_phoenix__DOT__timer_spk = (1U & ((IData)(vlSelf->pcxt_phoenix__DOT__pit__DOT__counter2__DOT__mode) 
                                                  >> 6U));
    vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_mmr__DOT__rrate_I 
        = ((8U & (vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_mmr__DOT__u_reg__DOT__u_csr__DOT__u_regch__DOT__bits
                  [3U] >> 0xeU)) | ((4U & (vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_mmr__DOT__u_reg__DOT__u_csr__DOT__u_regch__DOT__bits
                                           [2U] >> 0xfU)) 
                                    | ((2U & (vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_mmr__DOT__u_reg__DOT__u_csr__DOT__u_regch__DOT__bits
                                              [1U] 
                                              >> 0x10U)) 
                                       | (1U & (vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_mmr__DOT__u_reg__DOT__u_csr__DOT__u_regch__DOT__bits
                                                [0U] 
                                                >> 0x11U)))));
    vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_mmr__DOT__amen_IV 
        = (1U & (vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_mmr__DOT__u_reg__DOT__u_csr__DOT__u_regch__DOT__bits
                 [0x1fU] >> 0x11U));
    vlSelf->pcxt_phoenix__DOT__opl2__DOT__sample = 
        (1U & vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_mmr__DOT__u_reg__DOT__slot);
    vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_mmr__DOT__viben_I 
        = (1U & (vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_mmr__DOT__u_reg__DOT__u_csr__DOT__u_regch__DOT__bits
                 [0x1eU] >> 0x11U));
    vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_mmr__DOT__mul_II 
        = ((8U & (vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_mmr__DOT__u_reg__DOT__u_csr__DOT__u_regch__DOT__bits
                  [0x1bU] >> 0xeU)) | ((4U & (vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_mmr__DOT__u_reg__DOT__u_csr__DOT__u_regch__DOT__bits
                                              [0x1aU] 
                                              >> 0xfU)) 
                                       | ((2U & (vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_mmr__DOT__u_reg__DOT__u_csr__DOT__u_regch__DOT__bits
                                                 [0x19U] 
                                                 >> 0x10U)) 
                                          | (1U & (
                                                   vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_mmr__DOT__u_reg__DOT__u_csr__DOT__u_regch__DOT__bits
                                                   [0x18U] 
                                                   >> 0x11U)))));
    vlSelf->pcxt_phoenix__DOT__cpu_rst = (1U & (~ ((IData)(vlSelf->pcxt_phoenix__DOT__rstcount) 
                                                   >> 4U)));
    vlSelf->pcxt_phoenix__DOT__cache_dout = vlSelf->pcxt_phoenix__DOT__cache__DOT__ram__DOT__qb;
    vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_mmr__DOT__u_reg__DOT__en_sus 
        = (1U & (vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_mmr__DOT__u_reg__DOT__u_csr__DOT__u_regch__DOT__bits
                 [0x1dU] >> 0x11U));
    vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_mmr__DOT__cenop 
        = vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_mmr__DOT__u_div__DOT__cenop;
    vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_eg__DOT__keyon_last_I 
        = (1U & (vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_eg__DOT__u_konsh__DOT__bits
                 [0U] >> 0x11U));
    vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_op__DOT__op_d 
        = (1U & (vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_op__DOT__u_delay__DOT__bits
                 [4U] >> 2U));
    vlSelf->pcxt_phoenix__DOT__video__DOT__hres = (1U 
                                                   & (IData)(vlSelf->pcxt_phoenix__DOT__video__DOT__mode));
    vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_op__DOT__prev0 
        = ((0x2000000U & (vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_op__DOT__u_csr0__DOT__bits
                          [0x19U] << 0x17U)) | ((0x1000000U 
                                                 & (vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_op__DOT__u_csr0__DOT__bits
                                                    [0x18U] 
                                                    << 0x16U)) 
                                                | ((0x800000U 
                                                    & (vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_op__DOT__u_csr0__DOT__bits
                                                       [0x17U] 
                                                       << 0x15U)) 
                                                   | ((0x400000U 
                                                       & (vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_op__DOT__u_csr0__DOT__bits
                                                          [0x16U] 
                                                          << 0x14U)) 
                                                      | ((0x200000U 
                                                          & (vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_op__DOT__u_csr0__DOT__bits
                                                             [0x15U] 
                                                             << 0x13U)) 
                                                         | ((0x100000U 
                                                             & (vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_op__DOT__u_csr0__DOT__bits
                                                                [0x14U] 
                                                                << 0x12U)) 
                                                            | ((0x80000U 
                                                                & (vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_op__DOT__u_csr0__DOT__bits
                                                                   [0x13U] 
                                                                   << 0x11U)) 
                                                               | ((0x40000U 
                                                                   & (vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_op__DOT__u_csr0__DOT__bits
                                                                      [0x12U] 
                                                                      << 0x10U)) 
                                                                  | ((0x20000U 
                                                                      & (vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_op__DOT__u_csr0__DOT__bits
                                                                         [0x11U] 
                                                                         << 0xfU)) 
                                                                     | ((0x10000U 
                                                                         & (vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_op__DOT__u_csr0__DOT__bits
                                                                            [0x10U] 
                                                                            << 0xeU)) 
                                                                        | ((0x8000U 
                                                                            & (vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_op__DOT__u_csr0__DOT__bits
                                                                               [0xfU] 
                                                                               << 0xdU)) 
                                                                           | ((0x4000U 
                                                                               & (vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_op__DOT__u_csr0__DOT__bits
                                                                                [0xeU] 
                                                                                << 0xcU)) 
                                                                              | ((0x2000U 
                                                                                & (vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_op__DOT__u_csr0__DOT__bits
                                                                                [0xdU] 
                                                                                << 0xbU)) 
                                                                                | ((0x1000U 
                                                                                & (vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_op__DOT__u_csr0__DOT__bits
                                                                                [0xcU] 
                                                                                << 0xaU)) 
                                                                                | ((0x800U 
                                                                                & (vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_op__DOT__u_csr0__DOT__bits
                                                                                [0xbU] 
                                                                                << 9U)) 
                                                                                | ((0x400U 
                                                                                & (vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_op__DOT__u_csr0__DOT__bits
                                                                                [0xaU] 
                                                                                << 8U)) 
                                                                                | ((0x200U 
                                                                                & (vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_op__DOT__u_csr0__DOT__bits
                                                                                [9U] 
                                                                                << 7U)) 
                                                                                | ((0x100U 
                                                                                & (vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_op__DOT__u_csr0__DOT__bits
                                                                                [8U] 
                                                                                << 6U)) 
                                                                                | ((0x80U 
                                                                                & (vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_op__DOT__u_csr0__DOT__bits
                                                                                [7U] 
                                                                                << 5U)) 
                                                                                | ((0x40U 
                                                                                & (vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_op__DOT__u_csr0__DOT__bits
                                                                                [6U] 
                                                                                << 4U)) 
                                                                                | ((0x20U 
                                                                                & (vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_op__DOT__u_csr0__DOT__bits
                                                                                [5U] 
                                                                                << 3U)) 
                                                                                | ((0x10U 
                                                                                & (vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_op__DOT__u_csr0__DOT__bits
                                                                                [4U] 
                                                                                << 2U)) 
                                                                                | ((8U 
                                                                                & (vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_op__DOT__u_csr0__DOT__bits
                                                                                [3U] 
                                                                                << 1U)) 
                                                                                | ((4U 
                                                                                & vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_op__DOT__u_csr0__DOT__bits
                                                                                [2U]) 
                                                                                | ((2U 
                                                                                & (vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_op__DOT__u_csr0__DOT__bits
                                                                                [1U] 
                                                                                >> 1U)) 
                                                                                | (1U 
                                                                                & (vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_op__DOT__u_csr0__DOT__bits
                                                                                [0U] 
                                                                                >> 2U)))))))))))))))))))))))))));
    vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_op__DOT__prev1 
        = ((0x2000000U & (vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_op__DOT__u_csr1__DOT__bits
                          [0x19U] << 0x17U)) | ((0x1000000U 
                                                 & (vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_op__DOT__u_csr1__DOT__bits
                                                    [0x18U] 
                                                    << 0x16U)) 
                                                | ((0x800000U 
                                                    & (vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_op__DOT__u_csr1__DOT__bits
                                                       [0x17U] 
                                                       << 0x15U)) 
                                                   | ((0x400000U 
                                                       & (vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_op__DOT__u_csr1__DOT__bits
                                                          [0x16U] 
                                                          << 0x14U)) 
                                                      | ((0x200000U 
                                                          & (vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_op__DOT__u_csr1__DOT__bits
                                                             [0x15U] 
                                                             << 0x13U)) 
                                                         | ((0x100000U 
                                                             & (vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_op__DOT__u_csr1__DOT__bits
                                                                [0x14U] 
                                                                << 0x12U)) 
                                                            | ((0x80000U 
                                                                & (vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_op__DOT__u_csr1__DOT__bits
                                                                   [0x13U] 
                                                                   << 0x11U)) 
                                                               | ((0x40000U 
                                                                   & (vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_op__DOT__u_csr1__DOT__bits
                                                                      [0x12U] 
                                                                      << 0x10U)) 
                                                                  | ((0x20000U 
                                                                      & (vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_op__DOT__u_csr1__DOT__bits
                                                                         [0x11U] 
                                                                         << 0xfU)) 
                                                                     | ((0x10000U 
                                                                         & (vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_op__DOT__u_csr1__DOT__bits
                                                                            [0x10U] 
                                                                            << 0xeU)) 
                                                                        | ((0x8000U 
                                                                            & (vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_op__DOT__u_csr1__DOT__bits
                                                                               [0xfU] 
                                                                               << 0xdU)) 
                                                                           | ((0x4000U 
                                                                               & (vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_op__DOT__u_csr1__DOT__bits
                                                                                [0xeU] 
                                                                                << 0xcU)) 
                                                                              | ((0x2000U 
                                                                                & (vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_op__DOT__u_csr1__DOT__bits
                                                                                [0xdU] 
                                                                                << 0xbU)) 
                                                                                | ((0x1000U 
                                                                                & (vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_op__DOT__u_csr1__DOT__bits
                                                                                [0xcU] 
                                                                                << 0xaU)) 
                                                                                | ((0x800U 
                                                                                & (vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_op__DOT__u_csr1__DOT__bits
                                                                                [0xbU] 
                                                                                << 9U)) 
                                                                                | ((0x400U 
                                                                                & (vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_op__DOT__u_csr1__DOT__bits
                                                                                [0xaU] 
                                                                                << 8U)) 
                                                                                | ((0x200U 
                                                                                & (vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_op__DOT__u_csr1__DOT__bits
                                                                                [9U] 
                                                                                << 7U)) 
                                                                                | ((0x100U 
                                                                                & (vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_op__DOT__u_csr1__DOT__bits
                                                                                [8U] 
                                                                                << 6U)) 
                                                                                | ((0x80U 
                                                                                & (vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_op__DOT__u_csr1__DOT__bits
                                                                                [7U] 
                                                                                << 5U)) 
                                                                                | ((0x40U 
                                                                                & (vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_op__DOT__u_csr1__DOT__bits
                                                                                [6U] 
                                                                                << 4U)) 
                                                                                | ((0x20U 
                                                                                & (vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_op__DOT__u_csr1__DOT__bits
                                                                                [5U] 
                                                                                << 3U)) 
                                                                                | ((0x10U 
                                                                                & (vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_op__DOT__u_csr1__DOT__bits
                                                                                [4U] 
                                                                                << 2U)) 
                                                                                | ((8U 
                                                                                & (vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_op__DOT__u_csr1__DOT__bits
                                                                                [3U] 
                                                                                << 1U)) 
                                                                                | ((4U 
                                                                                & vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_op__DOT__u_csr1__DOT__bits
                                                                                [2U]) 
                                                                                | ((2U 
                                                                                & (vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_op__DOT__u_csr1__DOT__bits
                                                                                [1U] 
                                                                                >> 1U)) 
                                                                                | (1U 
                                                                                & (vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_op__DOT__u_csr1__DOT__bits
                                                                                [0U] 
                                                                                >> 2U)))))))))))))))))))))))))));
    vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_op__DOT__prev2 
        = ((0x2000000U & (vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_op__DOT__u_csr2__DOT__bits
                          [0x19U] << 0x17U)) | ((0x1000000U 
                                                 & (vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_op__DOT__u_csr2__DOT__bits
                                                    [0x18U] 
                                                    << 0x16U)) 
                                                | ((0x800000U 
                                                    & (vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_op__DOT__u_csr2__DOT__bits
                                                       [0x17U] 
                                                       << 0x15U)) 
                                                   | ((0x400000U 
                                                       & (vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_op__DOT__u_csr2__DOT__bits
                                                          [0x16U] 
                                                          << 0x14U)) 
                                                      | ((0x200000U 
                                                          & (vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_op__DOT__u_csr2__DOT__bits
                                                             [0x15U] 
                                                             << 0x13U)) 
                                                         | ((0x100000U 
                                                             & (vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_op__DOT__u_csr2__DOT__bits
                                                                [0x14U] 
                                                                << 0x12U)) 
                                                            | ((0x80000U 
                                                                & (vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_op__DOT__u_csr2__DOT__bits
                                                                   [0x13U] 
                                                                   << 0x11U)) 
                                                               | ((0x40000U 
                                                                   & (vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_op__DOT__u_csr2__DOT__bits
                                                                      [0x12U] 
                                                                      << 0x10U)) 
                                                                  | ((0x20000U 
                                                                      & (vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_op__DOT__u_csr2__DOT__bits
                                                                         [0x11U] 
                                                                         << 0xfU)) 
                                                                     | ((0x10000U 
                                                                         & (vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_op__DOT__u_csr2__DOT__bits
                                                                            [0x10U] 
                                                                            << 0xeU)) 
                                                                        | ((0x8000U 
                                                                            & (vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_op__DOT__u_csr2__DOT__bits
                                                                               [0xfU] 
                                                                               << 0xdU)) 
                                                                           | ((0x4000U 
                                                                               & (vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_op__DOT__u_csr2__DOT__bits
                                                                                [0xeU] 
                                                                                << 0xcU)) 
                                                                              | ((0x2000U 
                                                                                & (vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_op__DOT__u_csr2__DOT__bits
                                                                                [0xdU] 
                                                                                << 0xbU)) 
                                                                                | ((0x1000U 
                                                                                & (vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_op__DOT__u_csr2__DOT__bits
                                                                                [0xcU] 
                                                                                << 0xaU)) 
                                                                                | ((0x800U 
                                                                                & (vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_op__DOT__u_csr2__DOT__bits
                                                                                [0xbU] 
                                                                                << 9U)) 
                                                                                | ((0x400U 
                                                                                & (vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_op__DOT__u_csr2__DOT__bits
                                                                                [0xaU] 
                                                                                << 8U)) 
                                                                                | ((0x200U 
                                                                                & (vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_op__DOT__u_csr2__DOT__bits
                                                                                [9U] 
                                                                                << 7U)) 
                                                                                | ((0x100U 
                                                                                & (vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_op__DOT__u_csr2__DOT__bits
                                                                                [8U] 
                                                                                << 6U)) 
                                                                                | ((0x80U 
                                                                                & (vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_op__DOT__u_csr2__DOT__bits
                                                                                [7U] 
                                                                                << 5U)) 
                                                                                | ((0x40U 
                                                                                & (vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_op__DOT__u_csr2__DOT__bits
                                                                                [6U] 
                                                                                << 4U)) 
                                                                                | ((0x20U 
                                                                                & (vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_op__DOT__u_csr2__DOT__bits
                                                                                [5U] 
                                                                                << 3U)) 
                                                                                | ((0x10U 
                                                                                & (vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_op__DOT__u_csr2__DOT__bits
                                                                                [4U] 
                                                                                << 2U)) 
                                                                                | ((8U 
                                                                                & (vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_op__DOT__u_csr2__DOT__bits
                                                                                [3U] 
                                                                                << 1U)) 
                                                                                | ((4U 
                                                                                & vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_op__DOT__u_csr2__DOT__bits
                                                                                [2U]) 
                                                                                | ((2U 
                                                                                & (vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_op__DOT__u_csr2__DOT__bits
                                                                                [1U] 
                                                                                >> 1U)) 
                                                                                | (1U 
                                                                                & (vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_op__DOT__u_csr2__DOT__bits
                                                                                [0U] 
                                                                                >> 2U)))))))))))))))))))))))))));
    vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_mmr__DOT__u_reg__DOT__match 
        = ((((IData)(vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_mmr__DOT__u_reg__DOT__group) 
             << 3U) | (IData)(vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_mmr__DOT__u_reg__DOT__subslot)) 
           == (((IData)(vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_mmr__DOT__sel_group) 
                << 3U) | (IData)(vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_mmr__DOT__sel_sub)));
    vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_mmr__DOT__u_reg__DOT__update_op_I 
        = ((~ (IData)(vlSelf->pcxt_phoenix__DOT__opl_wr)) 
           & (((IData)(vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_mmr__DOT__sel_group) 
               == (IData)(vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_mmr__DOT__u_reg__DOT__group)) 
              & ((IData)(vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_mmr__DOT__sel_sub) 
                 == (IData)(vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_mmr__DOT__u_reg__DOT__subslot))));
    vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_op__DOT__group_d 
        = ((2U & (vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_op__DOT__u_delay__DOT__bits
                  [6U] >> 1U)) | (1U & (vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_op__DOT__u_delay__DOT__bits
                                        [5U] >> 2U)));
    vlSelf->pcxt_phoenix__DOT__cache__DOT__st0 = (1U 
                                                  & (~ (IData)(vlSelf->pcxt_phoenix__DOT__cache__DOT__busy)));
    vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_timers__DOT__flag_B 
        = ((IData)(vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_mmr__DOT__flagen_B) 
           & (IData)(vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_timers__DOT__timer_B__DOT__flag));
    vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_timers__DOT__flag_A 
        = ((IData)(vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_mmr__DOT__flagen_A) 
           & (IData)(vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_timers__DOT__timer_A__DOT__flag));
    vlSelf->pcxt_phoenix__DOT__video__DOT__vs = (0x7ffU 
                                                 & ((0x1f4U 
                                                     <= (IData)(vlSelf->pcxt_phoenix__DOT__video__DOT__vc))
                                                     ? 
                                                    ((IData)(vlSelf->pcxt_phoenix__DOT__video__DOT__vc) 
                                                     - (IData)(0x20dU))
                                                     : (IData)(vlSelf->pcxt_phoenix__DOT__video__DOT__vc)));
    vlSelf->pcxt_phoenix__DOT__clk = vlSelf->clk;
    vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_mmr__DOT__ks_II 
        = (1U & (vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_mmr__DOT__u_reg__DOT__u_csr__DOT__u_regch__DOT__bits
                 [0x1cU] >> 0x11U));
    vlSelf->pcxt_phoenix__DOT__video__DOT__gfx = (1U 
                                                  & ((IData)(vlSelf->pcxt_phoenix__DOT__video__DOT__mode) 
                                                     >> 1U));
    vlSelf->pcxt_phoenix__DOT__thr_ok = (0U == (IData)(vlSelf->pcxt_phoenix__DOT__thr_cnt));
    vlSelf->pcxt_phoenix__DOT__spi_busy = (0U != (IData)(vlSelf->pcxt_phoenix__DOT__sd_bits));
    vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_mmr__DOT__u_reg__DOT__chcfg1_out 
        = ((0x20000U & (vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_mmr__DOT__u_reg__DOT__u_group1__DOT__bits
                        [0x11U] << 0xfU)) | ((0x10000U 
                                              & (vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_mmr__DOT__u_reg__DOT__u_group1__DOT__bits
                                                 [0x10U] 
                                                 << 0xeU)) 
                                             | ((0x8000U 
                                                 & (vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_mmr__DOT__u_reg__DOT__u_group1__DOT__bits
                                                    [0xfU] 
                                                    << 0xdU)) 
                                                | ((0x4000U 
                                                    & (vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_mmr__DOT__u_reg__DOT__u_group1__DOT__bits
                                                       [0xeU] 
                                                       << 0xcU)) 
                                                   | ((0x2000U 
                                                       & (vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_mmr__DOT__u_reg__DOT__u_group1__DOT__bits
                                                          [0xdU] 
                                                          << 0xbU)) 
                                                      | ((0x1000U 
                                                          & (vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_mmr__DOT__u_reg__DOT__u_group1__DOT__bits
                                                             [0xcU] 
                                                             << 0xaU)) 
                                                         | ((0x800U 
                                                             & (vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_mmr__DOT__u_reg__DOT__u_group1__DOT__bits
                                                                [0xbU] 
                                                                << 9U)) 
                                                            | ((0x400U 
                                                                & (vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_mmr__DOT__u_reg__DOT__u_group1__DOT__bits
                                                                   [0xaU] 
                                                                   << 8U)) 
                                                               | ((0x200U 
                                                                   & (vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_mmr__DOT__u_reg__DOT__u_group1__DOT__bits
                                                                      [9U] 
                                                                      << 7U)) 
                                                                  | ((0x100U 
                                                                      & (vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_mmr__DOT__u_reg__DOT__u_group1__DOT__bits
                                                                         [8U] 
                                                                         << 6U)) 
                                                                     | ((0x80U 
                                                                         & (vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_mmr__DOT__u_reg__DOT__u_group1__DOT__bits
                                                                            [7U] 
                                                                            << 5U)) 
                                                                        | ((0x40U 
                                                                            & (vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_mmr__DOT__u_reg__DOT__u_group1__DOT__bits
                                                                               [6U] 
                                                                               << 4U)) 
                                                                           | ((0x20U 
                                                                               & (vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_mmr__DOT__u_reg__DOT__u_group1__DOT__bits
                                                                                [5U] 
                                                                                << 3U)) 
                                                                              | ((0x10U 
                                                                                & (vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_mmr__DOT__u_reg__DOT__u_group1__DOT__bits
                                                                                [4U] 
                                                                                << 2U)) 
                                                                                | ((8U 
                                                                                & (vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_mmr__DOT__u_reg__DOT__u_group1__DOT__bits
                                                                                [3U] 
                                                                                << 1U)) 
                                                                                | ((4U 
                                                                                & vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_mmr__DOT__u_reg__DOT__u_group1__DOT__bits
                                                                                [2U]) 
                                                                                | ((2U 
                                                                                & (vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_mmr__DOT__u_reg__DOT__u_group1__DOT__bits
                                                                                [1U] 
                                                                                >> 1U)) 
                                                                                | (1U 
                                                                                & (vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_mmr__DOT__u_reg__DOT__u_group1__DOT__bits
                                                                                [0U] 
                                                                                >> 2U)))))))))))))))))));
    vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_mmr__DOT__u_reg__DOT__chcfg2_out 
        = ((0x20000U & (vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_mmr__DOT__u_reg__DOT__u_group2__DOT__bits
                        [0x11U] << 0xfU)) | ((0x10000U 
                                              & (vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_mmr__DOT__u_reg__DOT__u_group2__DOT__bits
                                                 [0x10U] 
                                                 << 0xeU)) 
                                             | ((0x8000U 
                                                 & (vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_mmr__DOT__u_reg__DOT__u_group2__DOT__bits
                                                    [0xfU] 
                                                    << 0xdU)) 
                                                | ((0x4000U 
                                                    & (vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_mmr__DOT__u_reg__DOT__u_group2__DOT__bits
                                                       [0xeU] 
                                                       << 0xcU)) 
                                                   | ((0x2000U 
                                                       & (vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_mmr__DOT__u_reg__DOT__u_group2__DOT__bits
                                                          [0xdU] 
                                                          << 0xbU)) 
                                                      | ((0x1000U 
                                                          & (vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_mmr__DOT__u_reg__DOT__u_group2__DOT__bits
                                                             [0xcU] 
                                                             << 0xaU)) 
                                                         | ((0x800U 
                                                             & (vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_mmr__DOT__u_reg__DOT__u_group2__DOT__bits
                                                                [0xbU] 
                                                                << 9U)) 
                                                            | ((0x400U 
                                                                & (vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_mmr__DOT__u_reg__DOT__u_group2__DOT__bits
                                                                   [0xaU] 
                                                                   << 8U)) 
                                                               | ((0x200U 
                                                                   & (vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_mmr__DOT__u_reg__DOT__u_group2__DOT__bits
                                                                      [9U] 
                                                                      << 7U)) 
                                                                  | ((0x100U 
                                                                      & (vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_mmr__DOT__u_reg__DOT__u_group2__DOT__bits
                                                                         [8U] 
                                                                         << 6U)) 
                                                                     | ((0x80U 
                                                                         & (vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_mmr__DOT__u_reg__DOT__u_group2__DOT__bits
                                                                            [7U] 
                                                                            << 5U)) 
                                                                        | ((0x40U 
                                                                            & (vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_mmr__DOT__u_reg__DOT__u_group2__DOT__bits
                                                                               [6U] 
                                                                               << 4U)) 
                                                                           | ((0x20U 
                                                                               & (vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_mmr__DOT__u_reg__DOT__u_group2__DOT__bits
                                                                                [5U] 
                                                                                << 3U)) 
                                                                              | ((0x10U 
                                                                                & (vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_mmr__DOT__u_reg__DOT__u_group2__DOT__bits
                                                                                [4U] 
                                                                                << 2U)) 
                                                                                | ((8U 
                                                                                & (vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_mmr__DOT__u_reg__DOT__u_group2__DOT__bits
                                                                                [3U] 
                                                                                << 1U)) 
                                                                                | ((4U 
                                                                                & vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_mmr__DOT__u_reg__DOT__u_group2__DOT__bits
                                                                                [2U]) 
                                                                                | ((2U 
                                                                                & (vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_mmr__DOT__u_reg__DOT__u_group2__DOT__bits
                                                                                [1U] 
                                                                                >> 1U)) 
                                                                                | (1U 
                                                                                & (vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_mmr__DOT__u_reg__DOT__u_group2__DOT__bits
                                                                                [0U] 
                                                                                >> 2U)))))))))))))))))));
    vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_mmr__DOT__u_reg__DOT__chcfg0_out 
        = ((0x20000U & (vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_mmr__DOT__u_reg__DOT__u_group0__DOT__bits
                        [0x11U] << 0xfU)) | ((0x10000U 
                                              & (vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_mmr__DOT__u_reg__DOT__u_group0__DOT__bits
                                                 [0x10U] 
                                                 << 0xeU)) 
                                             | ((0x8000U 
                                                 & (vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_mmr__DOT__u_reg__DOT__u_group0__DOT__bits
                                                    [0xfU] 
                                                    << 0xdU)) 
                                                | ((0x4000U 
                                                    & (vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_mmr__DOT__u_reg__DOT__u_group0__DOT__bits
                                                       [0xeU] 
                                                       << 0xcU)) 
                                                   | ((0x2000U 
                                                       & (vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_mmr__DOT__u_reg__DOT__u_group0__DOT__bits
                                                          [0xdU] 
                                                          << 0xbU)) 
                                                      | ((0x1000U 
                                                          & (vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_mmr__DOT__u_reg__DOT__u_group0__DOT__bits
                                                             [0xcU] 
                                                             << 0xaU)) 
                                                         | ((0x800U 
                                                             & (vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_mmr__DOT__u_reg__DOT__u_group0__DOT__bits
                                                                [0xbU] 
                                                                << 9U)) 
                                                            | ((0x400U 
                                                                & (vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_mmr__DOT__u_reg__DOT__u_group0__DOT__bits
                                                                   [0xaU] 
                                                                   << 8U)) 
                                                               | ((0x200U 
                                                                   & (vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_mmr__DOT__u_reg__DOT__u_group0__DOT__bits
                                                                      [9U] 
                                                                      << 7U)) 
                                                                  | ((0x100U 
                                                                      & (vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_mmr__DOT__u_reg__DOT__u_group0__DOT__bits
                                                                         [8U] 
                                                                         << 6U)) 
                                                                     | ((0x80U 
                                                                         & (vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_mmr__DOT__u_reg__DOT__u_group0__DOT__bits
                                                                            [7U] 
                                                                            << 5U)) 
                                                                        | ((0x40U 
                                                                            & (vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_mmr__DOT__u_reg__DOT__u_group0__DOT__bits
                                                                               [6U] 
                                                                               << 4U)) 
                                                                           | ((0x20U 
                                                                               & (vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_mmr__DOT__u_reg__DOT__u_group0__DOT__bits
                                                                                [5U] 
                                                                                << 3U)) 
                                                                              | ((0x10U 
                                                                                & (vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_mmr__DOT__u_reg__DOT__u_group0__DOT__bits
                                                                                [4U] 
                                                                                << 2U)) 
                                                                                | ((8U 
                                                                                & (vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_mmr__DOT__u_reg__DOT__u_group0__DOT__bits
                                                                                [3U] 
                                                                                << 1U)) 
                                                                                | ((4U 
                                                                                & vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_mmr__DOT__u_reg__DOT__u_group0__DOT__bits
                                                                                [2U]) 
                                                                                | ((2U 
                                                                                & (vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_mmr__DOT__u_reg__DOT__u_group0__DOT__bits
                                                                                [1U] 
                                                                                >> 1U)) 
                                                                                | (1U 
                                                                                & (vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_mmr__DOT__u_reg__DOT__u_group0__DOT__bits
                                                                                [0U] 
                                                                                >> 2U)))))))))))))))))));
    vlSelf->pcxt_phoenix__DOT__video__DOT__m13 = (1U 
                                                  & (IData)(vlSelf->pcxt_phoenix__DOT__video__DOT__mcga));
    vlSelf->pcxt_phoenix__DOT__PORT_ADDR = ((8U & vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__FETCH
                                             [0U]) ? (IData)(vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__REGS__DOT__DX)
                                             : vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__FETCH
                                            [1U]);
    vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__NULLSEG = 0U;
    vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__BIU__DOT__qnofull 
        = (0xdU > (IData)(vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__BIU__DOT__qsize));
    vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__SI 
        = vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__REGS__DOT__SI;
    vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__DI 
        = vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__REGS__DOT__DI;
    vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__SP 
        = vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__REGS__DOT__SP;
    vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__BX 
        = vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__REGS__DOT__BX;
    vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__TMP16 
        = vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__REGS__DOT__TMP16;
    pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT____VdfgTmp_h2c652285__0 
        = (1U & VL_REDXOR_16((0x110U & (IData)(vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__REGS__DOT__FLG))));
    vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__AX 
        = vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__REGS__DOT__AX;
    vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__NRORCXLE1 
        = (1U & (~ (((IData)(vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__CPUStatus) 
                     >> 4U) & (0U != (0x7fffU & ((IData)(vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__REGS__DOT__CX) 
                                                 >> 1U))))));
    vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT____Vcellinp__ALU16__FETCH23 
        = ((vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__FETCH
            [3U] << 8U) | vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__FETCH
           [2U]);
    vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__CXZ 
        = (((IData)((0U != (0x7fffU & ((IData)(vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__REGS__DOT__CX) 
                                       >> 1U)))) << 1U) 
           | (1U & (IData)(vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__REGS__DOT__CX)));
    vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__PUSH_SP = 0U;
    vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__IDIV 
        = (1U & ((vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__FETCH
                  [0U] >> 1U) & (vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__FETCH
                                 [1U] >> 3U)));
    vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__FLAGS 
        = (2U | ((0xfc0U & ((IData)(vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__REGS__DOT__FLG) 
                            << 3U)) | ((0x10U & ((IData)(vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__REGS__DOT__FLG) 
                                                 << 2U)) 
                                       | ((4U & ((IData)(vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__REGS__DOT__FLG) 
                                                 << 1U)) 
                                          | (1U & (IData)(vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__REGS__DOT__FLG))))));
    vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__RM 
        = (7U & vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__FETCH
           [1U]);
    vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__DIVEND 
        = (1U & ((1U & vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__FETCH
                  [0U]) ? ((IData)(vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__STAGE) 
                           >> 6U) : ((IData)(vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__STAGE) 
                                     >> 5U)));
    vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__MOD 
        = (3U & (vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__FETCH
                 [1U] >> 6U));
    vlSelf->pcxt_phoenix__DOT__mem__DOT__sram_din = vlSelf->pcxt_phoenix__DOT__sram_din;
    vlSelf->pcxt_phoenix__DOT__pit__DOT__counter2__DOT__gate 
        = vlSelf->pcxt_phoenix__DOT__pit__DOT__gate2;
    vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__cs_n 
        = vlSelf->pcxt_phoenix__DOT__opl2__DOT__cs_n;
    vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__wr_n 
        = vlSelf->pcxt_phoenix__DOT__opl2__DOT__wr_n;
    vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_mmr__DOT__u_reg__DOT__u_csr__DOT__din 
        = vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_mmr__DOT__u_reg__DOT__din;
    vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_mmr__DOT__u_reg__DOT__u_csr__DOT__up_mult 
        = vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_mmr__DOT__u_reg__DOT__up_mult;
    vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_mmr__DOT__u_reg__DOT__u_csr__DOT__up_ksl_tl 
        = vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_mmr__DOT__u_reg__DOT__up_ksl_tl;
    vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_mmr__DOT__u_reg__DOT__u_csr__DOT__up_ar_dr 
        = vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_mmr__DOT__u_reg__DOT__up_ar_dr;
    vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_mmr__DOT__u_reg__DOT__u_csr__DOT__up_sl_rr 
        = vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_mmr__DOT__u_reg__DOT__up_sl_rr;
    vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_mmr__DOT__u_reg__DOT__u_csr__DOT__up_wav 
        = vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_mmr__DOT__u_reg__DOT__up_wav;
    vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_pg__DOT__u_comb__DOT__u_sum__DOT__phinc_pure 
        = vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_pg__DOT__u_comb__DOT__phinc_in;
    vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_pg__DOT__u_comb__DOT__u_rhy__DOT__hh 
        = vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_pg__DOT__u_comb__DOT__hh;
    vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_pg__DOT__u_comb__DOT__u_rhy__DOT__rm_xor 
        = vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_pg__DOT__u_comb__DOT__rm_xor;
    vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_eg__DOT__u_comb__DOT__u_step__DOT__attack 
        = vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_eg__DOT__u_comb__DOT__step_attack;
    vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_eg__DOT__u_comb__DOT__u_step__DOT__base_rate 
        = vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_eg__DOT__u_comb__DOT__step_rate_in;
    vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_eg__DOT__u_comb__DOT__u_pure__DOT__attack 
        = vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_eg__DOT__u_comb__DOT__pure_attack;
    vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_eg__DOT__u_comb__DOT__u_pure__DOT__step 
        = vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_eg__DOT__u_comb__DOT__pure_step;
    vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_eg__DOT__u_comb__DOT__u_pure__DOT__rate 
        = vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_eg__DOT__u_comb__DOT__pure_rate;
    vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_eg__DOT__u_comb__DOT__u_pure__DOT__eg_in 
        = vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_eg__DOT__u_comb__DOT__pure_eg_in;
    vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_eg__DOT__u_comb__DOT__u_pure__DOT__sum_up 
        = vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_eg__DOT__u_comb__DOT__sum_up_in;
    vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_eg__DOT__u_comb__DOT__u_final__DOT__keycode 
        = vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_eg__DOT__u_comb__DOT__final_keycode;
    vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_eg__DOT__u_comb__DOT__u_final__DOT__eg_pure_in 
        = vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_eg__DOT__u_comb__DOT__final_eg_in;
    vlSelf->pcxt_phoenix__DOT__sram_addr = vlSelf->sram_addr;
    vlSelf->pcxt_phoenix__DOT__sram_dout = vlSelf->sram_dout;
    vlSelf->pcxt_phoenix__DOT__sram_doe = vlSelf->sram_doe;
    vlSelf->pcxt_phoenix__DOT__sram_we_n = vlSelf->sram_we_n;
    vlSelf->pcxt_phoenix__DOT__sram_oe_n = vlSelf->sram_oe_n;
    vlSelf->pcxt_phoenix__DOT__led = vlSelf->led;
    vlSelf->pcxt_phoenix__DOT__sd_mosi = vlSelf->sd_mosi;
    vlSelf->pcxt_phoenix__DOT__vid_r = vlSelf->vid_r;
    vlSelf->pcxt_phoenix__DOT__vid_g = vlSelf->vid_g;
    vlSelf->pcxt_phoenix__DOT__vid_b = vlSelf->vid_b;
    vlSelf->pcxt_phoenix__DOT__vid_hsync_n = vlSelf->vid_hsync_n;
    vlSelf->pcxt_phoenix__DOT__vid_vsync_n = vlSelf->vid_vsync_n;
    vlSelf->pcxt_phoenix__DOT__vid_blank = vlSelf->vid_blank;
    vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__REGS__DOT__CS 
        = vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__CS;
    vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_timers__DOT__flagen_A 
        = vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__flagen_A;
    vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_timers__DOT__flagen_B 
        = vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__flagen_B;
    vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_pg__DOT__rhy_en 
        = vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__rhy_en;
    vlSelf->pcxt_phoenix__DOT__mem__DOT__c_req = vlSelf->pcxt_phoenix__DOT__c_req;
    vlSelf->pcxt_phoenix__DOT__cache__DOT__c_ack = vlSelf->pcxt_phoenix__DOT__c_ack;
    vlSelf->pcxt_phoenix__DOT__mem__DOT__c_flush = vlSelf->pcxt_phoenix__DOT__c_flush;
    vlSelf->pcxt_phoenix__DOT__mem__DOT__c_flush_line 
        = vlSelf->pcxt_phoenix__DOT__c_flush_line;
    vlSelf->pcxt_phoenix__DOT__mem__DOT__c_fill_line 
        = vlSelf->pcxt_phoenix__DOT__c_fill_line;
    vlSelf->pcxt_phoenix__DOT__mem__DOT__c_blk = vlSelf->pcxt_phoenix__DOT__c_blk;
    vlSelf->pcxt_phoenix__DOT__mem__DOT__v_req = vlSelf->pcxt_phoenix__DOT__v_req;
    vlSelf->pcxt_phoenix__DOT__video__DOT__v_ack = vlSelf->pcxt_phoenix__DOT__v_ack;
    vlSelf->pcxt_phoenix__DOT__mem__DOT__v_base = vlSelf->pcxt_phoenix__DOT__v_base;
    vlSelf->pcxt_phoenix__DOT__mem__DOT__v_off = vlSelf->pcxt_phoenix__DOT__v_off;
    vlSelf->pcxt_phoenix__DOT__mem__DOT__v_mask = vlSelf->pcxt_phoenix__DOT__v_mask;
    vlSelf->pcxt_phoenix__DOT__mem__DOT__v_len = vlSelf->pcxt_phoenix__DOT__v_len;
    vlSelf->pcxt_phoenix__DOT__mem__DOT__v_half = vlSelf->pcxt_phoenix__DOT__v_half;
    vlSelf->pcxt_phoenix__DOT__video__DOT__lb_waddr 
        = vlSelf->pcxt_phoenix__DOT__lb_addr;
    vlSelf->pcxt_phoenix__DOT__video__DOT__lb_we = vlSelf->pcxt_phoenix__DOT__lb_we;
    vlSelf->pcxt_phoenix__DOT__video__DOT__lb_wdata 
        = vlSelf->pcxt_phoenix__DOT__lb_din;
    vlSelf->pcxt_phoenix__DOT__kbc__DOT__Keyboard__DOT__data_out 
        = vlSelf->pcxt_phoenix__DOT__kbc__DOT__kb_data;
    vlSelf->pcxt_phoenix__DOT__video__DOT__reset = vlSelf->pcxt_phoenix__DOT__sys_reset;
    vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_eg__DOT__u_egcnt__DOT__cen 
        = vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_eg__DOT____Vcellinp__u_egcnt__cen;
    vlSelf->pcxt_phoenix__DOT__kbc__DOT__ps2_clk_i 
        = vlSelf->pcxt_phoenix__DOT__ps2_clk_i;
    vlSelf->pcxt_phoenix__DOT__kbc__DOT__ps2_data_i 
        = vlSelf->pcxt_phoenix__DOT__ps2_data_i;
    vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__din 
        = vlSelf->pcxt_phoenix__DOT__opl2__DOT__din;
    vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__addr 
        = vlSelf->pcxt_phoenix__DOT__opl2__DOT__addr;
    vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__LOCK 
        = vlSelf->pcxt_phoenix__DOT__LOCK;
    vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__LOCK 
        = vlSelf->pcxt_phoenix__DOT__LOCK;
    vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__NMI = vlSelf->pcxt_phoenix__DOT__nmi;
    vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_mmr__DOT__write 
        = vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__write;
    vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_op__DOT__group 
        = vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_mmr__DOT__group;
    vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__group 
        = vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_mmr__DOT__group;
    vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_op__DOT__op 
        = vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_mmr__DOT__op;
    vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__op 
        = vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_mmr__DOT__op;
    vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__INTR 
        = vlSelf->pcxt_phoenix__DOT__INT;
    vlSelf->pcxt_phoenix__DOT__cache__DOT__ca_we = vlSelf->pcxt_phoenix__DOT__ca_we;
    vlSelf->pcxt_phoenix__DOT__cache__DOT__ca_din = vlSelf->pcxt_phoenix__DOT__ca_din;
    vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_timers__DOT__load_A 
        = vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__load_A;
    vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_timers__DOT__load_B 
        = vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__load_B;
    vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_timers__DOT__clr_flag_A 
        = vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__clr_flag_A;
    vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_timers__DOT__clr_flag_B 
        = vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__clr_flag_B;
    vlSelf->pcxt_phoenix__DOT__kbc__DOT__kb_shift = 
        ((~ (IData)(vlSelf->pcxt_phoenix__DOT__kbc__DOT__Keyboard__DOT__data_in_ready)) 
         & (((IData)(vlSelf->pcxt_phoenix__DOT__kbc__DOT__cnt100us) 
             >> 7U) & (IData)(vlSelf->pcxt_phoenix__DOT__kbc__DOT__Keyboard__DOT__ps2_clk_fall)));
    vlSelf->pcxt_phoenix__DOT__video__DOT__cga_len 
        = ((0xc8U < (IData)(vlSelf->pcxt_phoenix__DOT__video__DOT__r1x2))
            ? 0xc8U : (IData)(vlSelf->pcxt_phoenix__DOT__video__DOT__r1x2));
    vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__cen 
        = vlSelf->pcxt_phoenix__DOT__opl2__DOT__cen;
    vlSelf->pcxt_phoenix__DOT__ps2_clk_low = vlSelf->ps2_clk_low;
    vlSelf->pcxt_phoenix__DOT__kbc__DOT__ps2_clk_low 
        = vlSelf->ps2_clk_low;
    vlSelf->pcxt_phoenix__DOT__kbc__DOT__Keyboard__DOT__ps2_clk_low 
        = vlSelf->ps2_clk_low;
    vlSelf->pcxt_phoenix__DOT__ps2_data_low = vlSelf->ps2_data_low;
    vlSelf->pcxt_phoenix__DOT__kbc__DOT__ps2_data_low 
        = vlSelf->ps2_data_low;
    vlSelf->pcxt_phoenix__DOT__kbc__DOT__Keyboard__DOT__ps2_data_low 
        = vlSelf->ps2_data_low;
    vlSelf->pcxt_phoenix__DOT__opl2__DOT__snd = vlSelf->pcxt_phoenix__DOT__opl_snd;
    vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__snd 
        = vlSelf->pcxt_phoenix__DOT__opl_snd;
    vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_acc__DOT__snd 
        = vlSelf->pcxt_phoenix__DOT__opl_snd;
    vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_eg__DOT__keycode_II 
        = vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__keycode_II;
    vlSelf->pcxt_phoenix__DOT__mem__DOT__ca_dout = vlSelf->pcxt_phoenix__DOT__ca_dout;
    vlSelf->pcxt_phoenix__DOT__cache__DOT__ca_dout 
        = vlSelf->pcxt_phoenix__DOT__ca_dout;
    vlSelf->pcxt_phoenix__DOT__cache__DOT__ram__DOT__douta 
        = vlSelf->pcxt_phoenix__DOT__ca_dout;
    vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_timers__DOT__timer_A__DOT__init 
        = vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__value_A;
    vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_timers__DOT__value_A 
        = vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__value_A;
    vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_timers__DOT__timer_B__DOT__init 
        = vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__value_B;
    vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_timers__DOT__value_B 
        = vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__value_B;
    vlSelf->pcxt_phoenix__DOT__cache__DOT__fblk = (
                                                   (((0U 
                                                      == 
                                                      (7U 
                                                       & (vlSelf->pcxt_phoenix__DOT__cache__DOT__cache4 
                                                          >> 1U))) 
                                                     | ((0U 
                                                         == 
                                                         (7U 
                                                          & (vlSelf->pcxt_phoenix__DOT__cache__DOT__cache5 
                                                             >> 1U))) 
                                                        | (IData)(pcxt_phoenix__DOT__cache__DOT____VdfgTmp_hda1712ab__0))) 
                                                    << 2U) 
                                                   | ((((0U 
                                                         == 
                                                         (7U 
                                                          & (vlSelf->pcxt_phoenix__DOT__cache__DOT__cache2 
                                                             >> 1U))) 
                                                        | ((0U 
                                                            == 
                                                            (7U 
                                                             & (vlSelf->pcxt_phoenix__DOT__cache__DOT__cache3 
                                                                >> 1U))) 
                                                           | (IData)(pcxt_phoenix__DOT__cache__DOT____VdfgTmp_hda1712ab__0))) 
                                                       << 1U) 
                                                      | ((0U 
                                                          == 
                                                          (7U 
                                                           & (vlSelf->pcxt_phoenix__DOT__cache__DOT__cache1 
                                                              >> 1U))) 
                                                         | ((0U 
                                                             == 
                                                             (7U 
                                                              & (vlSelf->pcxt_phoenix__DOT__cache__DOT__cache3 
                                                                 >> 1U))) 
                                                            | ((0U 
                                                                == 
                                                                (7U 
                                                                 & (vlSelf->pcxt_phoenix__DOT__cache__DOT__cache5 
                                                                    >> 1U))) 
                                                               | (0U 
                                                                  == 
                                                                  (7U 
                                                                   & (vlSelf->pcxt_phoenix__DOT__cache__DOT__cache7 
                                                                      >> 1U))))))));
    vlSelf->pcxt_phoenix__DOT__mem__DOT__ca_addr = vlSelf->pcxt_phoenix__DOT__ca_addr;
    vlSelf->pcxt_phoenix__DOT__cache__DOT__ca_addr 
        = vlSelf->pcxt_phoenix__DOT__ca_addr;
    vlSelf->pcxt_phoenix__DOT__mem__DOT__clk = vlSelf->pcxt_phoenix__DOT__mclk;
    vlSelf->pcxt_phoenix__DOT__video__DOT__mclk = vlSelf->pcxt_phoenix__DOT__mclk;
    vlSelf->pcxt_phoenix__DOT__cache__DOT__mclk = vlSelf->pcxt_phoenix__DOT__mclk;
    vlSelf->pcxt_phoenix__DOT__kbc__DOT__I_MOUSE = vlSelf->pcxt_phoenix__DOT__I_MOUSE;
    vlSelf->pcxt_phoenix__DOT__kbc__DOT__I_KB = vlSelf->pcxt_phoenix__DOT__I_KB;
    vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_op__DOT__eg_atten_II 
        = vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__eg_V;
    vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_op__DOT__subtresult 
        = (0x7ffU & ((IData)(vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__eg_V) 
                     + (0x3ffU & ((IData)(vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_op__DOT__logsin_II) 
                                  >> 2U))));
    vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_op__DOT__level_II 
        = (0xfffU & (((0xffcU & ((IData)(vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_op__DOT__subtresult) 
                                 << 2U)) | (3U & (IData)(vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_op__DOT__logsin_II))) 
                     | (- (IData)((1U & ((IData)(vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_op__DOT__subtresult) 
                                         >> 0xaU))))));
    if (vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_op__DOT__nullify_II) {
        vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_op__DOT__level_II = 0xfffU;
    }
    if ((1U & (~ ((((((((0U == (IData)(vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__ICODE1)) 
                        | (1U == (IData)(vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__ICODE1))) 
                       | (2U == (IData)(vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__ICODE1))) 
                      | (3U == (IData)(vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__ICODE1))) 
                     | (4U == (IData)(vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__ICODE1))) 
                    | (5U == (IData)(vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__ICODE1))) 
                   | (6U == (IData)(vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__ICODE1))) 
                  | (7U == (IData)(vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__ICODE1)))))) {
        if ((1U & (~ ((((((((8U == (IData)(vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__ICODE1)) 
                            | (9U == (IData)(vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__ICODE1))) 
                           | (0xaU == (IData)(vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__ICODE1))) 
                          | (0xbU == (IData)(vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__ICODE1))) 
                         | (0xcU == (IData)(vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__ICODE1))) 
                        | (0xdU == (IData)(vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__ICODE1))) 
                       | (0xeU == (IData)(vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__ICODE1))) 
                      | (0xfU == (IData)(vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__ICODE1)))))) {
            if ((1U & (~ ((((((((0x10U == (IData)(vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__ICODE1)) 
                                | (0x11U == (IData)(vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__ICODE1))) 
                               | (0x12U == (IData)(vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__ICODE1))) 
                              | (0x13U == (IData)(vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__ICODE1))) 
                             | (0x14U == (IData)(vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__ICODE1))) 
                            | (0x15U == (IData)(vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__ICODE1))) 
                           | (0x16U == (IData)(vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__ICODE1))) 
                          | (0x17U == (IData)(vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__ICODE1)))))) {
                if ((1U & (~ ((((((((0x18U == (IData)(vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__ICODE1)) 
                                    | (0x19U == (IData)(vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__ICODE1))) 
                                   | (0x1aU == (IData)(vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__ICODE1))) 
                                  | (0x1bU == (IData)(vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__ICODE1))) 
                                 | (0x1cU == (IData)(vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__ICODE1))) 
                                | (0x1dU == (IData)(vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__ICODE1))) 
                               | (0x1eU == (IData)(vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__ICODE1))) 
                              | (0x1fU == (IData)(vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__ICODE1)))))) {
                    if (((((((((0x20U == (IData)(vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__ICODE1)) 
                               | (0x21U == (IData)(vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__ICODE1))) 
                              | (0x22U == (IData)(vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__ICODE1))) 
                             | (0x23U == (IData)(vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__ICODE1))) 
                            | (0x24U == (IData)(vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__ICODE1))) 
                           | (0x25U == (IData)(vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__ICODE1))) 
                          | (0x26U == (IData)(vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__ICODE1))) 
                         | (0x27U == (IData)(vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__ICODE1)))) {
                        if ((0x20U == (IData)(vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__ICODE1))) {
                            if ((1U & (IData)(vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__STAGE))) {
                                vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__REPINT = 1U;
                            }
                        } else if ((0x21U == (IData)(vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__ICODE1))) {
                            if ((0U != (3U & (IData)(vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__STAGE)))) {
                                if ((1U != (3U & (IData)(vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__STAGE)))) {
                                    if ((2U == (3U 
                                                & (IData)(vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__STAGE)))) {
                                        vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__REPINT = 1U;
                                    }
                                }
                            }
                        } else if ((0x22U == (IData)(vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__ICODE1))) {
                            if ((1U & (IData)(vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__STAGE))) {
                                vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__REPINT = 1U;
                            }
                        } else if ((0x23U == (IData)(vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__ICODE1))) {
                            if ((1U & (IData)(vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__STAGE))) {
                                vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__REPINT = 1U;
                            }
                        } else if ((0x24U == (IData)(vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__ICODE1))) {
                            vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__REPINT = 1U;
                        } else if ((0x25U == (IData)(vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__ICODE1))) {
                            if ((1U & (IData)(vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__STAGE))) {
                                vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__REPINT = 1U;
                            }
                        } else if ((0x26U == (IData)(vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__ICODE1))) {
                            if ((1U & (IData)(vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__STAGE))) {
                                vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__REPINT = 1U;
                            }
                        }
                    }
                    if ((1U & (~ ((((((((0x20U == (IData)(vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__ICODE1)) 
                                        | (0x21U == (IData)(vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__ICODE1))) 
                                       | (0x22U == (IData)(vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__ICODE1))) 
                                      | (0x23U == (IData)(vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__ICODE1))) 
                                     | (0x24U == (IData)(vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__ICODE1))) 
                                    | (0x25U == (IData)(vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__ICODE1))) 
                                   | (0x26U == (IData)(vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__ICODE1))) 
                                  | (0x27U == (IData)(vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__ICODE1)))))) {
                        if ((1U & (~ ((((((((0x28U 
                                             == (IData)(vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__ICODE1)) 
                                            | (0x29U 
                                               == (IData)(vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__ICODE1))) 
                                           | (0x2aU 
                                              == (IData)(vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__ICODE1))) 
                                          | (0x2bU 
                                             == (IData)(vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__ICODE1))) 
                                         | (0x2cU == (IData)(vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__ICODE1))) 
                                        | (0x2dU == (IData)(vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__ICODE1))) 
                                       | (0x2eU == (IData)(vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__ICODE1))) 
                                      | (0x2fU == (IData)(vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__ICODE1)))))) {
                            if (((((((((0x30U == (IData)(vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__ICODE1)) 
                                       | (0x31U == (IData)(vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__ICODE1))) 
                                      | (0x32U == (IData)(vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__ICODE1))) 
                                     | (0x33U == (IData)(vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__ICODE1))) 
                                    | (0x34U == (IData)(vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__ICODE1))) 
                                   | (0x35U == (IData)(vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__ICODE1))) 
                                  | (0x36U == (IData)(vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__ICODE1))) 
                                 | (0x37U == (IData)(vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__ICODE1)))) {
                                if ((0x30U != (IData)(vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__ICODE1))) {
                                    if ((0x31U != (IData)(vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__ICODE1))) {
                                        if ((0x32U 
                                             != (IData)(vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__ICODE1))) {
                                            if ((0x33U 
                                                 == (IData)(vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__ICODE1))) {
                                                vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__HALT = 1U;
                                            }
                                        }
                                    }
                                }
                            }
                        }
                    }
                }
                if (((((((((0x18U == (IData)(vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__ICODE1)) 
                           | (0x19U == (IData)(vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__ICODE1))) 
                          | (0x1aU == (IData)(vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__ICODE1))) 
                         | (0x1bU == (IData)(vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__ICODE1))) 
                        | (0x1cU == (IData)(vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__ICODE1))) 
                       | (0x1dU == (IData)(vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__ICODE1))) 
                      | (0x1eU == (IData)(vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__ICODE1))) 
                     | (0x1fU == (IData)(vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__ICODE1)))) {
                    if ((0x18U != (IData)(vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__ICODE1))) {
                        if ((0x19U != (IData)(vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__ICODE1))) {
                            if ((0x1aU != (IData)(vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__ICODE1))) {
                                if ((0x1bU == (IData)(vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__ICODE1))) {
                                    if ((0x20U & vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__FETCH
                                         [1U])) {
                                        if ((0x10U 
                                             & vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__FETCH
                                             [1U])) {
                                            vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__IRQL = 0U;
                                        }
                                    }
                                }
                            }
                        }
                    }
                } else if ((1U & (~ ((((((((0x20U == (IData)(vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__ICODE1)) 
                                           | (0x21U 
                                              == (IData)(vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__ICODE1))) 
                                          | (0x22U 
                                             == (IData)(vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__ICODE1))) 
                                         | (0x23U == (IData)(vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__ICODE1))) 
                                        | (0x24U == (IData)(vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__ICODE1))) 
                                       | (0x25U == (IData)(vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__ICODE1))) 
                                      | (0x26U == (IData)(vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__ICODE1))) 
                                     | (0x27U == (IData)(vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__ICODE1)))))) {
                    if ((1U & (~ ((((((((0x28U == (IData)(vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__ICODE1)) 
                                        | (0x29U == (IData)(vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__ICODE1))) 
                                       | (0x2aU == (IData)(vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__ICODE1))) 
                                      | (0x2bU == (IData)(vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__ICODE1))) 
                                     | (0x2cU == (IData)(vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__ICODE1))) 
                                    | (0x2dU == (IData)(vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__ICODE1))) 
                                   | (0x2eU == (IData)(vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__ICODE1))) 
                                  | (0x2fU == (IData)(vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__ICODE1)))))) {
                        if (((((((((0x30U == (IData)(vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__ICODE1)) 
                                   | (0x31U == (IData)(vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__ICODE1))) 
                                  | (0x32U == (IData)(vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__ICODE1))) 
                                 | (0x33U == (IData)(vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__ICODE1))) 
                                | (0x34U == (IData)(vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__ICODE1))) 
                               | (0x35U == (IData)(vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__ICODE1))) 
                              | (0x36U == (IData)(vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__ICODE1))) 
                             | (0x37U == (IData)(vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__ICODE1)))) {
                            if ((0x30U != (IData)(vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__ICODE1))) {
                                if ((0x31U == (IData)(vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__ICODE1))) {
                                    vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__IRQL 
                                        = ((2U & vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__FETCH
                                            [0U]) ? 4U
                                            : (3U & 
                                               (~ vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__FETCH
                                                [0U])));
                                } else if ((0x32U == (IData)(vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__ICODE1))) {
                                    if ((2U & (IData)(vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__STAGE))) {
                                        vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__IRQL = 5U;
                                    } else if ((1U 
                                                & (IData)(vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__STAGE))) {
                                        vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__IRQL = 5U;
                                    }
                                } else if ((0x33U != (IData)(vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__ICODE1))) {
                                    if ((0x34U != (IData)(vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__ICODE1))) {
                                        if ((0x35U 
                                             == (IData)(vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__ICODE1))) {
                                            vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__IRQL = 0U;
                                        }
                                    }
                                }
                            }
                        } else if ((0x1bU == (0x1fU 
                                              & (vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__FETCH
                                                 [0U] 
                                                 >> 3U)))) {
                            vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__IRQL = 7U;
                        }
                    }
                }
            }
        }
    }
    vlSelf->pcxt_phoenix__DOT__HALT = vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__HALT;
    vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_timers__DOT__overflow_A 
        = vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_timers__DOT__timer_A__DOT__overflow;
    vlSelf->pcxt_phoenix__DOT__pit__DOT__out0 = vlSelf->pcxt_phoenix__DOT__timer_int;
    vlSelf->pcxt_phoenix__DOT__pit__DOT__counter0__DOT__out 
        = vlSelf->pcxt_phoenix__DOT__timer_int;
    vlSelf->pcxt_phoenix__DOT____Vcellinp__pic__I = 
        (((IData)(vlSelf->pcxt_phoenix__DOT__I_MOUSE) 
          << 3U) | (((IData)(vlSelf->pcxt_phoenix__DOT__rtc_end) 
                     << 2U) | (((IData)(vlSelf->pcxt_phoenix__DOT__I_KB) 
                                << 1U) | (IData)(vlSelf->pcxt_phoenix__DOT__timer_int))));
    vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_acc__DOT__op_result 
        = vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__op_result;
    vlSelf->pcxt_phoenix__DOT__cache__DOT__dirty = 0U;
    if ((IData)((0U != (IData)(vlSelf->pcxt_phoenix__DOT__cache__DOT__free)))) {
        vlSelf->pcxt_phoenix__DOT__cache__DOT__dirty 
            = (1U & ((1U & (IData)(vlSelf->pcxt_phoenix__DOT__cache__DOT__free))
                      ? vlSelf->pcxt_phoenix__DOT__cache__DOT__cache0
                      : ((2U & (IData)(vlSelf->pcxt_phoenix__DOT__cache__DOT__free))
                          ? vlSelf->pcxt_phoenix__DOT__cache__DOT__cache1
                          : ((4U & (IData)(vlSelf->pcxt_phoenix__DOT__cache__DOT__free))
                              ? vlSelf->pcxt_phoenix__DOT__cache__DOT__cache2
                              : ((8U & (IData)(vlSelf->pcxt_phoenix__DOT__cache__DOT__free))
                                  ? vlSelf->pcxt_phoenix__DOT__cache__DOT__cache3
                                  : ((0x10U & (IData)(vlSelf->pcxt_phoenix__DOT__cache__DOT__free))
                                      ? vlSelf->pcxt_phoenix__DOT__cache__DOT__cache4
                                      : ((0x20U & (IData)(vlSelf->pcxt_phoenix__DOT__cache__DOT__free))
                                          ? vlSelf->pcxt_phoenix__DOT__cache__DOT__cache5
                                          : ((0x40U 
                                              & (IData)(vlSelf->pcxt_phoenix__DOT__cache__DOT__free))
                                              ? vlSelf->pcxt_phoenix__DOT__cache__DOT__cache6
                                              : vlSelf->pcxt_phoenix__DOT__cache__DOT__cache7))))))));
    }
    vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_op__DOT__pg_phase_I 
        = vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_pg__DOT__phase_IV;
    vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__phase_IV 
        = vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_pg__DOT__phase_IV;
    vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_pg__DOT__u_pad__DOT__drop 
        = vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_pg__DOT__phase_IV;
    vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_lfo__DOT__slot 
        = vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_mmr__DOT__slot;
    vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_pg__DOT__slot 
        = vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_mmr__DOT__slot;
    vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__slot 
        = vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_mmr__DOT__slot;
    vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_lfo__DOT__am_inc 
        = (((vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_mmr__DOT__slot 
             | (IData)(vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_lfo__DOT__am_dir)) 
            & (IData)(vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_lfo__DOT__am_step)) 
           & (IData)(vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_lfo__DOT__am_incen));
    vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_lfo__DOT__am_bit 
        = (3U & (((1U & (IData)(vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_lfo__DOT__am_cnt)) 
                  + (IData)(vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_lfo__DOT__am_inc)) 
                 + ((IData)(vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_lfo__DOT__am_carry) 
                    & (IData)(vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_lfo__DOT__am_incen))));
    vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_eg__DOT__u_cntsh__DOT__drop 
        = vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_eg__DOT__cnt_in_II;
    vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_eg__DOT__u_comb__DOT__cnt_in 
        = vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_eg__DOT__cnt_in_II;
    vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_eg__DOT__u_comb__DOT__u_pure__DOT__eg_pre_fastar 
        = (0x3ffU & ((IData)(vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_eg__DOT__sum_in_III)
                      ? ((IData)(vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_eg__DOT__attack_III)
                          ? ((0x400U & (IData)(vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_eg__DOT__u_comb__DOT__u_pure__DOT__ar_result))
                              ? 0U : (IData)(vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_eg__DOT__u_comb__DOT__u_pure__DOT__ar_result))
                          : ((0x400U & (IData)(vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_eg__DOT__u_comb__DOT__u_pure__DOT__dr_result))
                              ? 0x3ffU : (IData)(vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_eg__DOT__u_comb__DOT__u_pure__DOT__dr_result)))
                      : (IData)(vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_eg__DOT__eg_in_III)));
    vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_eg__DOT__u_comb__DOT__u_pure__DOT__eg_pure 
        = (((IData)(vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_eg__DOT__attack_III) 
            & (0x1fU == (IData)(vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_eg__DOT__rate_in_III)))
            ? 0U : (IData)(vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_eg__DOT__u_comb__DOT__u_pure__DOT__eg_pre_fastar));
    vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_pg__DOT__u_comb__DOT__hh_en 
        = vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_pg__DOT__hh_en;
    vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_pg__DOT__u_comb__DOT__sd_en 
        = vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_pg__DOT__sd_en;
    vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_pg__DOT__noise 
        = vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_pg__DOT__u_noise__DOT__noise;
    vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_pg__DOT__u_comb__DOT__noise 
        = vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_pg__DOT__u_noise__DOT__noise;
    vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_acc__DOT__op 
        = vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_op__DOT__op_out;
    vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__op_out 
        = vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_op__DOT__op_out;
    vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_acc__DOT__con 
        = vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_op__DOT__con_out;
    vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__con_out 
        = vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_op__DOT__con_out;
    vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_op__DOT__u_condly__DOT__drop 
        = (((IData)(vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_op__DOT__op_out) 
            << 1U) | (IData)(vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_op__DOT__con_out));
    vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_acc__DOT__sum_en 
        = ((IData)(vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_op__DOT__con_out) 
           | (IData)(vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_op__DOT__op_out));
    vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_eg__DOT__ams_IV 
        = vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__am_dep;
    vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_eg__DOT__lfo_mod 
        = vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__trem;
    vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__arate_I 
        = vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_mmr__DOT__arate_I;
    vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_mmr__DOT__u_reg__DOT__arate_I 
        = vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_mmr__DOT__arate_I;
    vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_eg__DOT__arate_I 
        = vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_mmr__DOT__arate_I;
    vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_pg__DOT__vib_dep 
        = vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__vib_dep;
    vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_eg__DOT__u_fnumsh__DOT__drop 
        = vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_eg__DOT__fnum_IV;
    vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_eg__DOT__u_comb__DOT__fnum 
        = vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_eg__DOT__fnum_IV;
    vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_eg__DOT__u_blocksh__DOT__drop 
        = vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_eg__DOT__block_IV;
    vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_eg__DOT__u_comb__DOT__block 
        = vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_eg__DOT__block_IV;
    vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__vib_cnt 
        = vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_lfo__DOT__vib_cnt;
    vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_pg__DOT__vib_cnt 
        = vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_lfo__DOT__vib_cnt;
    vlSelf->pcxt_phoenix__DOT__pic__DOT__IRQ = ((~ (IData)(vlSelf->pcxt_phoenix__DOT__pic__DOT__IMR)) 
                                                & (IData)(vlSelf->pcxt_phoenix__DOT__pic__DOT__IRR));
    vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_eg__DOT__u_egsh__DOT__drop 
        = vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_eg__DOT__eg_in_I;
    vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_eg__DOT__u_comb__DOT__eg_in 
        = vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_eg__DOT__eg_in_I;
    vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_eg__DOT__u_egstate__DOT__drop 
        = vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_eg__DOT__state_in_I;
    vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_eg__DOT__u_comb__DOT__state_in 
        = vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_eg__DOT__state_in_I;
    vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__ksl_IV 
        = vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_mmr__DOT__ksl_IV;
    vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_mmr__DOT__u_reg__DOT__ksl_IV 
        = vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_mmr__DOT__ksl_IV;
    vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_eg__DOT__ksl_IV 
        = vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_mmr__DOT__ksl_IV;
    vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_eg__DOT__u_comb__DOT__u_final__DOT__ksl_base 
        = (0xffU & (vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_eg__DOT__u_comb__DOT__u_final__DOT__ksl_lut
                    [vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_eg__DOT__fnum_IV] 
                    - (0x78U & (((IData)(8U) - (IData)(vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_eg__DOT__block_IV)) 
                                << 3U))));
    vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_eg__DOT__u_comb__DOT__u_final__DOT__ksl_dB 
        = ((IData)((((IData)(vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_eg__DOT__u_comb__DOT__u_final__DOT__ksl_base) 
                     >> 7U) | (0U == (IData)(vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_mmr__DOT__ksl_IV))))
            ? 0U : (0x1ffU & ((0x1fcU & ((IData)(vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_eg__DOT__u_comb__DOT__u_final__DOT__ksl_base) 
                                         << 2U)) >> 
                              (3U & (~ (IData)(vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_mmr__DOT__ksl_IV))))));
    vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_eg__DOT__u_comb__DOT__eg_cnt 
        = vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_eg__DOT__eg_cnt;
    vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_mmr__DOT__wavsel_I 
        = ((IData)(vlSelf->__VdfgTmp_h1a01134a__0) 
           & (- (IData)((IData)(vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_mmr__DOT__wave_mode))));
    vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__sl_I 
        = vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_mmr__DOT__sl_I;
    vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_mmr__DOT__u_reg__DOT__sl_I 
        = vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_mmr__DOT__sl_I;
    vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_eg__DOT__sl_I 
        = vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_mmr__DOT__sl_I;
    vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_eg__DOT__u_comb__DOT__u_ctrl__DOT__sustain 
        = (((IData)((0xfU == (IData)(vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_mmr__DOT__sl_I))) 
            << 4U) | (IData)(vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_mmr__DOT__sl_I));
    vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_pg__DOT__pg_rst_II 
        = vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__pg_rst_II;
    vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_pg__DOT__u_phsh__DOT__drop 
        = vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_pg__DOT__phase_drop;
    vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_pg__DOT__u_comb__DOT__phase_in 
        = vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_pg__DOT__phase_drop;
    vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__drate_I 
        = vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_mmr__DOT__drate_I;
    vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_mmr__DOT__u_reg__DOT__drate_I 
        = vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_mmr__DOT__drate_I;
    vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_eg__DOT__drate_I 
        = vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_mmr__DOT__drate_I;
    vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__tl_IV 
        = vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_mmr__DOT__tl_IV;
    vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_mmr__DOT__u_reg__DOT__tl_IV 
        = vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_mmr__DOT__tl_IV;
    vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_eg__DOT__tl_IV 
        = vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_mmr__DOT__tl_IV;
    if ((1U & (~ ((((((((0U == (IData)(vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__ICODE1)) 
                        | (1U == (IData)(vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__ICODE1))) 
                       | (2U == (IData)(vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__ICODE1))) 
                      | (3U == (IData)(vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__ICODE1))) 
                     | (4U == (IData)(vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__ICODE1))) 
                    | (5U == (IData)(vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__ICODE1))) 
                   | (6U == (IData)(vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__ICODE1))) 
                  | (7U == (IData)(vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__ICODE1)))))) {
        if ((1U & (~ ((((((((8U == (IData)(vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__ICODE1)) 
                            | (9U == (IData)(vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__ICODE1))) 
                           | (0xaU == (IData)(vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__ICODE1))) 
                          | (0xbU == (IData)(vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__ICODE1))) 
                         | (0xcU == (IData)(vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__ICODE1))) 
                        | (0xdU == (IData)(vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__ICODE1))) 
                       | (0xeU == (IData)(vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__ICODE1))) 
                      | (0xfU == (IData)(vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__ICODE1)))))) {
            if ((1U & (~ ((((((((0x10U == (IData)(vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__ICODE1)) 
                                | (0x11U == (IData)(vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__ICODE1))) 
                               | (0x12U == (IData)(vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__ICODE1))) 
                              | (0x13U == (IData)(vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__ICODE1))) 
                             | (0x14U == (IData)(vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__ICODE1))) 
                            | (0x15U == (IData)(vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__ICODE1))) 
                           | (0x16U == (IData)(vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__ICODE1))) 
                          | (0x17U == (IData)(vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__ICODE1)))))) {
                if ((1U & (~ ((((((((0x18U == (IData)(vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__ICODE1)) 
                                    | (0x19U == (IData)(vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__ICODE1))) 
                                   | (0x1aU == (IData)(vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__ICODE1))) 
                                  | (0x1bU == (IData)(vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__ICODE1))) 
                                 | (0x1cU == (IData)(vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__ICODE1))) 
                                | (0x1dU == (IData)(vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__ICODE1))) 
                               | (0x1eU == (IData)(vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__ICODE1))) 
                              | (0x1fU == (IData)(vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__ICODE1)))))) {
                    if ((1U & (~ ((((((((0x20U == (IData)(vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__ICODE1)) 
                                        | (0x21U == (IData)(vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__ICODE1))) 
                                       | (0x22U == (IData)(vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__ICODE1))) 
                                      | (0x23U == (IData)(vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__ICODE1))) 
                                     | (0x24U == (IData)(vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__ICODE1))) 
                                    | (0x25U == (IData)(vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__ICODE1))) 
                                   | (0x26U == (IData)(vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__ICODE1))) 
                                  | (0x27U == (IData)(vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__ICODE1)))))) {
                        if ((1U & (~ ((((((((0x28U 
                                             == (IData)(vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__ICODE1)) 
                                            | (0x29U 
                                               == (IData)(vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__ICODE1))) 
                                           | (0x2aU 
                                              == (IData)(vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__ICODE1))) 
                                          | (0x2bU 
                                             == (IData)(vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__ICODE1))) 
                                         | (0x2cU == (IData)(vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__ICODE1))) 
                                        | (0x2dU == (IData)(vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__ICODE1))) 
                                       | (0x2eU == (IData)(vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__ICODE1))) 
                                      | (0x2fU == (IData)(vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__ICODE1)))))) {
                            if (((((((((0x30U == (IData)(vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__ICODE1)) 
                                       | (0x31U == (IData)(vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__ICODE1))) 
                                      | (0x32U == (IData)(vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__ICODE1))) 
                                     | (0x33U == (IData)(vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__ICODE1))) 
                                    | (0x34U == (IData)(vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__ICODE1))) 
                                   | (0x35U == (IData)(vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__ICODE1))) 
                                  | (0x36U == (IData)(vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__ICODE1))) 
                                 | (0x37U == (IData)(vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__ICODE1)))) {
                                if ((0x30U != (IData)(vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__ICODE1))) {
                                    if ((0x31U != (IData)(vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__ICODE1))) {
                                        if ((0x32U 
                                             != (IData)(vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__ICODE1))) {
                                            if ((0x33U 
                                                 != (IData)(vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__ICODE1))) {
                                                if (
                                                    (0x34U 
                                                     != (IData)(vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__ICODE1))) {
                                                    if (
                                                        (0x35U 
                                                         != (IData)(vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__ICODE1))) {
                                                        if (
                                                            (0x36U 
                                                             == (IData)(vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__ICODE1))) {
                                                            if (
                                                                (8U 
                                                                 & (IData)(vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__STAGE))) {
                                                                if (
                                                                    (1U 
                                                                     & (~ 
                                                                        vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__FETCH
                                                                        [5U]))) {
                                                                    if (
                                                                        (8U 
                                                                         == 
                                                                         ((8U 
                                                                           & (vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__FETCH
                                                                              [5U] 
                                                                              << 2U)) 
                                                                          | (7U 
                                                                             & (IData)(vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__STAGE))))) {
                                                                        vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__INTA = 1U;
                                                                    }
                                                                }
                                                            }
                                                        }
                                                    }
                                                }
                                            }
                                        }
                                    }
                                }
                            }
                        }
                    }
                }
            }
        }
    }
    vlSelf->pcxt_phoenix__DOT__INTA = vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__INTA;
    vlSelf->pcxt_phoenix__DOT__pit__DOT__counter0__DOT__dout 
        = vlSelf->pcxt_phoenix__DOT__pit__DOT__dout0;
    vlSelf->pcxt_phoenix__DOT__pit__DOT__counter2__DOT__dout 
        = vlSelf->pcxt_phoenix__DOT__pit__DOT__dout2;
    vlSelf->pcxt_phoenix__DOT__pit__DOT__out2 = vlSelf->pcxt_phoenix__DOT__timer_spk;
    vlSelf->pcxt_phoenix__DOT__pit__DOT__counter2__DOT__out 
        = vlSelf->pcxt_phoenix__DOT__timer_spk;
    vlSelf->pcxt_phoenix__DOT__spk = (((IData)(vlSelf->pcxt_phoenix__DOT__timer_spk) 
                                       & ((IData)(vlSelf->pcxt_phoenix__DOT__speaker_on) 
                                          >> 1U)) ? 0x2ee0U
                                       : 0x3d120U);
    vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__rrate_I 
        = vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_mmr__DOT__rrate_I;
    vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_mmr__DOT__u_reg__DOT__rrate_I 
        = vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_mmr__DOT__rrate_I;
    vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_eg__DOT__rrate_I 
        = vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_mmr__DOT__rrate_I;
    vlSelf->__VdfgTmp_h3f8d458c__0 = ((0x80U & (vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_mmr__DOT__u_reg__DOT__u_csr__DOT__u_regch__DOT__bits
                                                [7U] 
                                                >> 0xaU)) 
                                      | ((0x40U & (
                                                   vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_mmr__DOT__u_reg__DOT__u_csr__DOT__u_regch__DOT__bits
                                                   [6U] 
                                                   >> 0xbU)) 
                                         | ((0x20U 
                                             & (vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_mmr__DOT__u_reg__DOT__u_csr__DOT__u_regch__DOT__bits
                                                [5U] 
                                                >> 0xcU)) 
                                            | ((0x10U 
                                                & (vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_mmr__DOT__u_reg__DOT__u_csr__DOT__u_regch__DOT__bits
                                                   [4U] 
                                                   >> 0xdU)) 
                                               | (IData)(vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_mmr__DOT__rrate_I)))));
    vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__amen_IV 
        = vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_mmr__DOT__amen_IV;
    vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_mmr__DOT__u_reg__DOT__amen_IV 
        = vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_mmr__DOT__amen_IV;
    vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_eg__DOT__amsen_IV 
        = vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_mmr__DOT__amen_IV;
    vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_op__DOT__zero 
        = vlSelf->pcxt_phoenix__DOT__opl2__DOT__sample;
    vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__sample 
        = vlSelf->pcxt_phoenix__DOT__opl2__DOT__sample;
    vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__zero 
        = vlSelf->pcxt_phoenix__DOT__opl2__DOT__sample;
    vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_mmr__DOT__zero 
        = vlSelf->pcxt_phoenix__DOT__opl2__DOT__sample;
    vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_mmr__DOT__u_reg__DOT__zero 
        = vlSelf->pcxt_phoenix__DOT__opl2__DOT__sample;
    vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_eg__DOT__zero 
        = vlSelf->pcxt_phoenix__DOT__opl2__DOT__sample;
    vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_acc__DOT__zero 
        = vlSelf->pcxt_phoenix__DOT__opl2__DOT__sample;
    vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_timers__DOT__zero 
        = vlSelf->pcxt_phoenix__DOT__opl2__DOT__sample;
    vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_pg__DOT__tc_en 
        = ((IData)(vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_mmr__DOT__rhy_en) 
           & (IData)(vlSelf->pcxt_phoenix__DOT__opl2__DOT__sample));
    vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__viben_I 
        = vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_mmr__DOT__viben_I;
    vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_mmr__DOT__u_reg__DOT__viben_I 
        = vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_mmr__DOT__viben_I;
    vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_pg__DOT__viben_I 
        = vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_mmr__DOT__viben_I;
    vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__mul_II 
        = vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_mmr__DOT__mul_II;
    vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_mmr__DOT__u_reg__DOT__mul_II 
        = vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_mmr__DOT__mul_II;
    vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_pg__DOT__mul_II 
        = vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_mmr__DOT__mul_II;
    vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_pg__DOT__u_comb__DOT__u_sum__DOT__phinc_mul 
        = (0x3fffffU & (vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_pg__DOT__phinc_II 
                        * vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_pg__DOT__u_comb__DOT__u_sum__DOT__factor
                        [vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_mmr__DOT__mul_II]));
    vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_pg__DOT__u_comb__DOT__u_sum__DOT__phase_out 
        = ((IData)(vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__pg_rst_II)
            ? 0U : (0x7ffffU & (vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_pg__DOT__phase_drop 
                                + (0x7ffffU & (vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_pg__DOT__u_comb__DOT__u_sum__DOT__phinc_mul 
                                               >> 1U)))));
    vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_pg__DOT__u_comb__DOT__u_sum__DOT__phase_op 
        = (0x3ffU & (vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_pg__DOT__u_comb__DOT__u_sum__DOT__phase_out 
                     >> 9U));
    vlSelf->pcxt_phoenix__DOT__pic__DOT__RST = vlSelf->pcxt_phoenix__DOT__cpu_rst;
    vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__RST = vlSelf->pcxt_phoenix__DOT__cpu_rst;
    vlSelf->pcxt_phoenix__DOT__opl2__DOT__rst = vlSelf->pcxt_phoenix__DOT__cpu_rst;
    vlSelf->pcxt_phoenix__DOT__cache__DOT__dout = vlSelf->pcxt_phoenix__DOT__cache_dout;
    vlSelf->pcxt_phoenix__DOT__cache__DOT__ram__DOT__doutb 
        = vlSelf->pcxt_phoenix__DOT__cache_dout;
    vlSelf->pcxt_phoenix__DOT__CPU_DIN = ((0U == (IData)(vlSelf->pcxt_phoenix__DOT__dsrc))
                                           ? vlSelf->pcxt_phoenix__DOT__cache_dout
                                           : ((1U == (IData)(vlSelf->pcxt_phoenix__DOT__dsrc))
                                               ? vlSelf->pcxt_phoenix__DOT__u_data
                                               : ((2U 
                                                   == (IData)(vlSelf->pcxt_phoenix__DOT__dsrc))
                                                   ? vlSelf->pcxt_phoenix__DOT__bios_q
                                                   : 0xffffffffU)));
    vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_mmr__DOT__en_sus_I 
        = ((~ (IData)(vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_mmr__DOT__u_reg__DOT__rhy_oen)) 
           & (IData)(vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_mmr__DOT__u_reg__DOT__en_sus));
    vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_lfo__DOT__cenop 
        = vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_mmr__DOT__cenop;
    vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__cenop 
        = vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_mmr__DOT__cenop;
    vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_acc__DOT__cenop 
        = vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_mmr__DOT__cenop;
    vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_timers__DOT__cenop 
        = vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_mmr__DOT__cenop;
    vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_pg__DOT__cenop 
        = vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_mmr__DOT__cenop;
    vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_mmr__DOT__u_reg__DOT__cen 
        = vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_mmr__DOT__cenop;
    vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_eg__DOT__cenop 
        = vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_mmr__DOT__cenop;
    vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_op__DOT__cenop 
        = vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_mmr__DOT__cenop;
    vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_eg__DOT__u_konsh__DOT__drop 
        = vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_eg__DOT__keyon_last_I;
    vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_op__DOT____Vcellinp__u_condly__din 
        = (((IData)(vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_op__DOT__op_d) 
            << 1U) | (IData)(vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_op__DOT__con_I_d));
    vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_op__DOT__ctrl_dly 
        = ((0x100U & (vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_op__DOT__u_delay__DOT__bits
                      [8U] << 6U)) | ((0x80U & (vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_op__DOT__u_delay__DOT__bits
                                                [7U] 
                                                << 5U)) 
                                      | ((0x40U & (
                                                   vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_op__DOT__u_delay__DOT__bits
                                                   [6U] 
                                                   << 4U)) 
                                         | ((0x20U 
                                             & (vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_op__DOT__u_delay__DOT__bits
                                                [5U] 
                                                << 3U)) 
                                            | (((IData)(vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_op__DOT__op_d) 
                                                << 4U) 
                                               | (((IData)(vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_op__DOT__con_I_d) 
                                                   << 3U) 
                                                  | (IData)(vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_op__DOT__fb_I_d)))))));
    vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_op__DOT__u_csr0__DOT__drop 
        = vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_op__DOT__prev0;
    vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_op__DOT__u_csr1__DOT__drop 
        = vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_op__DOT__prev1;
    vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_op__DOT__u_csr2__DOT__drop 
        = vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_op__DOT__prev2;
    vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_mmr__DOT__u_reg__DOT__up_fnumlo_ch 
        = ((IData)(vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_mmr__DOT__up_fnumlo) 
           & (IData)(vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_mmr__DOT__u_reg__DOT__match));
    vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_mmr__DOT__u_reg__DOT__up_fnumhi_ch 
        = ((IData)(vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_mmr__DOT__up_fnumhi) 
           & (IData)(vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_mmr__DOT__u_reg__DOT__match));
    vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_mmr__DOT__u_reg__DOT__up_fbcon_ch 
        = ((IData)(vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_mmr__DOT__up_fbcon) 
           & (IData)(vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_mmr__DOT__u_reg__DOT__match));
    vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_mmr__DOT__u_reg__DOT__u_csr__DOT__update_op_I 
        = vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_mmr__DOT__u_reg__DOT__update_op_I;
    vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_mmr__DOT__u_reg__DOT__u_csr__DOT__up_wav_I 
        = ((IData)(vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_mmr__DOT__up_wav) 
           & (IData)(vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_mmr__DOT__u_reg__DOT__update_op_I));
    vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_mmr__DOT__u_reg__DOT__u_csr__DOT__up_mult_I 
        = ((IData)(vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_mmr__DOT__up_mult) 
           & (IData)(vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_mmr__DOT__u_reg__DOT__update_op_I));
    vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_mmr__DOT__u_reg__DOT__u_csr__DOT__up_ar_dr_op 
        = ((IData)(vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_mmr__DOT__up_ar_dr) 
           & (IData)(vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_mmr__DOT__u_reg__DOT__update_op_I));
    vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_mmr__DOT__u_reg__DOT__u_csr__DOT__up_sl_rr_op 
        = ((IData)(vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_mmr__DOT__up_sl_rr) 
           & (IData)(vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_mmr__DOT__u_reg__DOT__update_op_I));
    vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_op__DOT__prev1_din 
        = (((IData)(vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_op__DOT__op_d) 
            & (1U == (IData)(vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_op__DOT__group_d)))
            ? ((0x3ffe000U & (vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_op__DOT__prev1 
                              << 0xdU)) | (IData)(vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_op__DOT__op_result))
            : vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_op__DOT__prev1);
    vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_op__DOT__prev0_din 
        = (((IData)(vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_op__DOT__op_d) 
            & (0U == (IData)(vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_op__DOT__group_d)))
            ? ((0x3ffe000U & (vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_op__DOT__prev0 
                              << 0xdU)) | (IData)(vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_op__DOT__op_result))
            : vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_op__DOT__prev0);
    vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_op__DOT__prev2_din 
        = (((IData)(vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_op__DOT__op_d) 
            & (2U == (IData)(vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_op__DOT__group_d)))
            ? ((0x3ffe000U & (vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_op__DOT__prev2 
                              << 0xdU)) | (IData)(vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_op__DOT__op_result))
            : vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_op__DOT__prev2);
    vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_op__DOT__prev 
        = ((1U == (IData)(vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_op__DOT__group_d))
            ? vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_op__DOT__prev1
            : ((2U == (IData)(vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_op__DOT__group_d))
                ? vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_op__DOT__prev2
                : vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_op__DOT__prev0));
    vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__flag_B 
        = vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_timers__DOT__flag_B;
    vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_mmr__DOT__flag_A 
        = vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_timers__DOT__flag_A;
    vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__flag_A 
        = vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_timers__DOT__flag_A;
    __VdfgTmp_h0433c9c8__0 = ((IData)(vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_timers__DOT__flag_A) 
                              | (IData)(vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_timers__DOT__flag_B));
    vlSelf->pcxt_phoenix__DOT__video__DOT__vd = (0x7ffU 
                                                 & ((IData)(vlSelf->pcxt_phoenix__DOT__video__DOT__vs) 
                                                    - (IData)(vlSelf->pcxt_phoenix__DOT__video__DOT__top)));
    vlSelf->pcxt_phoenix__DOT__pic__DOT__clk = vlSelf->pcxt_phoenix__DOT__clk;
    vlSelf->pcxt_phoenix__DOT__pit__DOT__CLK_25 = vlSelf->pcxt_phoenix__DOT__clk;
    vlSelf->pcxt_phoenix__DOT__video__DOT__clk = vlSelf->pcxt_phoenix__DOT__clk;
    vlSelf->pcxt_phoenix__DOT__cache__DOT__clk = vlSelf->pcxt_phoenix__DOT__clk;
    vlSelf->pcxt_phoenix__DOT__kbc__DOT__clk = vlSelf->pcxt_phoenix__DOT__clk;
    vlSelf->pcxt_phoenix__DOT__pit__DOT__clk = vlSelf->pcxt_phoenix__DOT__clk;
    vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__CLK = vlSelf->pcxt_phoenix__DOT__clk;
    vlSelf->pcxt_phoenix__DOT__opl2__DOT__clk = vlSelf->pcxt_phoenix__DOT__clk;
    vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__ksr_II 
        = vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_mmr__DOT__ks_II;
    vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_mmr__DOT__u_reg__DOT__ks_II 
        = vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_mmr__DOT__ks_II;
    vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_eg__DOT__ksr_II 
        = vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_mmr__DOT__ks_II;
    pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_eg__DOT__u_comb__DOT__u_step__DOT____VdfgTmp_h244329c8__0 
        = (0x7fU & (((IData)(vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_eg__DOT__base_rate_II) 
                     << 1U) + ((IData)(vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_mmr__DOT__ks_II)
                                ? (IData)(vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_pg__DOT__keycode_II)
                                : (3U & ((IData)(vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_pg__DOT__keycode_II) 
                                         >> 2U)))));
    vlSelf->pcxt_phoenix__DOT__video__DOT__tandy = 
        (((IData)(vlSelf->pcxt_phoenix__DOT__video__DOT__mode) 
          >> 6U) & (IData)(vlSelf->pcxt_phoenix__DOT__video__DOT__gfx));
    vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_mmr__DOT__u_reg__DOT__u_group1__DOT__drop 
        = vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_mmr__DOT__u_reg__DOT__chcfg1_out;
    vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_mmr__DOT__u_reg__DOT__u_group2__DOT__drop 
        = vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_mmr__DOT__u_reg__DOT__chcfg2_out;
    vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_mmr__DOT__u_reg__DOT__u_group0__DOT__drop 
        = vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_mmr__DOT__u_reg__DOT__chcfg0_out;
    vlSelf->pcxt_phoenix__DOT__video__DOT__m11 = ((~ (IData)(vlSelf->pcxt_phoenix__DOT__video__DOT__m13)) 
                                                  & ((IData)(vlSelf->pcxt_phoenix__DOT__video__DOT__mcga) 
                                                     >> 1U));
    vlSelf->pcxt_phoenix__DOT__kbc__DOT__cmd = (1U 
                                                & ((IData)(vlSelf->pcxt_phoenix__DOT__PORT_ADDR) 
                                                   >> 2U));
    vlSelf->pcxt_phoenix__DOT__pic__DOT__A = (1U & 
                                              ((IData)(vlSelf->pcxt_phoenix__DOT__PORT_ADDR) 
                                               >> 0U));
    vlSelf->pcxt_phoenix__DOT__pic__DOT__slave = (1U 
                                                  & ((IData)(vlSelf->pcxt_phoenix__DOT__PORT_ADDR) 
                                                     >> 7U));
    vlSelf->pcxt_phoenix__DOT__pit__DOT__addr = (3U 
                                                 & ((IData)(vlSelf->pcxt_phoenix__DOT__PORT_ADDR) 
                                                    >> 0U));
    vlSelf->pcxt_phoenix__DOT__video__DOT__io_addr 
        = vlSelf->pcxt_phoenix__DOT__PORT_ADDR;
    vlSelf->pcxt_phoenix__DOT__RTC_OE = (0x70U == (IData)(vlSelf->pcxt_phoenix__DOT__PORT_ADDR));
    vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__PORT_ADDR 
        = vlSelf->pcxt_phoenix__DOT__PORT_ADDR;
    vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__PORT_ADDR 
        = vlSelf->pcxt_phoenix__DOT__PORT_ADDR;
    vlSelf->pcxt_phoenix__DOT__pit__DOT__a2 = (2U == 
                                               (3U 
                                                & (IData)(vlSelf->pcxt_phoenix__DOT__PORT_ADDR)));
    vlSelf->pcxt_phoenix__DOT__pit__DOT__a3 = (3U == 
                                               (3U 
                                                & (IData)(vlSelf->pcxt_phoenix__DOT__PORT_ADDR)));
    vlSelf->pcxt_phoenix__DOT__SPEAKER_OE = (0x61U 
                                             == (IData)(vlSelf->pcxt_phoenix__DOT__PORT_ADDR));
    vlSelf->pcxt_phoenix__DOT__MEMSIZE_OE = (0x98U 
                                             == (IData)(vlSelf->pcxt_phoenix__DOT__PORT_ADDR));
    vlSelf->pcxt_phoenix__DOT__adlib_port = (0x1c4U 
                                             == (0x7fffU 
                                                 & ((IData)(vlSelf->pcxt_phoenix__DOT__PORT_ADDR) 
                                                    >> 1U)));
    vlSelf->pcxt_phoenix__DOT__KB_OE = (IData)(((0x60U 
                                                 == 
                                                 (0xfff0U 
                                                  & (IData)(vlSelf->pcxt_phoenix__DOT__PORT_ADDR))) 
                                                & (0U 
                                                   == 
                                                   ((4U 
                                                     & ((IData)(vlSelf->pcxt_phoenix__DOT__PORT_ADDR) 
                                                        >> 1U)) 
                                                    | (3U 
                                                       & (IData)(vlSelf->pcxt_phoenix__DOT__PORT_ADDR))))));
    vlSelf->pcxt_phoenix__DOT__PIC_OE = (IData)((0x20U 
                                                 == 
                                                 (0xff7eU 
                                                  & (IData)(vlSelf->pcxt_phoenix__DOT__PORT_ADDR))));
    vlSelf->pcxt_phoenix__DOT__SPEED_OE = (0x97U == (IData)(vlSelf->pcxt_phoenix__DOT__PORT_ADDR));
    vlSelf->pcxt_phoenix__DOT__KB_DOUT = ((4U & (IData)(vlSelf->pcxt_phoenix__DOT__PORT_ADDR))
                                           ? (0x14U 
                                              | (((IData)(vlSelf->pcxt_phoenix__DOT__kbc__DOT__MOBF) 
                                                  << 5U) 
                                                 | (((IData)(vlSelf->pcxt_phoenix__DOT__kbc__DOT__wcfg) 
                                                     << 3U) 
                                                    | (((IData)(vlSelf->pcxt_phoenix__DOT__kbc__DOT__IBF) 
                                                        << 1U) 
                                                       | ((IData)(vlSelf->pcxt_phoenix__DOT__kbc__DOT__OBF) 
                                                          | ((IData)(vlSelf->pcxt_phoenix__DOT__kbc__DOT__MOBF) 
                                                             | (IData)(vlSelf->pcxt_phoenix__DOT__kbc__DOT__ctl_outb)))))))
                                           : ((IData)(vlSelf->pcxt_phoenix__DOT__kbc__DOT__ctl_outb)
                                               ? ((0x30U 
                                                   & ((IData)(vlSelf->pcxt_phoenix__DOT__kbc__DOT__cmdbyte) 
                                                      << 2U)) 
                                                  | (3U 
                                                     & (IData)(vlSelf->pcxt_phoenix__DOT__kbc__DOT__cmdbyte)))
                                               : (IData)(vlSelf->pcxt_phoenix__DOT__kbc__DOT__s_data)));
    vlSelf->pcxt_phoenix__DOT__video__DOT__mode_cs 
        = (0x3d8U == (IData)(vlSelf->pcxt_phoenix__DOT__PORT_ADDR));
    vlSelf->pcxt_phoenix__DOT__video__DOT__color_cs 
        = (0x3d9U == (IData)(vlSelf->pcxt_phoenix__DOT__PORT_ADDR));
    vlSelf->pcxt_phoenix__DOT__video__DOT__status_cs 
        = (0x3daU == (IData)(vlSelf->pcxt_phoenix__DOT__PORT_ADDR));
    vlSelf->pcxt_phoenix__DOT__video__DOT__dac_cs = 
        ((IData)((0x3c6U == (0xfffeU & (IData)(vlSelf->pcxt_phoenix__DOT__PORT_ADDR)))) 
         | (0x1e4U == (0x7fffU & ((IData)(vlSelf->pcxt_phoenix__DOT__PORT_ADDR) 
                                  >> 1U))));
    vlSelf->pcxt_phoenix__DOT__pit__DOT__a0 = (0U == 
                                               (3U 
                                                & (IData)(vlSelf->pcxt_phoenix__DOT__PORT_ADDR)));
    vlSelf->pcxt_phoenix__DOT__video__DOT__crtc_cs 
        = (0x1eaU == (0x7fffU & ((IData)(vlSelf->pcxt_phoenix__DOT__PORT_ADDR) 
                                 >> 1U)));
    vlSelf->pcxt_phoenix__DOT__video__DOT__io_rdata = 0U;
    vlSelf->pcxt_phoenix__DOT__video__DOT__io_rdata 
        = (0xffU & ((8U & (IData)(vlSelf->pcxt_phoenix__DOT__PORT_ADDR))
                     ? ((4U & (IData)(vlSelf->pcxt_phoenix__DOT__PORT_ADDR))
                         ? 0U : ((2U & (IData)(vlSelf->pcxt_phoenix__DOT__PORT_ADDR))
                                  ? ((1U & (IData)(vlSelf->pcxt_phoenix__DOT__PORT_ADDR))
                                      ? 0U : (0xf0U 
                                              | (((IData)(vlSelf->pcxt_phoenix__DOT__video__DOT__vretrace) 
                                                  << 3U) 
                                                 | (IData)(vlSelf->pcxt_phoenix__DOT__video__DOT__dispoff))))
                                  : ((1U & (IData)(vlSelf->pcxt_phoenix__DOT__PORT_ADDR))
                                      ? ((0x10U & (IData)(vlSelf->pcxt_phoenix__DOT__PORT_ADDR))
                                          ? (IData)(vlSelf->pcxt_phoenix__DOT__video__DOT__color)
                                          : (0x3fU 
                                             & ((0U 
                                                 == (IData)(vlSelf->pcxt_phoenix__DOT__video__DOT__dac_rsub))
                                                 ? 
                                                (vlSelf->pcxt_phoenix__DOT__video__DOT__dac_qa 
                                                 >> 0xcU)
                                                 : 
                                                ((1U 
                                                  == (IData)(vlSelf->pcxt_phoenix__DOT__video__DOT__dac_rsub))
                                                  ? 
                                                 (vlSelf->pcxt_phoenix__DOT__video__DOT__dac_qa 
                                                  >> 6U)
                                                  : vlSelf->pcxt_phoenix__DOT__video__DOT__dac_qa))))
                                      : ((0x10U & (IData)(vlSelf->pcxt_phoenix__DOT__PORT_ADDR))
                                          ? (IData)(vlSelf->pcxt_phoenix__DOT__video__DOT__mode)
                                          : (IData)(vlSelf->pcxt_phoenix__DOT__video__DOT__dac_widx)))))
                     : ((4U & (IData)(vlSelf->pcxt_phoenix__DOT__PORT_ADDR))
                         ? ((2U & (IData)(vlSelf->pcxt_phoenix__DOT__PORT_ADDR))
                             ? ((1U & (IData)(vlSelf->pcxt_phoenix__DOT__PORT_ADDR))
                                 ? ((IData)(vlSelf->pcxt_phoenix__DOT__video__DOT__dac_rmode)
                                     ? 0U : 3U) : (IData)(vlSelf->pcxt_phoenix__DOT__video__DOT__pel_mask))
                             : ((1U & (IData)(vlSelf->pcxt_phoenix__DOT__PORT_ADDR))
                                 ? ((0x10U & (IData)(vlSelf->pcxt_phoenix__DOT__video__DOT__crtc_idx))
                                     ? ((8U & (IData)(vlSelf->pcxt_phoenix__DOT__video__DOT__crtc_idx))
                                         ? 0U : ((4U 
                                                  & (IData)(vlSelf->pcxt_phoenix__DOT__video__DOT__crtc_idx))
                                                  ? 0U
                                                  : 
                                                 ((2U 
                                                   & (IData)(vlSelf->pcxt_phoenix__DOT__video__DOT__crtc_idx))
                                                   ? 0U
                                                   : 
                                                  ((1U 
                                                    & (IData)(vlSelf->pcxt_phoenix__DOT__video__DOT__crtc_idx))
                                                    ? 0U
                                                    : (IData)(vlSelf->pcxt_phoenix__DOT__video__DOT__mcga)))))
                                     : ((8U & (IData)(vlSelf->pcxt_phoenix__DOT__video__DOT__crtc_idx))
                                         ? ((4U & (IData)(vlSelf->pcxt_phoenix__DOT__video__DOT__crtc_idx))
                                             ? ((2U 
                                                 & (IData)(vlSelf->pcxt_phoenix__DOT__video__DOT__crtc_idx))
                                                 ? 
                                                ((1U 
                                                  & (IData)(vlSelf->pcxt_phoenix__DOT__video__DOT__crtc_idx))
                                                  ? (IData)(vlSelf->pcxt_phoenix__DOT__video__DOT__cursor)
                                                  : 
                                                 (0x3fU 
                                                  & ((IData)(vlSelf->pcxt_phoenix__DOT__video__DOT__cursor) 
                                                     >> 8U)))
                                                 : 
                                                ((1U 
                                                  & (IData)(vlSelf->pcxt_phoenix__DOT__video__DOT__crtc_idx))
                                                  ? (IData)(vlSelf->pcxt_phoenix__DOT__video__DOT__start)
                                                  : 
                                                 (0x3fU 
                                                  & ((IData)(vlSelf->pcxt_phoenix__DOT__video__DOT__start) 
                                                     >> 8U))))
                                             : ((2U 
                                                 & (IData)(vlSelf->pcxt_phoenix__DOT__video__DOT__crtc_idx))
                                                 ? 
                                                ((1U 
                                                  & (IData)(vlSelf->pcxt_phoenix__DOT__video__DOT__crtc_idx))
                                                  ? (IData)(vlSelf->pcxt_phoenix__DOT__video__DOT__r11)
                                                  : (IData)(vlSelf->pcxt_phoenix__DOT__video__DOT__r10))
                                                 : 0U))
                                         : 0U)) : (IData)(vlSelf->pcxt_phoenix__DOT__video__DOT__crtc_idx)))
                         : 0U)));
    vlSelf->pcxt_phoenix__DOT__TIMER_OE = (0x10U == 
                                           (0x3fffU 
                                            & ((IData)(vlSelf->pcxt_phoenix__DOT__PORT_ADDR) 
                                               >> 2U)));
    vlSelf->pcxt_phoenix__DOT__sd_port = (0x300U == (IData)(vlSelf->pcxt_phoenix__DOT__PORT_ADDR));
    vlSelf->pcxt_phoenix__DOT__sd_port2 = (0x301U == (IData)(vlSelf->pcxt_phoenix__DOT__PORT_ADDR));
    vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__EA__DOT__SI 
        = vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__SI;
    vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__EA__DOT__DI 
        = vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__DI;
    vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__EA__DOT__SP 
        = vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__SP;
    vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__EA__DOT__BX 
        = vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__BX;
    vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__ALU16__DOT__TMP16 
        = vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__TMP16;
    vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__EA__DOT__TMP16 
        = vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__TMP16;
    vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__JMPC 
        = ((0x80U & (((IData)(pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT____VdfgTmp_h2c652285__0) 
                      << 7U) | (0xffffff80U & ((IData)(vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__REGS__DOT__FLG) 
                                               << 4U)))) 
           | (((IData)(pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT____VdfgTmp_h2c652285__0) 
               << 6U) | ((0x20U & ((IData)(vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__REGS__DOT__FLG) 
                                   << 4U)) | ((0x10U 
                                               & (IData)(vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__REGS__DOT__FLG)) 
                                              | (((IData)(
                                                          (0U 
                                                           != 
                                                           (9U 
                                                            & (IData)(vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__REGS__DOT__FLG)))) 
                                                  << 3U) 
                                                 | ((4U 
                                                     & ((IData)(vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__REGS__DOT__FLG) 
                                                        >> 1U)) 
                                                    | ((2U 
                                                        & ((IData)(vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__REGS__DOT__FLG) 
                                                           << 1U)) 
                                                       | (1U 
                                                          & ((IData)(vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__REGS__DOT__FLG) 
                                                             >> 8U)))))))));
    vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__ALU16__DOT__FETCH23 
        = vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT____Vcellinp__ALU16__FETCH23;
    vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__REGS__DOT__CXZ 
        = vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__CXZ;
    vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__DECCX = 0U;
    vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__LOOPC 
        = (((0U != (IData)(vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__CXZ)) 
            << 3U) | (((1U == (IData)(vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__CXZ)) 
                       << 2U) | ((2U & (((~ ((IData)(vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__REGS__DOT__FLG) 
                                             >> 3U)) 
                                         | (1U == (IData)(vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__CXZ))) 
                                        << 1U)) | (1U 
                                                   & ((1U 
                                                       == (IData)(vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__CXZ)) 
                                                      | ((IData)(vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__REGS__DOT__FLG) 
                                                         >> 3U))))));
    vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__RCXZ 
        = (1U & ((~ (IData)((0U != (IData)(vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__CXZ)))) 
                 & ((IData)(vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__CPUStatus) 
                    >> 4U)));
    vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__ALU16__DOT__FIN 
        = vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__FLAGS;
    vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__REGS__DOT__FOUT 
        = vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__FLAGS;
    vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__USEBP 
        = (1U & ((~ (IData)((7U == (IData)(vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__RM)))) 
                 & (vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__FETCH
                    [1U] >> 1U)));
    vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__REGS__DOT__DIVEND 
        = vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__DIVEND;
    vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__DIVOP = 0U;
    vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__ALUSTAGE = 0U;
    vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__ASEL = 0U;
    vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__EAC 
        = vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__RM;
    vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__BBSEL 
        = (1U & ((~ (vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__FETCH
                     [0U] >> 1U)) | (3U == (IData)(vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__MOD))));
    vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__DEXT = 0U;
    vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__ISEL = 0U;
    vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__RBSEL 
        = (7U & ((2U & vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__FETCH
                  [0U]) ? (IData)(vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__RM)
                  : (vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__FETCH
                     [1U] >> 3U)));
    vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__DOSEL = 0U;
    vlSelf->pcxt_phoenix__DOT__kbc__DOT__Keyboard__DOT__ps2_clk_i 
        = vlSelf->pcxt_phoenix__DOT__kbc__DOT__ps2_clk_i;
    vlSelf->pcxt_phoenix__DOT__kbc__DOT__Keyboard__DOT__ps2_data_i 
        = vlSelf->pcxt_phoenix__DOT__kbc__DOT__ps2_data_i;
    vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_mmr__DOT__din 
        = vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__din;
    vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_mmr__DOT__addr 
        = vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__addr;
    vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__NMI 
        = vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__NMI;
    vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_mmr__DOT__u_reg__DOT__write 
        = vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_mmr__DOT__write;
    vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__INTR 
        = vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__INTR;
    vlSelf->pcxt_phoenix__DOT__cache__DOT__ram__DOT__wea 
        = vlSelf->pcxt_phoenix__DOT__cache__DOT__ca_we;
    vlSelf->pcxt_phoenix__DOT__cache__DOT__ram__DOT__dina 
        = vlSelf->pcxt_phoenix__DOT__cache__DOT__ca_din;
    vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_timers__DOT__timer_A__DOT__load 
        = vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_timers__DOT__load_A;
    vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_timers__DOT__timer_B__DOT__load 
        = vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_timers__DOT__load_B;
    vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_timers__DOT__timer_A__DOT__clr_flag 
        = vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_timers__DOT__clr_flag_A;
    vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_timers__DOT__timer_B__DOT__clr_flag 
        = vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_timers__DOT__clr_flag_B;
    vlSelf->pcxt_phoenix__DOT__kbc__DOT__Keyboard__DOT__data_shift 
        = vlSelf->pcxt_phoenix__DOT__kbc__DOT__kb_shift;
    vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_mmr__DOT__cen 
        = vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__cen;
    vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_eg__DOT__u_comb__DOT__keycode 
        = vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_eg__DOT__keycode_II;
    vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_timers__DOT__timer_A__DOT__start_value 
        = vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_timers__DOT__value_A;
    vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_timers__DOT__timer_B__DOT__start_value 
        = vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_timers__DOT__value_B;
    vlSelf->pcxt_phoenix__DOT__cache__DOT__ram__DOT__addra 
        = vlSelf->pcxt_phoenix__DOT__cache__DOT__ca_addr;
    vlSelf->pcxt_phoenix__DOT__cache__DOT__ram__DOT__clka 
        = vlSelf->pcxt_phoenix__DOT__cache__DOT__mclk;
    vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_op__DOT__u_exprom__DOT__addr 
        = (0xffU & ((IData)(vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_op__DOT__level_II) 
                    >> 0U));
    vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__HALT 
        = vlSelf->pcxt_phoenix__DOT__HALT;
    vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_mmr__DOT__overflow_A 
        = vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_timers__DOT__overflow_A;
    vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__overflow_A 
        = vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_timers__DOT__overflow_A;
    vlSelf->pcxt_phoenix__DOT__pic__DOT__I = vlSelf->pcxt_phoenix__DOT____Vcellinp__pic__I;
    vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_acc__DOT__u_acc__DOT__op_result 
        = vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_acc__DOT__op_result;
    vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_eg__DOT__u_comb__DOT__u_step__DOT__cnt_in 
        = vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_eg__DOT__u_comb__DOT__cnt_in;
    vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_eg__DOT__u_comb__DOT__pure_eg_out 
        = vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_eg__DOT__u_comb__DOT__u_pure__DOT__eg_pure;
    vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_pg__DOT__u_comb__DOT__u_rhy__DOT__hh_en 
        = vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_pg__DOT__u_comb__DOT__hh_en;
    vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_pg__DOT__u_comb__DOT__u_rhy__DOT__sd_en 
        = vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_pg__DOT__u_comb__DOT__sd_en;
    vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_pg__DOT__u_comb__DOT__u_rhy__DOT__noise 
        = vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_pg__DOT__u_comb__DOT__noise;
    if (vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_acc__DOT__sum_en) {
        vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_acc__DOT__u_acc__DOT__sum_en = 1U;
        vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_acc__DOT__u_acc__DOT__current 
            = ((0xe000U & ((- (IData)((1U & ((IData)(vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__op_result) 
                                             >> 0xcU)))) 
                           << 0xdU)) | (IData)(vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__op_result));
    } else {
        vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_acc__DOT__u_acc__DOT__sum_en = 0U;
        vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_acc__DOT__u_acc__DOT__current = 0U;
    }
    vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_acc__DOT__u_acc__DOT__next 
        = (0xffffU & ((IData)(vlSelf->pcxt_phoenix__DOT__opl2__DOT__sample)
                       ? (IData)(vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_acc__DOT__u_acc__DOT__current)
                       : ((IData)(vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_acc__DOT__u_acc__DOT__current) 
                          + (IData)(vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_acc__DOT__u_acc__DOT__acc))));
    vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_acc__DOT__u_acc__DOT__overflow 
        = (((~ (IData)(vlSelf->pcxt_phoenix__DOT__opl2__DOT__sample)) 
            & ((1U & ((IData)(vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_acc__DOT__u_acc__DOT__current) 
                      >> 0xfU)) == (1U & ((IData)(vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_acc__DOT__u_acc__DOT__acc) 
                                          >> 0xfU)))) 
           & ((1U & ((IData)(vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_acc__DOT__u_acc__DOT__acc) 
                     >> 0xfU)) != (1U & ((IData)(vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_acc__DOT__u_acc__DOT__next) 
                                         >> 0xfU))));
    vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_eg__DOT__u_comb__DOT__ams 
        = vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_eg__DOT__ams_IV;
    vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_eg__DOT__u_comb__DOT__lfo_mod 
        = vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_eg__DOT__lfo_mod;
    vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_eg__DOT__u_comb__DOT__arate 
        = vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_eg__DOT__arate_I;
    vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_pg__DOT__u_comb__DOT__vib_dep 
        = vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_pg__DOT__vib_dep;
    vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_eg__DOT__u_comb__DOT__u_final__DOT__fnum 
        = vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_eg__DOT__u_comb__DOT__fnum;
    vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_eg__DOT__u_comb__DOT__u_final__DOT__block 
        = vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_eg__DOT__u_comb__DOT__block;
    vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_pg__DOT__u_comb__DOT__vib_cnt 
        = vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_pg__DOT__vib_cnt;
    vlSelf->pcxt_phoenix__DOT__PIC_IVECT = ((1U & (IData)(vlSelf->pcxt_phoenix__DOT__pic__DOT__IRQ))
                                             ? 8U : 
                                            ((2U & (IData)(vlSelf->pcxt_phoenix__DOT__pic__DOT__IRQ))
                                              ? 9U : 
                                             ((4U & (IData)(vlSelf->pcxt_phoenix__DOT__pic__DOT__IRQ))
                                               ? 0x70U
                                               : ((8U 
                                                   & (IData)(vlSelf->pcxt_phoenix__DOT__pic__DOT__IRQ))
                                                   ? 0x74U
                                                   : 
                                                  ((0x10U 
                                                    & (IData)(vlSelf->pcxt_phoenix__DOT__pic__DOT__IRQ))
                                                    ? 0xcU
                                                    : 0U)))));
    vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_eg__DOT__u_comb__DOT__u_ctrl__DOT__eg 
        = vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_eg__DOT__u_comb__DOT__eg_in;
    vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_eg__DOT__u_comb__DOT__u_ctrl__DOT__state_in 
        = vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_eg__DOT__u_comb__DOT__state_in;
    vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_eg__DOT__u_comb__DOT__ksl 
        = vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_eg__DOT__ksl_IV;
    vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_eg__DOT__u_comb__DOT__u_final__DOT__am_final 
        = ((IData)(vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_mmr__DOT__amen_IV)
            ? ((IData)(vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__am_dep)
                ? ((IData)(vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__trem) 
                   << 2U) : (IData)(vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__trem))
            : 0U);
    vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_eg__DOT__u_comb__DOT__u_final__DOT__sum_eg_tl 
        = (0xfffU & ((((IData)(vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_mmr__DOT__tl_IV) 
                       << 3U) + ((IData)(vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_eg__DOT__u_comb__DOT__u_final__DOT__ksl_dB) 
                                 << 1U)) + (IData)(vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_eg__DOT__eg_in_IV)));
    vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_eg__DOT__u_comb__DOT__u_final__DOT__sum_eg_tl_am 
        = (0xfffU & ((IData)(vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_eg__DOT__u_comb__DOT__u_final__DOT__sum_eg_tl) 
                     + (IData)(vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_eg__DOT__u_comb__DOT__u_final__DOT__am_final)));
    vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_eg__DOT__u_comb__DOT__u_step__DOT__eg_cnt 
        = vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_eg__DOT__u_comb__DOT__eg_cnt;
    vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_op__DOT__wavsel_I 
        = vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_mmr__DOT__wavsel_I;
    vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__wavsel_I 
        = vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_mmr__DOT__wavsel_I;
    vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_mmr__DOT__u_reg__DOT__wavsel_I 
        = vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_mmr__DOT__wavsel_I;
    vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_eg__DOT__u_comb__DOT__sl 
        = vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_eg__DOT__sl_I;
    vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_pg__DOT__u_comb__DOT__pg_rst 
        = vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_pg__DOT__pg_rst_II;
    vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_pg__DOT__u_comb__DOT__u_sum__DOT__phase_in 
        = vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_pg__DOT__u_comb__DOT__phase_in;
    vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_eg__DOT__u_comb__DOT__drate 
        = vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_eg__DOT__drate_I;
    vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_eg__DOT__u_comb__DOT__tl 
        = vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_eg__DOT__tl_IV;
    vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__INTA 
        = vlSelf->pcxt_phoenix__DOT__INTA;
    vlSelf->pcxt_phoenix__DOT__spk_mix = ((2U & (IData)(vlSelf->pcxt_phoenix__DOT__speaker_on))
                                           ? vlSelf->pcxt_phoenix__DOT__spk
                                           : 0U);
    vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_eg__DOT__u_comb__DOT__rrate 
        = vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_eg__DOT__rrate_I;
    vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_mmr__DOT__u_reg__DOT__u_csr__DOT__shift_out 
        = (((QData)((IData)((1U & (vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_mmr__DOT__u_reg__DOT__u_csr__DOT__u_regch__DOT__bits
                                   [0x21U] >> 0x11U)))) 
            << 0x21U) | (((QData)((IData)((1U & (vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_mmr__DOT__u_reg__DOT__u_csr__DOT__u_regch__DOT__bits
                                                 [0x20U] 
                                                 >> 0x11U)))) 
                          << 0x20U) | (QData)((IData)(
                                                      (((IData)(vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_mmr__DOT__amen_IV) 
                                                        << 0x1fU) 
                                                       | (((IData)(vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_mmr__DOT__viben_I) 
                                                           << 0x1eU) 
                                                          | (((IData)(vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_mmr__DOT__u_reg__DOT__en_sus) 
                                                              << 0x1dU) 
                                                             | (((IData)(vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_mmr__DOT__ks_II) 
                                                                 << 0x1cU) 
                                                                | ((0x8000000U 
                                                                    & (vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_mmr__DOT__u_reg__DOT__u_csr__DOT__u_regch__DOT__bits
                                                                       [0x1bU] 
                                                                       << 0xaU)) 
                                                                   | ((0x4000000U 
                                                                       & (vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_mmr__DOT__u_reg__DOT__u_csr__DOT__u_regch__DOT__bits
                                                                          [0x1aU] 
                                                                          << 9U)) 
                                                                      | ((0x2000000U 
                                                                          & (vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_mmr__DOT__u_reg__DOT__u_csr__DOT__u_regch__DOT__bits
                                                                             [0x19U] 
                                                                             << 8U)) 
                                                                         | ((0x1000000U 
                                                                             & (vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_mmr__DOT__u_reg__DOT__u_csr__DOT__u_regch__DOT__bits
                                                                                [0x18U] 
                                                                                << 7U)) 
                                                                            | ((0x800000U 
                                                                                & (vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_mmr__DOT__u_reg__DOT__u_csr__DOT__u_regch__DOT__bits
                                                                                [0x17U] 
                                                                                << 6U)) 
                                                                               | ((0x400000U 
                                                                                & (vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_mmr__DOT__u_reg__DOT__u_csr__DOT__u_regch__DOT__bits
                                                                                [0x16U] 
                                                                                << 5U)) 
                                                                                | ((0x200000U 
                                                                                & (vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_mmr__DOT__u_reg__DOT__u_csr__DOT__u_regch__DOT__bits
                                                                                [0x15U] 
                                                                                << 4U)) 
                                                                                | ((0x100000U 
                                                                                & (vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_mmr__DOT__u_reg__DOT__u_csr__DOT__u_regch__DOT__bits
                                                                                [0x14U] 
                                                                                << 3U)) 
                                                                                | ((0x80000U 
                                                                                & (vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_mmr__DOT__u_reg__DOT__u_csr__DOT__u_regch__DOT__bits
                                                                                [0x13U] 
                                                                                << 2U)) 
                                                                                | ((0x40000U 
                                                                                & (vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_mmr__DOT__u_reg__DOT__u_csr__DOT__u_regch__DOT__bits
                                                                                [0x12U] 
                                                                                << 1U)) 
                                                                                | ((0x20000U 
                                                                                & vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_mmr__DOT__u_reg__DOT__u_csr__DOT__u_regch__DOT__bits
                                                                                [0x11U]) 
                                                                                | ((0x10000U 
                                                                                & (vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_mmr__DOT__u_reg__DOT__u_csr__DOT__u_regch__DOT__bits
                                                                                [0x10U] 
                                                                                >> 1U)) 
                                                                                | ((0x8000U 
                                                                                & (vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_mmr__DOT__u_reg__DOT__u_csr__DOT__u_regch__DOT__bits
                                                                                [0xfU] 
                                                                                >> 2U)) 
                                                                                | ((0x4000U 
                                                                                & (vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_mmr__DOT__u_reg__DOT__u_csr__DOT__u_regch__DOT__bits
                                                                                [0xeU] 
                                                                                >> 3U)) 
                                                                                | ((0x2000U 
                                                                                & (vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_mmr__DOT__u_reg__DOT__u_csr__DOT__u_regch__DOT__bits
                                                                                [0xdU] 
                                                                                >> 4U)) 
                                                                                | ((0x1000U 
                                                                                & (vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_mmr__DOT__u_reg__DOT__u_csr__DOT__u_regch__DOT__bits
                                                                                [0xcU] 
                                                                                >> 5U)) 
                                                                                | ((0x800U 
                                                                                & (vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_mmr__DOT__u_reg__DOT__u_csr__DOT__u_regch__DOT__bits
                                                                                [0xbU] 
                                                                                >> 6U)) 
                                                                                | ((0x400U 
                                                                                & (vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_mmr__DOT__u_reg__DOT__u_csr__DOT__u_regch__DOT__bits
                                                                                [0xaU] 
                                                                                >> 7U)) 
                                                                                | ((0x200U 
                                                                                & (vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_mmr__DOT__u_reg__DOT__u_csr__DOT__u_regch__DOT__bits
                                                                                [9U] 
                                                                                >> 8U)) 
                                                                                | ((0x100U 
                                                                                & (vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_mmr__DOT__u_reg__DOT__u_csr__DOT__u_regch__DOT__bits
                                                                                [8U] 
                                                                                >> 9U)) 
                                                                                | (IData)(vlSelf->__VdfgTmp_h3f8d458c__0)))))))))))))))))))))))))))));
    vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_eg__DOT__u_comb__DOT__amsen 
        = vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_eg__DOT__amsen_IV;
    vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_eg__DOT__u_egcnt__DOT__zero 
        = vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_eg__DOT__zero;
    vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_acc__DOT__u_acc__DOT__zero 
        = vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_acc__DOT__zero;
    vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_timers__DOT__timer_A__DOT__zero 
        = vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_timers__DOT__zero;
    vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_timers__DOT__timer_B__DOT__zero 
        = vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_timers__DOT__zero;
    vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_pg__DOT__u_comb__DOT__tc_en 
        = vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_pg__DOT__tc_en;
    vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_pg__DOT__u_comb__DOT__viben 
        = vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_pg__DOT__viben_I;
    vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_pg__DOT__u_comb__DOT__mul 
        = vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_pg__DOT__mul_II;
    vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_pg__DOT__u_comb__DOT__phase_out 
        = vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_pg__DOT__u_comb__DOT__u_sum__DOT__phase_out;
    vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_pg__DOT__u_comb__DOT__phase_pre 
        = vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_pg__DOT__u_comb__DOT__u_sum__DOT__phase_op;
    vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__RST 
        = vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__RST;
    vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__rst 
        = vlSelf->pcxt_phoenix__DOT__opl2__DOT__rst;
    vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__DIN = vlSelf->pcxt_phoenix__DOT__CPU_DIN;
    vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__en_sus_I 
        = vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_mmr__DOT__en_sus_I;
    vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_mmr__DOT__u_reg__DOT__en_sus_I 
        = vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_mmr__DOT__en_sus_I;
    vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_eg__DOT__en_sus_I 
        = vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_mmr__DOT__en_sus_I;
    vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_acc__DOT__u_acc__DOT__cenop 
        = vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_acc__DOT__cenop;
    vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_timers__DOT__timer_A__DOT__cenop 
        = vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_timers__DOT__cenop;
    vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_timers__DOT__timer_B__DOT__cenop 
        = vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_timers__DOT__cenop;
    vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_pg__DOT__u_noise__DOT__cen 
        = vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_pg__DOT__cenop;
    vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_pg__DOT__u_phsh__DOT__cen 
        = vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_pg__DOT__cenop;
    vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_pg__DOT__u_pad__DOT__cen 
        = vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_pg__DOT__cenop;
    vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_mmr__DOT__u_reg__DOT__u_group0__DOT__cen 
        = vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_mmr__DOT__u_reg__DOT__cen;
    vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_mmr__DOT__u_reg__DOT__u_group1__DOT__cen 
        = vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_mmr__DOT__u_reg__DOT__cen;
    vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_mmr__DOT__u_reg__DOT__u_group2__DOT__cen 
        = vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_mmr__DOT__u_reg__DOT__cen;
    vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_mmr__DOT__u_reg__DOT__u_csr__DOT__cen 
        = vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_mmr__DOT__u_reg__DOT__cen;
    vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_eg__DOT__u_cntsh__DOT__cen 
        = vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_eg__DOT__cenop;
    vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_eg__DOT__u_fnumsh__DOT__cen 
        = vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_eg__DOT__cenop;
    vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_eg__DOT__u_blocksh__DOT__cen 
        = vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_eg__DOT__cenop;
    vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_eg__DOT__u_egsh__DOT__cen 
        = vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_eg__DOT__cenop;
    vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_eg__DOT__u_egstate__DOT__cen 
        = vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_eg__DOT__cenop;
    vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_eg__DOT__u_konsh__DOT__cen 
        = vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_eg__DOT__cenop;
    vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_op__DOT__u_delay__DOT__cen 
        = vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_op__DOT__cenop;
    vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_op__DOT__u_condly__DOT__cen 
        = vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_op__DOT__cenop;
    vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_op__DOT__u_csr0__DOT__cen 
        = vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_op__DOT__cenop;
    vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_op__DOT__u_csr1__DOT__cen 
        = vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_op__DOT__cenop;
    vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_op__DOT__u_csr2__DOT__cen 
        = vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_op__DOT__cenop;
    vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_op__DOT__u_logsin__DOT__cen 
        = vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_op__DOT__cenop;
    vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_op__DOT__u_exprom__DOT__cen 
        = vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_op__DOT__cenop;
    vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_op__DOT__u_condly__DOT__din 
        = vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_op__DOT____Vcellinp__u_condly__din;
    vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_op__DOT__u_delay__DOT__drop 
        = vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_op__DOT__ctrl_dly;
    vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_mmr__DOT__u_reg__DOT__u_csr__DOT__regop_in 
        = (((QData)((IData)((3U & ((IData)(vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_mmr__DOT__u_reg__DOT__u_csr__DOT__up_wav_I)
                                    ? (IData)(vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_mmr__DOT__din_copy)
                                    : (IData)(vlSelf->__VdfgTmp_h1a01134a__0))))) 
            << 0x20U) | (QData)((IData)(((((IData)(vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_mmr__DOT__u_reg__DOT__u_csr__DOT__up_mult_IV)
                                            ? ((IData)(vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_mmr__DOT__din_copy) 
                                               >> 7U)
                                            : (IData)(vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_mmr__DOT__amen_IV)) 
                                          << 0x1fU) 
                                         | ((0x60000000U 
                                             & (((IData)(vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_mmr__DOT__u_reg__DOT__u_csr__DOT__up_mult_I)
                                                  ? 
                                                 ((IData)(vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_mmr__DOT__din_copy) 
                                                  >> 5U)
                                                  : 
                                                 (((IData)(vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_mmr__DOT__viben_I) 
                                                   << 1U) 
                                                  | (IData)(vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_mmr__DOT__u_reg__DOT__en_sus))) 
                                                << 0x1dU)) 
                                            | ((0x1f000000U 
                                                & (((IData)(vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_mmr__DOT__u_reg__DOT__u_csr__DOT__up_mult_II)
                                                     ? (IData)(vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_mmr__DOT__din_copy)
                                                     : 
                                                    (((IData)(vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_mmr__DOT__ks_II) 
                                                      << 4U) 
                                                     | (IData)(vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_mmr__DOT__mul_II))) 
                                                   << 0x18U)) 
                                               | ((((IData)(vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_mmr__DOT__u_reg__DOT__u_csr__DOT__up_ksl_tl_IV)
                                                     ? (IData)(vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_mmr__DOT__din_copy)
                                                     : 
                                                    ((0x80U 
                                                      & (vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_mmr__DOT__u_reg__DOT__u_csr__DOT__u_regch__DOT__bits
                                                         [0x17U] 
                                                         >> 0xaU)) 
                                                     | ((0x40U 
                                                         & (vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_mmr__DOT__u_reg__DOT__u_csr__DOT__u_regch__DOT__bits
                                                            [0x16U] 
                                                            >> 0xbU)) 
                                                        | (IData)(vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_mmr__DOT__tl_IV)))) 
                                                   << 0x10U) 
                                                  | ((((IData)(vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_mmr__DOT__u_reg__DOT__u_csr__DOT__up_ar_dr_op)
                                                        ? (IData)(vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_mmr__DOT__din_copy)
                                                        : 
                                                       ((0x80U 
                                                         & (vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_mmr__DOT__u_reg__DOT__u_csr__DOT__u_regch__DOT__bits
                                                            [0xfU] 
                                                            >> 0xaU)) 
                                                        | ((0x40U 
                                                            & (vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_mmr__DOT__u_reg__DOT__u_csr__DOT__u_regch__DOT__bits
                                                               [0xeU] 
                                                               >> 0xbU)) 
                                                           | ((0x20U 
                                                               & (vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_mmr__DOT__u_reg__DOT__u_csr__DOT__u_regch__DOT__bits
                                                                  [0xdU] 
                                                                  >> 0xcU)) 
                                                              | ((0x10U 
                                                                  & (vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_mmr__DOT__u_reg__DOT__u_csr__DOT__u_regch__DOT__bits
                                                                     [0xcU] 
                                                                     >> 0xdU)) 
                                                                 | (IData)(vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_mmr__DOT__drate_I)))))) 
                                                      << 8U) 
                                                     | ((IData)(vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_mmr__DOT__u_reg__DOT__u_csr__DOT__up_sl_rr_op)
                                                         ? (IData)(vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_mmr__DOT__din_copy)
                                                         : (IData)(vlSelf->__VdfgTmp_h3f8d458c__0))))))))));
    vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_op__DOT__u_csr1__DOT__din 
        = vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_op__DOT__prev1_din;
    vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_op__DOT__u_csr0__DOT__din 
        = vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_op__DOT__prev0_din;
    vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_op__DOT__u_csr2__DOT__din 
        = vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_op__DOT__prev2_din;
    vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_op__DOT__fb1 
        = (0x1fffU & (vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_op__DOT__prev 
                      >> 0xdU));
    vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_op__DOT__fb0 
        = (0x1fffU & vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_op__DOT__prev);
    vlSelf->pcxt_phoenix__DOT__opl2__DOT__irq_n = (1U 
                                                   & (~ (IData)(__VdfgTmp_h0433c9c8__0)));
    vlSelf->pcxt_phoenix__DOT__opl2_dout = (6U | (((IData)(__VdfgTmp_h0433c9c8__0) 
                                                   << 7U) 
                                                  | (((IData)(vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_timers__DOT__flag_A) 
                                                      << 6U) 
                                                     | ((IData)(vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_timers__DOT__flag_B) 
                                                        << 5U))));
    vlSelf->pcxt_phoenix__DOT__video__DOT__fd = (0x7ffU 
                                                 & ((IData)(1U) 
                                                    + (IData)(vlSelf->pcxt_phoenix__DOT__video__DOT__vd)));
    vlSelf->pcxt_phoenix__DOT__video__DOT__pd = (0x7ffU 
                                                 & ((IData)(vlSelf->pcxt_phoenix__DOT__video__DOT__vd) 
                                                    + 
                                                    (0x310U 
                                                     <= (IData)(vlSelf->pcxt_phoenix__DOT__video__DOT__hc))));
    if (vlSelf->pcxt_phoenix__DOT__video__DOT__dbl) {
        vlSelf->pcxt_phoenix__DOT__video__DOT__sl = 
            (0x7ffU & VL_SHIFTRS_III(11,11,32, (IData)(vlSelf->pcxt_phoenix__DOT__video__DOT__vd), 1U));
        vlSelf->pcxt_phoenix__DOT__video__DOT__fsn 
            = (0x7ffU & ((IData)(1U) + VL_SHIFTRS_III(11,11,32, (IData)(vlSelf->pcxt_phoenix__DOT__video__DOT__fd), 1U)));
        vlSelf->pcxt_phoenix__DOT__video__DOT__psl 
            = (0x7ffU & VL_SHIFTRS_III(11,11,32, (IData)(vlSelf->pcxt_phoenix__DOT__video__DOT__pd), 1U));
    } else {
        vlSelf->pcxt_phoenix__DOT__video__DOT__sl = 
            (0x7ffU & (IData)(vlSelf->pcxt_phoenix__DOT__video__DOT__vd));
        vlSelf->pcxt_phoenix__DOT__video__DOT__fsn 
            = (0x7ffU & ((IData)(2U) + (IData)(vlSelf->pcxt_phoenix__DOT__video__DOT__vd)));
        vlSelf->pcxt_phoenix__DOT__video__DOT__psl 
            = (0x7ffU & (IData)(vlSelf->pcxt_phoenix__DOT__video__DOT__pd));
    }
    vlSelf->pcxt_phoenix__DOT__cache__DOT__ram__DOT__clkb 
        = vlSelf->pcxt_phoenix__DOT__cache__DOT__clk;
    vlSelf->pcxt_phoenix__DOT__kbc__DOT__Keyboard__DOT__clk 
        = vlSelf->pcxt_phoenix__DOT__kbc__DOT__clk;
    vlSelf->pcxt_phoenix__DOT__pit__DOT__counter0__DOT__clk 
        = vlSelf->pcxt_phoenix__DOT__pit__DOT__clk;
    vlSelf->pcxt_phoenix__DOT__pit__DOT__counter2__DOT__clk 
        = vlSelf->pcxt_phoenix__DOT__pit__DOT__clk;
    vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__BIU__DOT__CLK 
        = vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__CLK;
    vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__CLK 
        = vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__CLK;
    vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__clk 
        = vlSelf->pcxt_phoenix__DOT__opl2__DOT__clk;
    vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_eg__DOT__u_comb__DOT__ksr 
        = vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_eg__DOT__ksr_II;
    vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_eg__DOT__u_comb__DOT__u_step__DOT__pre_rate 
        = ((0U == (IData)(vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_eg__DOT__base_rate_II))
            ? 0U : (IData)(pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_eg__DOT__u_comb__DOT__u_step__DOT____VdfgTmp_h244329c8__0));
    vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_mmr__DOT__u_reg__DOT__chcfg 
        = ((1U == (IData)(vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_mmr__DOT__u_reg__DOT__group))
            ? vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_mmr__DOT__u_reg__DOT__chcfg1_out
            : ((2U == (IData)(vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_mmr__DOT__u_reg__DOT__group))
                ? vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_mmr__DOT__u_reg__DOT__chcfg2_out
                : vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_mmr__DOT__u_reg__DOT__chcfg0_out));
    vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_eg__DOT__u_fnumsh__DOT__din 
        = (0xfU & (vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_mmr__DOT__u_reg__DOT__chcfg 
                   >> 0xaU));
    vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_pg__DOT__u_comb__DOT__keycode 
        = (0xfU & (vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_mmr__DOT__u_reg__DOT__chcfg 
                   >> 0xdU));
    vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_mmr__DOT__fb_I 
        = (7U & (vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_mmr__DOT__u_reg__DOT__chcfg 
                 >> 1U));
    vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_mmr__DOT__u_reg__DOT__con_csr 
        = (1U & vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_mmr__DOT__u_reg__DOT__chcfg);
    vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_mmr__DOT__u_reg__DOT__chcfg_inmux 
        = ((0x3f000U & (((IData)(vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_mmr__DOT__u_reg__DOT__up_fnumhi_ch)
                          ? (IData)(vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_mmr__DOT__din_copy)
                          : (vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_mmr__DOT__u_reg__DOT__chcfg 
                             >> 0xcU)) << 0xcU)) | 
           ((0xff0U & (((IData)(vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_mmr__DOT__u_reg__DOT__up_fnumlo_ch)
                         ? (IData)(vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_mmr__DOT__din_copy)
                         : (vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_mmr__DOT__u_reg__DOT__chcfg 
                            >> 4U)) << 4U)) | (0xfU 
                                               & ((IData)(vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_mmr__DOT__u_reg__DOT__up_fbcon_ch)
                                                   ? (IData)(vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_mmr__DOT__din_copy)
                                                   : vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_mmr__DOT__u_reg__DOT__chcfg))));
    vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_mmr__DOT__u_reg__DOT__chcfg1_in 
        = ((1U == (IData)(vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_mmr__DOT__u_reg__DOT__group))
            ? vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_mmr__DOT__u_reg__DOT__chcfg_inmux
            : vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_mmr__DOT__u_reg__DOT__chcfg1_out);
    vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_mmr__DOT__block_I 
        = (7U & (vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_mmr__DOT__u_reg__DOT__chcfg 
                 >> 0xeU));
    vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_mmr__DOT__fnum_I 
        = (0x3ffU & (vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_mmr__DOT__u_reg__DOT__chcfg 
                     >> 4U));
    vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_mmr__DOT__u_reg__DOT__keyon_csr 
        = (1U & (vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_mmr__DOT__u_reg__DOT__chcfg 
                 >> 0x11U));
    vlSelf->pcxt_phoenix__DOT__video__DOT__cga = (1U 
                                                  & ((~ (IData)(vlSelf->pcxt_phoenix__DOT__video__DOT__m13)) 
                                                     & (~ (IData)(vlSelf->pcxt_phoenix__DOT__video__DOT__m11))));
    vlSelf->pcxt_phoenix__DOT__PIC_DOUT = ((1U & (IData)(vlSelf->pcxt_phoenix__DOT__PORT_ADDR))
                                            ? ((0x80U 
                                                & (IData)(vlSelf->pcxt_phoenix__DOT__PORT_ADDR))
                                                ? (IData)(vlSelf->pcxt_phoenix__DOT__pic__DOT__IMR_s)
                                                : (IData)(vlSelf->pcxt_phoenix__DOT__pic__DOT__IMR_m))
                                            : ((IData)(vlSelf->pcxt_phoenix__DOT__pic__DOT__RIS)
                                                ? (
                                                   (0x80U 
                                                    & (IData)(vlSelf->pcxt_phoenix__DOT__PORT_ADDR))
                                                    ? 
                                                   ((0x10U 
                                                     & ((IData)(vlSelf->pcxt_phoenix__DOT__pic__DOT__ISR) 
                                                        << 1U)) 
                                                    | (1U 
                                                       & ((IData)(vlSelf->pcxt_phoenix__DOT__pic__DOT__ISR) 
                                                          >> 2U)))
                                                    : 
                                                   (0x13U 
                                                    & (IData)(vlSelf->pcxt_phoenix__DOT__pic__DOT__ISR)))
                                                : (
                                                   (0x80U 
                                                    & (IData)(vlSelf->pcxt_phoenix__DOT__PORT_ADDR))
                                                    ? 
                                                   ((0x10U 
                                                     & ((IData)(vlSelf->pcxt_phoenix__DOT__pic__DOT__IRR) 
                                                        << 1U)) 
                                                    | (1U 
                                                       & ((IData)(vlSelf->pcxt_phoenix__DOT__pic__DOT__IRR) 
                                                          >> 2U)))
                                                    : 
                                                   (0x13U 
                                                    & (IData)(vlSelf->pcxt_phoenix__DOT__pic__DOT__IRR)))));
    vlSelf->pcxt_phoenix__DOT__pic__DOT__dout = vlSelf->pcxt_phoenix__DOT__PIC_DOUT;
    vlSelf->pcxt_phoenix__DOT__kbc__DOT__dout = vlSelf->pcxt_phoenix__DOT__KB_DOUT;
    vlSelf->pcxt_phoenix__DOT__TIMER_DOUT = ((IData)(vlSelf->pcxt_phoenix__DOT__pit__DOT__a0)
                                              ? (IData)(vlSelf->pcxt_phoenix__DOT__pit__DOT__dout0)
                                              : (IData)(vlSelf->pcxt_phoenix__DOT__pit__DOT__dout2));
    vlSelf->pcxt_phoenix__DOT__vid_sel = ((IData)(vlSelf->pcxt_phoenix__DOT__video__DOT__crtc_cs) 
                                          | ((IData)(vlSelf->pcxt_phoenix__DOT__video__DOT__mode_cs) 
                                             | ((IData)(vlSelf->pcxt_phoenix__DOT__video__DOT__color_cs) 
                                                | ((IData)(vlSelf->pcxt_phoenix__DOT__video__DOT__status_cs) 
                                                   | (IData)(vlSelf->pcxt_phoenix__DOT__video__DOT__dac_cs)))));
    vlSelf->pcxt_phoenix__DOT__vid_dout = vlSelf->pcxt_phoenix__DOT__video__DOT__io_rdata;
    pcxt_phoenix__DOT____VdfgExtracted_h2aae540c__0 
        = ((IData)(vlSelf->pcxt_phoenix__DOT__sd_port) 
           | (IData)(vlSelf->pcxt_phoenix__DOT__sd_port2));
    if ((1U & (~ ((((((((0U == (IData)(vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__ICODE1)) 
                        | (1U == (IData)(vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__ICODE1))) 
                       | (2U == (IData)(vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__ICODE1))) 
                      | (3U == (IData)(vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__ICODE1))) 
                     | (4U == (IData)(vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__ICODE1))) 
                    | (5U == (IData)(vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__ICODE1))) 
                   | (6U == (IData)(vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__ICODE1))) 
                  | (7U == (IData)(vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__ICODE1)))))) {
        if ((1U & (~ ((((((((8U == (IData)(vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__ICODE1)) 
                            | (9U == (IData)(vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__ICODE1))) 
                           | (0xaU == (IData)(vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__ICODE1))) 
                          | (0xbU == (IData)(vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__ICODE1))) 
                         | (0xcU == (IData)(vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__ICODE1))) 
                        | (0xdU == (IData)(vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__ICODE1))) 
                       | (0xeU == (IData)(vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__ICODE1))) 
                      | (0xfU == (IData)(vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__ICODE1)))))) {
            if ((1U & (~ ((((((((0x10U == (IData)(vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__ICODE1)) 
                                | (0x11U == (IData)(vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__ICODE1))) 
                               | (0x12U == (IData)(vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__ICODE1))) 
                              | (0x13U == (IData)(vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__ICODE1))) 
                             | (0x14U == (IData)(vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__ICODE1))) 
                            | (0x15U == (IData)(vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__ICODE1))) 
                           | (0x16U == (IData)(vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__ICODE1))) 
                          | (0x17U == (IData)(vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__ICODE1)))))) {
                if ((1U & (~ ((((((((0x18U == (IData)(vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__ICODE1)) 
                                    | (0x19U == (IData)(vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__ICODE1))) 
                                   | (0x1aU == (IData)(vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__ICODE1))) 
                                  | (0x1bU == (IData)(vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__ICODE1))) 
                                 | (0x1cU == (IData)(vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__ICODE1))) 
                                | (0x1dU == (IData)(vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__ICODE1))) 
                               | (0x1eU == (IData)(vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__ICODE1))) 
                              | (0x1fU == (IData)(vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__ICODE1)))))) {
                    if ((1U & (~ ((((((((0x20U == (IData)(vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__ICODE1)) 
                                        | (0x21U == (IData)(vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__ICODE1))) 
                                       | (0x22U == (IData)(vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__ICODE1))) 
                                      | (0x23U == (IData)(vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__ICODE1))) 
                                     | (0x24U == (IData)(vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__ICODE1))) 
                                    | (0x25U == (IData)(vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__ICODE1))) 
                                   | (0x26U == (IData)(vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__ICODE1))) 
                                  | (0x27U == (IData)(vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__ICODE1)))))) {
                        if ((1U & (~ ((((((((0x28U 
                                             == (IData)(vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__ICODE1)) 
                                            | (0x29U 
                                               == (IData)(vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__ICODE1))) 
                                           | (0x2aU 
                                              == (IData)(vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__ICODE1))) 
                                          | (0x2bU 
                                             == (IData)(vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__ICODE1))) 
                                         | (0x2cU == (IData)(vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__ICODE1))) 
                                        | (0x2dU == (IData)(vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__ICODE1))) 
                                       | (0x2eU == (IData)(vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__ICODE1))) 
                                      | (0x2fU == (IData)(vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__ICODE1)))))) {
                            if (((((((((0x30U == (IData)(vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__ICODE1)) 
                                       | (0x31U == (IData)(vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__ICODE1))) 
                                      | (0x32U == (IData)(vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__ICODE1))) 
                                     | (0x33U == (IData)(vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__ICODE1))) 
                                    | (0x34U == (IData)(vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__ICODE1))) 
                                   | (0x35U == (IData)(vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__ICODE1))) 
                                  | (0x36U == (IData)(vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__ICODE1))) 
                                 | (0x37U == (IData)(vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__ICODE1)))) {
                                if ((0x30U != (IData)(vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__ICODE1))) {
                                    if ((0x31U != (IData)(vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__ICODE1))) {
                                        if ((0x32U 
                                             != (IData)(vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__ICODE1))) {
                                            if ((0x33U 
                                                 != (IData)(vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__ICODE1))) {
                                                if (
                                                    (0x34U 
                                                     != (IData)(vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__ICODE1))) {
                                                    if (
                                                        (0x35U 
                                                         != (IData)(vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__ICODE1))) {
                                                        if (
                                                            (0x36U 
                                                             == (IData)(vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__ICODE1))) {
                                                            if (
                                                                (8U 
                                                                 & (IData)(vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__STAGE))) {
                                                                if (
                                                                    (1U 
                                                                     & (~ 
                                                                        vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__FETCH
                                                                        [5U]))) {
                                                                    if (
                                                                        (8U 
                                                                         != 
                                                                         ((8U 
                                                                           & (vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__FETCH
                                                                              [5U] 
                                                                              << 2U)) 
                                                                          | (7U 
                                                                             & (IData)(vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__STAGE))))) {
                                                                        if (
                                                                            (1U 
                                                                             & (~ 
                                                                                ((9U 
                                                                                == 
                                                                                ((8U 
                                                                                & (vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__FETCH
                                                                                [5U] 
                                                                                << 2U)) 
                                                                                | (7U 
                                                                                & (IData)(vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__STAGE)))) 
                                                                                | (0U 
                                                                                == 
                                                                                ((8U 
                                                                                & (vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__FETCH
                                                                                [5U] 
                                                                                << 2U)) 
                                                                                | (7U 
                                                                                & (IData)(vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__STAGE)))))))) {
                                                                            if (
                                                                                (1U 
                                                                                & (~ 
                                                                                ((0xaU 
                                                                                == 
                                                                                ((8U 
                                                                                & (vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__FETCH
                                                                                [5U] 
                                                                                << 2U)) 
                                                                                | (7U 
                                                                                & (IData)(vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__STAGE)))) 
                                                                                | (1U 
                                                                                == 
                                                                                ((8U 
                                                                                & (vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__FETCH
                                                                                [5U] 
                                                                                << 2U)) 
                                                                                | (7U 
                                                                                & (IData)(vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__STAGE)))))))) {
                                                                                if (
                                                                                ((0xbU 
                                                                                == 
                                                                                ((8U 
                                                                                & (vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__FETCH
                                                                                [5U] 
                                                                                << 2U)) 
                                                                                | (7U 
                                                                                & (IData)(vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__STAGE)))) 
                                                                                | (2U 
                                                                                == 
                                                                                ((8U 
                                                                                & (vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__FETCH
                                                                                [5U] 
                                                                                << 2U)) 
                                                                                | (7U 
                                                                                & (IData)(vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__STAGE)))))) {
                                                                                vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__NULLSEG = 1U;
                                                                                } else if (
                                                                                ((0xcU 
                                                                                == 
                                                                                ((8U 
                                                                                & (vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__FETCH
                                                                                [5U] 
                                                                                << 2U)) 
                                                                                | (7U 
                                                                                & (IData)(vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__STAGE)))) 
                                                                                | (3U 
                                                                                == 
                                                                                ((8U 
                                                                                & (vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__FETCH
                                                                                [5U] 
                                                                                << 2U)) 
                                                                                | (7U 
                                                                                & (IData)(vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__STAGE)))))) {
                                                                                vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__NULLSEG = 1U;
                                                                                }
                                                                            }
                                                                        }
                                                                    }
                                                                }
                                                            }
                                                        }
                                                    }
                                                }
                                            }
                                        }
                                    }
                                }
                            }
                        }
                    }
                    if (((((((((0x20U == (IData)(vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__ICODE1)) 
                               | (0x21U == (IData)(vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__ICODE1))) 
                              | (0x22U == (IData)(vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__ICODE1))) 
                             | (0x23U == (IData)(vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__ICODE1))) 
                            | (0x24U == (IData)(vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__ICODE1))) 
                           | (0x25U == (IData)(vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__ICODE1))) 
                          | (0x26U == (IData)(vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__ICODE1))) 
                         | (0x27U == (IData)(vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__ICODE1)))) {
                        if ((0x20U == (IData)(vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__ICODE1))) {
                            if ((1U & (IData)(vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__STAGE))) {
                                vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__DECCX 
                                    = (1U & ((IData)(vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__CPUStatus) 
                                             >> 4U));
                            }
                        } else if ((0x21U == (IData)(vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__ICODE1))) {
                            if ((0U != (3U & (IData)(vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__STAGE)))) {
                                if ((1U != (3U & (IData)(vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__STAGE)))) {
                                    if ((2U == (3U 
                                                & (IData)(vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__STAGE)))) {
                                        vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__DECCX 
                                            = (1U & 
                                               ((IData)(vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__CPUStatus) 
                                                >> 4U));
                                    }
                                }
                            }
                        } else if ((0x22U == (IData)(vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__ICODE1))) {
                            if ((1U & (IData)(vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__STAGE))) {
                                vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__DECCX 
                                    = (1U & ((IData)(vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__CPUStatus) 
                                             >> 4U));
                            }
                        } else if ((0x23U == (IData)(vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__ICODE1))) {
                            if ((1U & (IData)(vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__STAGE))) {
                                vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__DECCX 
                                    = (1U & ((IData)(vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__CPUStatus) 
                                             >> 4U));
                            }
                        } else if ((0x24U == (IData)(vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__ICODE1))) {
                            vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__DECCX 
                                = (((IData)(vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__CPUStatus) 
                                    >> 4U) & (0U != (IData)(vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__CXZ)));
                        } else if ((0x25U == (IData)(vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__ICODE1))) {
                            if ((1U & (IData)(vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__STAGE))) {
                                vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__DECCX 
                                    = (1U & ((IData)(vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__CPUStatus) 
                                             >> 4U));
                            }
                        } else if ((0x26U == (IData)(vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__ICODE1))) {
                            if ((1U & (IData)(vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__STAGE))) {
                                vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__DECCX 
                                    = (1U & ((IData)(vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__CPUStatus) 
                                             >> 4U));
                            }
                        }
                    } else if (((((((((0x28U == (IData)(vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__ICODE1)) 
                                      | (0x29U == (IData)(vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__ICODE1))) 
                                     | (0x2aU == (IData)(vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__ICODE1))) 
                                    | (0x2bU == (IData)(vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__ICODE1))) 
                                   | (0x2cU == (IData)(vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__ICODE1))) 
                                  | (0x2dU == (IData)(vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__ICODE1))) 
                                 | (0x2eU == (IData)(vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__ICODE1))) 
                                | (0x2fU == (IData)(vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__ICODE1)))) {
                        if ((0x28U != (IData)(vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__ICODE1))) {
                            if ((0x29U != (IData)(vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__ICODE1))) {
                                if ((0x2aU != (IData)(vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__ICODE1))) {
                                    if ((0x2bU != (IData)(vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__ICODE1))) {
                                        if ((0x2cU 
                                             != (IData)(vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__ICODE1))) {
                                            if ((0x2dU 
                                                 == (IData)(vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__ICODE1))) {
                                                vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__DECCX 
                                                    = 
                                                    ((vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__FETCH
                                                      [0U] 
                                                      >> 7U) 
                                                     & (3U 
                                                        != 
                                                        (3U 
                                                         & vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__FETCH
                                                         [0U])));
                                            }
                                        }
                                    }
                                }
                            }
                        }
                    }
                }
            }
        }
        if (((((((((8U == (IData)(vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__ICODE1)) 
                   | (9U == (IData)(vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__ICODE1))) 
                  | (0xaU == (IData)(vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__ICODE1))) 
                 | (0xbU == (IData)(vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__ICODE1))) 
                | (0xcU == (IData)(vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__ICODE1))) 
               | (0xdU == (IData)(vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__ICODE1))) 
              | (0xeU == (IData)(vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__ICODE1))) 
             | (0xfU == (IData)(vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__ICODE1)))) {
            if ((8U == (IData)(vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__ICODE1))) {
                vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__PUSH_SP 
                    = (((vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__FETCH
                         [0U] >> 6U) & (4U == (7U & 
                                               vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__FETCH
                                               [0U])))
                        ? 1U : 0U);
            }
        }
    }
    vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__REGS__DOT__DECCX 
        = vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__DECCX;
    vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__IPWSEL = 1U;
    if (((((((((0U == (IData)(vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__ICODE1)) 
               | (1U == (IData)(vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__ICODE1))) 
              | (2U == (IData)(vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__ICODE1))) 
             | (3U == (IData)(vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__ICODE1))) 
            | (4U == (IData)(vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__ICODE1))) 
           | (5U == (IData)(vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__ICODE1))) 
          | (6U == (IData)(vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__ICODE1))) 
         | (7U == (IData)(vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__ICODE1)))) {
        if ((0U != (IData)(vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__ICODE1))) {
            if ((1U != (IData)(vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__ICODE1))) {
                if ((2U != (IData)(vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__ICODE1))) {
                    if ((3U != (IData)(vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__ICODE1))) {
                        if ((4U == (IData)(vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__ICODE1))) {
                            vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__status 
                                = (4U | ((0x38U & (IData)(vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__CPUStatus)) 
                                         | (3U & (vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__FETCH
                                                  [0U] 
                                                  >> 3U))));
                        } else if ((5U == (IData)(vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__ICODE1))) {
                            vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__status 
                                = (0x10U | ((0x20U 
                                             & (IData)(vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__CPUStatus)) 
                                            | ((8U 
                                                & (vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__FETCH
                                                   [0U] 
                                                   << 3U)) 
                                               | (7U 
                                                  & (IData)(vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__CPUStatus)))));
                        } else if ((6U == (IData)(vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__ICODE1))) {
                            vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__status 
                                = (0x20U | (0x1fU & (IData)(vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__CPUStatus)));
                        }
                        if ((4U != (IData)(vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__ICODE1))) {
                            if ((5U != (IData)(vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__ICODE1))) {
                                if ((6U != (IData)(vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__ICODE1))) {
                                    if ((1U & vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__FETCH
                                         [0U])) {
                                        if ((0x20U 
                                             & vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__FETCH
                                             [1U])) {
                                            if ((1U 
                                                 & (~ 
                                                    (vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__FETCH
                                                     [1U] 
                                                     >> 4U)))) {
                                                if (
                                                    (8U 
                                                     & vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__FETCH
                                                     [1U])) {
                                                    if (
                                                        (1U 
                                                         != 
                                                         ((6U 
                                                           & ((IData)(vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__STAGE) 
                                                              << 1U)) 
                                                          | (1U 
                                                             & (vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__FETCH
                                                                [1U] 
                                                                >> 4U))))) {
                                                        if (
                                                            ((3U 
                                                              == 
                                                              ((6U 
                                                                & ((IData)(vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__STAGE) 
                                                                   << 1U)) 
                                                               | (1U 
                                                                  & (vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__FETCH
                                                                     [1U] 
                                                                     >> 4U)))) 
                                                             | (0U 
                                                                == 
                                                                ((6U 
                                                                  & ((IData)(vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__STAGE) 
                                                                     << 1U)) 
                                                                 | (1U 
                                                                    & (vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__FETCH
                                                                       [1U] 
                                                                       >> 4U)))))) {
                                                            vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__DOSEL = 3U;
                                                        } else if (
                                                                   (1U 
                                                                    & (~ 
                                                                       ((5U 
                                                                         == 
                                                                         ((6U 
                                                                           & ((IData)(vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__STAGE) 
                                                                              << 1U)) 
                                                                          | (1U 
                                                                             & (vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__FETCH
                                                                                [1U] 
                                                                                >> 4U)))) 
                                                                        | (2U 
                                                                           == 
                                                                           ((6U 
                                                                             & ((IData)(vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__STAGE) 
                                                                                << 1U)) 
                                                                            | (1U 
                                                                               & (vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__FETCH
                                                                                [1U] 
                                                                                >> 4U)))))))) {
                                                            if (
                                                                ((7U 
                                                                  == 
                                                                  ((6U 
                                                                    & ((IData)(vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__STAGE) 
                                                                       << 1U)) 
                                                                   | (1U 
                                                                      & (vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__FETCH
                                                                         [1U] 
                                                                         >> 4U)))) 
                                                                 | (4U 
                                                                    == 
                                                                    ((6U 
                                                                      & ((IData)(vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__STAGE) 
                                                                         << 1U)) 
                                                                     | (1U 
                                                                        & (vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__FETCH
                                                                           [1U] 
                                                                           >> 4U)))))) {
                                                                vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__DOSEL = 1U;
                                                            }
                                                        }
                                                        if (
                                                            (1U 
                                                             & (~ 
                                                                ((3U 
                                                                  == 
                                                                  ((6U 
                                                                    & ((IData)(vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__STAGE) 
                                                                       << 1U)) 
                                                                   | (1U 
                                                                      & (vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__FETCH
                                                                         [1U] 
                                                                         >> 4U)))) 
                                                                 | (0U 
                                                                    == 
                                                                    ((6U 
                                                                      & ((IData)(vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__STAGE) 
                                                                         << 1U)) 
                                                                     | (1U 
                                                                        & (vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__FETCH
                                                                           [1U] 
                                                                           >> 4U)))))))) {
                                                            if (
                                                                (1U 
                                                                 & (~ 
                                                                    ((5U 
                                                                      == 
                                                                      ((6U 
                                                                        & ((IData)(vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__STAGE) 
                                                                           << 1U)) 
                                                                       | (1U 
                                                                          & (vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__FETCH
                                                                             [1U] 
                                                                             >> 4U)))) 
                                                                     | (2U 
                                                                        == 
                                                                        ((6U 
                                                                          & ((IData)(vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__STAGE) 
                                                                             << 1U)) 
                                                                         | (1U 
                                                                            & (vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__FETCH
                                                                               [1U] 
                                                                               >> 4U)))))))) {
                                                                if (
                                                                    ((7U 
                                                                      == 
                                                                      ((6U 
                                                                        & ((IData)(vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__STAGE) 
                                                                           << 1U)) 
                                                                       | (1U 
                                                                          & (vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__FETCH
                                                                             [1U] 
                                                                             >> 4U)))) 
                                                                     | (4U 
                                                                        == 
                                                                        ((6U 
                                                                          & ((IData)(vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__STAGE) 
                                                                             << 1U)) 
                                                                         | (1U 
                                                                            & (vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__FETCH
                                                                               [1U] 
                                                                               >> 4U)))))) {
                                                                    vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__IPWSEL = 0U;
                                                                }
                                                            }
                                                        }
                                                    }
                                                } else if (
                                                           (1U 
                                                            & (~ 
                                                               ((~ (IData)(vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__STAGE)) 
                                                                & (~ (IData)(
                                                                             (3U 
                                                                              == (IData)(vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__MOD)))))))) {
                                                    vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__DOSEL = 1U;
                                                    vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__IPWSEL = 0U;
                                                }
                                            }
                                        } else if (
                                                   (0x10U 
                                                    & vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__FETCH
                                                    [1U])) {
                                            if ((8U 
                                                 & vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__FETCH
                                                 [1U])) {
                                                if (
                                                    (1U 
                                                     != 
                                                     ((6U 
                                                       & ((IData)(vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__STAGE) 
                                                          << 1U)) 
                                                      | (1U 
                                                         & (vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__FETCH
                                                            [1U] 
                                                            >> 4U))))) {
                                                    if (
                                                        ((3U 
                                                          == 
                                                          ((6U 
                                                            & ((IData)(vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__STAGE) 
                                                               << 1U)) 
                                                           | (1U 
                                                              & (vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__FETCH
                                                                 [1U] 
                                                                 >> 4U)))) 
                                                         | (0U 
                                                            == 
                                                            ((6U 
                                                              & ((IData)(vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__STAGE) 
                                                                 << 1U)) 
                                                             | (1U 
                                                                & (vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__FETCH
                                                                   [1U] 
                                                                   >> 4U)))))) {
                                                        vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__DOSEL = 3U;
                                                    } else if (
                                                               (1U 
                                                                & (~ 
                                                                   ((5U 
                                                                     == 
                                                                     ((6U 
                                                                       & ((IData)(vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__STAGE) 
                                                                          << 1U)) 
                                                                      | (1U 
                                                                         & (vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__FETCH
                                                                            [1U] 
                                                                            >> 4U)))) 
                                                                    | (2U 
                                                                       == 
                                                                       ((6U 
                                                                         & ((IData)(vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__STAGE) 
                                                                            << 1U)) 
                                                                        | (1U 
                                                                           & (vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__FETCH
                                                                              [1U] 
                                                                              >> 4U)))))))) {
                                                        if (
                                                            ((7U 
                                                              == 
                                                              ((6U 
                                                                & ((IData)(vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__STAGE) 
                                                                   << 1U)) 
                                                               | (1U 
                                                                  & (vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__FETCH
                                                                     [1U] 
                                                                     >> 4U)))) 
                                                             | (4U 
                                                                == 
                                                                ((6U 
                                                                  & ((IData)(vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__STAGE) 
                                                                     << 1U)) 
                                                                 | (1U 
                                                                    & (vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__FETCH
                                                                       [1U] 
                                                                       >> 4U)))))) {
                                                            vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__DOSEL = 1U;
                                                        }
                                                    }
                                                    if (
                                                        (1U 
                                                         & (~ 
                                                            ((3U 
                                                              == 
                                                              ((6U 
                                                                & ((IData)(vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__STAGE) 
                                                                   << 1U)) 
                                                               | (1U 
                                                                  & (vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__FETCH
                                                                     [1U] 
                                                                     >> 4U)))) 
                                                             | (0U 
                                                                == 
                                                                ((6U 
                                                                  & ((IData)(vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__STAGE) 
                                                                     << 1U)) 
                                                                 | (1U 
                                                                    & (vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__FETCH
                                                                       [1U] 
                                                                       >> 4U)))))))) {
                                                        if (
                                                            (1U 
                                                             & (~ 
                                                                ((5U 
                                                                  == 
                                                                  ((6U 
                                                                    & ((IData)(vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__STAGE) 
                                                                       << 1U)) 
                                                                   | (1U 
                                                                      & (vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__FETCH
                                                                         [1U] 
                                                                         >> 4U)))) 
                                                                 | (2U 
                                                                    == 
                                                                    ((6U 
                                                                      & ((IData)(vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__STAGE) 
                                                                         << 1U)) 
                                                                     | (1U 
                                                                        & (vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__FETCH
                                                                           [1U] 
                                                                           >> 4U)))))))) {
                                                            if (
                                                                ((7U 
                                                                  == 
                                                                  ((6U 
                                                                    & ((IData)(vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__STAGE) 
                                                                       << 1U)) 
                                                                   | (1U 
                                                                      & (vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__FETCH
                                                                         [1U] 
                                                                         >> 4U)))) 
                                                                 | (4U 
                                                                    == 
                                                                    ((6U 
                                                                      & ((IData)(vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__STAGE) 
                                                                         << 1U)) 
                                                                     | (1U 
                                                                        & (vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__FETCH
                                                                           [1U] 
                                                                           >> 4U)))))) {
                                                                vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__IPWSEL = 0U;
                                                            }
                                                        }
                                                    }
                                                }
                                            } else if (
                                                       (1U 
                                                        & (~ 
                                                           ((~ (IData)(vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__STAGE)) 
                                                            & (~ (IData)(
                                                                         (3U 
                                                                          == (IData)(vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__MOD)))))))) {
                                                vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__DOSEL = 1U;
                                                vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__IPWSEL = 0U;
                                            }
                                        }
                                    }
                                }
                            }
                        }
                    }
                    if ((3U == (IData)(vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__ICODE1))) {
                        vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__EAC = 6U;
                        vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__RBSEL = 0U;
                    } else if ((4U != (IData)(vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__ICODE1))) {
                        if ((5U != (IData)(vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__ICODE1))) {
                            if ((6U != (IData)(vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__ICODE1))) {
                                if ((1U & vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__FETCH
                                     [0U])) {
                                    if ((0x20U & vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__FETCH
                                         [1U])) {
                                        if ((0x10U 
                                             & vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__FETCH
                                             [1U])) {
                                            if ((1U 
                                                 & (~ 
                                                    (vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__FETCH
                                                     [1U] 
                                                     >> 3U)))) {
                                                if (
                                                    (1U 
                                                     & ((3U 
                                                         == (IData)(vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__MOD)) 
                                                        | (IData)(vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__STAGE)))) {
                                                    vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__EAC = 8U;
                                                }
                                            }
                                        } else if (
                                                   (8U 
                                                    & vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__FETCH
                                                    [1U])) {
                                            if ((1U 
                                                 == 
                                                 ((6U 
                                                   & ((IData)(vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__STAGE) 
                                                      << 1U)) 
                                                  | (1U 
                                                     & (vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__FETCH
                                                        [1U] 
                                                        >> 4U))))) {
                                                vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__EAC = 8U;
                                            } else if (
                                                       (1U 
                                                        & (~ 
                                                           ((3U 
                                                             == 
                                                             ((6U 
                                                               & ((IData)(vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__STAGE) 
                                                                  << 1U)) 
                                                              | (1U 
                                                                 & (vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__FETCH
                                                                    [1U] 
                                                                    >> 4U)))) 
                                                            | (0U 
                                                               == 
                                                               ((6U 
                                                                 & ((IData)(vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__STAGE) 
                                                                    << 1U)) 
                                                                | (1U 
                                                                   & (vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__FETCH
                                                                      [1U] 
                                                                      >> 4U)))))))) {
                                                if (
                                                    ((5U 
                                                      == 
                                                      ((6U 
                                                        & ((IData)(vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__STAGE) 
                                                           << 1U)) 
                                                       | (1U 
                                                          & (vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__FETCH
                                                             [1U] 
                                                             >> 4U)))) 
                                                     | (2U 
                                                        == 
                                                        ((6U 
                                                          & ((IData)(vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__STAGE) 
                                                             << 1U)) 
                                                         | (1U 
                                                            & (vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__FETCH
                                                               [1U] 
                                                               >> 4U)))))) {
                                                    vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__EAC = 0xbU;
                                                } else if (
                                                           ((7U 
                                                             == 
                                                             ((6U 
                                                               & ((IData)(vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__STAGE) 
                                                                  << 1U)) 
                                                              | (1U 
                                                                 & (vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__FETCH
                                                                    [1U] 
                                                                    >> 4U)))) 
                                                            | (4U 
                                                               == 
                                                               ((6U 
                                                                 & ((IData)(vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__STAGE) 
                                                                    << 1U)) 
                                                                | (1U 
                                                                   & (vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__FETCH
                                                                      [1U] 
                                                                      >> 4U)))))) {
                                                    vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__EAC = 8U;
                                                }
                                            }
                                        } else if (
                                                   (1U 
                                                    & (~ 
                                                       ((~ (IData)(vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__STAGE)) 
                                                        & (~ (IData)(
                                                                     (3U 
                                                                      == (IData)(vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__MOD)))))))) {
                                            vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__EAC = 8U;
                                        }
                                        if ((1U & (~ 
                                                   (vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__FETCH
                                                    [1U] 
                                                    >> 4U)))) {
                                            if ((8U 
                                                 & vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__FETCH
                                                 [1U])) {
                                                if (
                                                    (1U 
                                                     == 
                                                     ((6U 
                                                       & ((IData)(vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__STAGE) 
                                                          << 1U)) 
                                                      | (1U 
                                                         & (vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__FETCH
                                                            [1U] 
                                                            >> 4U))))) {
                                                    vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__RBSEL = 1U;
                                                } else if (
                                                           ((3U 
                                                             == 
                                                             ((6U 
                                                               & ((IData)(vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__STAGE) 
                                                                  << 1U)) 
                                                              | (1U 
                                                                 & (vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__FETCH
                                                                    [1U] 
                                                                    >> 4U)))) 
                                                            | (0U 
                                                               == 
                                                               ((6U 
                                                                 & ((IData)(vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__STAGE) 
                                                                    << 1U)) 
                                                                | (1U 
                                                                   & (vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__FETCH
                                                                      [1U] 
                                                                      >> 4U)))))) {
                                                    vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__RBSEL = 4U;
                                                }
                                            }
                                        }
                                    } else if ((0x10U 
                                                & vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__FETCH
                                                [1U])) {
                                        if ((8U & vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__FETCH
                                             [1U])) {
                                            if ((1U 
                                                 == 
                                                 ((6U 
                                                   & ((IData)(vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__STAGE) 
                                                      << 1U)) 
                                                  | (1U 
                                                     & (vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__FETCH
                                                        [1U] 
                                                        >> 4U))))) {
                                                vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__EAC = 8U;
                                                vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__RBSEL = 1U;
                                            } else {
                                                if (
                                                    (1U 
                                                     & (~ 
                                                        ((3U 
                                                          == 
                                                          ((6U 
                                                            & ((IData)(vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__STAGE) 
                                                               << 1U)) 
                                                           | (1U 
                                                              & (vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__FETCH
                                                                 [1U] 
                                                                 >> 4U)))) 
                                                         | (0U 
                                                            == 
                                                            ((6U 
                                                              & ((IData)(vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__STAGE) 
                                                                 << 1U)) 
                                                             | (1U 
                                                                & (vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__FETCH
                                                                   [1U] 
                                                                   >> 4U)))))))) {
                                                    if (
                                                        ((5U 
                                                          == 
                                                          ((6U 
                                                            & ((IData)(vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__STAGE) 
                                                               << 1U)) 
                                                           | (1U 
                                                              & (vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__FETCH
                                                                 [1U] 
                                                                 >> 4U)))) 
                                                         | (2U 
                                                            == 
                                                            ((6U 
                                                              & ((IData)(vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__STAGE) 
                                                                 << 1U)) 
                                                             | (1U 
                                                                & (vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__FETCH
                                                                   [1U] 
                                                                   >> 4U)))))) {
                                                        vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__EAC = 0xbU;
                                                    } else if (
                                                               ((7U 
                                                                 == 
                                                                 ((6U 
                                                                   & ((IData)(vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__STAGE) 
                                                                      << 1U)) 
                                                                  | (1U 
                                                                     & (vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__FETCH
                                                                        [1U] 
                                                                        >> 4U)))) 
                                                                | (4U 
                                                                   == 
                                                                   ((6U 
                                                                     & ((IData)(vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__STAGE) 
                                                                        << 1U)) 
                                                                    | (1U 
                                                                       & (vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__FETCH
                                                                          [1U] 
                                                                          >> 4U)))))) {
                                                        vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__EAC = 8U;
                                                    }
                                                }
                                                if (
                                                    ((3U 
                                                      == 
                                                      ((6U 
                                                        & ((IData)(vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__STAGE) 
                                                           << 1U)) 
                                                       | (1U 
                                                          & (vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__FETCH
                                                             [1U] 
                                                             >> 4U)))) 
                                                     | (0U 
                                                        == 
                                                        ((6U 
                                                          & ((IData)(vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__STAGE) 
                                                             << 1U)) 
                                                         | (1U 
                                                            & (vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__FETCH
                                                               [1U] 
                                                               >> 4U)))))) {
                                                    vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__RBSEL = 4U;
                                                }
                                            }
                                        } else if (
                                                   (1U 
                                                    & (~ 
                                                       ((~ (IData)(vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__STAGE)) 
                                                        & (~ (IData)(
                                                                     (3U 
                                                                      == (IData)(vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__MOD)))))))) {
                                            vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__EAC = 8U;
                                        }
                                    }
                                }
                            }
                        }
                    }
                }
            }
            if ((1U == (IData)(vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__ICODE1))) {
                vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__ISEL 
                    = vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__ISELS;
            } else if ((2U == (IData)(vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__ICODE1))) {
                vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__ISEL = 0U;
            } else if ((3U != (IData)(vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__ICODE1))) {
                if ((4U != (IData)(vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__ICODE1))) {
                    if ((5U != (IData)(vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__ICODE1))) {
                        if ((6U != (IData)(vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__ICODE1))) {
                            if ((1U & vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__FETCH
                                 [0U])) {
                                if ((0x20U & vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__FETCH
                                     [1U])) {
                                    if ((1U & (~ (vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__FETCH
                                                  [1U] 
                                                  >> 4U)))) {
                                        if ((8U & vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__FETCH
                                             [1U])) {
                                            if ((1U 
                                                 != 
                                                 ((6U 
                                                   & ((IData)(vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__STAGE) 
                                                      << 1U)) 
                                                  | (1U 
                                                     & (vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__FETCH
                                                        [1U] 
                                                        >> 4U))))) {
                                                if (
                                                    (1U 
                                                     & (~ 
                                                        ((3U 
                                                          == 
                                                          ((6U 
                                                            & ((IData)(vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__STAGE) 
                                                               << 1U)) 
                                                           | (1U 
                                                              & (vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__FETCH
                                                                 [1U] 
                                                                 >> 4U)))) 
                                                         | (0U 
                                                            == 
                                                            ((6U 
                                                              & ((IData)(vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__STAGE) 
                                                                 << 1U)) 
                                                             | (1U 
                                                                & (vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__FETCH
                                                                   [1U] 
                                                                   >> 4U)))))))) {
                                                    if (
                                                        (1U 
                                                         & (~ 
                                                            ((5U 
                                                              == 
                                                              ((6U 
                                                                & ((IData)(vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__STAGE) 
                                                                   << 1U)) 
                                                               | (1U 
                                                                  & (vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__FETCH
                                                                     [1U] 
                                                                     >> 4U)))) 
                                                             | (2U 
                                                                == 
                                                                ((6U 
                                                                  & ((IData)(vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__STAGE) 
                                                                     << 1U)) 
                                                                 | (1U 
                                                                    & (vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__FETCH
                                                                       [1U] 
                                                                       >> 4U)))))))) {
                                                        if (
                                                            ((7U 
                                                              == 
                                                              ((6U 
                                                                & ((IData)(vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__STAGE) 
                                                                   << 1U)) 
                                                               | (1U 
                                                                  & (vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__FETCH
                                                                     [1U] 
                                                                     >> 4U)))) 
                                                             | (4U 
                                                                == 
                                                                ((6U 
                                                                  & ((IData)(vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__STAGE) 
                                                                     << 1U)) 
                                                                 | (1U 
                                                                    & (vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__FETCH
                                                                       [1U] 
                                                                       >> 4U)))))) {
                                                            vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__ISEL = 1U;
                                                        }
                                                    }
                                                }
                                            }
                                        }
                                    }
                                } else if ((0x10U & 
                                            vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__FETCH
                                            [1U])) {
                                    if ((8U & vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__FETCH
                                         [1U])) {
                                        if ((1U != 
                                             ((6U & 
                                               ((IData)(vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__STAGE) 
                                                << 1U)) 
                                              | (1U 
                                                 & (vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__FETCH
                                                    [1U] 
                                                    >> 4U))))) {
                                            if ((1U 
                                                 & (~ 
                                                    ((3U 
                                                      == 
                                                      ((6U 
                                                        & ((IData)(vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__STAGE) 
                                                           << 1U)) 
                                                       | (1U 
                                                          & (vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__FETCH
                                                             [1U] 
                                                             >> 4U)))) 
                                                     | (0U 
                                                        == 
                                                        ((6U 
                                                          & ((IData)(vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__STAGE) 
                                                             << 1U)) 
                                                         | (1U 
                                                            & (vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__FETCH
                                                               [1U] 
                                                               >> 4U)))))))) {
                                                if (
                                                    (1U 
                                                     & (~ 
                                                        ((5U 
                                                          == 
                                                          ((6U 
                                                            & ((IData)(vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__STAGE) 
                                                               << 1U)) 
                                                           | (1U 
                                                              & (vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__FETCH
                                                                 [1U] 
                                                                 >> 4U)))) 
                                                         | (2U 
                                                            == 
                                                            ((6U 
                                                              & ((IData)(vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__STAGE) 
                                                                 << 1U)) 
                                                             | (1U 
                                                                & (vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__FETCH
                                                                   [1U] 
                                                                   >> 4U)))))))) {
                                                    if (
                                                        ((7U 
                                                          == 
                                                          ((6U 
                                                            & ((IData)(vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__STAGE) 
                                                               << 1U)) 
                                                           | (1U 
                                                              & (vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__FETCH
                                                                 [1U] 
                                                                 >> 4U)))) 
                                                         | (4U 
                                                            == 
                                                            ((6U 
                                                              & ((IData)(vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__STAGE) 
                                                                 << 1U)) 
                                                             | (1U 
                                                                & (vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__FETCH
                                                                   [1U] 
                                                                   >> 4U)))))) {
                                                        vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__ISEL = 1U;
                                                    }
                                                }
                                            }
                                        }
                                    }
                                }
                            }
                        }
                    }
                }
            }
        }
        if ((0U == (IData)(vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__ICODE1))) {
            vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__ASEL = 1U;
            if ((2U == (3U & (vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__FETCH
                              [0U] >> 1U)))) {
                vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__BBSEL = 3U;
            }
        } else if ((1U == (IData)(vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__ICODE1))) {
            vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__ASEL = 1U;
            vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__BBSEL = 2U;
        } else {
            if ((2U != (IData)(vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__ICODE1))) {
                if ((3U == (IData)(vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__ICODE1))) {
                    vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__ASEL = 0U;
                } else if ((4U != (IData)(vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__ICODE1))) {
                    if ((5U != (IData)(vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__ICODE1))) {
                        if ((6U != (IData)(vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__ICODE1))) {
                            if ((1U & vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__FETCH
                                 [0U])) {
                                if ((0x20U & vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__FETCH
                                     [1U])) {
                                    if ((0x10U & vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__FETCH
                                         [1U])) {
                                        if ((1U & (~ 
                                                   (vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__FETCH
                                                    [1U] 
                                                    >> 3U)))) {
                                            if ((1U 
                                                 & (~ 
                                                    ((3U 
                                                      == (IData)(vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__MOD)) 
                                                     | (IData)(vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__STAGE))))) {
                                                vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__ASEL = 1U;
                                            }
                                        }
                                    } else if ((8U 
                                                & vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__FETCH
                                                [1U])) {
                                        if ((1U != 
                                             ((6U & 
                                               ((IData)(vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__STAGE) 
                                                << 1U)) 
                                              | (1U 
                                                 & (vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__FETCH
                                                    [1U] 
                                                    >> 4U))))) {
                                            if (((3U 
                                                  == 
                                                  ((6U 
                                                    & ((IData)(vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__STAGE) 
                                                       << 1U)) 
                                                   | (1U 
                                                      & (vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__FETCH
                                                         [1U] 
                                                         >> 4U)))) 
                                                 | (0U 
                                                    == 
                                                    ((6U 
                                                      & ((IData)(vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__STAGE) 
                                                         << 1U)) 
                                                     | (1U 
                                                        & (vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__FETCH
                                                           [1U] 
                                                           >> 4U)))))) {
                                                vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__ASEL = 1U;
                                            }
                                        }
                                    } else if ((1U 
                                                & ((~ (IData)(vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__STAGE)) 
                                                   & (~ (IData)(
                                                                (3U 
                                                                 == (IData)(vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__MOD))))))) {
                                        vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__ASEL = 1U;
                                    }
                                } else if ((0x10U & 
                                            vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__FETCH
                                            [1U])) {
                                    if ((8U & vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__FETCH
                                         [1U])) {
                                        if ((1U != 
                                             ((6U & 
                                               ((IData)(vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__STAGE) 
                                                << 1U)) 
                                              | (1U 
                                                 & (vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__FETCH
                                                    [1U] 
                                                    >> 4U))))) {
                                            if (((3U 
                                                  == 
                                                  ((6U 
                                                    & ((IData)(vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__STAGE) 
                                                       << 1U)) 
                                                   | (1U 
                                                      & (vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__FETCH
                                                         [1U] 
                                                         >> 4U)))) 
                                                 | (0U 
                                                    == 
                                                    ((6U 
                                                      & ((IData)(vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__STAGE) 
                                                         << 1U)) 
                                                     | (1U 
                                                        & (vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__FETCH
                                                           [1U] 
                                                           >> 4U)))))) {
                                                vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__ASEL = 1U;
                                            }
                                        }
                                    } else if ((1U 
                                                & ((~ (IData)(vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__STAGE)) 
                                                   & (~ (IData)(
                                                                (3U 
                                                                 == (IData)(vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__MOD))))))) {
                                        vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__ASEL = 1U;
                                    }
                                } else {
                                    vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__ASEL = 1U;
                                }
                            } else if ((1U & (~ (vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__FETCH
                                                 [1U] 
                                                 >> 5U)))) {
                                if ((1U & (~ (vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__FETCH
                                              [1U] 
                                              >> 4U)))) {
                                    vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__ASEL = 1U;
                                }
                            }
                        }
                    }
                }
            }
            if ((2U == (IData)(vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__ICODE1))) {
                vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__BBSEL = 2U;
            } else if ((3U == (IData)(vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__ICODE1))) {
                vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__BBSEL = 1U;
            } else if ((4U != (IData)(vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__ICODE1))) {
                if ((5U != (IData)(vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__ICODE1))) {
                    if ((6U != (IData)(vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__ICODE1))) {
                        if ((1U & vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__FETCH
                             [0U])) {
                            if ((0x20U & vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__FETCH
                                 [1U])) {
                                if ((1U & (~ (vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__FETCH
                                              [1U] 
                                              >> 4U)))) {
                                    if ((8U & vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__FETCH
                                         [1U])) {
                                        if ((1U == 
                                             ((6U & 
                                               ((IData)(vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__STAGE) 
                                                << 1U)) 
                                              | (1U 
                                                 & (vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__FETCH
                                                    [1U] 
                                                    >> 4U))))) {
                                            vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__BBSEL = 3U;
                                        } else if (
                                                   ((3U 
                                                     == 
                                                     ((6U 
                                                       & ((IData)(vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__STAGE) 
                                                          << 1U)) 
                                                      | (1U 
                                                         & (vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__FETCH
                                                            [1U] 
                                                            >> 4U)))) 
                                                    | (0U 
                                                       == 
                                                       ((6U 
                                                         & ((IData)(vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__STAGE) 
                                                            << 1U)) 
                                                        | (1U 
                                                           & (vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__FETCH
                                                              [1U] 
                                                              >> 4U)))))) {
                                            vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__BBSEL = 1U;
                                        } else if (
                                                   (1U 
                                                    & (~ 
                                                       ((5U 
                                                         == 
                                                         ((6U 
                                                           & ((IData)(vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__STAGE) 
                                                              << 1U)) 
                                                          | (1U 
                                                             & (vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__FETCH
                                                                [1U] 
                                                                >> 4U)))) 
                                                        | (2U 
                                                           == 
                                                           ((6U 
                                                             & ((IData)(vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__STAGE) 
                                                                << 1U)) 
                                                            | (1U 
                                                               & (vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__FETCH
                                                                  [1U] 
                                                                  >> 4U)))))))) {
                                            if (((7U 
                                                  == 
                                                  ((6U 
                                                    & ((IData)(vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__STAGE) 
                                                       << 1U)) 
                                                   | (1U 
                                                      & (vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__FETCH
                                                         [1U] 
                                                         >> 4U)))) 
                                                 | (4U 
                                                    == 
                                                    ((6U 
                                                      & ((IData)(vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__STAGE) 
                                                         << 1U)) 
                                                     | (1U 
                                                        & (vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__FETCH
                                                           [1U] 
                                                           >> 4U)))))) {
                                                vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__BBSEL = 2U;
                                            }
                                        }
                                    }
                                }
                            } else if ((0x10U & vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__FETCH
                                        [1U])) {
                                if ((8U & vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__FETCH
                                     [1U])) {
                                    if ((1U == ((6U 
                                                 & ((IData)(vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__STAGE) 
                                                    << 1U)) 
                                                | (1U 
                                                   & (vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__FETCH
                                                      [1U] 
                                                      >> 4U))))) {
                                        vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__BBSEL = 3U;
                                    } else if (((3U 
                                                 == 
                                                 ((6U 
                                                   & ((IData)(vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__STAGE) 
                                                      << 1U)) 
                                                  | (1U 
                                                     & (vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__FETCH
                                                        [1U] 
                                                        >> 4U)))) 
                                                | (0U 
                                                   == 
                                                   ((6U 
                                                     & ((IData)(vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__STAGE) 
                                                        << 1U)) 
                                                    | (1U 
                                                       & (vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__FETCH
                                                          [1U] 
                                                          >> 4U)))))) {
                                        vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__BBSEL = 1U;
                                    } else if ((1U 
                                                & (~ 
                                                   ((5U 
                                                     == 
                                                     ((6U 
                                                       & ((IData)(vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__STAGE) 
                                                          << 1U)) 
                                                      | (1U 
                                                         & (vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__FETCH
                                                            [1U] 
                                                            >> 4U)))) 
                                                    | (2U 
                                                       == 
                                                       ((6U 
                                                         & ((IData)(vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__STAGE) 
                                                            << 1U)) 
                                                        | (1U 
                                                           & (vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__FETCH
                                                              [1U] 
                                                              >> 4U)))))))) {
                                        if (((7U == 
                                              ((6U 
                                                & ((IData)(vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__STAGE) 
                                                   << 1U)) 
                                               | (1U 
                                                  & (vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__FETCH
                                                     [1U] 
                                                     >> 4U)))) 
                                             | (4U 
                                                == 
                                                ((6U 
                                                  & ((IData)(vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__STAGE) 
                                                     << 1U)) 
                                                 | (1U 
                                                    & (vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__FETCH
                                                       [1U] 
                                                       >> 4U)))))) {
                                            vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__BBSEL = 2U;
                                        }
                                    }
                                }
                            }
                        }
                    }
                }
            }
        }
    } else {
        if (((((((((8U == (IData)(vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__ICODE1)) 
                   | (9U == (IData)(vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__ICODE1))) 
                  | (0xaU == (IData)(vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__ICODE1))) 
                 | (0xbU == (IData)(vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__ICODE1))) 
                | (0xcU == (IData)(vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__ICODE1))) 
               | (0xdU == (IData)(vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__ICODE1))) 
              | (0xeU == (IData)(vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__ICODE1))) 
             | (0xfU == (IData)(vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__ICODE1)))) {
            if ((8U != (IData)(vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__ICODE1))) {
                if ((9U != (IData)(vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__ICODE1))) {
                    if ((0xaU != (IData)(vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__ICODE1))) {
                        if ((0xbU == (IData)(vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__ICODE1))) {
                            if ((0U == (7U & (vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__FETCH
                                              [1U] 
                                              >> 3U)))) {
                                if ((1U & (IData)(vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__STAGE))) {
                                    vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__ASEL = 1U;
                                }
                            }
                        } else if ((0xcU != (IData)(vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__ICODE1))) {
                            if ((0xdU != (IData)(vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__ICODE1))) {
                                if ((0xeU == (IData)(vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__ICODE1))) {
                                    vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__ASEL = 1U;
                                }
                            }
                        }
                    }
                }
                if ((9U == (IData)(vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__ICODE1))) {
                    vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__ISEL = 0U;
                }
            }
            if ((8U == (IData)(vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__ICODE1))) {
                vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__EAC = 8U;
                vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__BBSEL 
                    = (1U | (2U & ((~ (vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__FETCH
                                       [0U] >> 6U)) 
                                   << 1U)));
                vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__RBSEL 
                    = (7U & ((0x40U & vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__FETCH
                              [0U]) ? vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__FETCH
                             [0U] : (3U & (vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__FETCH
                                           [0U] >> 3U))));
            } else {
                if ((9U == (IData)(vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__ICODE1))) {
                    vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__EAC = 8U;
                    vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__BBSEL = 2U;
                } else if ((0xaU == (IData)(vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__ICODE1))) {
                    vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__EAC = 8U;
                    vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__BBSEL 
                        = ((2U & (IData)(vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__BBSEL)) 
                           | (4U != (7U & (IData)(vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__STAGE))));
                } else if ((0xbU == (IData)(vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__ICODE1))) {
                    if ((0U == (7U & (vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__FETCH
                                      [1U] >> 3U)))) {
                        if ((1U & (~ (IData)(vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__STAGE)))) {
                            vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__EAC = 9U;
                        }
                        if ((1U & (IData)(vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__STAGE))) {
                            vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__BBSEL = 0U;
                        }
                    }
                } else {
                    if ((0xcU == (IData)(vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__ICODE1))) {
                        vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__EAC = 9U;
                    } else if ((0xdU == (IData)(vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__ICODE1))) {
                        vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__EAC = 9U;
                    }
                    if ((0xcU != (IData)(vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__ICODE1))) {
                        if ((0xdU != (IData)(vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__ICODE1))) {
                            if ((0xeU == (IData)(vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__ICODE1))) {
                                vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__BBSEL 
                                    = ((1U & (IData)(vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__STAGE))
                                        ? 0U : 1U);
                            }
                        }
                    }
                }
                if ((9U != (IData)(vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__ICODE1))) {
                    if ((0xaU == (IData)(vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__ICODE1))) {
                        vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__RBSEL 
                            = (7U & (IData)(vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__STAGE));
                    } else if ((0xbU != (IData)(vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__ICODE1))) {
                        if ((0xcU != (IData)(vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__ICODE1))) {
                            if ((0xdU != (IData)(vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__ICODE1))) {
                                if ((0xeU == (IData)(vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__ICODE1))) {
                                    if ((1U & (~ (IData)(vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__STAGE)))) {
                                        vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__RBSEL 
                                            = ((0x10U 
                                                & vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__FETCH
                                                [0U])
                                                ? 0U
                                                : (IData)(vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__RM));
                                    }
                                }
                            }
                        }
                    }
                }
            }
        } else {
            if (((((((((0x10U == (IData)(vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__ICODE1)) 
                       | (0x11U == (IData)(vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__ICODE1))) 
                      | (0x12U == (IData)(vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__ICODE1))) 
                     | (0x13U == (IData)(vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__ICODE1))) 
                    | (0x14U == (IData)(vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__ICODE1))) 
                   | (0x15U == (IData)(vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__ICODE1))) 
                  | (0x16U == (IData)(vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__ICODE1))) 
                 | (0x17U == (IData)(vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__ICODE1)))) {
                if ((0x10U != (IData)(vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__ICODE1))) {
                    if ((0x11U != (IData)(vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__ICODE1))) {
                        if ((0x12U == (IData)(vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__ICODE1))) {
                            vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__ASEL = 1U;
                        } else if ((0x13U == (IData)(vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__ICODE1))) {
                            vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__ASEL = 1U;
                        } else if ((0x14U != (IData)(vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__ICODE1))) {
                            if ((0x15U != (IData)(vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__ICODE1))) {
                                if ((0x16U != (IData)(vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__ICODE1))) {
                                    vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__ASEL = 1U;
                                }
                            }
                        }
                    }
                    if ((0x11U == (IData)(vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__ICODE1))) {
                        vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__EAC = 0xaU;
                    } else if ((0x12U != (IData)(vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__ICODE1))) {
                        if ((0x13U == (IData)(vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__ICODE1))) {
                            if ((1U & (IData)(vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__STAGE))) {
                                vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__EAC = 0xbU;
                            }
                        } else if ((0x14U != (IData)(vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__ICODE1))) {
                            if ((0x15U == (IData)(vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__ICODE1))) {
                                vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__EAC = 8U;
                            } else if ((0x16U == (IData)(vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__ICODE1))) {
                                if ((1U & (~ (IData)(vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__STAGE)))) {
                                    vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__EAC = 9U;
                                }
                            }
                        }
                    }
                }
            } else {
                if (((((((((0x18U == (IData)(vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__ICODE1)) 
                           | (0x19U == (IData)(vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__ICODE1))) 
                          | (0x1aU == (IData)(vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__ICODE1))) 
                         | (0x1bU == (IData)(vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__ICODE1))) 
                        | (0x1cU == (IData)(vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__ICODE1))) 
                       | (0x1dU == (IData)(vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__ICODE1))) 
                      | (0x1eU == (IData)(vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__ICODE1))) 
                     | (0x1fU == (IData)(vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__ICODE1)))) {
                    if ((0x18U == (IData)(vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__ICODE1))) {
                        vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__ASEL = 1U;
                    } else if ((0x19U != (IData)(vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__ICODE1))) {
                        if ((0x1aU != (IData)(vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__ICODE1))) {
                            if ((0x1bU == (IData)(vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__ICODE1))) {
                                vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__ASEL = 1U;
                            } else if ((0x1cU == (IData)(vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__ICODE1))) {
                                vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__ASEL = 1U;
                            } else if ((0x1dU != (IData)(vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__ICODE1))) {
                                if ((0x1eU != (IData)(vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__ICODE1))) {
                                    vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__ASEL = 1U;
                                }
                            }
                        }
                    }
                } else if ((1U & (~ ((((((((0x20U == (IData)(vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__ICODE1)) 
                                           | (0x21U 
                                              == (IData)(vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__ICODE1))) 
                                          | (0x22U 
                                             == (IData)(vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__ICODE1))) 
                                         | (0x23U == (IData)(vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__ICODE1))) 
                                        | (0x24U == (IData)(vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__ICODE1))) 
                                       | (0x25U == (IData)(vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__ICODE1))) 
                                      | (0x26U == (IData)(vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__ICODE1))) 
                                     | (0x27U == (IData)(vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__ICODE1)))))) {
                    if (((((((((0x28U == (IData)(vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__ICODE1)) 
                               | (0x29U == (IData)(vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__ICODE1))) 
                              | (0x2aU == (IData)(vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__ICODE1))) 
                             | (0x2bU == (IData)(vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__ICODE1))) 
                            | (0x2cU == (IData)(vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__ICODE1))) 
                           | (0x2dU == (IData)(vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__ICODE1))) 
                          | (0x2eU == (IData)(vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__ICODE1))) 
                         | (0x2fU == (IData)(vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__ICODE1)))) {
                        if ((0x28U != (IData)(vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__ICODE1))) {
                            if ((0x29U == (IData)(vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__ICODE1))) {
                                if ((1U & (~ (IData)(vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__STAGE)))) {
                                    vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__ASEL = 0U;
                                }
                            } else if ((0x2aU == (IData)(vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__ICODE1))) {
                                if ((0U != (3U & (IData)(vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__STAGE)))) {
                                    if ((1U == (3U 
                                                & (IData)(vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__STAGE)))) {
                                        vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__ASEL = 0U;
                                    }
                                }
                            } else if ((0x2bU == (IData)(vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__ICODE1))) {
                                if ((1U & (~ ((IData)(vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__STAGE) 
                                              >> 1U)))) {
                                    if ((1U & (IData)(vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__STAGE))) {
                                        vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__ASEL = 0U;
                                    }
                                }
                            }
                        }
                    } else if (((((((((0x30U == (IData)(vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__ICODE1)) 
                                      | (0x31U == (IData)(vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__ICODE1))) 
                                     | (0x32U == (IData)(vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__ICODE1))) 
                                    | (0x33U == (IData)(vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__ICODE1))) 
                                   | (0x34U == (IData)(vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__ICODE1))) 
                                  | (0x35U == (IData)(vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__ICODE1))) 
                                 | (0x36U == (IData)(vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__ICODE1))) 
                                | (0x37U == (IData)(vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__ICODE1)))) {
                        if ((0x30U != (IData)(vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__ICODE1))) {
                            if ((0x31U != (IData)(vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__ICODE1))) {
                                if ((0x32U == (IData)(vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__ICODE1))) {
                                    if ((1U & (~ ((IData)(vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__STAGE) 
                                                  >> 1U)))) {
                                        if ((1U & (~ (IData)(vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__STAGE)))) {
                                            vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__ASEL = 1U;
                                        }
                                    }
                                } else if ((0x33U != (IData)(vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__ICODE1))) {
                                    if ((0x34U != (IData)(vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__ICODE1))) {
                                        if ((0x35U 
                                             != (IData)(vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__ICODE1))) {
                                            if ((0x36U 
                                                 == (IData)(vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__ICODE1))) {
                                                if (
                                                    (8U 
                                                     & (IData)(vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__STAGE))) {
                                                    if (
                                                        (1U 
                                                         & (~ 
                                                            vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__FETCH
                                                            [5U]))) {
                                                        if (
                                                            (8U 
                                                             != 
                                                             ((8U 
                                                               & (vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__FETCH
                                                                  [5U] 
                                                                  << 2U)) 
                                                              | (7U 
                                                                 & (IData)(vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__STAGE))))) {
                                                            if (
                                                                (1U 
                                                                 & (~ 
                                                                    ((9U 
                                                                      == 
                                                                      ((8U 
                                                                        & (vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__FETCH
                                                                           [5U] 
                                                                           << 2U)) 
                                                                       | (7U 
                                                                          & (IData)(vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__STAGE)))) 
                                                                     | (0U 
                                                                        == 
                                                                        ((8U 
                                                                          & (vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__FETCH
                                                                             [5U] 
                                                                             << 2U)) 
                                                                         | (7U 
                                                                            & (IData)(vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__STAGE)))))))) {
                                                                if (
                                                                    (1U 
                                                                     & (~ 
                                                                        ((0xaU 
                                                                          == 
                                                                          ((8U 
                                                                            & (vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__FETCH
                                                                               [5U] 
                                                                               << 2U)) 
                                                                           | (7U 
                                                                              & (IData)(vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__STAGE)))) 
                                                                         | (1U 
                                                                            == 
                                                                            ((8U 
                                                                              & (vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__FETCH
                                                                                [5U] 
                                                                                << 2U)) 
                                                                             | (7U 
                                                                                & (IData)(vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__STAGE)))))))) {
                                                                    if (
                                                                        ((0xbU 
                                                                          == 
                                                                          ((8U 
                                                                            & (vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__FETCH
                                                                               [5U] 
                                                                               << 2U)) 
                                                                           | (7U 
                                                                              & (IData)(vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__STAGE)))) 
                                                                         | (2U 
                                                                            == 
                                                                            ((8U 
                                                                              & (vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__FETCH
                                                                                [5U] 
                                                                                << 2U)) 
                                                                             | (7U 
                                                                                & (IData)(vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__STAGE)))))) {
                                                                        vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__ASEL = 1U;
                                                                    }
                                                                }
                                                            }
                                                        }
                                                    }
                                                }
                                            }
                                        }
                                    }
                                }
                            }
                        }
                    }
                }
                if ((1U & (~ ((((((((0x18U == (IData)(vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__ICODE1)) 
                                    | (0x19U == (IData)(vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__ICODE1))) 
                                   | (0x1aU == (IData)(vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__ICODE1))) 
                                  | (0x1bU == (IData)(vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__ICODE1))) 
                                 | (0x1cU == (IData)(vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__ICODE1))) 
                                | (0x1dU == (IData)(vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__ICODE1))) 
                               | (0x1eU == (IData)(vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__ICODE1))) 
                              | (0x1fU == (IData)(vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__ICODE1)))))) {
                    if (((((((((0x20U == (IData)(vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__ICODE1)) 
                               | (0x21U == (IData)(vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__ICODE1))) 
                              | (0x22U == (IData)(vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__ICODE1))) 
                             | (0x23U == (IData)(vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__ICODE1))) 
                            | (0x24U == (IData)(vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__ICODE1))) 
                           | (0x25U == (IData)(vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__ICODE1))) 
                          | (0x26U == (IData)(vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__ICODE1))) 
                         | (0x27U == (IData)(vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__ICODE1)))) {
                        if ((0x20U == (IData)(vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__ICODE1))) {
                            vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__EAC 
                                = ((1U & (IData)(vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__STAGE))
                                    ? 5U : 4U);
                        } else if ((0x21U == (IData)(vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__ICODE1))) {
                            if ((0U == (3U & (IData)(vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__STAGE)))) {
                                vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__EAC = 5U;
                            } else if ((1U == (3U & (IData)(vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__STAGE)))) {
                                vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__EAC = 4U;
                            }
                        } else if ((0x22U == (IData)(vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__ICODE1))) {
                            if ((1U & (~ (IData)(vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__STAGE)))) {
                                vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__EAC = 5U;
                            }
                        } else if ((0x23U == (IData)(vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__ICODE1))) {
                            if ((1U & (~ (IData)(vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__STAGE)))) {
                                vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__EAC = 4U;
                            }
                        } else if ((0x24U == (IData)(vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__ICODE1))) {
                            vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__EAC = 5U;
                        } else if ((0x25U == (IData)(vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__ICODE1))) {
                            if ((1U & (IData)(vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__STAGE))) {
                                vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__EAC = 5U;
                            }
                        } else if ((0x26U == (IData)(vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__ICODE1))) {
                            if ((1U & (~ (IData)(vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__STAGE)))) {
                                vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__EAC = 4U;
                            }
                        } else {
                            vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__EAC = 8U;
                        }
                    } else if (((((((((0x28U == (IData)(vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__ICODE1)) 
                                      | (0x29U == (IData)(vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__ICODE1))) 
                                     | (0x2aU == (IData)(vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__ICODE1))) 
                                    | (0x2bU == (IData)(vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__ICODE1))) 
                                   | (0x2cU == (IData)(vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__ICODE1))) 
                                  | (0x2dU == (IData)(vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__ICODE1))) 
                                 | (0x2eU == (IData)(vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__ICODE1))) 
                                | (0x2fU == (IData)(vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__ICODE1)))) {
                        if ((0x28U == (IData)(vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__ICODE1))) {
                            if ((0U == ((6U & ((IData)(vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__STAGE) 
                                               << 1U)) 
                                        | (1U & (vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__FETCH
                                                 [0U] 
                                                 >> 6U))))) {
                                vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__EAC = 8U;
                            } else if ((1U & (~ ((2U 
                                                  == 
                                                  ((6U 
                                                    & ((IData)(vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__STAGE) 
                                                       << 1U)) 
                                                   | (1U 
                                                      & (vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__FETCH
                                                         [0U] 
                                                         >> 6U)))) 
                                                 | (1U 
                                                    == 
                                                    ((6U 
                                                      & ((IData)(vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__STAGE) 
                                                         << 1U)) 
                                                     | (1U 
                                                        & (vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__FETCH
                                                           [0U] 
                                                           >> 6U)))))))) {
                                if (((4U == ((6U & 
                                              ((IData)(vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__STAGE) 
                                               << 1U)) 
                                             | (1U 
                                                & (vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__FETCH
                                                   [0U] 
                                                   >> 6U)))) 
                                     | (3U == ((6U 
                                                & ((IData)(vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__STAGE) 
                                                   << 1U)) 
                                               | (1U 
                                                  & (vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__FETCH
                                                     [0U] 
                                                     >> 6U)))))) {
                                    vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__EAC = 8U;
                                }
                            }
                        } else if ((0x29U == (IData)(vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__ICODE1))) {
                            if ((1U & (~ (IData)(vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__STAGE)))) {
                                vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__EAC 
                                    = (9U | (4U & (
                                                   (~ 
                                                    vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__FETCH
                                                    [0U]) 
                                                   << 2U)));
                            }
                        } else if ((0x2aU == (IData)(vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__ICODE1))) {
                            if ((0U == (3U & (IData)(vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__STAGE)))) {
                                vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__EAC = 9U;
                            } else if ((1U == (3U & (IData)(vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__STAGE)))) {
                                vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__EAC 
                                    = (9U | (4U & (
                                                   (~ 
                                                    vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__FETCH
                                                    [0U]) 
                                                   << 2U)));
                            }
                        } else if ((0x2bU == (IData)(vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__ICODE1))) {
                            if ((2U & (IData)(vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__STAGE))) {
                                if ((1U & (~ (IData)(vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__STAGE)))) {
                                    vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__EAC = 9U;
                                }
                            } else {
                                vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__EAC 
                                    = ((1U & (IData)(vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__STAGE))
                                        ? (9U | (4U 
                                                 & ((~ 
                                                     vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__FETCH
                                                     [0U]) 
                                                    << 2U)))
                                        : 9U);
                            }
                        } else if ((0x2cU != (IData)(vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__ICODE1))) {
                            if ((0x2dU != (IData)(vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__ICODE1))) {
                                if ((0x2eU != (IData)(vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__ICODE1))) {
                                    if ((0U == (3U 
                                                & (IData)(vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__STAGE)))) {
                                        vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__EAC = 8U;
                                    }
                                }
                            }
                        }
                    } else if (((((((((0x30U == (IData)(vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__ICODE1)) 
                                      | (0x31U == (IData)(vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__ICODE1))) 
                                     | (0x32U == (IData)(vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__ICODE1))) 
                                    | (0x33U == (IData)(vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__ICODE1))) 
                                   | (0x34U == (IData)(vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__ICODE1))) 
                                  | (0x35U == (IData)(vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__ICODE1))) 
                                 | (0x36U == (IData)(vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__ICODE1))) 
                                | (0x37U == (IData)(vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__ICODE1)))) {
                        if ((0x30U == (IData)(vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__ICODE1))) {
                            if ((1U & (IData)(vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__STAGE))) {
                                vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__EAC = 9U;
                            }
                        } else if ((0x31U != (IData)(vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__ICODE1))) {
                            if ((0x32U == (IData)(vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__ICODE1))) {
                                if ((2U & (IData)(vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__STAGE))) {
                                    vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__EAC = 0xbU;
                                } else if ((1U & (IData)(vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__STAGE))) {
                                    vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__EAC = 0xbU;
                                }
                            } else if ((0x33U != (IData)(vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__ICODE1))) {
                                if ((0x34U != (IData)(vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__ICODE1))) {
                                    if ((0x35U != (IData)(vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__ICODE1))) {
                                        if ((0x36U 
                                             == (IData)(vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__ICODE1))) {
                                            if ((8U 
                                                 & (IData)(vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__STAGE))) {
                                                if (
                                                    (1U 
                                                     & (~ 
                                                        vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__FETCH
                                                        [5U]))) {
                                                    if (
                                                        (8U 
                                                         != 
                                                         ((8U 
                                                           & (vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__FETCH
                                                              [5U] 
                                                              << 2U)) 
                                                          | (7U 
                                                             & (IData)(vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__STAGE))))) {
                                                        if (
                                                            ((9U 
                                                              == 
                                                              ((8U 
                                                                & (vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__FETCH
                                                                   [5U] 
                                                                   << 2U)) 
                                                               | (7U 
                                                                  & (IData)(vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__STAGE)))) 
                                                             | (0U 
                                                                == 
                                                                ((8U 
                                                                  & (vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__FETCH
                                                                     [5U] 
                                                                     << 2U)) 
                                                                 | (7U 
                                                                    & (IData)(vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__STAGE)))))) {
                                                            vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__EAC = 8U;
                                                        } else if (
                                                                   ((0xaU 
                                                                     == 
                                                                     ((8U 
                                                                       & (vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__FETCH
                                                                          [5U] 
                                                                          << 2U)) 
                                                                      | (7U 
                                                                         & (IData)(vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__STAGE)))) 
                                                                    | (1U 
                                                                       == 
                                                                       ((8U 
                                                                         & (vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__FETCH
                                                                            [5U] 
                                                                            << 2U)) 
                                                                        | (7U 
                                                                           & (IData)(vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__STAGE)))))) {
                                                            vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__EAC = 8U;
                                                        } else if (
                                                                   ((0xbU 
                                                                     == 
                                                                     ((8U 
                                                                       & (vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__FETCH
                                                                          [5U] 
                                                                          << 2U)) 
                                                                      | (7U 
                                                                         & (IData)(vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__STAGE)))) 
                                                                    | (2U 
                                                                       == 
                                                                       ((8U 
                                                                         & (vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__FETCH
                                                                            [5U] 
                                                                            << 2U)) 
                                                                        | (7U 
                                                                           & (IData)(vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__STAGE)))))) {
                                                            vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__EAC = 0xeU;
                                                        } else if (
                                                                   ((0xcU 
                                                                     == 
                                                                     ((8U 
                                                                       & (vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__FETCH
                                                                          [5U] 
                                                                          << 2U)) 
                                                                      | (7U 
                                                                         & (IData)(vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__STAGE)))) 
                                                                    | (3U 
                                                                       == 
                                                                       ((8U 
                                                                         & (vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__FETCH
                                                                            [5U] 
                                                                            << 2U)) 
                                                                        | (7U 
                                                                           & (IData)(vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__STAGE)))))) {
                                                            vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__EAC = 0xbU;
                                                        } else if (
                                                                   ((0xdU 
                                                                     == 
                                                                     ((8U 
                                                                       & (vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__FETCH
                                                                          [5U] 
                                                                          << 2U)) 
                                                                      | (7U 
                                                                         & (IData)(vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__STAGE)))) 
                                                                    | (4U 
                                                                       == 
                                                                       ((8U 
                                                                         & (vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__FETCH
                                                                            [5U] 
                                                                            << 2U)) 
                                                                        | (7U 
                                                                           & (IData)(vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__STAGE)))))) {
                                                            vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__EAC = 8U;
                                                        }
                                                    }
                                                }
                                            }
                                        }
                                    }
                                }
                            }
                        }
                    }
                }
            }
            if ((1U & (~ ((((((((0x10U == (IData)(vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__ICODE1)) 
                                | (0x11U == (IData)(vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__ICODE1))) 
                               | (0x12U == (IData)(vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__ICODE1))) 
                              | (0x13U == (IData)(vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__ICODE1))) 
                             | (0x14U == (IData)(vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__ICODE1))) 
                            | (0x15U == (IData)(vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__ICODE1))) 
                           | (0x16U == (IData)(vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__ICODE1))) 
                          | (0x17U == (IData)(vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__ICODE1)))))) {
                if (((((((((0x18U == (IData)(vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__ICODE1)) 
                           | (0x19U == (IData)(vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__ICODE1))) 
                          | (0x1aU == (IData)(vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__ICODE1))) 
                         | (0x1bU == (IData)(vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__ICODE1))) 
                        | (0x1cU == (IData)(vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__ICODE1))) 
                       | (0x1dU == (IData)(vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__ICODE1))) 
                      | (0x1eU == (IData)(vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__ICODE1))) 
                     | (0x1fU == (IData)(vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__ICODE1)))) {
                    if ((0x18U == (IData)(vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__ICODE1))) {
                        if ((1U & ((3U == (IData)(vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__MOD)) 
                                   | (IData)(vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__STAGE)))) {
                            vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__BBSEL = 2U;
                            vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__ISEL 
                                = vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__ISELS;
                        }
                    } else if ((0x19U == (IData)(vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__ICODE1))) {
                        vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__BBSEL = 2U;
                        vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__ISEL = 0U;
                    } else if ((0x1aU != (IData)(vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__ICODE1))) {
                        if ((0x1bU == (IData)(vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__ICODE1))) {
                            if ((0x20U & vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__FETCH
                                 [1U])) {
                                if ((0x10U & vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__FETCH
                                     [1U])) {
                                    if (vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__DIVEND) {
                                        if ((2U & (IData)(vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__STAGE))) {
                                            if ((1U 
                                                 & (IData)(vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__STAGE))) {
                                                vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__BBSEL = 2U;
                                                vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__ISEL = 1U;
                                            }
                                        }
                                    } else if ((2U 
                                                & (IData)(vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__STAGE))) {
                                        if ((1U & (IData)(vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__STAGE))) {
                                            vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__BBSEL = 2U;
                                            vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__ISEL = 1U;
                                        }
                                    }
                                }
                            } else if ((1U & (~ (vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__FETCH
                                                 [1U] 
                                                 >> 4U)))) {
                                if ((1U & (~ (vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__FETCH
                                              [1U] 
                                              >> 3U)))) {
                                    if (((3U == (IData)(vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__MOD)) 
                                         | (0U != (3U 
                                                   & (IData)(vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__STAGE))))) {
                                        vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__BBSEL = 2U;
                                        vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__ISEL 
                                            = vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__ISELS;
                                    }
                                }
                            }
                        } else if ((0x1cU == (IData)(vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__ICODE1))) {
                            if ((1U & (~ (IData)(vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__STAGE)))) {
                                vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__BBSEL = 2U;
                                vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__ISEL 
                                    = vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__ISELS;
                            }
                        } else if ((0x1dU == (IData)(vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__ICODE1))) {
                            if ((2U & (IData)(vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__STAGE))) {
                                if ((1U & (~ (IData)(vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__STAGE)))) {
                                    vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__BBSEL = 0U;
                                }
                            } else if ((1U & (~ (IData)(vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__STAGE)))) {
                                vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__BBSEL = 2U;
                            }
                            if ((1U & (~ ((IData)(vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__STAGE) 
                                          >> 1U)))) {
                                if ((1U & (~ (IData)(vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__STAGE)))) {
                                    vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__ISEL = 0U;
                                }
                            }
                        } else if ((0x1eU != (IData)(vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__ICODE1))) {
                            if ((1U & ((3U == (IData)(vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__MOD)) 
                                       | (IData)(vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__STAGE)))) {
                                vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__BBSEL 
                                    = ((2U & vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__FETCH
                                        [0U]) ? 1U : 2U);
                                vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__ISEL 
                                    = vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__ISELS;
                            }
                        }
                    }
                    if ((0x18U != (IData)(vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__ICODE1))) {
                        if ((0x19U != (IData)(vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__ICODE1))) {
                            if ((0x1aU != (IData)(vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__ICODE1))) {
                                if ((0x1bU != (IData)(vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__ICODE1))) {
                                    if ((0x1cU != (IData)(vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__ICODE1))) {
                                        if ((0x1dU 
                                             == (IData)(vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__ICODE1))) {
                                            if ((2U 
                                                 & (IData)(vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__STAGE))) {
                                                if (
                                                    (1U 
                                                     & (IData)(vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__STAGE))) {
                                                    vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__RBSEL = 4U;
                                                }
                                            }
                                        } else if (
                                                   (0x1eU 
                                                    != (IData)(vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__ICODE1))) {
                                            if ((1U 
                                                 & ((3U 
                                                     == (IData)(vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__MOD)) 
                                                    | (IData)(vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__STAGE)))) {
                                                vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__RBSEL = 1U;
                                            }
                                        }
                                    }
                                }
                            }
                        }
                    }
                } else {
                    if (((((((((0x20U == (IData)(vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__ICODE1)) 
                               | (0x21U == (IData)(vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__ICODE1))) 
                              | (0x22U == (IData)(vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__ICODE1))) 
                             | (0x23U == (IData)(vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__ICODE1))) 
                            | (0x24U == (IData)(vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__ICODE1))) 
                           | (0x25U == (IData)(vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__ICODE1))) 
                          | (0x26U == (IData)(vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__ICODE1))) 
                         | (0x27U == (IData)(vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__ICODE1)))) {
                        if ((0x20U != (IData)(vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__ICODE1))) {
                            if ((0x21U == (IData)(vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__ICODE1))) {
                                if ((0U != (3U & (IData)(vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__STAGE)))) {
                                    if ((1U != (3U 
                                                & (IData)(vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__STAGE)))) {
                                        if ((2U == 
                                             (3U & (IData)(vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__STAGE)))) {
                                            vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__BBSEL = 2U;
                                            vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__ISEL = 1U;
                                        }
                                    }
                                }
                            } else {
                                if ((0x22U == (IData)(vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__ICODE1))) {
                                    if ((1U & (IData)(vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__STAGE))) {
                                        vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__BBSEL = 0U;
                                    }
                                } else if ((0x23U != (IData)(vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__ICODE1))) {
                                    if ((0x24U != (IData)(vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__ICODE1))) {
                                        if ((0x25U 
                                             != (IData)(vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__ICODE1))) {
                                            if ((0x26U 
                                                 != (IData)(vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__ICODE1))) {
                                                vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__BBSEL = 2U;
                                            }
                                        }
                                    }
                                }
                                if ((0x22U != (IData)(vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__ICODE1))) {
                                    if ((0x23U != (IData)(vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__ICODE1))) {
                                        if ((0x24U 
                                             != (IData)(vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__ICODE1))) {
                                            if ((0x25U 
                                                 != (IData)(vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__ICODE1))) {
                                                if (
                                                    (0x26U 
                                                     != (IData)(vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__ICODE1))) {
                                                    vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__ISEL = 0U;
                                                }
                                            }
                                        }
                                    }
                                }
                            }
                        }
                    } else if (((((((((0x28U == (IData)(vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__ICODE1)) 
                                      | (0x29U == (IData)(vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__ICODE1))) 
                                     | (0x2aU == (IData)(vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__ICODE1))) 
                                    | (0x2bU == (IData)(vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__ICODE1))) 
                                   | (0x2cU == (IData)(vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__ICODE1))) 
                                  | (0x2dU == (IData)(vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__ICODE1))) 
                                 | (0x2eU == (IData)(vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__ICODE1))) 
                                | (0x2fU == (IData)(vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__ICODE1)))) {
                        if ((0x28U == (IData)(vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__ICODE1))) {
                            if ((0U == ((6U & ((IData)(vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__STAGE) 
                                               << 1U)) 
                                        | (1U & (vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__FETCH
                                                 [0U] 
                                                 >> 6U))))) {
                                vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__BBSEL = 3U;
                            } else if (((2U == ((6U 
                                                 & ((IData)(vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__STAGE) 
                                                    << 1U)) 
                                                | (1U 
                                                   & (vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__FETCH
                                                      [0U] 
                                                      >> 6U)))) 
                                        | (1U == ((6U 
                                                   & ((IData)(vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__STAGE) 
                                                      << 1U)) 
                                                  | (1U 
                                                     & (vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__FETCH
                                                        [0U] 
                                                        >> 6U)))))) {
                                vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__BBSEL = 2U;
                            } else if (((4U == ((6U 
                                                 & ((IData)(vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__STAGE) 
                                                    << 1U)) 
                                                | (1U 
                                                   & (vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__FETCH
                                                      [0U] 
                                                      >> 6U)))) 
                                        | (3U == ((6U 
                                                   & ((IData)(vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__STAGE) 
                                                      << 1U)) 
                                                  | (1U 
                                                     & (vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__FETCH
                                                        [0U] 
                                                        >> 6U)))))) {
                                vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__BBSEL = 2U;
                            }
                            if ((0U != ((6U & ((IData)(vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__STAGE) 
                                               << 1U)) 
                                        | (1U & (vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__FETCH
                                                 [0U] 
                                                 >> 6U))))) {
                                if (((2U == ((6U & 
                                              ((IData)(vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__STAGE) 
                                               << 1U)) 
                                             | (1U 
                                                & (vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__FETCH
                                                   [0U] 
                                                   >> 6U)))) 
                                     | (1U == ((6U 
                                                & ((IData)(vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__STAGE) 
                                                   << 1U)) 
                                               | (1U 
                                                  & (vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__FETCH
                                                     [0U] 
                                                     >> 6U)))))) {
                                    vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__ISEL = 2U;
                                } else if (((4U == 
                                             ((6U & 
                                               ((IData)(vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__STAGE) 
                                                << 1U)) 
                                              | (1U 
                                                 & (vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__FETCH
                                                    [0U] 
                                                    >> 6U)))) 
                                            | (3U == 
                                               ((6U 
                                                 & ((IData)(vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__STAGE) 
                                                    << 1U)) 
                                                | (1U 
                                                   & (vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__FETCH
                                                      [0U] 
                                                      >> 6U)))))) {
                                    vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__ISEL = 0U;
                                }
                            }
                        } else {
                            if ((0x29U == (IData)(vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__ICODE1))) {
                                if ((1U & (IData)(vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__STAGE))) {
                                    vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__BBSEL = 0U;
                                }
                            } else if ((0x2aU == (IData)(vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__ICODE1))) {
                                if ((0U != (3U & (IData)(vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__STAGE)))) {
                                    if ((1U != (3U 
                                                & (IData)(vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__STAGE)))) {
                                        if ((2U == 
                                             (3U & (IData)(vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__STAGE)))) {
                                            vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__BBSEL = 0U;
                                        }
                                    }
                                }
                            } else if ((0x2bU == (IData)(vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__ICODE1))) {
                                if ((2U & (IData)(vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__STAGE))) {
                                    if ((1U & (IData)(vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__STAGE))) {
                                        vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__BBSEL = 2U;
                                    }
                                }
                            } else if ((0x2cU != (IData)(vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__ICODE1))) {
                                if ((0x2dU == (IData)(vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__ICODE1))) {
                                    vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__BBSEL = 2U;
                                } else if ((0x2eU != (IData)(vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__ICODE1))) {
                                    if ((0U != (3U 
                                                & (IData)(vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__STAGE)))) {
                                        if ((1U != 
                                             (3U & (IData)(vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__STAGE)))) {
                                            if ((2U 
                                                 == 
                                                 (3U 
                                                  & (IData)(vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__STAGE)))) {
                                                vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__BBSEL = 2U;
                                            }
                                        }
                                    }
                                }
                            }
                            if ((0x29U != (IData)(vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__ICODE1))) {
                                if ((0x2aU != (IData)(vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__ICODE1))) {
                                    if ((0x2bU == (IData)(vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__ICODE1))) {
                                        if ((2U & (IData)(vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__STAGE))) {
                                            if ((1U 
                                                 & (IData)(vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__STAGE))) {
                                                vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__ISEL = 1U;
                                            }
                                        }
                                    } else if ((0x2cU 
                                                != (IData)(vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__ICODE1))) {
                                        if ((0x2dU 
                                             == (IData)(vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__ICODE1))) {
                                            vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__ISEL = 0U;
                                        } else if (
                                                   (0x2eU 
                                                    != (IData)(vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__ICODE1))) {
                                            if ((0U 
                                                 != 
                                                 (3U 
                                                  & (IData)(vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__STAGE)))) {
                                                if (
                                                    (1U 
                                                     != 
                                                     (3U 
                                                      & (IData)(vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__STAGE)))) {
                                                    if (
                                                        (2U 
                                                         == 
                                                         (3U 
                                                          & (IData)(vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__STAGE)))) {
                                                        vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__ISEL = 0U;
                                                    }
                                                }
                                            }
                                        }
                                    }
                                }
                            }
                        }
                    } else if (((((((((0x30U == (IData)(vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__ICODE1)) 
                                      | (0x31U == (IData)(vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__ICODE1))) 
                                     | (0x32U == (IData)(vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__ICODE1))) 
                                    | (0x33U == (IData)(vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__ICODE1))) 
                                   | (0x34U == (IData)(vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__ICODE1))) 
                                  | (0x35U == (IData)(vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__ICODE1))) 
                                 | (0x36U == (IData)(vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__ICODE1))) 
                                | (0x37U == (IData)(vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__ICODE1)))) {
                        if ((0x30U != (IData)(vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__ICODE1))) {
                            if ((0x31U != (IData)(vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__ICODE1))) {
                                if ((0x32U == (IData)(vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__ICODE1))) {
                                    if ((2U & (IData)(vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__STAGE))) {
                                        vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__BBSEL = 2U;
                                        vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__ISEL = 1U;
                                    } else if ((1U 
                                                & (IData)(vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__STAGE))) {
                                        vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__BBSEL = 2U;
                                        vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__ISEL = 1U;
                                    } else {
                                        vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__BBSEL = 1U;
                                    }
                                } else if ((0x33U != (IData)(vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__ICODE1))) {
                                    if ((0x34U != (IData)(vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__ICODE1))) {
                                        if ((0x35U 
                                             == (IData)(vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__ICODE1))) {
                                            if ((0U 
                                                 == 
                                                 (((IData)(vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__DIVEND) 
                                                   << 2U) 
                                                  | (3U 
                                                     & (IData)(vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__STAGE))))) {
                                                vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__BBSEL = 0U;
                                            } else if (
                                                       ((1U 
                                                         == 
                                                         (((IData)(vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__DIVEND) 
                                                           << 2U) 
                                                          | (3U 
                                                             & (IData)(vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__STAGE)))) 
                                                        | (5U 
                                                           == 
                                                           (((IData)(vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__DIVEND) 
                                                             << 2U) 
                                                            | (3U 
                                                               & (IData)(vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__STAGE)))))) {
                                                vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__BBSEL = 2U;
                                            } else if (
                                                       (6U 
                                                        != 
                                                        (((IData)(vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__DIVEND) 
                                                          << 2U) 
                                                         | (3U 
                                                            & (IData)(vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__STAGE))))) {
                                                if (
                                                    (7U 
                                                     == 
                                                     (((IData)(vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__DIVEND) 
                                                       << 2U) 
                                                      | (3U 
                                                         & (IData)(vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__STAGE))))) {
                                                    vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__BBSEL = 0U;
                                                }
                                            }
                                            if ((0U 
                                                 != 
                                                 (((IData)(vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__DIVEND) 
                                                   << 2U) 
                                                  | (3U 
                                                     & (IData)(vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__STAGE))))) {
                                                if (
                                                    ((1U 
                                                      == 
                                                      (((IData)(vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__DIVEND) 
                                                        << 2U) 
                                                       | (3U 
                                                          & (IData)(vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__STAGE)))) 
                                                     | (5U 
                                                        == 
                                                        (((IData)(vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__DIVEND) 
                                                          << 2U) 
                                                         | (3U 
                                                            & (IData)(vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__STAGE)))))) {
                                                    vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__ISEL = 0U;
                                                }
                                            }
                                        } else if (
                                                   (0x36U 
                                                    == (IData)(vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__ICODE1))) {
                                            if ((8U 
                                                 & (IData)(vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__STAGE))) {
                                                if (
                                                    (1U 
                                                     & vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__FETCH
                                                     [5U])) {
                                                    vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__BBSEL = 0U;
                                                } else if (
                                                           (8U 
                                                            != 
                                                            ((8U 
                                                              & (vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__FETCH
                                                                 [5U] 
                                                                 << 2U)) 
                                                             | (7U 
                                                                & (IData)(vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__STAGE))))) {
                                                    if (
                                                        (1U 
                                                         & (~ 
                                                            ((9U 
                                                              == 
                                                              ((8U 
                                                                & (vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__FETCH
                                                                   [5U] 
                                                                   << 2U)) 
                                                               | (7U 
                                                                  & (IData)(vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__STAGE)))) 
                                                             | (0U 
                                                                == 
                                                                ((8U 
                                                                  & (vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__FETCH
                                                                     [5U] 
                                                                     << 2U)) 
                                                                 | (7U 
                                                                    & (IData)(vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__STAGE)))))))) {
                                                        if (
                                                            ((0xaU 
                                                              == 
                                                              ((8U 
                                                                & (vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__FETCH
                                                                   [5U] 
                                                                   << 2U)) 
                                                               | (7U 
                                                                  & (IData)(vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__STAGE)))) 
                                                             | (1U 
                                                                == 
                                                                ((8U 
                                                                  & (vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__FETCH
                                                                     [5U] 
                                                                     << 2U)) 
                                                                 | (7U 
                                                                    & (IData)(vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__STAGE)))))) {
                                                            vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__BBSEL = 3U;
                                                        } else if (
                                                                   ((0xbU 
                                                                     == 
                                                                     ((8U 
                                                                       & (vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__FETCH
                                                                          [5U] 
                                                                          << 2U)) 
                                                                      | (7U 
                                                                         & (IData)(vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__STAGE)))) 
                                                                    | (2U 
                                                                       == 
                                                                       ((8U 
                                                                         & (vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__FETCH
                                                                            [5U] 
                                                                            << 2U)) 
                                                                        | (7U 
                                                                           & (IData)(vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__STAGE)))))) {
                                                            vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__BBSEL = 1U;
                                                        } else if (
                                                                   (1U 
                                                                    & (~ 
                                                                       ((0xcU 
                                                                         == 
                                                                         ((8U 
                                                                           & (vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__FETCH
                                                                              [5U] 
                                                                              << 2U)) 
                                                                          | (7U 
                                                                             & (IData)(vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__STAGE)))) 
                                                                        | (3U 
                                                                           == 
                                                                           ((8U 
                                                                             & (vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__FETCH
                                                                                [5U] 
                                                                                << 2U)) 
                                                                            | (7U 
                                                                               & (IData)(vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__STAGE)))))))) {
                                                            if (
                                                                ((0xdU 
                                                                  == 
                                                                  ((8U 
                                                                    & (vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__FETCH
                                                                       [5U] 
                                                                       << 2U)) 
                                                                   | (7U 
                                                                      & (IData)(vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__STAGE)))) 
                                                                 | (4U 
                                                                    == 
                                                                    ((8U 
                                                                      & (vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__FETCH
                                                                         [5U] 
                                                                         << 2U)) 
                                                                     | (7U 
                                                                        & (IData)(vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__STAGE)))))) {
                                                                vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__BBSEL = 2U;
                                                            }
                                                        }
                                                    }
                                                }
                                                if (
                                                    (1U 
                                                     & (~ 
                                                        vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__FETCH
                                                        [5U]))) {
                                                    if (
                                                        (8U 
                                                         != 
                                                         ((8U 
                                                           & (vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__FETCH
                                                              [5U] 
                                                              << 2U)) 
                                                          | (7U 
                                                             & (IData)(vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__STAGE))))) {
                                                        if (
                                                            (1U 
                                                             & (~ 
                                                                ((9U 
                                                                  == 
                                                                  ((8U 
                                                                    & (vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__FETCH
                                                                       [5U] 
                                                                       << 2U)) 
                                                                   | (7U 
                                                                      & (IData)(vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__STAGE)))) 
                                                                 | (0U 
                                                                    == 
                                                                    ((8U 
                                                                      & (vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__FETCH
                                                                         [5U] 
                                                                         << 2U)) 
                                                                     | (7U 
                                                                        & (IData)(vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__STAGE)))))))) {
                                                            if (
                                                                (1U 
                                                                 & (~ 
                                                                    ((0xaU 
                                                                      == 
                                                                      ((8U 
                                                                        & (vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__FETCH
                                                                           [5U] 
                                                                           << 2U)) 
                                                                       | (7U 
                                                                          & (IData)(vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__STAGE)))) 
                                                                     | (1U 
                                                                        == 
                                                                        ((8U 
                                                                          & (vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__FETCH
                                                                             [5U] 
                                                                             << 2U)) 
                                                                         | (7U 
                                                                            & (IData)(vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__STAGE)))))))) {
                                                                if (
                                                                    (1U 
                                                                     & (~ 
                                                                        ((0xbU 
                                                                          == 
                                                                          ((8U 
                                                                            & (vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__FETCH
                                                                               [5U] 
                                                                               << 2U)) 
                                                                           | (7U 
                                                                              & (IData)(vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__STAGE)))) 
                                                                         | (2U 
                                                                            == 
                                                                            ((8U 
                                                                              & (vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__FETCH
                                                                                [5U] 
                                                                                << 2U)) 
                                                                             | (7U 
                                                                                & (IData)(vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__STAGE)))))))) {
                                                                    if (
                                                                        (1U 
                                                                         & (~ 
                                                                            ((0xcU 
                                                                              == 
                                                                              ((8U 
                                                                                & (vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__FETCH
                                                                                [5U] 
                                                                                << 2U)) 
                                                                               | (7U 
                                                                                & (IData)(vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__STAGE)))) 
                                                                             | (3U 
                                                                                == 
                                                                                ((8U 
                                                                                & (vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__FETCH
                                                                                [5U] 
                                                                                << 2U)) 
                                                                                | (7U 
                                                                                & (IData)(vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__STAGE)))))))) {
                                                                        if (
                                                                            ((0xdU 
                                                                              == 
                                                                              ((8U 
                                                                                & (vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__FETCH
                                                                                [5U] 
                                                                                << 2U)) 
                                                                               | (7U 
                                                                                & (IData)(vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__STAGE)))) 
                                                                             | (4U 
                                                                                == 
                                                                                ((8U 
                                                                                & (vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__FETCH
                                                                                [5U] 
                                                                                << 2U)) 
                                                                                | (7U 
                                                                                & (IData)(vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__STAGE)))))) {
                                                                            vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__ISEL = 1U;
                                                                        }
                                                                    }
                                                                }
                                                            }
                                                        }
                                                    }
                                                }
                                            }
                                        } else {
                                            vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__BBSEL = 0U;
                                        }
                                    }
                                }
                            }
                        }
                    }
                    if ((1U & (~ ((((((((0x20U == (IData)(vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__ICODE1)) 
                                        | (0x21U == (IData)(vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__ICODE1))) 
                                       | (0x22U == (IData)(vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__ICODE1))) 
                                      | (0x23U == (IData)(vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__ICODE1))) 
                                     | (0x24U == (IData)(vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__ICODE1))) 
                                    | (0x25U == (IData)(vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__ICODE1))) 
                                   | (0x26U == (IData)(vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__ICODE1))) 
                                  | (0x27U == (IData)(vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__ICODE1)))))) {
                        if (((((((((0x28U == (IData)(vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__ICODE1)) 
                                   | (0x29U == (IData)(vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__ICODE1))) 
                                  | (0x2aU == (IData)(vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__ICODE1))) 
                                 | (0x2bU == (IData)(vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__ICODE1))) 
                                | (0x2cU == (IData)(vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__ICODE1))) 
                               | (0x2dU == (IData)(vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__ICODE1))) 
                              | (0x2eU == (IData)(vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__ICODE1))) 
                             | (0x2fU == (IData)(vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__ICODE1)))) {
                            if ((0x28U == (IData)(vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__ICODE1))) {
                                if ((0U == ((6U & ((IData)(vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__STAGE) 
                                                   << 1U)) 
                                            | (1U & 
                                               (vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__FETCH
                                                [0U] 
                                                >> 6U))))) {
                                    vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__RBSEL = 1U;
                                }
                            } else if ((0x29U != (IData)(vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__ICODE1))) {
                                if ((0x2aU != (IData)(vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__ICODE1))) {
                                    if ((0x2bU != (IData)(vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__ICODE1))) {
                                        if ((0x2cU 
                                             == (IData)(vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__ICODE1))) {
                                            vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__RBSEL = 0U;
                                        } else if (
                                                   (0x2dU 
                                                    != (IData)(vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__ICODE1))) {
                                            if ((0x2eU 
                                                 != (IData)(vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__ICODE1))) {
                                                if (
                                                    (0U 
                                                     == 
                                                     (3U 
                                                      & (IData)(vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__STAGE)))) {
                                                    vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__RBSEL = 5U;
                                                } else if (
                                                           (1U 
                                                            == 
                                                            (3U 
                                                             & (IData)(vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__STAGE)))) {
                                                    vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__RBSEL = 4U;
                                                }
                                            }
                                        }
                                    }
                                }
                            }
                        } else if (((((((((0x30U == (IData)(vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__ICODE1)) 
                                          | (0x31U 
                                             == (IData)(vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__ICODE1))) 
                                         | (0x32U == (IData)(vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__ICODE1))) 
                                        | (0x33U == (IData)(vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__ICODE1))) 
                                       | (0x34U == (IData)(vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__ICODE1))) 
                                      | (0x35U == (IData)(vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__ICODE1))) 
                                     | (0x36U == (IData)(vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__ICODE1))) 
                                    | (0x37U == (IData)(vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__ICODE1)))) {
                            if ((0x30U == (IData)(vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__ICODE1))) {
                                if ((1U & (~ (IData)(vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__STAGE)))) {
                                    vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__RBSEL = 5U;
                                }
                            } else if ((0x31U != (IData)(vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__ICODE1))) {
                                if ((0x32U == (IData)(vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__ICODE1))) {
                                    if ((1U & (~ ((IData)(vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__STAGE) 
                                                  >> 1U)))) {
                                        if ((1U & (~ (IData)(vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__STAGE)))) {
                                            vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__RBSEL = 4U;
                                        }
                                    }
                                } else if ((0x33U != (IData)(vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__ICODE1))) {
                                    if ((0x34U != (IData)(vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__ICODE1))) {
                                        if ((0x35U 
                                             == (IData)(vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__ICODE1))) {
                                            if ((0U 
                                                 != 
                                                 (((IData)(vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__DIVEND) 
                                                   << 2U) 
                                                  | (3U 
                                                     & (IData)(vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__STAGE))))) {
                                                if (
                                                    (1U 
                                                     & (~ 
                                                        ((1U 
                                                          == 
                                                          (((IData)(vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__DIVEND) 
                                                            << 2U) 
                                                           | (3U 
                                                              & (IData)(vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__STAGE)))) 
                                                         | (5U 
                                                            == 
                                                            (((IData)(vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__DIVEND) 
                                                              << 2U) 
                                                             | (3U 
                                                                & (IData)(vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__STAGE)))))))) {
                                                    if (
                                                        (6U 
                                                         == 
                                                         (((IData)(vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__DIVEND) 
                                                           << 2U) 
                                                          | (3U 
                                                             & (IData)(vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__STAGE))))) {
                                                        vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__RBSEL = 0U;
                                                    }
                                                }
                                            }
                                        } else if (
                                                   (0x36U 
                                                    == (IData)(vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__ICODE1))) {
                                            if ((8U 
                                                 & (IData)(vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__STAGE))) {
                                                if (
                                                    (1U 
                                                     & (~ 
                                                        vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__FETCH
                                                        [5U]))) {
                                                    if (
                                                        (8U 
                                                         != 
                                                         ((8U 
                                                           & (vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__FETCH
                                                              [5U] 
                                                              << 2U)) 
                                                          | (7U 
                                                             & (IData)(vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__STAGE))))) {
                                                        if (
                                                            (1U 
                                                             & (~ 
                                                                ((9U 
                                                                  == 
                                                                  ((8U 
                                                                    & (vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__FETCH
                                                                       [5U] 
                                                                       << 2U)) 
                                                                   | (7U 
                                                                      & (IData)(vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__STAGE)))) 
                                                                 | (0U 
                                                                    == 
                                                                    ((8U 
                                                                      & (vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__FETCH
                                                                         [5U] 
                                                                         << 2U)) 
                                                                     | (7U 
                                                                        & (IData)(vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__STAGE)))))))) {
                                                            if (
                                                                ((0xaU 
                                                                  == 
                                                                  ((8U 
                                                                    & (vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__FETCH
                                                                       [5U] 
                                                                       << 2U)) 
                                                                   | (7U 
                                                                      & (IData)(vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__STAGE)))) 
                                                                 | (1U 
                                                                    == 
                                                                    ((8U 
                                                                      & (vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__FETCH
                                                                         [5U] 
                                                                         << 2U)) 
                                                                     | (7U 
                                                                        & (IData)(vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__STAGE)))))) {
                                                                vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__RBSEL = 1U;
                                                            } else if (
                                                                       ((0xbU 
                                                                         == 
                                                                         ((8U 
                                                                           & (vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__FETCH
                                                                              [5U] 
                                                                              << 2U)) 
                                                                          | (7U 
                                                                             & (IData)(vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__STAGE)))) 
                                                                        | (2U 
                                                                           == 
                                                                           ((8U 
                                                                             & (vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__FETCH
                                                                                [5U] 
                                                                                << 2U)) 
                                                                            | (7U 
                                                                               & (IData)(vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__STAGE)))))) {
                                                                vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__RBSEL = 4U;
                                                            }
                                                        }
                                                    }
                                                }
                                            }
                                        }
                                    }
                                }
                            }
                        }
                    }
                }
            }
        }
        if ((1U & (~ ((((((((8U == (IData)(vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__ICODE1)) 
                            | (9U == (IData)(vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__ICODE1))) 
                           | (0xaU == (IData)(vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__ICODE1))) 
                          | (0xbU == (IData)(vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__ICODE1))) 
                         | (0xcU == (IData)(vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__ICODE1))) 
                        | (0xdU == (IData)(vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__ICODE1))) 
                       | (0xeU == (IData)(vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__ICODE1))) 
                      | (0xfU == (IData)(vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__ICODE1)))))) {
            if (((((((((0x10U == (IData)(vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__ICODE1)) 
                       | (0x11U == (IData)(vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__ICODE1))) 
                      | (0x12U == (IData)(vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__ICODE1))) 
                     | (0x13U == (IData)(vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__ICODE1))) 
                    | (0x14U == (IData)(vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__ICODE1))) 
                   | (0x15U == (IData)(vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__ICODE1))) 
                  | (0x16U == (IData)(vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__ICODE1))) 
                 | (0x17U == (IData)(vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__ICODE1)))) {
                if ((0x10U == (IData)(vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__ICODE1))) {
                    vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__DOSEL = 3U;
                }
            } else if (((((((((0x18U == (IData)(vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__ICODE1)) 
                              | (0x19U == (IData)(vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__ICODE1))) 
                             | (0x1aU == (IData)(vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__ICODE1))) 
                            | (0x1bU == (IData)(vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__ICODE1))) 
                           | (0x1cU == (IData)(vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__ICODE1))) 
                          | (0x1dU == (IData)(vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__ICODE1))) 
                         | (0x1eU == (IData)(vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__ICODE1))) 
                        | (0x1fU == (IData)(vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__ICODE1)))) {
                if ((0x18U != (IData)(vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__ICODE1))) {
                    if ((0x19U != (IData)(vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__ICODE1))) {
                        if ((0x1aU != (IData)(vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__ICODE1))) {
                            if ((0x1bU == (IData)(vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__ICODE1))) {
                                if ((0x20U & vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__FETCH
                                     [1U])) {
                                    if ((0x10U & vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__FETCH
                                         [1U])) {
                                        if ((1U & (~ (IData)(vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__DIVEND)))) {
                                            if ((1U 
                                                 & (~ 
                                                    ((IData)(vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__STAGE) 
                                                     >> 1U)))) {
                                                if (
                                                    (1U 
                                                     & (~ (IData)(vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__STAGE)))) {
                                                    vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__DOSEL = 3U;
                                                }
                                            }
                                        }
                                    } else if ((0U 
                                                == 
                                                (3U 
                                                 & (IData)(vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__STAGE)))) {
                                        vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__DOSEL = 3U;
                                    }
                                }
                            } else if ((0x1cU == (IData)(vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__ICODE1))) {
                                if ((1U & (~ (IData)(vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__STAGE)))) {
                                    vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__DOSEL = 3U;
                                }
                            } else if ((0x1dU == (IData)(vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__ICODE1))) {
                                if ((1U & (~ ((IData)(vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__STAGE) 
                                              >> 1U)))) {
                                    if ((1U & (~ (IData)(vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__STAGE)))) {
                                        vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__DOSEL = 3U;
                                    }
                                }
                            }
                        }
                    }
                }
            } else if (((((((((0x20U == (IData)(vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__ICODE1)) 
                              | (0x21U == (IData)(vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__ICODE1))) 
                             | (0x22U == (IData)(vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__ICODE1))) 
                            | (0x23U == (IData)(vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__ICODE1))) 
                           | (0x24U == (IData)(vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__ICODE1))) 
                          | (0x25U == (IData)(vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__ICODE1))) 
                         | (0x26U == (IData)(vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__ICODE1))) 
                        | (0x27U == (IData)(vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__ICODE1)))) {
                if ((0x20U == (IData)(vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__ICODE1))) {
                    if ((1U & (IData)(vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__STAGE))) {
                        vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__DOSEL = 2U;
                    }
                } else if ((0x21U == (IData)(vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__ICODE1))) {
                    if ((0U == (3U & (IData)(vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__STAGE)))) {
                        vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__DOSEL = 3U;
                    }
                } else if ((0x22U != (IData)(vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__ICODE1))) {
                    if ((0x23U != (IData)(vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__ICODE1))) {
                        if ((0x24U == (IData)(vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__ICODE1))) {
                            vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__DOSEL = 3U;
                        } else if ((0x25U == (IData)(vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__ICODE1))) {
                            if ((1U & (IData)(vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__STAGE))) {
                                vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__DOSEL = 2U;
                            }
                        } else if ((0x26U == (IData)(vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__ICODE1))) {
                            if ((1U & (IData)(vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__STAGE))) {
                                vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__DOSEL = 2U;
                            }
                        } else {
                            vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__DOSEL = 1U;
                        }
                    }
                }
            } else if (((((((((0x28U == (IData)(vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__ICODE1)) 
                              | (0x29U == (IData)(vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__ICODE1))) 
                             | (0x2aU == (IData)(vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__ICODE1))) 
                            | (0x2bU == (IData)(vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__ICODE1))) 
                           | (0x2cU == (IData)(vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__ICODE1))) 
                          | (0x2dU == (IData)(vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__ICODE1))) 
                         | (0x2eU == (IData)(vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__ICODE1))) 
                        | (0x2fU == (IData)(vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__ICODE1)))) {
                if ((0x28U == (IData)(vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__ICODE1))) {
                    if ((0U != ((6U & ((IData)(vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__STAGE) 
                                       << 1U)) | (1U 
                                                  & (vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__FETCH
                                                     [0U] 
                                                     >> 6U))))) {
                        if ((1U & (~ ((2U == ((6U & 
                                               ((IData)(vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__STAGE) 
                                                << 1U)) 
                                              | (1U 
                                                 & (vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__FETCH
                                                    [0U] 
                                                    >> 6U)))) 
                                      | (1U == ((6U 
                                                 & ((IData)(vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__STAGE) 
                                                    << 1U)) 
                                                | (1U 
                                                   & (vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__FETCH
                                                      [0U] 
                                                      >> 6U)))))))) {
                            if (((4U == ((6U & ((IData)(vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__STAGE) 
                                                << 1U)) 
                                         | (1U & (vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__FETCH
                                                  [0U] 
                                                  >> 6U)))) 
                                 | (3U == ((6U & ((IData)(vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__STAGE) 
                                                  << 1U)) 
                                           | (1U & 
                                              (vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__FETCH
                                               [0U] 
                                               >> 6U)))))) {
                                vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__DOSEL = 1U;
                            }
                        }
                    }
                } else if ((0x29U != (IData)(vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__ICODE1))) {
                    if ((0x2aU != (IData)(vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__ICODE1))) {
                        if ((0x2bU == (IData)(vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__ICODE1))) {
                            if ((1U & (~ ((IData)(vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__STAGE) 
                                          >> 1U)))) {
                                if ((1U & (~ (IData)(vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__STAGE)))) {
                                    vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__DOSEL = 3U;
                                }
                            }
                        } else if ((0x2cU != (IData)(vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__ICODE1))) {
                            if ((0x2dU == (IData)(vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__ICODE1))) {
                                vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__DOSEL = 1U;
                            }
                        }
                    }
                }
            } else if (((((((((0x30U == (IData)(vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__ICODE1)) 
                              | (0x31U == (IData)(vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__ICODE1))) 
                             | (0x32U == (IData)(vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__ICODE1))) 
                            | (0x33U == (IData)(vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__ICODE1))) 
                           | (0x34U == (IData)(vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__ICODE1))) 
                          | (0x35U == (IData)(vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__ICODE1))) 
                         | (0x36U == (IData)(vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__ICODE1))) 
                        | (0x37U == (IData)(vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__ICODE1)))) {
                if ((0x30U != (IData)(vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__ICODE1))) {
                    if ((0x31U != (IData)(vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__ICODE1))) {
                        if ((0x32U == (IData)(vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__ICODE1))) {
                            vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__DOSEL = 3U;
                        } else if ((0x33U != (IData)(vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__ICODE1))) {
                            if ((0x34U != (IData)(vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__ICODE1))) {
                                if ((0x35U != (IData)(vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__ICODE1))) {
                                    if ((0x36U == (IData)(vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__ICODE1))) {
                                        if ((8U & (IData)(vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__STAGE))) {
                                            if ((1U 
                                                 & (~ 
                                                    vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__FETCH
                                                    [5U]))) {
                                                if (
                                                    (8U 
                                                     == 
                                                     ((8U 
                                                       & (vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__FETCH
                                                          [5U] 
                                                          << 2U)) 
                                                      | (7U 
                                                         & (IData)(vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__STAGE))))) {
                                                    vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__DOSEL = 3U;
                                                } else if (
                                                           (1U 
                                                            & (~ 
                                                               ((9U 
                                                                 == 
                                                                 ((8U 
                                                                   & (vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__FETCH
                                                                      [5U] 
                                                                      << 2U)) 
                                                                  | (7U 
                                                                     & (IData)(vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__STAGE)))) 
                                                                | (0U 
                                                                   == 
                                                                   ((8U 
                                                                     & (vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__FETCH
                                                                        [5U] 
                                                                        << 2U)) 
                                                                    | (7U 
                                                                       & (IData)(vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__STAGE)))))))) {
                                                    if (
                                                        (1U 
                                                         & (~ 
                                                            ((0xaU 
                                                              == 
                                                              ((8U 
                                                                & (vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__FETCH
                                                                   [5U] 
                                                                   << 2U)) 
                                                               | (7U 
                                                                  & (IData)(vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__STAGE)))) 
                                                             | (1U 
                                                                == 
                                                                ((8U 
                                                                  & (vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__FETCH
                                                                     [5U] 
                                                                     << 2U)) 
                                                                 | (7U 
                                                                    & (IData)(vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__STAGE)))))))) {
                                                        if (
                                                            ((0xbU 
                                                              == 
                                                              ((8U 
                                                                & (vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__FETCH
                                                                   [5U] 
                                                                   << 2U)) 
                                                               | (7U 
                                                                  & (IData)(vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__STAGE)))) 
                                                             | (2U 
                                                                == 
                                                                ((8U 
                                                                  & (vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__FETCH
                                                                     [5U] 
                                                                     << 2U)) 
                                                                 | (7U 
                                                                    & (IData)(vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__STAGE)))))) {
                                                            vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__DOSEL = 3U;
                                                        } else if (
                                                                   (1U 
                                                                    & (~ 
                                                                       ((0xcU 
                                                                         == 
                                                                         ((8U 
                                                                           & (vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__FETCH
                                                                              [5U] 
                                                                              << 2U)) 
                                                                          | (7U 
                                                                             & (IData)(vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__STAGE)))) 
                                                                        | (3U 
                                                                           == 
                                                                           ((8U 
                                                                             & (vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__FETCH
                                                                                [5U] 
                                                                                << 2U)) 
                                                                            | (7U 
                                                                               & (IData)(vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__STAGE)))))))) {
                                                            if (
                                                                ((0xdU 
                                                                  == 
                                                                  ((8U 
                                                                    & (vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__FETCH
                                                                       [5U] 
                                                                       << 2U)) 
                                                                   | (7U 
                                                                      & (IData)(vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__STAGE)))) 
                                                                 | (4U 
                                                                    == 
                                                                    ((8U 
                                                                      & (vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__FETCH
                                                                         [5U] 
                                                                         << 2U)) 
                                                                     | (7U 
                                                                        & (IData)(vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__STAGE)))))) {
                                                                vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__DOSEL = 1U;
                                                            }
                                                        }
                                                    }
                                                }
                                            }
                                        }
                                    }
                                }
                            }
                        }
                    }
                }
            }
            if ((1U & (~ ((((((((0x10U == (IData)(vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__ICODE1)) 
                                | (0x11U == (IData)(vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__ICODE1))) 
                               | (0x12U == (IData)(vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__ICODE1))) 
                              | (0x13U == (IData)(vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__ICODE1))) 
                             | (0x14U == (IData)(vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__ICODE1))) 
                            | (0x15U == (IData)(vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__ICODE1))) 
                           | (0x16U == (IData)(vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__ICODE1))) 
                          | (0x17U == (IData)(vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__ICODE1)))))) {
                if ((1U & (~ ((((((((0x18U == (IData)(vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__ICODE1)) 
                                    | (0x19U == (IData)(vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__ICODE1))) 
                                   | (0x1aU == (IData)(vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__ICODE1))) 
                                  | (0x1bU == (IData)(vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__ICODE1))) 
                                 | (0x1cU == (IData)(vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__ICODE1))) 
                                | (0x1dU == (IData)(vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__ICODE1))) 
                               | (0x1eU == (IData)(vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__ICODE1))) 
                              | (0x1fU == (IData)(vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__ICODE1)))))) {
                    if (((((((((0x20U == (IData)(vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__ICODE1)) 
                               | (0x21U == (IData)(vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__ICODE1))) 
                              | (0x22U == (IData)(vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__ICODE1))) 
                             | (0x23U == (IData)(vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__ICODE1))) 
                            | (0x24U == (IData)(vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__ICODE1))) 
                           | (0x25U == (IData)(vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__ICODE1))) 
                          | (0x26U == (IData)(vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__ICODE1))) 
                         | (0x27U == (IData)(vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__ICODE1)))) {
                        if ((0x20U != (IData)(vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__ICODE1))) {
                            if ((0x21U != (IData)(vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__ICODE1))) {
                                if ((0x22U != (IData)(vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__ICODE1))) {
                                    if ((0x23U != (IData)(vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__ICODE1))) {
                                        if ((0x24U 
                                             != (IData)(vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__ICODE1))) {
                                            if ((0x25U 
                                                 != (IData)(vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__ICODE1))) {
                                                if (
                                                    (0x26U 
                                                     != (IData)(vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__ICODE1))) {
                                                    vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__IPWSEL = 0U;
                                                }
                                            }
                                        }
                                    }
                                }
                            }
                        }
                    } else if (((((((((0x28U == (IData)(vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__ICODE1)) 
                                      | (0x29U == (IData)(vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__ICODE1))) 
                                     | (0x2aU == (IData)(vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__ICODE1))) 
                                    | (0x2bU == (IData)(vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__ICODE1))) 
                                   | (0x2cU == (IData)(vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__ICODE1))) 
                                  | (0x2dU == (IData)(vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__ICODE1))) 
                                 | (0x2eU == (IData)(vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__ICODE1))) 
                                | (0x2fU == (IData)(vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__ICODE1)))) {
                        if ((0x28U == (IData)(vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__ICODE1))) {
                            if ((0U != ((6U & ((IData)(vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__STAGE) 
                                               << 1U)) 
                                        | (1U & (vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__FETCH
                                                 [0U] 
                                                 >> 6U))))) {
                                if ((1U & (~ ((2U == 
                                               ((6U 
                                                 & ((IData)(vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__STAGE) 
                                                    << 1U)) 
                                                | (1U 
                                                   & (vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__FETCH
                                                      [0U] 
                                                      >> 6U)))) 
                                              | (1U 
                                                 == 
                                                 ((6U 
                                                   & ((IData)(vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__STAGE) 
                                                      << 1U)) 
                                                  | (1U 
                                                     & (vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__FETCH
                                                        [0U] 
                                                        >> 6U)))))))) {
                                    if (((4U == ((6U 
                                                  & ((IData)(vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__STAGE) 
                                                     << 1U)) 
                                                 | (1U 
                                                    & (vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__FETCH
                                                       [0U] 
                                                       >> 6U)))) 
                                         | (3U == (
                                                   (6U 
                                                    & ((IData)(vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__STAGE) 
                                                       << 1U)) 
                                                   | (1U 
                                                      & (vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__FETCH
                                                         [0U] 
                                                         >> 6U)))))) {
                                        vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__IPWSEL = 0U;
                                    }
                                }
                            }
                        } else if ((0x29U == (IData)(vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__ICODE1))) {
                            if ((1U & (IData)(vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__STAGE))) {
                                vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__IPWSEL = 0U;
                            }
                        } else if ((0x2aU == (IData)(vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__ICODE1))) {
                            if ((0U != (3U & (IData)(vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__STAGE)))) {
                                if ((1U != (3U & (IData)(vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__STAGE)))) {
                                    if ((2U == (3U 
                                                & (IData)(vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__STAGE)))) {
                                        vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__IPWSEL = 0U;
                                    }
                                }
                            }
                        } else if ((0x2bU == (IData)(vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__ICODE1))) {
                            if ((2U & (IData)(vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__STAGE))) {
                                if ((1U & (IData)(vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__STAGE))) {
                                    vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__IPWSEL = 0U;
                                }
                            }
                        } else if ((0x2cU != (IData)(vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__ICODE1))) {
                            if ((0x2dU == (IData)(vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__ICODE1))) {
                                vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__IPWSEL 
                                    = (1U & ((0x80U 
                                              & vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__FETCH
                                              [0U])
                                              ? ((IData)(vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__LOOPC) 
                                                 >> 
                                                 (3U 
                                                  & vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__FETCH
                                                  [0U]))
                                              : (~ 
                                                 (((IData)(vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__JMPC) 
                                                   >> 
                                                   (7U 
                                                    & (vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__FETCH
                                                       [0U] 
                                                       >> 1U))) 
                                                  ^ 
                                                  vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__FETCH
                                                  [0U]))));
                            }
                        }
                    } else if (((((((((0x30U == (IData)(vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__ICODE1)) 
                                      | (0x31U == (IData)(vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__ICODE1))) 
                                     | (0x32U == (IData)(vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__ICODE1))) 
                                    | (0x33U == (IData)(vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__ICODE1))) 
                                   | (0x34U == (IData)(vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__ICODE1))) 
                                  | (0x35U == (IData)(vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__ICODE1))) 
                                 | (0x36U == (IData)(vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__ICODE1))) 
                                | (0x37U == (IData)(vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__ICODE1)))) {
                        if ((0x30U != (IData)(vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__ICODE1))) {
                            if ((0x31U != (IData)(vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__ICODE1))) {
                                if ((0x32U != (IData)(vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__ICODE1))) {
                                    if ((0x33U != (IData)(vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__ICODE1))) {
                                        if ((0x34U 
                                             != (IData)(vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__ICODE1))) {
                                            if ((0x35U 
                                                 != (IData)(vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__ICODE1))) {
                                                if (
                                                    (0x36U 
                                                     == (IData)(vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__ICODE1))) {
                                                    if (
                                                        (8U 
                                                         & (IData)(vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__STAGE))) {
                                                        if (
                                                            (1U 
                                                             & vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__FETCH
                                                             [5U])) {
                                                            vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__IPWSEL = 0U;
                                                        } else if (
                                                                   (8U 
                                                                    != 
                                                                    ((8U 
                                                                      & (vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__FETCH
                                                                         [5U] 
                                                                         << 2U)) 
                                                                     | (7U 
                                                                        & (IData)(vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__STAGE))))) {
                                                            if (
                                                                (1U 
                                                                 & (~ 
                                                                    ((9U 
                                                                      == 
                                                                      ((8U 
                                                                        & (vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__FETCH
                                                                           [5U] 
                                                                           << 2U)) 
                                                                       | (7U 
                                                                          & (IData)(vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__STAGE)))) 
                                                                     | (0U 
                                                                        == 
                                                                        ((8U 
                                                                          & (vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__FETCH
                                                                             [5U] 
                                                                             << 2U)) 
                                                                         | (7U 
                                                                            & (IData)(vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__STAGE)))))))) {
                                                                if (
                                                                    (1U 
                                                                     & (~ 
                                                                        ((0xaU 
                                                                          == 
                                                                          ((8U 
                                                                            & (vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__FETCH
                                                                               [5U] 
                                                                               << 2U)) 
                                                                           | (7U 
                                                                              & (IData)(vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__STAGE)))) 
                                                                         | (1U 
                                                                            == 
                                                                            ((8U 
                                                                              & (vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__FETCH
                                                                                [5U] 
                                                                                << 2U)) 
                                                                             | (7U 
                                                                                & (IData)(vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__STAGE)))))))) {
                                                                    if (
                                                                        (1U 
                                                                         & (~ 
                                                                            ((0xbU 
                                                                              == 
                                                                              ((8U 
                                                                                & (vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__FETCH
                                                                                [5U] 
                                                                                << 2U)) 
                                                                               | (7U 
                                                                                & (IData)(vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__STAGE)))) 
                                                                             | (2U 
                                                                                == 
                                                                                ((8U 
                                                                                & (vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__FETCH
                                                                                [5U] 
                                                                                << 2U)) 
                                                                                | (7U 
                                                                                & (IData)(vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__STAGE)))))))) {
                                                                        if (
                                                                            (1U 
                                                                             & (~ 
                                                                                ((0xcU 
                                                                                == 
                                                                                ((8U 
                                                                                & (vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__FETCH
                                                                                [5U] 
                                                                                << 2U)) 
                                                                                | (7U 
                                                                                & (IData)(vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__STAGE)))) 
                                                                                | (3U 
                                                                                == 
                                                                                ((8U 
                                                                                & (vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__FETCH
                                                                                [5U] 
                                                                                << 2U)) 
                                                                                | (7U 
                                                                                & (IData)(vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__STAGE)))))))) {
                                                                            if (
                                                                                ((0xdU 
                                                                                == 
                                                                                ((8U 
                                                                                & (vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__FETCH
                                                                                [5U] 
                                                                                << 2U)) 
                                                                                | (7U 
                                                                                & (IData)(vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__STAGE)))) 
                                                                                | (4U 
                                                                                == 
                                                                                ((8U 
                                                                                & (vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__FETCH
                                                                                [5U] 
                                                                                << 2U)) 
                                                                                | (7U 
                                                                                & (IData)(vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__STAGE)))))) {
                                                                                vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__IPWSEL = 0U;
                                                                            }
                                                                        }
                                                                    }
                                                                }
                                                            }
                                                        }
                                                    }
                                                }
                                            }
                                        }
                                    }
                                }
                            }
                        }
                    }
                }
            }
        }
    }
    vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__IORQ = 0U;
    if ((1U & (~ ((((((((0U == (IData)(vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__ICODE1)) 
                        | (1U == (IData)(vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__ICODE1))) 
                       | (2U == (IData)(vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__ICODE1))) 
                      | (3U == (IData)(vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__ICODE1))) 
                     | (4U == (IData)(vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__ICODE1))) 
                    | (5U == (IData)(vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__ICODE1))) 
                   | (6U == (IData)(vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__ICODE1))) 
                  | (7U == (IData)(vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__ICODE1)))))) {
        if ((1U & (~ ((((((((8U == (IData)(vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__ICODE1)) 
                            | (9U == (IData)(vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__ICODE1))) 
                           | (0xaU == (IData)(vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__ICODE1))) 
                          | (0xbU == (IData)(vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__ICODE1))) 
                         | (0xcU == (IData)(vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__ICODE1))) 
                        | (0xdU == (IData)(vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__ICODE1))) 
                       | (0xeU == (IData)(vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__ICODE1))) 
                      | (0xfU == (IData)(vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__ICODE1)))))) {
            if ((1U & (~ ((((((((0x10U == (IData)(vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__ICODE1)) 
                                | (0x11U == (IData)(vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__ICODE1))) 
                               | (0x12U == (IData)(vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__ICODE1))) 
                              | (0x13U == (IData)(vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__ICODE1))) 
                             | (0x14U == (IData)(vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__ICODE1))) 
                            | (0x15U == (IData)(vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__ICODE1))) 
                           | (0x16U == (IData)(vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__ICODE1))) 
                          | (0x17U == (IData)(vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__ICODE1)))))) {
                if (((((((((0x18U == (IData)(vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__ICODE1)) 
                           | (0x19U == (IData)(vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__ICODE1))) 
                          | (0x1aU == (IData)(vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__ICODE1))) 
                         | (0x1bU == (IData)(vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__ICODE1))) 
                        | (0x1cU == (IData)(vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__ICODE1))) 
                       | (0x1dU == (IData)(vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__ICODE1))) 
                      | (0x1eU == (IData)(vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__ICODE1))) 
                     | (0x1fU == (IData)(vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__ICODE1)))) {
                    if ((0x18U != (IData)(vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__ICODE1))) {
                        if ((0x19U != (IData)(vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__ICODE1))) {
                            if ((0x1aU != (IData)(vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__ICODE1))) {
                                if ((0x1bU == (IData)(vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__ICODE1))) {
                                    if ((0x20U & vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__FETCH
                                         [1U])) {
                                        if ((0x10U 
                                             & vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__FETCH
                                             [1U])) {
                                            if (vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__DIVEND) {
                                                if (
                                                    (2U 
                                                     & (IData)(vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__STAGE))) {
                                                    if (
                                                        (1U 
                                                         & (IData)(vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__STAGE))) {
                                                        vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__DIVOP = 1U;
                                                        vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__ALUSTAGE 
                                                            = 
                                                            (1U 
                                                             & ((~ (IData)(vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__DIVEND)) 
                                                                | (~ (IData)(vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__DIVQSGN))));
                                                    }
                                                }
                                            } else if (
                                                       (2U 
                                                        & (IData)(vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__STAGE))) {
                                                if (
                                                    (1U 
                                                     & (IData)(vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__STAGE))) {
                                                    vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__DIVOP = 1U;
                                                    vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__ALUSTAGE 
                                                        = 
                                                        (1U 
                                                         & ((~ (IData)(vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__DIVEND)) 
                                                            | (~ (IData)(vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__DIVQSGN))));
                                                }
                                            } else if (
                                                       (1U 
                                                        & (IData)(vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__STAGE))) {
                                                vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__ALUSTAGE 
                                                    = 
                                                    (1U 
                                                     & (~ 
                                                        (((IData)(vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__DIVQSGN) 
                                                          & vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__FETCH
                                                          [0U]) 
                                                         & (IData)(vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__RCOUT))));
                                            }
                                        }
                                    }
                                } else if ((0x1cU != (IData)(vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__ICODE1))) {
                                    if ((0x1dU != (IData)(vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__ICODE1))) {
                                        if ((0x1eU 
                                             != (IData)(vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__ICODE1))) {
                                            if ((1U 
                                                 & ((3U 
                                                     == (IData)(vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__MOD)) 
                                                    | (IData)(vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__STAGE)))) {
                                                vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__ALUSTAGE = 1U;
                                            }
                                        }
                                    }
                                }
                            }
                        }
                    }
                } else {
                    if ((1U & (~ ((((((((0x20U == (IData)(vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__ICODE1)) 
                                        | (0x21U == (IData)(vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__ICODE1))) 
                                       | (0x22U == (IData)(vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__ICODE1))) 
                                      | (0x23U == (IData)(vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__ICODE1))) 
                                     | (0x24U == (IData)(vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__ICODE1))) 
                                    | (0x25U == (IData)(vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__ICODE1))) 
                                   | (0x26U == (IData)(vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__ICODE1))) 
                                  | (0x27U == (IData)(vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__ICODE1)))))) {
                        if ((1U & (~ ((((((((0x28U 
                                             == (IData)(vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__ICODE1)) 
                                            | (0x29U 
                                               == (IData)(vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__ICODE1))) 
                                           | (0x2aU 
                                              == (IData)(vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__ICODE1))) 
                                          | (0x2bU 
                                             == (IData)(vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__ICODE1))) 
                                         | (0x2cU == (IData)(vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__ICODE1))) 
                                        | (0x2dU == (IData)(vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__ICODE1))) 
                                       | (0x2eU == (IData)(vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__ICODE1))) 
                                      | (0x2fU == (IData)(vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__ICODE1)))))) {
                            if (((((((((0x30U == (IData)(vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__ICODE1)) 
                                       | (0x31U == (IData)(vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__ICODE1))) 
                                      | (0x32U == (IData)(vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__ICODE1))) 
                                     | (0x33U == (IData)(vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__ICODE1))) 
                                    | (0x34U == (IData)(vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__ICODE1))) 
                                   | (0x35U == (IData)(vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__ICODE1))) 
                                  | (0x36U == (IData)(vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__ICODE1))) 
                                 | (0x37U == (IData)(vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__ICODE1)))) {
                                if ((0x30U != (IData)(vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__ICODE1))) {
                                    if ((0x31U != (IData)(vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__ICODE1))) {
                                        if ((0x32U 
                                             != (IData)(vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__ICODE1))) {
                                            if ((0x33U 
                                                 != (IData)(vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__ICODE1))) {
                                                if (
                                                    (0x34U 
                                                     != (IData)(vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__ICODE1))) {
                                                    if (
                                                        (0x35U 
                                                         == (IData)(vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__ICODE1))) {
                                                        if (
                                                            (0U 
                                                             != 
                                                             (((IData)(vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__DIVEND) 
                                                               << 2U) 
                                                              | (3U 
                                                                 & (IData)(vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__STAGE))))) {
                                                            if (
                                                                ((1U 
                                                                  == 
                                                                  (((IData)(vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__DIVEND) 
                                                                    << 2U) 
                                                                   | (3U 
                                                                      & (IData)(vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__STAGE)))) 
                                                                 | (5U 
                                                                    == 
                                                                    (((IData)(vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__DIVEND) 
                                                                      << 2U) 
                                                                     | (3U 
                                                                        & (IData)(vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__STAGE)))))) {
                                                                vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__DIVOP = 1U;
                                                            }
                                                        }
                                                    }
                                                }
                                            }
                                        }
                                    }
                                }
                            }
                        }
                    }
                    if (((((((((0x20U == (IData)(vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__ICODE1)) 
                               | (0x21U == (IData)(vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__ICODE1))) 
                              | (0x22U == (IData)(vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__ICODE1))) 
                             | (0x23U == (IData)(vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__ICODE1))) 
                            | (0x24U == (IData)(vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__ICODE1))) 
                           | (0x25U == (IData)(vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__ICODE1))) 
                          | (0x26U == (IData)(vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__ICODE1))) 
                         | (0x27U == (IData)(vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__ICODE1)))) {
                        if ((0x20U != (IData)(vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__ICODE1))) {
                            if ((0x21U == (IData)(vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__ICODE1))) {
                                if ((0U != (3U & (IData)(vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__STAGE)))) {
                                    if ((1U != (3U 
                                                & (IData)(vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__STAGE)))) {
                                        if ((2U == 
                                             (3U & (IData)(vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__STAGE)))) {
                                            vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__ALUSTAGE = 1U;
                                        }
                                    }
                                }
                            }
                        }
                    } else if ((1U & (~ ((((((((0x28U 
                                                == (IData)(vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__ICODE1)) 
                                               | (0x29U 
                                                  == (IData)(vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__ICODE1))) 
                                              | (0x2aU 
                                                 == (IData)(vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__ICODE1))) 
                                             | (0x2bU 
                                                == (IData)(vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__ICODE1))) 
                                            | (0x2cU 
                                               == (IData)(vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__ICODE1))) 
                                           | (0x2dU 
                                              == (IData)(vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__ICODE1))) 
                                          | (0x2eU 
                                             == (IData)(vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__ICODE1))) 
                                         | (0x2fU == (IData)(vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__ICODE1)))))) {
                        if (((((((((0x30U == (IData)(vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__ICODE1)) 
                                   | (0x31U == (IData)(vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__ICODE1))) 
                                  | (0x32U == (IData)(vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__ICODE1))) 
                                 | (0x33U == (IData)(vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__ICODE1))) 
                                | (0x34U == (IData)(vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__ICODE1))) 
                               | (0x35U == (IData)(vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__ICODE1))) 
                              | (0x36U == (IData)(vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__ICODE1))) 
                             | (0x37U == (IData)(vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__ICODE1)))) {
                            if ((0x30U != (IData)(vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__ICODE1))) {
                                if ((0x31U != (IData)(vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__ICODE1))) {
                                    if ((0x32U != (IData)(vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__ICODE1))) {
                                        if ((0x33U 
                                             != (IData)(vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__ICODE1))) {
                                            if ((0x34U 
                                                 != (IData)(vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__ICODE1))) {
                                                if (
                                                    (0x35U 
                                                     == (IData)(vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__ICODE1))) {
                                                    if (
                                                        (0U 
                                                         != 
                                                         (((IData)(vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__DIVEND) 
                                                           << 2U) 
                                                          | (3U 
                                                             & (IData)(vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__STAGE))))) {
                                                        if (
                                                            ((1U 
                                                              == 
                                                              (((IData)(vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__DIVEND) 
                                                                << 2U) 
                                                               | (3U 
                                                                  & (IData)(vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__STAGE)))) 
                                                             | (5U 
                                                                == 
                                                                (((IData)(vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__DIVEND) 
                                                                  << 2U) 
                                                                 | (3U 
                                                                    & (IData)(vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__STAGE)))))) {
                                                            vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__ALUSTAGE 
                                                                = 
                                                                (1U 
                                                                 & (~ (IData)(vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__DIVEND)));
                                                        }
                                                    }
                                                }
                                            }
                                        }
                                    }
                                }
                            }
                        }
                    }
                }
            }
        }
        if (((((((((8U == (IData)(vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__ICODE1)) 
                   | (9U == (IData)(vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__ICODE1))) 
                  | (0xaU == (IData)(vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__ICODE1))) 
                 | (0xbU == (IData)(vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__ICODE1))) 
                | (0xcU == (IData)(vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__ICODE1))) 
               | (0xdU == (IData)(vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__ICODE1))) 
              | (0xeU == (IData)(vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__ICODE1))) 
             | (0xfU == (IData)(vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__ICODE1)))) {
            if ((8U != (IData)(vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__ICODE1))) {
                if ((9U == (IData)(vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__ICODE1))) {
                    vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__DEXT 
                        = (1U & (vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__FETCH
                                 [0U] >> 1U));
                }
                if ((9U != (IData)(vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__ICODE1))) {
                    if ((0xaU != (IData)(vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__ICODE1))) {
                        if ((0xbU != (IData)(vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__ICODE1))) {
                            if ((0xcU != (IData)(vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__ICODE1))) {
                                if ((0xdU != (IData)(vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__ICODE1))) {
                                    if ((0xeU != (IData)(vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__ICODE1))) {
                                        vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__IORQ = 1U;
                                    }
                                }
                            }
                        }
                    }
                }
            }
        } else {
            if ((1U & (~ ((((((((0x10U == (IData)(vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__ICODE1)) 
                                | (0x11U == (IData)(vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__ICODE1))) 
                               | (0x12U == (IData)(vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__ICODE1))) 
                              | (0x13U == (IData)(vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__ICODE1))) 
                             | (0x14U == (IData)(vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__ICODE1))) 
                            | (0x15U == (IData)(vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__ICODE1))) 
                           | (0x16U == (IData)(vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__ICODE1))) 
                          | (0x17U == (IData)(vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__ICODE1)))))) {
                if (((((((((0x18U == (IData)(vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__ICODE1)) 
                           | (0x19U == (IData)(vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__ICODE1))) 
                          | (0x1aU == (IData)(vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__ICODE1))) 
                         | (0x1bU == (IData)(vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__ICODE1))) 
                        | (0x1cU == (IData)(vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__ICODE1))) 
                       | (0x1dU == (IData)(vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__ICODE1))) 
                      | (0x1eU == (IData)(vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__ICODE1))) 
                     | (0x1fU == (IData)(vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__ICODE1)))) {
                    if ((0x18U == (IData)(vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__ICODE1))) {
                        if ((1U & ((3U == (IData)(vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__MOD)) 
                                   | (IData)(vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__STAGE)))) {
                            vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__DEXT 
                                = (1U & (vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__FETCH
                                         [0U] >> 1U));
                        }
                    } else if ((0x19U != (IData)(vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__ICODE1))) {
                        if ((0x1aU != (IData)(vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__ICODE1))) {
                            if ((0x1bU != (IData)(vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__ICODE1))) {
                                if ((0x1cU == (IData)(vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__ICODE1))) {
                                    if ((1U & (~ (IData)(vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__STAGE)))) {
                                        vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__DEXT 
                                            = (1U & 
                                               (vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__FETCH
                                                [0U] 
                                                >> 1U));
                                    }
                                }
                            }
                        }
                    }
                } else if (((((((((0x20U == (IData)(vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__ICODE1)) 
                                  | (0x21U == (IData)(vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__ICODE1))) 
                                 | (0x22U == (IData)(vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__ICODE1))) 
                                | (0x23U == (IData)(vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__ICODE1))) 
                               | (0x24U == (IData)(vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__ICODE1))) 
                              | (0x25U == (IData)(vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__ICODE1))) 
                             | (0x26U == (IData)(vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__ICODE1))) 
                            | (0x27U == (IData)(vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__ICODE1)))) {
                    if ((0x20U != (IData)(vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__ICODE1))) {
                        if ((0x21U != (IData)(vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__ICODE1))) {
                            if ((0x22U != (IData)(vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__ICODE1))) {
                                if ((0x23U != (IData)(vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__ICODE1))) {
                                    if ((0x24U != (IData)(vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__ICODE1))) {
                                        if ((0x25U 
                                             != (IData)(vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__ICODE1))) {
                                            if ((0x26U 
                                                 != (IData)(vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__ICODE1))) {
                                                vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__DEXT 
                                                    = 
                                                    (1U 
                                                     & (vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__FETCH
                                                        [0U] 
                                                        >> 1U));
                                            }
                                        }
                                    }
                                }
                            }
                        }
                    }
                } else if (((((((((0x28U == (IData)(vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__ICODE1)) 
                                  | (0x29U == (IData)(vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__ICODE1))) 
                                 | (0x2aU == (IData)(vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__ICODE1))) 
                                | (0x2bU == (IData)(vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__ICODE1))) 
                               | (0x2cU == (IData)(vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__ICODE1))) 
                              | (0x2dU == (IData)(vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__ICODE1))) 
                             | (0x2eU == (IData)(vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__ICODE1))) 
                            | (0x2fU == (IData)(vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__ICODE1)))) {
                    if ((0x28U != (IData)(vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__ICODE1))) {
                        if ((0x29U != (IData)(vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__ICODE1))) {
                            if ((0x2aU != (IData)(vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__ICODE1))) {
                                if ((0x2bU == (IData)(vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__ICODE1))) {
                                    if ((2U & (IData)(vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__STAGE))) {
                                        if ((1U & (IData)(vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__STAGE))) {
                                            vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__DEXT = 0U;
                                        }
                                    }
                                } else if ((0x2cU != (IData)(vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__ICODE1))) {
                                    if ((0x2dU == (IData)(vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__ICODE1))) {
                                        vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__DEXT = 1U;
                                    }
                                }
                            }
                        }
                    }
                }
            }
            if (((((((((0x10U == (IData)(vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__ICODE1)) 
                       | (0x11U == (IData)(vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__ICODE1))) 
                      | (0x12U == (IData)(vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__ICODE1))) 
                     | (0x13U == (IData)(vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__ICODE1))) 
                    | (0x14U == (IData)(vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__ICODE1))) 
                   | (0x15U == (IData)(vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__ICODE1))) 
                  | (0x16U == (IData)(vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__ICODE1))) 
                 | (0x17U == (IData)(vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__ICODE1)))) {
                if ((0x10U == (IData)(vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__ICODE1))) {
                    vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__IORQ = 1U;
                }
            } else if ((1U & (~ ((((((((0x18U == (IData)(vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__ICODE1)) 
                                       | (0x19U == (IData)(vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__ICODE1))) 
                                      | (0x1aU == (IData)(vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__ICODE1))) 
                                     | (0x1bU == (IData)(vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__ICODE1))) 
                                    | (0x1cU == (IData)(vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__ICODE1))) 
                                   | (0x1dU == (IData)(vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__ICODE1))) 
                                  | (0x1eU == (IData)(vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__ICODE1))) 
                                 | (0x1fU == (IData)(vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__ICODE1)))))) {
                if (((((((((0x20U == (IData)(vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__ICODE1)) 
                           | (0x21U == (IData)(vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__ICODE1))) 
                          | (0x22U == (IData)(vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__ICODE1))) 
                         | (0x23U == (IData)(vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__ICODE1))) 
                        | (0x24U == (IData)(vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__ICODE1))) 
                       | (0x25U == (IData)(vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__ICODE1))) 
                      | (0x26U == (IData)(vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__ICODE1))) 
                     | (0x27U == (IData)(vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__ICODE1)))) {
                    if ((0x20U != (IData)(vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__ICODE1))) {
                        if ((0x21U != (IData)(vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__ICODE1))) {
                            if ((0x22U != (IData)(vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__ICODE1))) {
                                if ((0x23U != (IData)(vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__ICODE1))) {
                                    if ((0x24U != (IData)(vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__ICODE1))) {
                                        if ((0x25U 
                                             == (IData)(vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__ICODE1))) {
                                            if ((1U 
                                                 & (~ (IData)(vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__STAGE)))) {
                                                vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__IORQ 
                                                    = 
                                                    (1U 
                                                     & (~ (IData)(vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__RCXZ)));
                                            }
                                        } else if (
                                                   (0x26U 
                                                    == (IData)(vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__ICODE1))) {
                                            if ((1U 
                                                 & (IData)(vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__STAGE))) {
                                                vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__IORQ = 1U;
                                            }
                                        }
                                    }
                                }
                            }
                        }
                    }
                }
            }
        }
    }
    vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__REGS__DOT__DIVOP 
        = vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__DIVOP;
    vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__AIMM1 
        = ((IData)(vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__ASEL)
            ? (IData)(vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT____Vcellinp__ALU16__FETCH23)
            : ((vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__FETCH
                [2U] << 8U) | vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__FETCH
               [1U]));
    vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__EA__DOT__EAC 
        = vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__EAC;
    vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__POP 
        = (5U == ((4U & ((IData)(vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__EAC) 
                         >> 1U)) | (3U & (IData)(vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__EAC))));
    vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__EA__DOT__OP2 
        = ((8U & (IData)(vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__EAC))
            ? ((4U & (IData)(vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__EAC))
                ? ((2U & (IData)(vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__EAC))
                    ? 0U : ((1U & (IData)(vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__EAC))
                             ? 2U : 0U)) : ((1U & (IData)(vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__EAC))
                                             ? 2U : 0U))
            : ((4U & (IData)(vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__EAC))
                ? ((2U & (IData)(vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__EAC))
                    ? 0U : ((1U & (IData)(vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__EAC))
                             ? (IData)(vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__DI)
                             : (IData)(vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__SI)))
                : ((1U & (IData)(vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__EAC))
                    ? (IData)(vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__DI)
                    : (IData)(vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__SI))));
    vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__REGS__DOT__BBSEL 
        = vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__BBSEL;
    vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__DIMM1 
        = ((2U & (IData)(vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__ISEL))
            ? ((1U & (IData)(vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__ISEL))
                ? ((vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__FETCH
                    [5U] << 8U) | vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__FETCH
                   [4U]) : ((vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__FETCH
                             [4U] << 8U) | vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__FETCH
                            [3U])) : ((1U & (IData)(vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__ISEL))
                                       ? ((vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__FETCH
                                           [3U] << 8U) 
                                          | vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__FETCH
                                          [2U]) : (
                                                   (vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__FETCH
                                                    [2U] 
                                                    << 8U) 
                                                   | vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__FETCH
                                                   [1U])));
    vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__REGS__DOT__RBSEL 
        = vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__RBSEL;
    vlSelf->pcxt_phoenix__DOT__CPU_DOUT = ((1U & (IData)(vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__DOSEL))
                                            ? (IData)(vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__REGS__DOT__AX)
                                            : (IData)(vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__REGS__DOT__TMP16));
    if ((1U & (IData)(vlSelf->pcxt_phoenix__DOT__PORT_ADDR))) {
        vlSelf->pcxt_phoenix__DOT__video__DOT__crtc_wdat 
            = (0xffU & (IData)(vlSelf->pcxt_phoenix__DOT__CPU_DOUT));
        vlSelf->pcxt_phoenix__DOT__video__DOT__crtc_widx 
            = (0x1fU & (IData)(vlSelf->pcxt_phoenix__DOT__video__DOT__crtc_idx));
    } else {
        vlSelf->pcxt_phoenix__DOT__video__DOT__crtc_wdat 
            = (0xffU & ((IData)(vlSelf->pcxt_phoenix__DOT__CPU_DOUT) 
                        >> 8U));
        vlSelf->pcxt_phoenix__DOT__video__DOT__crtc_widx 
            = (0x1fU & (IData)(vlSelf->pcxt_phoenix__DOT__CPU_DOUT));
    }
    vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_mmr__DOT__u_div__DOT__cen 
        = vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_mmr__DOT__cen;
    vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_eg__DOT__u_comb__DOT__u_step__DOT__keycode 
        = vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_eg__DOT__u_comb__DOT__keycode;
    vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_eg__DOT__pure_eg_out_III 
        = vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_eg__DOT__u_comb__DOT__pure_eg_out;
    vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_eg__DOT__u_comb__DOT__u_final__DOT__ams 
        = vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_eg__DOT__u_comb__DOT__ams;
    vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_eg__DOT__u_comb__DOT__u_final__DOT__lfo_mod 
        = vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_eg__DOT__u_comb__DOT__lfo_mod;
    vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_eg__DOT__u_comb__DOT__u_ctrl__DOT__arate 
        = vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_eg__DOT__u_comb__DOT__arate;
    vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_pg__DOT__u_comb__DOT__u_pm__DOT__vib_dep 
        = vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_pg__DOT__u_comb__DOT__vib_dep;
    vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_pg__DOT__u_comb__DOT__u_pm__DOT__vib_cnt 
        = vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_pg__DOT__u_comb__DOT__vib_cnt;
    vlSelf->pcxt_phoenix__DOT__pic__DOT__ivect = vlSelf->pcxt_phoenix__DOT__PIC_IVECT;
    vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_eg__DOT__u_comb__DOT__u_final__DOT__ksl 
        = vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_eg__DOT__u_comb__DOT__ksl;
    vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_eg__DOT__u_comb__DOT__final_eg_out 
        = ((0U == (3U & ((IData)(vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_eg__DOT__u_comb__DOT__u_final__DOT__sum_eg_tl_am) 
                         >> 0xaU))) ? (0x3ffU & (IData)(vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_eg__DOT__u_comb__DOT__u_final__DOT__sum_eg_tl_am))
            : 0x3ffU);
    vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_eg__DOT__u_comb__DOT__u_ctrl__DOT__sl 
        = vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_eg__DOT__u_comb__DOT__sl;
    vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_pg__DOT__u_comb__DOT__u_sum__DOT__pg_rst 
        = vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_pg__DOT__u_comb__DOT__pg_rst;
    vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_eg__DOT__u_comb__DOT__u_ctrl__DOT__drate 
        = vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_eg__DOT__u_comb__DOT__drate;
    vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_eg__DOT__u_comb__DOT__u_final__DOT__tl 
        = vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_eg__DOT__u_comb__DOT__tl;
    vlSelf->pcxt_phoenix__DOT__mix = (0x3ffffU & ((
                                                   (0x30000U 
                                                    & ((- (IData)(
                                                                  (1U 
                                                                   & ((IData)(vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_acc__DOT__u_acc__DOT__snd) 
                                                                      >> 0xfU)))) 
                                                       << 0x10U)) 
                                                   | (IData)(vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_acc__DOT__u_acc__DOT__snd)) 
                                                  + vlSelf->pcxt_phoenix__DOT__spk_mix));
    vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_eg__DOT__u_comb__DOT__u_ctrl__DOT__rrate 
        = vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_eg__DOT__u_comb__DOT__rrate;
    vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_mmr__DOT__u_reg__DOT__shift_out 
        = vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_mmr__DOT__u_reg__DOT__u_csr__DOT__shift_out;
    vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_mmr__DOT__u_reg__DOT__u_csr__DOT__u_regch__DOT__drop 
        = vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_mmr__DOT__u_reg__DOT__u_csr__DOT__shift_out;
    vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_eg__DOT__u_comb__DOT__u_final__DOT__amsen 
        = vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_eg__DOT__u_comb__DOT__amsen;
    vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_pg__DOT__u_comb__DOT__u_rhy__DOT__tc_en 
        = vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_pg__DOT__u_comb__DOT__tc_en;
    vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_pg__DOT__u_comb__DOT__u_pm__DOT__viben 
        = vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_pg__DOT__u_comb__DOT__viben;
    vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_pg__DOT__u_comb__DOT__u_sum__DOT__mul 
        = vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_pg__DOT__u_comb__DOT__mul;
    vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_pg__DOT__u_phsh__DOT__din 
        = vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_pg__DOT__u_comb__DOT__phase_out;
    vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_pg__DOT__phase_in 
        = vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_pg__DOT__u_comb__DOT__phase_out;
    vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_pg__DOT__u_comb__DOT__u_rhy__DOT__phase_pre 
        = vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_pg__DOT__u_comb__DOT__phase_pre;
    if (vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_pg__DOT__hh_en) {
        vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_pg__DOT__u_comb__DOT__u_rhy__DOT__phase_op 
            = ((IData)(vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_pg__DOT__rm_xor) 
               << 9U);
        vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_pg__DOT__u_comb__DOT__u_rhy__DOT__phase_op 
            = (((IData)(vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_pg__DOT__rm_xor) 
                ^ (IData)(vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_pg__DOT__u_noise__DOT__noise))
                ? (0xd0U | (IData)(vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_pg__DOT__u_comb__DOT__u_rhy__DOT__phase_op))
                : (0x34U | (IData)(vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_pg__DOT__u_comb__DOT__u_rhy__DOT__phase_op)));
    } else {
        vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_pg__DOT__u_comb__DOT__u_rhy__DOT__phase_op 
            = ((IData)(vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_pg__DOT__sd_en)
                ? ((0x200U & ((IData)(vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_pg__DOT__hh) 
                              << 1U)) | (0x100U & (
                                                   (0xffffff00U 
                                                    & (IData)(vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_pg__DOT__hh)) 
                                                   ^ 
                                                   ((IData)(vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_pg__DOT__u_noise__DOT__noise) 
                                                    << 8U))))
                : ((IData)(vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_pg__DOT__tc_en)
                    ? (0x80U | ((IData)(vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_pg__DOT__rm_xor) 
                                << 9U)) : (IData)(vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_pg__DOT__u_comb__DOT__phase_pre)));
    }
    vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_lfo__DOT__rst 
        = vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__rst;
    vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_op__DOT__rst 
        = vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__rst;
    vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_acc__DOT__rst 
        = vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__rst;
    vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_timers__DOT__rst 
        = vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__rst;
    vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_pg__DOT__rst 
        = vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__rst;
    vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_eg__DOT__rst 
        = vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__rst;
    vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_mmr__DOT__rst 
        = vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__rst;
    vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__BIU__DOT__RAM_DIN 
        = vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__DIN;
    vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_eg__DOT__u_comb__DOT__en_sus 
        = vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_eg__DOT__en_sus_I;
    vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_mmr__DOT__u_reg__DOT__u_csr__DOT__u_regch__DOT__cen 
        = vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_mmr__DOT__u_reg__DOT__u_csr__DOT__cen;
    vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_mmr__DOT__u_reg__DOT__u_csr__DOT__u_regch__DOT__din 
        = vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_mmr__DOT__u_reg__DOT__u_csr__DOT__regop_in;
    vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_op__DOT__modmux_I 
        = (0x1fffU & ((IData)(vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_op__DOT__op_d)
                       ? (IData)(vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_op__DOT__op_result)
                       : ((IData)(vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_op__DOT__fb1) 
                          + (IData)(vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_op__DOT__fb0))));
    vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_op__DOT__fbmod_I 
        = (0x1fffU & VL_SHIFTRS_III(13,13,4, (IData)(vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_op__DOT__modmux_I), 
                                    (0xfU & ((IData)(9U) 
                                             - (IData)(vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_op__DOT__fb_I_d)))));
    vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_op__DOT__phasemod_I 
        = (0x3ffU & ((IData)(vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_op__DOT__op_d)
                      ? ((IData)(vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_op__DOT__con_I_d)
                          ? 0U : (IData)(vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_op__DOT__modmux_I))
                      : ((0U == (IData)(vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_op__DOT__fb_I_d))
                          ? 0U : (IData)(vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_op__DOT__fbmod_I))));
    vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__irq_n 
        = vlSelf->pcxt_phoenix__DOT__opl2__DOT__irq_n;
    vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_timers__DOT__irq_n 
        = vlSelf->pcxt_phoenix__DOT__opl2__DOT__irq_n;
    vlSelf->pcxt_phoenix__DOT__opl2__DOT__dout = vlSelf->pcxt_phoenix__DOT__opl2_dout;
    vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__dout 
        = vlSelf->pcxt_phoenix__DOT__opl2_dout;
    vlSelf->pcxt_phoenix__DOT__video__DOT__line_on 
        = (VL_LTES_III(32, 0U, VL_EXTENDS_II(32,11, (IData)(vlSelf->pcxt_phoenix__DOT__video__DOT__vd))) 
           & VL_LTS_III(11, (IData)(vlSelf->pcxt_phoenix__DOT__video__DOT__sl), (IData)(vlSelf->pcxt_phoenix__DOT__video__DOT__src_h)));
    vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__REGS__DOT__CLK 
        = vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__CLK;
    vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__ALU16__DOT__CLK 
        = vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__CLK;
    vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_lfo__DOT__clk 
        = vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__clk;
    vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_acc__DOT__clk 
        = vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__clk;
    vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_timers__DOT__clk 
        = vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__clk;
    vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_pg__DOT__clk 
        = vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__clk;
    vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_mmr__DOT__clk 
        = vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__clk;
    vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_eg__DOT__clk 
        = vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__clk;
    vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_op__DOT__clk 
        = vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__clk;
    vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_eg__DOT__u_comb__DOT__u_step__DOT__ksr 
        = vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_eg__DOT__u_comb__DOT__ksr;
    vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_eg__DOT__u_comb__DOT__step_rate_out 
        = ((0x3cU <= (IData)(vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_eg__DOT__u_comb__DOT__u_step__DOT__pre_rate))
            ? 0x3fU : ((0U == (IData)(vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_eg__DOT__base_rate_II))
                        ? 0U : (0x3fU & (IData)(pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_eg__DOT__u_comb__DOT__u_step__DOT____VdfgTmp_h244329c8__0))));
    vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_eg__DOT__u_comb__DOT__u_step__DOT__mux_sel 
        = (0x1fU & (((0x3cU <= (IData)(vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_eg__DOT__u_comb__DOT__u_step__DOT__pre_rate))
                      ? 0xfU : ((0U == (IData)(vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_eg__DOT__base_rate_II))
                                 ? 0U : (0xfU & ((IData)(pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_eg__DOT__u_comb__DOT__u_step__DOT____VdfgTmp_h244329c8__0) 
                                                 >> 2U)))) 
                    + (IData)(vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_eg__DOT__attack_II)));
    vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_pg__DOT__keycode_I 
        = vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_pg__DOT__u_comb__DOT__keycode;
    vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_op__DOT__fb_I 
        = vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_mmr__DOT__fb_I;
    vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__fb_I 
        = vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_mmr__DOT__fb_I;
    vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_mmr__DOT__u_reg__DOT__fb_I 
        = vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_mmr__DOT__fb_I;
    vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_mmr__DOT__con_I 
        = (((IData)(vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_mmr__DOT__rhy_en) 
            & (IData)(vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_mmr__DOT__u_reg__DOT__disable_con)) 
           | (IData)(vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_mmr__DOT__u_reg__DOT__con_csr));
    vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_mmr__DOT__u_reg__DOT__chcfg0_in 
        = ((0U == (IData)(vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_mmr__DOT__u_reg__DOT__group))
            ? vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_mmr__DOT__u_reg__DOT__chcfg_inmux
            : vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_mmr__DOT__u_reg__DOT__chcfg0_out);
    vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_mmr__DOT__u_reg__DOT__chcfg2_in 
        = ((2U == (IData)(vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_mmr__DOT__u_reg__DOT__group))
            ? vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_mmr__DOT__u_reg__DOT__chcfg_inmux
            : vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_mmr__DOT__u_reg__DOT__chcfg2_out);
    vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__block_I 
        = vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_mmr__DOT__block_I;
    vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_mmr__DOT__u_reg__DOT__block_I 
        = vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_mmr__DOT__block_I;
    vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_eg__DOT__block_I 
        = vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_mmr__DOT__block_I;
    vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_pg__DOT__block_I 
        = vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_mmr__DOT__block_I;
    vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_eg__DOT__fnum_I 
        = vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_mmr__DOT__fnum_I;
    vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__fnum_I 
        = vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_mmr__DOT__fnum_I;
    vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_mmr__DOT__u_reg__DOT__fnum_I 
        = vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_mmr__DOT__fnum_I;
    vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_pg__DOT__fnum_I 
        = vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_mmr__DOT__fnum_I;
    if ((0U == (3U & (IData)(vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_lfo__DOT__vib_cnt)))) {
        vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_pg__DOT__u_comb__DOT__u_pm__DOT__range = 0U;
    } else {
        vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_pg__DOT__u_comb__DOT__u_pm__DOT__range 
            = (7U & ((7U & ((IData)(vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_mmr__DOT__fnum_I) 
                            >> 7U)) >> (1U & (IData)(vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_lfo__DOT__vib_cnt))));
        if ((1U & (~ (IData)(vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__vib_dep)))) {
            vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_pg__DOT__u_comb__DOT__u_pm__DOT__range 
                = (7U & ((IData)(vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_pg__DOT__u_comb__DOT__u_pm__DOT__range) 
                         >> 1U));
        }
    }
    vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_pg__DOT__u_comb__DOT__u_pm__DOT__pm_offset 
        = (0xfU & ((4U & (IData)(vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_lfo__DOT__vib_cnt))
                    ? ((IData)(1U) + (~ (IData)(vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_pg__DOT__u_comb__DOT__u_pm__DOT__range)))
                    : (IData)(vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_pg__DOT__u_comb__DOT__u_pm__DOT__range)));
    if ((1U & (~ (IData)(vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_mmr__DOT__viben_I)))) {
        vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_pg__DOT__u_comb__DOT__u_pm__DOT__pm_offset = 0U;
    }
    vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_mmr__DOT__keyon_I 
        = (1U & ((IData)(vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_mmr__DOT__u_reg__DOT__rhy_oen)
                  ? ((IData)(vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_mmr__DOT__u_reg__DOT__rhy_csr) 
                     >> 5U) : (IData)(vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_mmr__DOT__u_reg__DOT__keyon_csr)));
    vlSelf->pcxt_phoenix__DOT__video__DOT__text = (
                                                   (~ (IData)(vlSelf->pcxt_phoenix__DOT__video__DOT__gfx)) 
                                                   & (IData)(vlSelf->pcxt_phoenix__DOT__video__DOT__cga));
    vlSelf->pcxt_phoenix__DOT__pit__DOT__dout = vlSelf->pcxt_phoenix__DOT__TIMER_DOUT;
    vlSelf->pcxt_phoenix__DOT__video__DOT__io_sel = vlSelf->pcxt_phoenix__DOT__vid_sel;
    vlSelf->pcxt_phoenix__DOT__PORT_IN = 0U;
    if (pcxt_phoenix__DOT____VdfgExtracted_h2aae540c__0) {
        vlSelf->pcxt_phoenix__DOT__PORT_IN = (0xffffU 
                                              & (((IData)(vlSelf->pcxt_phoenix__DOT__sd_rx) 
                                                  << 8U) 
                                                 | (IData)(vlSelf->pcxt_phoenix__DOT__sd_rx)));
    }
    if (vlSelf->pcxt_phoenix__DOT__KB_OE) {
        vlSelf->pcxt_phoenix__DOT__PORT_IN = ((0xff00U 
                                               & (IData)(vlSelf->pcxt_phoenix__DOT__PORT_IN)) 
                                              | (IData)(vlSelf->pcxt_phoenix__DOT__KB_DOUT));
    }
    if (vlSelf->pcxt_phoenix__DOT__SPEAKER_OE) {
        vlSelf->pcxt_phoenix__DOT__PORT_IN = ((0xff00U 
                                               & (IData)(vlSelf->pcxt_phoenix__DOT__PORT_IN)) 
                                              | (((IData)(vlSelf->pcxt_phoenix__DOT__timer_spk) 
                                                  << 5U) 
                                                 | (((IData)(vlSelf->pcxt_phoenix__DOT__refresh) 
                                                     << 4U) 
                                                    | (IData)(vlSelf->pcxt_phoenix__DOT__speaker_on))));
    }
    if (vlSelf->pcxt_phoenix__DOT__vid_sel) {
        vlSelf->pcxt_phoenix__DOT__PORT_IN = ((0xff00U 
                                               & (IData)(vlSelf->pcxt_phoenix__DOT__PORT_IN)) 
                                              | (IData)(vlSelf->pcxt_phoenix__DOT__vid_dout));
    }
    if (vlSelf->pcxt_phoenix__DOT__MEMSIZE_OE) {
        vlSelf->pcxt_phoenix__DOT__PORT_IN = (3U | 
                                              (0xff00U 
                                               & (IData)(vlSelf->pcxt_phoenix__DOT__PORT_IN)));
    }
    if (vlSelf->pcxt_phoenix__DOT__TIMER_OE) {
        vlSelf->pcxt_phoenix__DOT__PORT_IN = ((0xff00U 
                                               & (IData)(vlSelf->pcxt_phoenix__DOT__PORT_IN)) 
                                              | (IData)(vlSelf->pcxt_phoenix__DOT__TIMER_DOUT));
    }
    if (vlSelf->pcxt_phoenix__DOT__PIC_OE) {
        vlSelf->pcxt_phoenix__DOT__PORT_IN = ((0xff00U 
                                               & (IData)(vlSelf->pcxt_phoenix__DOT__PORT_IN)) 
                                              | (IData)(vlSelf->pcxt_phoenix__DOT__PIC_DOUT));
    }
    if (vlSelf->pcxt_phoenix__DOT__adlib_port) {
        vlSelf->pcxt_phoenix__DOT__PORT_IN = ((0xff00U 
                                               & (IData)(vlSelf->pcxt_phoenix__DOT__PORT_IN)) 
                                              | (IData)(vlSelf->pcxt_phoenix__DOT__opl2_dout));
    }
    if ((0x20U == (0xfffU & ((IData)(vlSelf->pcxt_phoenix__DOT__PORT_ADDR) 
                             >> 4U)))) {
        vlSelf->pcxt_phoenix__DOT__PORT_IN = (0xffU 
                                              | (IData)(vlSelf->pcxt_phoenix__DOT__PORT_IN));
    }
    if (vlSelf->pcxt_phoenix__DOT__SPEED_OE) {
        vlSelf->pcxt_phoenix__DOT__PORT_IN = ((0xff00U 
                                               & (IData)(vlSelf->pcxt_phoenix__DOT__PORT_IN)) 
                                              | (IData)(vlSelf->pcxt_phoenix__DOT__speed));
    }
    vlSelf->pcxt_phoenix__DOT__IORQ = vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__IORQ;
    vlSelf->pcxt_phoenix__DOT__io_stall = (((IData)(vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__IORQ) 
                                            & ((IData)(pcxt_phoenix__DOT____VdfgExtracted_h2aae540c__0) 
                                               & (IData)(vlSelf->pcxt_phoenix__DOT__spi_busy))) 
                                           | (0U != (IData)(vlSelf->pcxt_phoenix__DOT__io_wait)));
    vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__REGS__DOT__INCSP 
        = vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__POP;
    vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT____Vcellinp__REGS__DIMM 
        = ((IData)(vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__DEXT)
            ? ((0xff00U & ((- (IData)((1U & ((IData)(vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__DIMM1) 
                                             >> 7U)))) 
                           << 8U)) | (0xffU & (IData)(vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__DIMM1)))
            : (IData)(vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__DIMM1));
    vlSelf->pcxt_phoenix__DOT__kbc__DOT__din = (0xffU 
                                                & ((IData)(vlSelf->pcxt_phoenix__DOT__CPU_DOUT) 
                                                   >> 0U));
    vlSelf->pcxt_phoenix__DOT__kbc__DOT__cpu_speed 
        = (3U & ((IData)(vlSelf->pcxt_phoenix__DOT__CPU_DOUT) 
                 >> 0U));
    vlSelf->pcxt_phoenix__DOT__pic__DOT__din = (0xffU 
                                                & ((IData)(vlSelf->pcxt_phoenix__DOT__CPU_DOUT) 
                                                   >> 0U));
    vlSelf->pcxt_phoenix__DOT__video__DOT__io_wdata 
        = vlSelf->pcxt_phoenix__DOT__CPU_DOUT;
    vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__CPU_DOUT 
        = vlSelf->pcxt_phoenix__DOT__CPU_DOUT;
    vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__POUT 
        = vlSelf->pcxt_phoenix__DOT__CPU_DOUT;
    vlSelf->pcxt_phoenix__DOT__pit__DOT__din = (0xffU 
                                                & ((IData)(vlSelf->pcxt_phoenix__DOT__CPU_DOUT) 
                                                   >> 0U));
    vlSelf->pcxt_phoenix__DOT__pit__DOT__cmd0 = ((IData)(vlSelf->pcxt_phoenix__DOT__pit__DOT__a3) 
                                                 & (0U 
                                                    == 
                                                    (0xc0U 
                                                     & (IData)(vlSelf->pcxt_phoenix__DOT__CPU_DOUT))));
    vlSelf->pcxt_phoenix__DOT__pit__DOT__cmd2 = ((IData)(vlSelf->pcxt_phoenix__DOT__pit__DOT__a3) 
                                                 & (0x80U 
                                                    == 
                                                    (0xc0U 
                                                     & (IData)(vlSelf->pcxt_phoenix__DOT__CPU_DOUT))));
    vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_eg__DOT__eg_out_IV 
        = vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_eg__DOT__u_comb__DOT__final_eg_out;
    vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_eg__DOT__u_comb__DOT__u_final__DOT__eg_limited 
        = vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_eg__DOT__u_comb__DOT__final_eg_out;
    vlSelf->pcxt_phoenix__DOT__mix8 = (0xfffffffU & 
                                       VL_EXTENDS_II(28,26, 
                                                     (vlSelf->pcxt_phoenix__DOT__mix 
                                                      << 8U)));
    vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_pg__DOT__u_comb__DOT__phase_op 
        = vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_pg__DOT__u_comb__DOT__u_rhy__DOT__phase_op;
    vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_timers__DOT__timer_A__DOT__rst 
        = vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_timers__DOT__rst;
    vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_timers__DOT__timer_B__DOT__rst 
        = vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_timers__DOT__rst;
    vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_pg__DOT__u_noise__DOT__rst 
        = vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_pg__DOT__rst;
    vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_pg__DOT__u_phsh__DOT__rst 
        = vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_pg__DOT__rst;
    vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_pg__DOT__u_pad__DOT__rst 
        = vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_pg__DOT__rst;
    vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_eg__DOT__u_egcnt__DOT__rst 
        = vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_eg__DOT__rst;
    vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_eg__DOT__u_egsh__DOT__rst 
        = vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_eg__DOT__rst;
    vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_eg__DOT__u_egstate__DOT__rst 
        = vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_eg__DOT__rst;
    vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_eg__DOT__u_konsh__DOT__rst 
        = vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_eg__DOT__rst;
    vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_mmr__DOT__u_div__DOT__rst 
        = vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_mmr__DOT__rst;
    vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_mmr__DOT__u_reg__DOT__rst 
        = vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_mmr__DOT__rst;
    vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_eg__DOT__u_comb__DOT__u_ctrl__DOT__en_sus 
        = vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_eg__DOT__u_comb__DOT__en_sus;
    vlSelf->pcxt_phoenix__DOT__video__DOT__fetch_now 
        = ((0x290U == (IData)(vlSelf->pcxt_phoenix__DOT__video__DOT__hc)) 
           & ((~ ((IData)(vlSelf->pcxt_phoenix__DOT__video__DOT__dbl) 
                  & (IData)(vlSelf->pcxt_phoenix__DOT__video__DOT__fd))) 
              & (VL_LTES_III(32, 0U, VL_EXTENDS_II(32,11, (IData)(vlSelf->pcxt_phoenix__DOT__video__DOT__fsn))) 
                 & VL_LTS_III(11, (IData)(vlSelf->pcxt_phoenix__DOT__video__DOT__fsn), (IData)(vlSelf->pcxt_phoenix__DOT__video__DOT__src_h)))));
    vlSelf->pcxt_phoenix__DOT__video__DOT__pline_on 
        = (VL_LTES_III(32, 0U, VL_EXTENDS_II(32,11, (IData)(vlSelf->pcxt_phoenix__DOT__video__DOT__pd))) 
           & VL_LTS_III(11, (IData)(vlSelf->pcxt_phoenix__DOT__video__DOT__psl), (IData)(vlSelf->pcxt_phoenix__DOT__video__DOT__src_h)));
    vlSelf->pcxt_phoenix__DOT__video__DOT__half = (1U 
                                                   & (IData)(vlSelf->pcxt_phoenix__DOT__video__DOT__psl));
    vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_acc__DOT__u_acc__DOT__clk 
        = vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_acc__DOT__clk;
    vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_timers__DOT__timer_A__DOT__clk 
        = vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_timers__DOT__clk;
    vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_timers__DOT__timer_B__DOT__clk 
        = vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_timers__DOT__clk;
    vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_pg__DOT__u_noise__DOT__clk 
        = vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_pg__DOT__clk;
    vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_pg__DOT__u_phsh__DOT__clk 
        = vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_pg__DOT__clk;
    vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_pg__DOT__u_pad__DOT__clk 
        = vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_pg__DOT__clk;
    vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_mmr__DOT__u_div__DOT__clk 
        = vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_mmr__DOT__clk;
    vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_mmr__DOT__u_reg__DOT__clk 
        = vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_mmr__DOT__clk;
    vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_eg__DOT__u_egcnt__DOT__clk 
        = vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_eg__DOT__clk;
    vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_eg__DOT__u_cntsh__DOT__clk 
        = vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_eg__DOT__clk;
    vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_eg__DOT__u_fnumsh__DOT__clk 
        = vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_eg__DOT__clk;
    vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_eg__DOT__u_blocksh__DOT__clk 
        = vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_eg__DOT__clk;
    vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_eg__DOT__u_egsh__DOT__clk 
        = vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_eg__DOT__clk;
    vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_eg__DOT__u_egstate__DOT__clk 
        = vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_eg__DOT__clk;
    vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_eg__DOT__u_konsh__DOT__clk 
        = vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_eg__DOT__clk;
    vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_op__DOT__u_delay__DOT__clk 
        = vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_op__DOT__clk;
    vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_op__DOT__u_condly__DOT__clk 
        = vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_op__DOT__clk;
    vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_op__DOT__u_csr0__DOT__clk 
        = vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_op__DOT__clk;
    vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_op__DOT__u_csr1__DOT__clk 
        = vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_op__DOT__clk;
    vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_op__DOT__u_csr2__DOT__clk 
        = vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_op__DOT__clk;
    vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_op__DOT__u_logsin__DOT__clk 
        = vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_op__DOT__clk;
    vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_op__DOT__u_exprom__DOT__clk 
        = vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_op__DOT__clk;
    vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_eg__DOT__rate_out_II 
        = vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_eg__DOT__u_comb__DOT__step_rate_out;
    vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_eg__DOT__u_comb__DOT__u_step__DOT__rate 
        = vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_eg__DOT__u_comb__DOT__step_rate_out;
    vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_eg__DOT__u_comb__DOT__u_step__DOT__cnt 
        = (7U & ((0x10U & (IData)(vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_eg__DOT__u_comb__DOT__u_step__DOT__mux_sel))
                  ? (IData)(vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_eg__DOT__eg_cnt)
                  : ((8U & (IData)(vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_eg__DOT__u_comb__DOT__u_step__DOT__mux_sel))
                      ? ((4U & (IData)(vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_eg__DOT__u_comb__DOT__u_step__DOT__mux_sel))
                          ? (IData)(vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_eg__DOT__eg_cnt)
                          : ((2U & (IData)(vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_eg__DOT__u_comb__DOT__u_step__DOT__mux_sel))
                              ? ((1U & (IData)(vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_eg__DOT__u_comb__DOT__u_step__DOT__mux_sel))
                                  ? ((IData)(vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_eg__DOT__eg_cnt) 
                                     >> 1U) : ((IData)(vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_eg__DOT__eg_cnt) 
                                               >> 2U))
                              : ((1U & (IData)(vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_eg__DOT__u_comb__DOT__u_step__DOT__mux_sel))
                                  ? ((IData)(vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_eg__DOT__eg_cnt) 
                                     >> 3U) : ((IData)(vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_eg__DOT__eg_cnt) 
                                               >> 4U))))
                      : ((4U & (IData)(vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_eg__DOT__u_comb__DOT__u_step__DOT__mux_sel))
                          ? ((2U & (IData)(vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_eg__DOT__u_comb__DOT__u_step__DOT__mux_sel))
                              ? ((1U & (IData)(vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_eg__DOT__u_comb__DOT__u_step__DOT__mux_sel))
                                  ? ((IData)(vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_eg__DOT__eg_cnt) 
                                     >> 5U) : ((IData)(vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_eg__DOT__eg_cnt) 
                                               >> 6U))
                              : ((1U & (IData)(vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_eg__DOT__u_comb__DOT__u_step__DOT__mux_sel))
                                  ? ((IData)(vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_eg__DOT__eg_cnt) 
                                     >> 7U) : ((IData)(vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_eg__DOT__eg_cnt) 
                                               >> 8U)))
                          : ((2U & (IData)(vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_eg__DOT__u_comb__DOT__u_step__DOT__mux_sel))
                              ? ((1U & (IData)(vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_eg__DOT__u_comb__DOT__u_step__DOT__mux_sel))
                                  ? ((IData)(vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_eg__DOT__eg_cnt) 
                                     >> 9U) : ((IData)(vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_eg__DOT__eg_cnt) 
                                               >> 0xaU))
                              : ((1U & (IData)(vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_eg__DOT__u_comb__DOT__u_step__DOT__mux_sel))
                                  ? ((IData)(vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_eg__DOT__eg_cnt) 
                                     >> 0xbU) : ((IData)(vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_eg__DOT__eg_cnt) 
                                                 >> 0xcU)))))));
    vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_op__DOT__con_I 
        = vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_mmr__DOT__con_I;
    vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__con_I 
        = vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_mmr__DOT__con_I;
    vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_mmr__DOT__u_reg__DOT__con_I 
        = vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_mmr__DOT__con_I;
    vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_op__DOT__ctrl_in 
        = (((IData)(vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_mmr__DOT__wavsel_I) 
            << 7U) | (((IData)(vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_mmr__DOT__u_reg__DOT__group) 
                       << 5U) | (((IData)(vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_mmr__DOT__u_reg__DOT__op) 
                                  << 4U) | (((IData)(vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_mmr__DOT__con_I) 
                                             << 3U) 
                                            | (IData)(vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_mmr__DOT__fb_I)))));
    vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_mmr__DOT__u_reg__DOT__u_group0__DOT__din 
        = vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_mmr__DOT__u_reg__DOT__chcfg0_in;
    vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_mmr__DOT__u_reg__DOT__u_group2__DOT__din 
        = vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_mmr__DOT__u_reg__DOT__chcfg2_in;
    vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_mmr__DOT__u_reg__DOT__u_group1__DOT__din 
        = vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_mmr__DOT__u_reg__DOT__chcfg1_in;
    vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_eg__DOT__u_blocksh__DOT__din 
        = vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_eg__DOT__block_I;
    vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_pg__DOT__u_comb__DOT__block 
        = vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_pg__DOT__block_I;
    vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_pg__DOT__u_comb__DOT__fnum 
        = vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_pg__DOT__fnum_I;
    vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_pg__DOT__u_comb__DOT__pm_offset 
        = vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_pg__DOT__u_comb__DOT__u_pm__DOT__pm_offset;
    vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__keyon_I 
        = vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_mmr__DOT__keyon_I;
    vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_mmr__DOT__u_reg__DOT__keyon_I 
        = vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_mmr__DOT__keyon_I;
    vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_eg__DOT__keyon_I 
        = vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_mmr__DOT__keyon_I;
    vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_eg__DOT__keyoff_now_I 
        = ((~ (IData)(vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_mmr__DOT__keyon_I)) 
           & (IData)(vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_eg__DOT__keyon_last_I));
    vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_eg__DOT__u_comb__DOT__pg_rst 
        = ((~ (IData)(vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_eg__DOT__keyon_last_I)) 
           & (IData)(vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_mmr__DOT__keyon_I));
    pcxt_phoenix__DOT__video__DOT____VdfgTmp_h5ee35b53__0 
        = ((IData)(vlSelf->pcxt_phoenix__DOT__video__DOT__text) 
           | (IData)(vlSelf->pcxt_phoenix__DOT__video__DOT__tandy));
    vlSelf->pcxt_phoenix__DOT__video__DOT__text40 = 
        ((~ (IData)(vlSelf->pcxt_phoenix__DOT__video__DOT__hres)) 
         & (IData)(vlSelf->pcxt_phoenix__DOT__video__DOT__text));
    vlSelf->pcxt_phoenix__DOT____Vcellinp__cpu_unit__INPORT 
        = ((IData)(vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__INTA)
            ? (IData)(vlSelf->pcxt_phoenix__DOT__PIC_IVECT)
            : (IData)(vlSelf->pcxt_phoenix__DOT__PORT_IN));
    vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__BIU__DOT__IORQ 
        = vlSelf->pcxt_phoenix__DOT__IORQ;
    vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__IORQ 
        = vlSelf->pcxt_phoenix__DOT__IORQ;
    vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__REGS__DOT__DIMM 
        = vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT____Vcellinp__REGS__DIMM;
    vlSelf->pcxt_phoenix__DOT__pit__DOT__counter0__DOT__din 
        = vlSelf->pcxt_phoenix__DOT__pit__DOT__din;
    vlSelf->pcxt_phoenix__DOT__pit__DOT__counter2__DOT__din 
        = vlSelf->pcxt_phoenix__DOT__pit__DOT__din;
    vlSelf->pcxt_phoenix__DOT__pit__DOT__counter0__DOT__cmd 
        = vlSelf->pcxt_phoenix__DOT__pit__DOT__cmd0;
    vlSelf->pcxt_phoenix__DOT__pit__DOT__counter2__DOT__cmd 
        = vlSelf->pcxt_phoenix__DOT__pit__DOT__cmd2;
    vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_pg__DOT__u_pad__DOT__din 
        = vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_pg__DOT__u_comb__DOT__phase_op;
    vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_pg__DOT__phase_II 
        = vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_pg__DOT__u_comb__DOT__phase_op;
    vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_mmr__DOT__u_reg__DOT__u_group0__DOT__rst 
        = vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_mmr__DOT__u_reg__DOT__rst;
    vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_mmr__DOT__u_reg__DOT__u_group1__DOT__rst 
        = vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_mmr__DOT__u_reg__DOT__rst;
    vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_mmr__DOT__u_reg__DOT__u_group2__DOT__rst 
        = vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_mmr__DOT__u_reg__DOT__rst;
    vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_mmr__DOT__u_reg__DOT__u_csr__DOT__rst 
        = vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_mmr__DOT__u_reg__DOT__rst;
    vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_op__DOT__phase 
        = (0x3ffU & ((IData)(vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_op__DOT__phasemod_I) 
                     + (IData)(vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_pg__DOT__phase_IV)));
    vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_op__DOT__aux_I 
        = (0xffU & ((IData)(vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_op__DOT__phase) 
                    ^ (- (IData)((1U & (~ ((IData)(vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_op__DOT__phase) 
                                           >> 8U)))))));
    vlSelf->pcxt_phoenix__DOT__video__DOT__row_ma = 
        vlSelf->pcxt_phoenix__DOT__video__DOT__meta_ma
        [vlSelf->pcxt_phoenix__DOT__video__DOT__half];
    vlSelf->pcxt_phoenix__DOT__video__DOT__scan = vlSelf->pcxt_phoenix__DOT__video__DOT__meta_scan
        [vlSelf->pcxt_phoenix__DOT__video__DOT__half];
    vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_mmr__DOT__u_reg__DOT__u_group0__DOT__clk 
        = vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_mmr__DOT__u_reg__DOT__clk;
    vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_mmr__DOT__u_reg__DOT__u_group1__DOT__clk 
        = vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_mmr__DOT__u_reg__DOT__clk;
    vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_mmr__DOT__u_reg__DOT__u_group2__DOT__clk 
        = vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_mmr__DOT__u_reg__DOT__clk;
    vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_mmr__DOT__u_reg__DOT__u_csr__DOT__clk 
        = vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_mmr__DOT__u_reg__DOT__clk;
    vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_eg__DOT__u_comb__DOT__u_step__DOT__step_idx 
        = ((3U == (3U & ((IData)(vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_eg__DOT__u_comb__DOT__step_rate_out) 
                         >> 4U))) ? ((IData)(((0x3cU 
                                               == (0x3cU 
                                                   & (IData)(vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_eg__DOT__u_comb__DOT__step_rate_out))) 
                                              & (IData)(vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_eg__DOT__attack_II)))
                                      ? 0xffU : ((2U 
                                                  & (IData)(vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_eg__DOT__u_comb__DOT__step_rate_out))
                                                  ? 
                                                 ((1U 
                                                   & (IData)(vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_eg__DOT__u_comb__DOT__step_rate_out))
                                                   ? 0xeeU
                                                   : 0xaaU)
                                                  : 
                                                 ((1U 
                                                   & (IData)(vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_eg__DOT__u_comb__DOT__step_rate_out))
                                                   ? 0x88U
                                                   : 0U)))
            : ((IData)(((0U == (0x3cU & (IData)(vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_eg__DOT__u_comb__DOT__step_rate_out))) 
                        & (~ (IData)(vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_eg__DOT__attack_II))))
                ? 0xfeU : ((2U & (IData)(vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_eg__DOT__u_comb__DOT__step_rate_out))
                            ? ((1U & (IData)(vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_eg__DOT__u_comb__DOT__step_rate_out))
                                ? 0xfeU : 0xeeU) : 
                           ((1U & (IData)(vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_eg__DOT__u_comb__DOT__step_rate_out))
                             ? 0xeaU : 0xaaU))));
    vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_eg__DOT__u_comb__DOT__u_step__DOT__step 
        = ((0U != (0x1fU & ((IData)(vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_eg__DOT__u_comb__DOT__step_rate_out) 
                            >> 1U))) & ((IData)(vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_eg__DOT__u_comb__DOT__u_step__DOT__step_idx) 
                                        >> (IData)(vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_eg__DOT__u_comb__DOT__u_step__DOT__cnt)));
    vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_eg__DOT__u_comb__DOT__cnt_lsb 
        = (1U & (IData)(vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_eg__DOT__u_comb__DOT__u_step__DOT__cnt));
    vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_op__DOT__u_delay__DOT__din 
        = vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_op__DOT__ctrl_in;
    vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_pg__DOT__u_comb__DOT__u_inc__DOT__block 
        = vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_pg__DOT__u_comb__DOT__block;
    vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_pg__DOT__u_comb__DOT__u_pm__DOT__fnum 
        = vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_pg__DOT__u_comb__DOT__fnum;
    vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_pg__DOT__u_comb__DOT__u_inc__DOT__fnum 
        = vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_pg__DOT__u_comb__DOT__fnum;
    vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_pg__DOT__u_comb__DOT__u_inc__DOT__pm_offset 
        = vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_pg__DOT__u_comb__DOT__pm_offset;
    vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_pg__DOT__u_comb__DOT__u_inc__DOT__freq 
        = (0x1ffffU & ((IData)(vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_mmr__DOT__fnum_I) 
                       + ((0x1fff0U & ((- (IData)((1U 
                                                   & ((IData)(vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_pg__DOT__u_comb__DOT__pm_offset) 
                                                      >> 3U)))) 
                                       << 4U)) | (IData)(vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_pg__DOT__u_comb__DOT__pm_offset))));
    vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_pg__DOT__u_comb__DOT__u_inc__DOT__freq 
        = (0x1ffffU & (vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_pg__DOT__u_comb__DOT__u_inc__DOT__freq 
                       << (IData)(vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_mmr__DOT__block_I)));
    vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_pg__DOT__u_comb__DOT__u_inc__DOT__phinc_pure 
        = (0x1ffffU & (vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_pg__DOT__u_comb__DOT__u_inc__DOT__freq 
                       >> 1U));
    vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_eg__DOT__u_konsh__DOT__din 
        = vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_eg__DOT__keyon_I;
    if (vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_eg__DOT__keyoff_now_I) {
        vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_eg__DOT__u_comb__DOT__keyoff_now = 1U;
        vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_eg__DOT__pg_rst_I 
            = vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_eg__DOT__u_comb__DOT__pg_rst;
        vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_eg__DOT__keyon_now_I 
            = vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_eg__DOT__u_comb__DOT__pg_rst;
        vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_eg__DOT__u_comb__DOT__u_ctrl__DOT__pg_rst 
            = vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_eg__DOT__u_comb__DOT__pg_rst;
        vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_eg__DOT__u_comb__DOT__keyon_now 
            = vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_eg__DOT__u_comb__DOT__pg_rst;
        vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_eg__DOT__u_comb__DOT__u_ctrl__DOT__base_rate 
            = (1U | ((IData)(vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_mmr__DOT__rrate_I) 
                     << 1U));
        vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_eg__DOT__u_comb__DOT__u_ctrl__DOT__state_next = 0U;
    } else {
        vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_eg__DOT__u_comb__DOT__keyoff_now = 0U;
        if (vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_eg__DOT__u_comb__DOT__pg_rst) {
            vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_eg__DOT__pg_rst_I = 1U;
            vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_eg__DOT__keyon_now_I = 1U;
            vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_eg__DOT__u_comb__DOT__u_ctrl__DOT__pg_rst = 1U;
            vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_eg__DOT__u_comb__DOT__keyon_now = 1U;
            vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_eg__DOT__u_comb__DOT__u_ctrl__DOT__base_rate 
                = ((IData)(vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_mmr__DOT__arate_I) 
                   << 1U);
            vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_eg__DOT__u_comb__DOT__u_ctrl__DOT__state_next = 1U;
        } else {
            vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_eg__DOT__pg_rst_I = 0U;
            vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_eg__DOT__keyon_now_I = 0U;
            vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_eg__DOT__u_comb__DOT__u_ctrl__DOT__pg_rst = 0U;
            vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_eg__DOT__u_comb__DOT__keyon_now = 0U;
            if ((4U & (IData)(vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_eg__DOT__state_in_I))) {
                if ((2U & (IData)(vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_eg__DOT__state_in_I))) {
                    vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_eg__DOT__u_comb__DOT__u_ctrl__DOT__base_rate 
                        = (1U | ((IData)(vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_mmr__DOT__rrate_I) 
                                 << 1U));
                    vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_eg__DOT__u_comb__DOT__u_ctrl__DOT__state_next = 0U;
                } else if ((1U & (IData)(vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_eg__DOT__state_in_I))) {
                    vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_eg__DOT__u_comb__DOT__u_ctrl__DOT__base_rate 
                        = (1U | ((IData)(vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_mmr__DOT__rrate_I) 
                                 << 1U));
                    vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_eg__DOT__u_comb__DOT__u_ctrl__DOT__state_next = 0U;
                } else {
                    vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_eg__DOT__u_comb__DOT__u_ctrl__DOT__base_rate = 0U;
                    vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_eg__DOT__u_comb__DOT__u_ctrl__DOT__state_next = 4U;
                }
            } else if ((2U & (IData)(vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_eg__DOT__state_in_I))) {
                if ((1U & (IData)(vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_eg__DOT__state_in_I))) {
                    vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_eg__DOT__u_comb__DOT__u_ctrl__DOT__base_rate 
                        = (1U | ((IData)(vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_mmr__DOT__rrate_I) 
                                 << 1U));
                    vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_eg__DOT__u_comb__DOT__u_ctrl__DOT__state_next = 0U;
                } else if (((0x1fU & ((IData)(vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_eg__DOT__eg_in_I) 
                                      >> 5U)) >= (IData)(vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_eg__DOT__u_comb__DOT__u_ctrl__DOT__sustain))) {
                    if (vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_mmr__DOT__en_sus_I) {
                        vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_eg__DOT__u_comb__DOT__u_ctrl__DOT__base_rate = 0U;
                        vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_eg__DOT__u_comb__DOT__u_ctrl__DOT__state_next = 4U;
                    } else {
                        vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_eg__DOT__u_comb__DOT__u_ctrl__DOT__base_rate 
                            = ((IData)(vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_mmr__DOT__rrate_I) 
                               << 1U);
                        vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_eg__DOT__u_comb__DOT__u_ctrl__DOT__state_next = 0U;
                    }
                } else {
                    vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_eg__DOT__u_comb__DOT__u_ctrl__DOT__base_rate 
                        = ((IData)(vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_mmr__DOT__drate_I) 
                           << 1U);
                    vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_eg__DOT__u_comb__DOT__u_ctrl__DOT__state_next = 2U;
                }
            } else if ((1U & (IData)(vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_eg__DOT__state_in_I))) {
                if ((0U == (IData)(vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_eg__DOT__eg_in_I))) {
                    vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_eg__DOT__u_comb__DOT__u_ctrl__DOT__base_rate 
                        = ((IData)(vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_mmr__DOT__drate_I) 
                           << 1U);
                    vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_eg__DOT__u_comb__DOT__u_ctrl__DOT__state_next = 2U;
                } else {
                    vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_eg__DOT__u_comb__DOT__u_ctrl__DOT__base_rate 
                        = ((IData)(vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_mmr__DOT__arate_I) 
                           << 1U);
                    vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_eg__DOT__u_comb__DOT__u_ctrl__DOT__state_next = 1U;
                }
            } else {
                vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_eg__DOT__u_comb__DOT__u_ctrl__DOT__base_rate 
                    = (1U | ((IData)(vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_mmr__DOT__rrate_I) 
                             << 1U));
                vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_eg__DOT__u_comb__DOT__u_ctrl__DOT__state_next = 0U;
            }
        }
    }
    if (vlSelf->pcxt_phoenix__DOT__video__DOT__text40) {
        vlSelf->pcxt_phoenix__DOT__video__DOT__g16 = 1U;
        vlSelf->pcxt_phoenix__DOT__video__DOT__glast 
            = (0xfU == (0xfU & (IData)(vlSelf->pcxt_phoenix__DOT__video__DOT__hc)));
        vlSelf->pcxt_phoenix__DOT__video__DOT__gcur 
            = (0x7fU & (0x3fU & ((IData)(vlSelf->pcxt_phoenix__DOT__video__DOT__hc) 
                                 >> 4U)));
        vlSelf->pcxt_phoenix__DOT__video__DOT__sub 
            = (0xfU & (IData)(vlSelf->pcxt_phoenix__DOT__video__DOT__hc));
        vlSelf->pcxt_phoenix__DOT__video__DOT__px = 
            (7U & ((IData)(vlSelf->pcxt_phoenix__DOT__video__DOT__sub) 
                   >> 1U));
    } else {
        vlSelf->pcxt_phoenix__DOT__video__DOT__g16 = 0U;
        vlSelf->pcxt_phoenix__DOT__video__DOT__glast 
            = (7U == (7U & (IData)(vlSelf->pcxt_phoenix__DOT__video__DOT__hc)));
        vlSelf->pcxt_phoenix__DOT__video__DOT__gcur 
            = (0x7fU & ((IData)(vlSelf->pcxt_phoenix__DOT__video__DOT__hc) 
                        >> 3U));
        vlSelf->pcxt_phoenix__DOT__video__DOT__sub 
            = (0xfU & (7U & (IData)(vlSelf->pcxt_phoenix__DOT__video__DOT__hc)));
        vlSelf->pcxt_phoenix__DOT__video__DOT__px = 
            (7U & (IData)(vlSelf->pcxt_phoenix__DOT__video__DOT__sub));
    }
    vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__INPORT 
        = vlSelf->pcxt_phoenix__DOT____Vcellinp__cpu_unit__INPORT;
    vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_mmr__DOT__u_reg__DOT__u_csr__DOT__u_regch__DOT__rst 
        = vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_mmr__DOT__u_reg__DOT__u_csr__DOT__rst;
    vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_op__DOT__u_logsin__DOT__addr 
        = vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_op__DOT__aux_I;
    vlSelf->pcxt_phoenix__DOT__video__DOT__font_addr 
        = (((IData)(vlSelf->pcxt_phoenix__DOT__video__DOT__d0) 
            << 3U) | (7U & (IData)(vlSelf->pcxt_phoenix__DOT__video__DOT__scan)));
    vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_mmr__DOT__u_reg__DOT__u_csr__DOT__u_regch__DOT__clk 
        = vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_mmr__DOT__u_reg__DOT__u_csr__DOT__clk;
    vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_eg__DOT__u_comb__DOT__step 
        = vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_eg__DOT__u_comb__DOT__u_step__DOT__step;
    vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_eg__DOT__u_cntsh__DOT__din 
        = vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_eg__DOT__u_comb__DOT__cnt_lsb;
    vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_eg__DOT__cnt_lsb_II 
        = vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_eg__DOT__u_comb__DOT__cnt_lsb;
    vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_eg__DOT__u_comb__DOT__u_step__DOT__cnt_lsb 
        = vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_eg__DOT__u_comb__DOT__cnt_lsb;
    vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_eg__DOT__u_comb__DOT__sum_up_out 
        = ((IData)(vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_eg__DOT__u_comb__DOT__cnt_lsb) 
           != (IData)(vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_eg__DOT__cnt_in_II));
    vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_pg__DOT__u_comb__DOT__phinc_out 
        = vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_pg__DOT__u_comb__DOT__u_inc__DOT__phinc_pure;
    vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_eg__DOT__u_comb__DOT__u_ctrl__DOT__keyoff_now 
        = vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_eg__DOT__u_comb__DOT__keyoff_now;
    vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_eg__DOT__u_comb__DOT__u_ctrl__DOT__keyon_now 
        = vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_eg__DOT__u_comb__DOT__keyon_now;
    vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_eg__DOT__u_comb__DOT__base_rate 
        = vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_eg__DOT__u_comb__DOT__u_ctrl__DOT__base_rate;
    vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_eg__DOT__u_comb__DOT__state_next 
        = vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_eg__DOT__u_comb__DOT__u_ctrl__DOT__state_next;
    vlSelf->pcxt_phoenix__DOT__video__DOT__gnext = 
        ((0x310U <= (IData)(vlSelf->pcxt_phoenix__DOT__video__DOT__hc))
          ? 0U : (0x7fU & ((IData)(1U) + (IData)(vlSelf->pcxt_phoenix__DOT__video__DOT__gcur))));
    if (vlSelf->pcxt_phoenix__DOT__video__DOT__m13) {
        vlSelf->pcxt_phoenix__DOT__video__DOT__v_len_disp = 0x140U;
        vlSelf->pcxt_phoenix__DOT__video__DOT__nbytes = 4U;
        vlSelf->pcxt_phoenix__DOT__video__DOT__gaddr 
            = ((IData)(vlSelf->pcxt_phoenix__DOT__video__DOT__gnext) 
               << 2U);
    } else {
        vlSelf->pcxt_phoenix__DOT__video__DOT__v_len_disp 
            = ((IData)(vlSelf->pcxt_phoenix__DOT__video__DOT__m11)
                ? 0x50U : (IData)(vlSelf->pcxt_phoenix__DOT__video__DOT__cga_len));
        if (pcxt_phoenix__DOT__video__DOT____VdfgTmp_h5ee35b53__0) {
            vlSelf->pcxt_phoenix__DOT__video__DOT__nbytes = 2U;
            vlSelf->pcxt_phoenix__DOT__video__DOT__gaddr 
                = ((IData)(vlSelf->pcxt_phoenix__DOT__video__DOT__gnext) 
                   << 1U);
        } else {
            vlSelf->pcxt_phoenix__DOT__video__DOT__nbytes = 1U;
            vlSelf->pcxt_phoenix__DOT__video__DOT__gaddr 
                = vlSelf->pcxt_phoenix__DOT__video__DOT__gnext;
        }
    }
    vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_eg__DOT__step_II 
        = vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_eg__DOT__u_comb__DOT__step;
    vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_eg__DOT__sum_out_II 
        = vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_eg__DOT__u_comb__DOT__sum_up_out;
    vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_eg__DOT__u_comb__DOT__u_step__DOT__sum_up 
        = vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_eg__DOT__u_comb__DOT__sum_up_out;
    vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_pg__DOT__phinc_I 
        = vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_pg__DOT__u_comb__DOT__phinc_out;
    vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_eg__DOT__base_rate_I 
        = vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_eg__DOT__u_comb__DOT__base_rate;
    vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_eg__DOT__u_egstate__DOT__din 
        = vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_eg__DOT__u_comb__DOT__state_next;
    vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_eg__DOT__state_next_I 
        = vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_eg__DOT__u_comb__DOT__state_next;
    vlSelf->pcxt_phoenix__DOT__video__DOT__gend = (0x3ffU 
                                                   & ((0x3ffU 
                                                       & ((IData)(1U) 
                                                          + (IData)(vlSelf->pcxt_phoenix__DOT__video__DOT__gnext))) 
                                                      * (IData)(vlSelf->pcxt_phoenix__DOT__video__DOT__nbytes)));
    vlSelf->pcxt_phoenix__DOT__video__DOT__lb_raddr 
        = (((IData)(vlSelf->pcxt_phoenix__DOT__video__DOT__half) 
            << 9U) | (0x1ffU & ((IData)(vlSelf->pcxt_phoenix__DOT__video__DOT__gaddr) 
                                + (3U & (IData)(vlSelf->pcxt_phoenix__DOT__video__DOT__sub)))));
    vlSelf->pcxt_phoenix__DOT__video__DOT__ci = 0U;
    vlSelf->pcxt_phoenix__DOT__video__DOT__c2 = 0U;
    vlSelf->pcxt_phoenix__DOT__video__DOT__c4 = 0U;
    vlSelf->pcxt_phoenix__DOT__video__DOT__bit1 = 0U;
    if (vlSelf->pcxt_phoenix__DOT__video__DOT__s_on) {
        if (vlSelf->pcxt_phoenix__DOT__video__DOT__m13) {
            vlSelf->pcxt_phoenix__DOT__video__DOT__ci 
                = ((0U == (3U & ((IData)(vlSelf->pcxt_phoenix__DOT__video__DOT__px) 
                                 >> 1U))) ? (IData)(vlSelf->pcxt_phoenix__DOT__video__DOT__s0)
                    : ((1U == (3U & ((IData)(vlSelf->pcxt_phoenix__DOT__video__DOT__px) 
                                     >> 1U))) ? (IData)(vlSelf->pcxt_phoenix__DOT__video__DOT__s1)
                        : ((2U == (3U & ((IData)(vlSelf->pcxt_phoenix__DOT__video__DOT__px) 
                                         >> 1U))) ? (IData)(vlSelf->pcxt_phoenix__DOT__video__DOT__s2)
                            : (IData)(vlSelf->pcxt_phoenix__DOT__video__DOT__s3))));
        } else if (vlSelf->pcxt_phoenix__DOT__video__DOT__m11) {
            vlSelf->pcxt_phoenix__DOT__video__DOT__ci 
                = ((1U & ((IData)(vlSelf->pcxt_phoenix__DOT__video__DOT__s0) 
                          >> (7U & ((IData)(7U) - (IData)(vlSelf->pcxt_phoenix__DOT__video__DOT__px)))))
                    ? 0xfU : 0U);
        } else if (vlSelf->pcxt_phoenix__DOT__video__DOT__text) {
            vlSelf->pcxt_phoenix__DOT__video__DOT__bit1 
                = (1U & (((IData)(vlSelf->pcxt_phoenix__DOT__video__DOT__sf) 
                          >> (7U & ((IData)(7U) - (IData)(vlSelf->pcxt_phoenix__DOT__video__DOT__px)))) 
                         | (IData)(vlSelf->pcxt_phoenix__DOT__video__DOT__s_cur)));
            if ((IData)(((((IData)(vlSelf->pcxt_phoenix__DOT__video__DOT__mode) 
                           >> 5U) & ((IData)(vlSelf->pcxt_phoenix__DOT__video__DOT__s1) 
                                     >> 7U)) & ((IData)(vlSelf->pcxt_phoenix__DOT__video__DOT__frame) 
                                                >> 4U)))) {
                vlSelf->pcxt_phoenix__DOT__video__DOT__bit1 = 0U;
            }
            vlSelf->pcxt_phoenix__DOT__video__DOT__ci 
                = ((IData)(vlSelf->pcxt_phoenix__DOT__video__DOT__bit1)
                    ? (0xfU & (IData)(vlSelf->pcxt_phoenix__DOT__video__DOT__s1))
                    : ((8U & (((~ ((IData)(vlSelf->pcxt_phoenix__DOT__video__DOT__mode) 
                                   >> 5U)) << 3U) & 
                              ((IData)(vlSelf->pcxt_phoenix__DOT__video__DOT__s1) 
                               >> 4U))) | (7U & ((IData)(vlSelf->pcxt_phoenix__DOT__video__DOT__s1) 
                                                 >> 4U))));
        } else if (vlSelf->pcxt_phoenix__DOT__video__DOT__tandy) {
            vlSelf->pcxt_phoenix__DOT__video__DOT__c4 
                = (0xfU & ((4U & (IData)(vlSelf->pcxt_phoenix__DOT__video__DOT__px))
                            ? ((2U & (IData)(vlSelf->pcxt_phoenix__DOT__video__DOT__px))
                                ? (IData)(vlSelf->pcxt_phoenix__DOT__video__DOT__s1)
                                : ((IData)(vlSelf->pcxt_phoenix__DOT__video__DOT__s1) 
                                   >> 4U)) : ((2U & (IData)(vlSelf->pcxt_phoenix__DOT__video__DOT__px))
                                               ? (IData)(vlSelf->pcxt_phoenix__DOT__video__DOT__s0)
                                               : ((IData)(vlSelf->pcxt_phoenix__DOT__video__DOT__s0) 
                                                  >> 4U))));
            vlSelf->pcxt_phoenix__DOT__video__DOT__ci 
                = vlSelf->pcxt_phoenix__DOT__video__DOT__c4;
        } else if (vlSelf->pcxt_phoenix__DOT__video__DOT__m640) {
            vlSelf->pcxt_phoenix__DOT__video__DOT__ci 
                = ((1U & ((IData)(vlSelf->pcxt_phoenix__DOT__video__DOT__s0) 
                          >> (7U & ((IData)(7U) - (IData)(vlSelf->pcxt_phoenix__DOT__video__DOT__px)))))
                    ? (0xfU & (IData)(vlSelf->pcxt_phoenix__DOT__video__DOT__color))
                    : 0U);
        } else {
            vlSelf->pcxt_phoenix__DOT__video__DOT__c2 
                = (3U & ((0U == (3U & ((IData)(vlSelf->pcxt_phoenix__DOT__video__DOT__px) 
                                       >> 1U))) ? ((IData)(vlSelf->pcxt_phoenix__DOT__video__DOT__s0) 
                                                   >> 6U)
                          : ((1U == (3U & ((IData)(vlSelf->pcxt_phoenix__DOT__video__DOT__px) 
                                           >> 1U)))
                              ? ((IData)(vlSelf->pcxt_phoenix__DOT__video__DOT__s0) 
                                 >> 4U) : ((2U == (3U 
                                                   & ((IData)(vlSelf->pcxt_phoenix__DOT__video__DOT__px) 
                                                      >> 1U)))
                                            ? ((IData)(vlSelf->pcxt_phoenix__DOT__video__DOT__s0) 
                                               >> 2U)
                                            : (IData)(vlSelf->pcxt_phoenix__DOT__video__DOT__s0)))));
            vlSelf->pcxt_phoenix__DOT__video__DOT__ci 
                = ((0U == (IData)(vlSelf->pcxt_phoenix__DOT__video__DOT__c2))
                    ? (0xfU & (IData)(vlSelf->pcxt_phoenix__DOT__video__DOT__color))
                    : ((4U & (IData)(vlSelf->pcxt_phoenix__DOT__video__DOT__mode))
                        ? ((8U & ((IData)(vlSelf->pcxt_phoenix__DOT__video__DOT__color) 
                                  >> 1U)) | ((1U == (IData)(vlSelf->pcxt_phoenix__DOT__video__DOT__c2))
                                              ? 3U : 
                                             ((2U == (IData)(vlSelf->pcxt_phoenix__DOT__video__DOT__c2))
                                               ? 4U
                                               : 7U)))
                        : ((8U & ((IData)(vlSelf->pcxt_phoenix__DOT__video__DOT__color) 
                                  >> 1U)) | ((0x20U 
                                              & (IData)(vlSelf->pcxt_phoenix__DOT__video__DOT__color))
                                              ? (1U 
                                                 | ((IData)(vlSelf->pcxt_phoenix__DOT__video__DOT__c2) 
                                                    << 1U))
                                              : ((IData)(vlSelf->pcxt_phoenix__DOT__video__DOT__c2) 
                                                 << 1U)))));
        }
    } else {
        vlSelf->pcxt_phoenix__DOT__video__DOT__ci = 
            ((((IData)(vlSelf->pcxt_phoenix__DOT__video__DOT__cga) 
               & (~ (IData)(vlSelf->pcxt_phoenix__DOT__video__DOT__m640))) 
              & (IData)(vlSelf->pcxt_phoenix__DOT__video__DOT__line_on))
              ? (0xfU & (IData)(vlSelf->pcxt_phoenix__DOT__video__DOT__color))
              : 0U);
    }
}

VL_INLINE_OPT void Vpcxt_phoenix___024root___ico_comb__TOP__0(Vpcxt_phoenix___024root* vlSelf) {
    if (false && vlSelf) {}  // Prevent unused
    Vpcxt_phoenix__Syms* const __restrict vlSymsp VL_ATTR_UNUSED = vlSelf->vlSymsp;
    VL_DEBUG_IF(VL_DBG_MSGF("+    Vpcxt_phoenix___024root___ico_comb__TOP__0\n"); );
    // Body
    vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__ISIZEI 
        = ((1U == (3U & vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__FETCH
                   [0U])) ? ((IData)(vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__DISP16)
                              ? ((IData)(vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__AEXT)
                                  ? 5U : 6U) : ((IData)(vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__AEXT)
                                                 ? 5U
                                                 : 4U))
            : ((IData)(vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__DISP16)
                ? 5U : ((IData)(vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__AEXT)
                         ? 4U : 3U)));
}

VL_INLINE_OPT void Vpcxt_phoenix___024root___ico_comb__TOP__1(Vpcxt_phoenix___024root* vlSelf) {
    if (false && vlSelf) {}  // Prevent unused
    Vpcxt_phoenix__Syms* const __restrict vlSymsp VL_ATTR_UNUSED = vlSelf->vlSymsp;
    VL_DEBUG_IF(VL_DBG_MSGF("+    Vpcxt_phoenix___024root___ico_comb__TOP__1\n"); );
    // Body
    if (((((((((0U == (IData)(vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__REGS__DOT__ASEL)) 
               | (1U == (IData)(vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__REGS__DOT__ASEL))) 
              | (2U == (IData)(vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__REGS__DOT__ASEL))) 
             | (3U == (IData)(vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__REGS__DOT__ASEL))) 
            | (4U == (IData)(vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__REGS__DOT__ASEL))) 
           | (5U == (IData)(vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__REGS__DOT__ASEL))) 
          | (6U == (IData)(vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__REGS__DOT__ASEL))) 
         | (7U == (IData)(vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__REGS__DOT__ASEL)))) {
        vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__REGS__DOT__REG_ASEL 
            = ((0U == (IData)(vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__REGS__DOT__ASEL))
                ? (IData)(vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__REGS__DOT__AX)
                : ((1U == (IData)(vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__REGS__DOT__ASEL))
                    ? (IData)(vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__REGS__DOT__CX)
                    : ((2U == (IData)(vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__REGS__DOT__ASEL))
                        ? (IData)(vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__REGS__DOT__DX)
                        : ((3U == (IData)(vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__REGS__DOT__ASEL))
                            ? (IData)(vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__REGS__DOT__BX)
                            : ((4U == (IData)(vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__REGS__DOT__ASEL))
                                ? (IData)(vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__REGS__DOT__SP)
                                : ((5U == (IData)(vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__REGS__DOT__ASEL))
                                    ? (IData)(vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__REGS__DOT__BP)
                                    : ((6U == (IData)(vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__REGS__DOT__ASEL))
                                        ? (IData)(vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__REGS__DOT__SI)
                                        : (IData)(vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__REGS__DOT__DI))))))));
    }
}

VL_INLINE_OPT void Vpcxt_phoenix___024root___ico_comb__TOP__2(Vpcxt_phoenix___024root* vlSelf) {
    if (false && vlSelf) {}  // Prevent unused
    Vpcxt_phoenix__Syms* const __restrict vlSymsp VL_ATTR_UNUSED = vlSelf->vlSymsp;
    VL_DEBUG_IF(VL_DBG_MSGF("+    Vpcxt_phoenix___024root___ico_comb__TOP__2\n"); );
    // Body
    vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__IPADD 
        = (0xffffU & ((0U == (IData)(vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__ISIZE))
                       ? (IData)(vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__CRTIP)
                       : ((IData)(vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__REGS__DOT__IP) 
                          + (IData)(vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__ISIZE))));
}

VL_INLINE_OPT void Vpcxt_phoenix___024root___ico_comb__TOP__3(Vpcxt_phoenix___024root* vlSelf) {
    if (false && vlSelf) {}  // Prevent unused
    Vpcxt_phoenix__Syms* const __restrict vlSymsp VL_ATTR_UNUSED = vlSelf->vlSymsp;
    VL_DEBUG_IF(VL_DBG_MSGF("+    Vpcxt_phoenix___024root___ico_comb__TOP__3\n"); );
    // Body
    vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__DIVRSGN 
        = (((IData)(vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__WORD)
             ? (vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__FETCH
                [3U] >> 7U) : (vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__FETCH
                               [2U] >> 7U)) & (IData)(vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__IDIV));
    vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__DIVSGN 
        = ((IData)(vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__DIVQSGN) 
           ^ (IData)(vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__DIVRSGN));
    vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__REGS__DOT__DIVSGN 
        = vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__DIVSGN;
    vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__ALUOP = 0U;
    if (((((((((0U == (IData)(vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__ICODE1)) 
               | (1U == (IData)(vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__ICODE1))) 
              | (2U == (IData)(vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__ICODE1))) 
             | (3U == (IData)(vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__ICODE1))) 
            | (4U == (IData)(vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__ICODE1))) 
           | (5U == (IData)(vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__ICODE1))) 
          | (6U == (IData)(vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__ICODE1))) 
         | (7U == (IData)(vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__ICODE1)))) {
        if ((0U == (IData)(vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__ICODE1))) {
            vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__ALUOP = 0x1fU;
        } else if ((1U == (IData)(vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__ICODE1))) {
            vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__ALUOP = 0x1fU;
        } else if ((2U == (IData)(vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__ICODE1))) {
            vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__ALUOP = 0x1fU;
        } else if ((3U == (IData)(vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__ICODE1))) {
            vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__ALUOP = 0x1fU;
        } else if ((4U != (IData)(vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__ICODE1))) {
            if ((5U != (IData)(vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__ICODE1))) {
                if ((6U != (IData)(vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__ICODE1))) {
                    if ((1U & vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__FETCH
                         [0U])) {
                        if ((0x20U & vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__FETCH
                             [1U])) {
                            if ((0x10U & vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__FETCH
                                 [1U])) {
                                if ((1U & (~ (vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__FETCH
                                              [1U] 
                                              >> 3U)))) {
                                    if ((1U & ((3U 
                                                == (IData)(vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__MOD)) 
                                               | (IData)(vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__STAGE)))) {
                                        vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__ALUOP = 0x1fU;
                                    }
                                }
                            } else if ((8U & vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__FETCH
                                        [1U])) {
                                vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__ALUOP = 0x1fU;
                            } else if ((1U & (~ ((~ (IData)(vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__STAGE)) 
                                                 & (~ (IData)(
                                                              (3U 
                                                               == (IData)(vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__MOD)))))))) {
                                vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__ALUOP = 0x1fU;
                            }
                        } else if ((0x10U & vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__FETCH
                                    [1U])) {
                            if ((8U & vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__FETCH
                                 [1U])) {
                                vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__ALUOP = 0x1fU;
                            } else if ((1U & (~ ((~ (IData)(vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__STAGE)) 
                                                 & (~ (IData)(
                                                              (3U 
                                                               == (IData)(vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__MOD)))))))) {
                                vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__ALUOP = 0x1fU;
                            }
                        } else if ((1U & ((3U == (IData)(vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__MOD)) 
                                          | (IData)(vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__STAGE)))) {
                            vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__ALUOP 
                                = (8U | (7U & (vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__FETCH
                                               [1U] 
                                               >> 3U)));
                        }
                    } else if ((1U & (~ (vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__FETCH
                                         [1U] >> 5U)))) {
                        if ((1U & (~ (vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__FETCH
                                      [1U] >> 4U)))) {
                            if ((1U & ((3U == (IData)(vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__MOD)) 
                                       | (IData)(vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__STAGE)))) {
                                vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__ALUOP 
                                    = (8U | (7U & (
                                                   vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__FETCH
                                                   [1U] 
                                                   >> 3U)));
                            }
                        }
                    }
                }
            }
        }
    } else if (((((((((8U == (IData)(vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__ICODE1)) 
                      | (9U == (IData)(vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__ICODE1))) 
                     | (0xaU == (IData)(vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__ICODE1))) 
                    | (0xbU == (IData)(vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__ICODE1))) 
                   | (0xcU == (IData)(vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__ICODE1))) 
                  | (0xdU == (IData)(vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__ICODE1))) 
                 | (0xeU == (IData)(vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__ICODE1))) 
                | (0xfU == (IData)(vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__ICODE1)))) {
        if ((8U == (IData)(vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__ICODE1))) {
            vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__ALUOP = 0x1fU;
        } else if ((9U == (IData)(vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__ICODE1))) {
            vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__ALUOP = 0x1fU;
        } else if ((0xaU == (IData)(vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__ICODE1))) {
            vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__ALUOP = 0x1fU;
        } else if ((0xbU == (IData)(vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__ICODE1))) {
            if ((0U == (7U & (vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__FETCH
                              [1U] >> 3U)))) {
                if ((1U & (IData)(vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__STAGE))) {
                    vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__ALUOP = 0x1fU;
                }
            }
        } else if ((0xcU != (IData)(vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__ICODE1))) {
            if ((0xdU != (IData)(vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__ICODE1))) {
                if ((0xeU == (IData)(vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__ICODE1))) {
                    vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__ALUOP = 0x1fU;
                }
            }
        }
    } else if (((((((((0x10U == (IData)(vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__ICODE1)) 
                      | (0x11U == (IData)(vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__ICODE1))) 
                     | (0x12U == (IData)(vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__ICODE1))) 
                    | (0x13U == (IData)(vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__ICODE1))) 
                   | (0x14U == (IData)(vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__ICODE1))) 
                  | (0x15U == (IData)(vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__ICODE1))) 
                 | (0x16U == (IData)(vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__ICODE1))) 
                | (0x17U == (IData)(vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__ICODE1)))) {
        if ((0x10U != (IData)(vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__ICODE1))) {
            if ((0x11U != (IData)(vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__ICODE1))) {
                if ((0x12U != (IData)(vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__ICODE1))) {
                    if ((0x13U != (IData)(vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__ICODE1))) {
                        if ((0x14U == (IData)(vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__ICODE1))) {
                            vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__ALUOP 
                                = ((1U & vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__FETCH
                                    [0U]) ? 0x1eU : 0x1fU);
                        } else if ((0x15U == (IData)(vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__ICODE1))) {
                            vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__ALUOP = 0x1eU;
                        } else if ((0x16U == (IData)(vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__ICODE1))) {
                            if ((1U & (IData)(vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__STAGE))) {
                                vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__ALUOP = 0x1fU;
                            }
                        } else if ((1U & ((3U == (IData)(vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__MOD)) 
                                          | (IData)(vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__STAGE)))) {
                            vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__ALUOP 
                                = ((4U & vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__FETCH
                                    [0U]) ? 4U : (7U 
                                                  & (vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__FETCH
                                                     [0U] 
                                                     >> 3U)));
                        }
                    }
                }
            }
        }
    } else if (((((((((0x18U == (IData)(vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__ICODE1)) 
                      | (0x19U == (IData)(vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__ICODE1))) 
                     | (0x1aU == (IData)(vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__ICODE1))) 
                    | (0x1bU == (IData)(vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__ICODE1))) 
                   | (0x1cU == (IData)(vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__ICODE1))) 
                  | (0x1dU == (IData)(vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__ICODE1))) 
                 | (0x1eU == (IData)(vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__ICODE1))) 
                | (0x1fU == (IData)(vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__ICODE1)))) {
        if ((0x18U == (IData)(vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__ICODE1))) {
            if ((1U & ((3U == (IData)(vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__MOD)) 
                       | (IData)(vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__STAGE)))) {
                vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__ALUOP 
                    = (7U & (vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__FETCH
                             [1U] >> 3U));
            }
        } else if ((0x19U == (IData)(vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__ICODE1))) {
            vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__ALUOP 
                = ((0x80U & vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__FETCH
                    [0U]) ? 4U : (7U & (vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__FETCH
                                        [0U] >> 3U)));
        } else if ((0x1aU == (IData)(vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__ICODE1))) {
            vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__ALUOP 
                = (8U | (7U & (vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__FETCH
                               [0U] >> 3U)));
        } else if ((0x1bU == (IData)(vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__ICODE1))) {
            if ((0x20U & vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__FETCH
                 [1U])) {
                vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__ALUOP 
                    = ((0x10U & vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__FETCH
                        [1U]) ? ((IData)(vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__DIVEND)
                                  ? ((2U & (IData)(vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__STAGE))
                                      ? ((1U & (IData)(vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__STAGE))
                                          ? ((IData)(vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__DIVSGN)
                                              ? 0U : 5U)
                                          : 8U) : 8U)
                                  : ((2U & (IData)(vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__STAGE))
                                      ? ((1U & (IData)(vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__STAGE))
                                          ? ((IData)(vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__DIVSGN)
                                              ? 0U : 5U)
                                          : 9U) : 9U))
                        : (0x10U | (1U & (vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__FETCH
                                          [1U] >> 3U))));
            } else if ((0x10U & vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__FETCH
                        [1U])) {
                if (((3U == (IData)(vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__MOD)) 
                     | (0U != (3U & (IData)(vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__STAGE))))) {
                    vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__ALUOP 
                        = (8U | (7U & (vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__FETCH
                                       [1U] >> 3U)));
                }
            } else if ((1U & (~ (vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__FETCH
                                 [1U] >> 3U)))) {
                if (((3U == (IData)(vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__MOD)) 
                     | (0U != (3U & (IData)(vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__STAGE))))) {
                    vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__ALUOP = 4U;
                }
            }
        } else if ((0x1cU == (IData)(vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__ICODE1))) {
            if ((1U & (IData)(vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__STAGE))) {
                vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__ALUOP = 0x11U;
            }
        } else if ((0x1dU == (IData)(vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__ICODE1))) {
            if ((2U & (IData)(vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__STAGE))) {
                vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__ALUOP 
                    = ((1U & (IData)(vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__STAGE))
                        ? 5U : 0U);
            } else if ((1U & (IData)(vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__STAGE))) {
                vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__ALUOP = 0x10U;
            }
        } else {
            vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__ALUOP 
                = ((0x1eU == (IData)(vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__ICODE1))
                    ? (8U | (7U & (vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__FETCH
                                   [0U] >> 3U))) : 
                   (0x1cU | (8U != (0xfU & (vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__FETCH
                                            [0U] >> 1U)))));
        }
    } else if (((((((((0x20U == (IData)(vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__ICODE1)) 
                      | (0x21U == (IData)(vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__ICODE1))) 
                     | (0x22U == (IData)(vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__ICODE1))) 
                    | (0x23U == (IData)(vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__ICODE1))) 
                   | (0x24U == (IData)(vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__ICODE1))) 
                  | (0x25U == (IData)(vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__ICODE1))) 
                 | (0x26U == (IData)(vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__ICODE1))) 
                | (0x27U == (IData)(vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__ICODE1)))) {
        if ((0x20U == (IData)(vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__ICODE1))) {
            vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__ALUOP 
                = ((1U & (IData)(vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__STAGE))
                    ? (8U | (1U & ((IData)(vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__FLAGS) 
                                   >> 0xaU))) : (8U 
                                                 | (1U 
                                                    & ((IData)(vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__FLAGS) 
                                                       >> 0xaU))));
        } else if ((0x21U == (IData)(vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__ICODE1))) {
            if ((0U == (3U & (IData)(vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__STAGE)))) {
                vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__ALUOP 
                    = (8U | (1U & ((IData)(vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__FLAGS) 
                                   >> 0xaU)));
            } else if ((1U == (3U & (IData)(vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__STAGE)))) {
                vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__ALUOP 
                    = (8U | (1U & ((IData)(vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__FLAGS) 
                                   >> 0xaU)));
            } else if ((2U == (3U & (IData)(vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__STAGE)))) {
                vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__ALUOP = 7U;
            }
        } else if ((0x22U == (IData)(vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__ICODE1))) {
            vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__ALUOP 
                = ((1U & (IData)(vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__STAGE))
                    ? 7U : (8U | (1U & ((IData)(vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__FLAGS) 
                                        >> 0xaU))));
        } else if ((0x23U == (IData)(vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__ICODE1))) {
            if ((1U & (IData)(vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__STAGE))) {
                vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__ALUOP 
                    = (8U | (1U & ((IData)(vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__FLAGS) 
                                   >> 0xaU)));
            }
        } else if ((0x24U == (IData)(vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__ICODE1))) {
            vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__ALUOP 
                = (8U | (1U & ((IData)(vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__FLAGS) 
                               >> 0xaU)));
        } else if ((0x25U == (IData)(vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__ICODE1))) {
            if ((1U & (IData)(vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__STAGE))) {
                vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__ALUOP 
                    = (8U | (1U & ((IData)(vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__FLAGS) 
                                   >> 0xaU)));
            }
        } else if ((0x26U == (IData)(vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__ICODE1))) {
            if ((1U & (~ (IData)(vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__STAGE)))) {
                vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__ALUOP 
                    = (8U | (1U & ((IData)(vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__FLAGS) 
                                   >> 0xaU)));
            }
        } else {
            vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__ALUOP = 0U;
        }
    } else if (((((((((0x28U == (IData)(vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__ICODE1)) 
                      | (0x29U == (IData)(vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__ICODE1))) 
                     | (0x2aU == (IData)(vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__ICODE1))) 
                    | (0x2bU == (IData)(vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__ICODE1))) 
                   | (0x2cU == (IData)(vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__ICODE1))) 
                  | (0x2dU == (IData)(vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__ICODE1))) 
                 | (0x2eU == (IData)(vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__ICODE1))) 
                | (0x2fU == (IData)(vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__ICODE1)))) {
        if ((0x28U == (IData)(vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__ICODE1))) {
            vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__ALUOP = 0x1fU;
        } else if ((0x29U == (IData)(vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__ICODE1))) {
            vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__ALUOP = 0x1fU;
        } else if ((0x2aU == (IData)(vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__ICODE1))) {
            vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__ALUOP = 0x1fU;
        } else if ((0x2bU == (IData)(vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__ICODE1))) {
            vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__ALUOP = 0x1fU;
        } else if ((0x2cU == (IData)(vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__ICODE1))) {
            vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__ALUOP 
                = (0x1aU | (1U & vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__FETCH
                            [0U]));
        } else if ((0x2dU == (IData)(vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__ICODE1))) {
            vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__ALUOP = 0U;
        } else if ((0x2eU == (IData)(vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__ICODE1))) {
            vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__ALUOP = 0x19U;
        } else if ((0U == (3U & (IData)(vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__STAGE)))) {
            vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__ALUOP = 0x1fU;
        } else if ((1U == (3U & (IData)(vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__STAGE)))) {
            vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__ALUOP = 0x1fU;
        } else if ((2U == (3U & (IData)(vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__STAGE)))) {
            vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__ALUOP = 5U;
        }
    } else if (((((((((0x30U == (IData)(vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__ICODE1)) 
                      | (0x31U == (IData)(vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__ICODE1))) 
                     | (0x32U == (IData)(vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__ICODE1))) 
                    | (0x33U == (IData)(vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__ICODE1))) 
                   | (0x34U == (IData)(vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__ICODE1))) 
                  | (0x35U == (IData)(vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__ICODE1))) 
                 | (0x36U == (IData)(vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__ICODE1))) 
                | (0x37U == (IData)(vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__ICODE1)))) {
        if ((0x30U == (IData)(vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__ICODE1))) {
            if ((1U & (~ (IData)(vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__STAGE)))) {
                vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__ALUOP = 0x1fU;
            }
        } else if ((0x31U != (IData)(vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__ICODE1))) {
            if ((0x32U == (IData)(vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__ICODE1))) {
                vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__ALUOP 
                    = ((2U & (IData)(vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__STAGE))
                        ? 7U : ((1U & (IData)(vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__STAGE))
                                 ? 7U : 0x1fU));
            } else if ((0x33U != (IData)(vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__ICODE1))) {
                if ((0x34U != (IData)(vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__ICODE1))) {
                    if ((0x35U == (IData)(vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__ICODE1))) {
                        if ((0U == (((IData)(vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__DIVEND) 
                                     << 2U) | (3U & (IData)(vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__STAGE))))) {
                            vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__ALUOP = 5U;
                        } else if (((1U == (((IData)(vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__DIVEND) 
                                             << 2U) 
                                            | (3U & (IData)(vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__STAGE)))) 
                                    | (5U == (((IData)(vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__DIVEND) 
                                               << 2U) 
                                              | (3U 
                                                 & (IData)(vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__STAGE)))))) {
                            vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__ALUOP = 5U;
                        } else if ((6U == (((IData)(vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__DIVEND) 
                                            << 2U) 
                                           | (3U & (IData)(vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__STAGE))))) {
                            vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__ALUOP = 0x1fU;
                        } else if ((7U == (((IData)(vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__DIVEND) 
                                            << 2U) 
                                           | (3U & (IData)(vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__STAGE))))) {
                            vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__ALUOP = 1U;
                        }
                    } else if ((0x36U == (IData)(vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__ICODE1))) {
                        if ((8U & (IData)(vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__STAGE))) {
                            if ((1U & vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__FETCH
                                 [5U])) {
                                vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__ALUOP 
                                    = ((1U & (IData)(vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__STAGE))
                                        ? ((2U & (IData)(vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__STAGE))
                                            ? 0x1fU
                                            : 9U) : 5U);
                            } else if ((8U != ((8U 
                                                & (vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__FETCH
                                                   [5U] 
                                                   << 2U)) 
                                               | (7U 
                                                  & (IData)(vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__STAGE))))) {
                                if (((9U == ((8U & 
                                              (vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__FETCH
                                               [5U] 
                                               << 2U)) 
                                             | (7U 
                                                & (IData)(vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__STAGE)))) 
                                     | (0U == ((8U 
                                                & (vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__FETCH
                                                   [5U] 
                                                   << 2U)) 
                                               | (7U 
                                                  & (IData)(vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__STAGE)))))) {
                                    vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__ALUOP = 0x1eU;
                                } else if (((0xaU == 
                                             ((8U & 
                                               (vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__FETCH
                                                [5U] 
                                                << 2U)) 
                                              | (7U 
                                                 & (IData)(vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__STAGE)))) 
                                            | (1U == 
                                               ((8U 
                                                 & (vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__FETCH
                                                    [5U] 
                                                    << 2U)) 
                                                | (7U 
                                                   & (IData)(vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__STAGE)))))) {
                                    vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__ALUOP = 0x1fU;
                                } else if (((0xbU == 
                                             ((8U & 
                                               (vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__FETCH
                                                [5U] 
                                                << 2U)) 
                                              | (7U 
                                                 & (IData)(vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__STAGE)))) 
                                            | (2U == 
                                               ((8U 
                                                 & (vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__FETCH
                                                    [5U] 
                                                    << 2U)) 
                                                | (7U 
                                                   & (IData)(vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__STAGE)))))) {
                                    vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__ALUOP = 0x1fU;
                                } else if ((1U & (~ 
                                                  ((0xcU 
                                                    == 
                                                    ((8U 
                                                      & (vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__FETCH
                                                         [5U] 
                                                         << 2U)) 
                                                     | (7U 
                                                        & (IData)(vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__STAGE)))) 
                                                   | (3U 
                                                      == 
                                                      ((8U 
                                                        & (vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__FETCH
                                                           [5U] 
                                                           << 2U)) 
                                                       | (7U 
                                                          & (IData)(vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__STAGE)))))))) {
                                    if (((0xdU == (
                                                   (8U 
                                                    & (vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__FETCH
                                                       [5U] 
                                                       << 2U)) 
                                                   | (7U 
                                                      & (IData)(vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__STAGE)))) 
                                         | (4U == (
                                                   (8U 
                                                    & (vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__FETCH
                                                       [5U] 
                                                       << 2U)) 
                                                   | (7U 
                                                      & (IData)(vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__STAGE)))))) {
                                        vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__ALUOP = 0x1fU;
                                    }
                                }
                            }
                        }
                    } else {
                        vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__ALUOP = 3U;
                    }
                }
            }
        }
    }
    vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__ALU16__DOT__ALUOP 
        = vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__ALUOP;
    vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__ALU16__DOT__SCIN1 
        = (1U & ((1U == (7U & ((IData)(vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__ALUOP) 
                               >> 1U))) ? (IData)(vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__REGS__DOT__FLG)
                  : (0xaU == (0xfU & (IData)(vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__ALUOP)))));
    if (vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__WORD) {
        vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__ALU16__DOT__MULOP1 
            = ((((IData)(vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__ALUOP) 
                 & ((IData)(vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__REGS__DOT__TMP16) 
                    >> 0xfU)) << 0x10U) | (IData)(vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__REGS__DOT__TMP16));
        vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__ALU16__DOT__MULOP2 
            = ((0x10000U & (((IData)(vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__ALUOP) 
                             << 0x10U) & (vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__FETCH
                                          [3U] << 9U))) 
               | (IData)(vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT____Vcellinp__ALU16__FETCH23));
    } else {
        vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__ALU16__DOT__MULOP1 
            = ((((1U & (IData)(vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__ALUOP))
                  ? (0x1ffU & (- (IData)((1U & ((IData)(vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__REGS__DOT__TMP16) 
                                                >> 7U)))))
                  : 0U) << 8U) | (0xffU & (IData)(vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__REGS__DOT__TMP16)));
        vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__ALU16__DOT__MULOP2 
            = ((((1U & (IData)(vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__ALUOP))
                  ? (0x1ffU & (- (IData)((1U & (vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__FETCH
                                                [2U] 
                                                >> 7U)))))
                  : 0U) << 8U) | vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__FETCH
               [2U]);
    }
    vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__ALU16__DOT__MUL 
        = VL_MULS_III(32, VL_EXTENDS_II(32,17, vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__ALU16__DOT__MULOP1), 
                      VL_EXTENDS_II(32,17, vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__ALU16__DOT__MULOP2));
}
