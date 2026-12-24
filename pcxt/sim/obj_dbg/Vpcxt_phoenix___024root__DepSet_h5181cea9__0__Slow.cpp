// Verilated -*- C++ -*-
// DESCRIPTION: Verilator output: Design implementation internals
// See Vpcxt_phoenix.h for the primary calling header

#include "verilated.h"
#include "verilated_dpi.h"

#include "Vpcxt_phoenix__Syms.h"
#include "Vpcxt_phoenix__Syms.h"
#include "Vpcxt_phoenix___024root.h"

#ifdef VL_DEBUG
VL_ATTR_COLD void Vpcxt_phoenix___024root___dump_triggers__stl(Vpcxt_phoenix___024root* vlSelf);
#endif  // VL_DEBUG

VL_ATTR_COLD void Vpcxt_phoenix___024root___eval_triggers__stl(Vpcxt_phoenix___024root* vlSelf) {
    if (false && vlSelf) {}  // Prevent unused
    Vpcxt_phoenix__Syms* const __restrict vlSymsp VL_ATTR_UNUSED = vlSelf->vlSymsp;
    VL_DEBUG_IF(VL_DBG_MSGF("+    Vpcxt_phoenix___024root___eval_triggers__stl\n"); );
    // Body
    vlSelf->__VstlTriggered.set(0U, (0U == vlSelf->__VstlIterCount));
    vlSelf->__VstlTriggered.set(1U, ((((IData)(vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__WORD) 
                                       != (IData)(vlSelf->__Vtrigprevexpr___TOP__pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__WORD__0)) 
                                      | ((IData)(vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__DISP16) 
                                         != (IData)(vlSelf->__Vtrigprevexpr___TOP__pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__DISP16__0))) 
                                     | ((IData)(vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__AEXT) 
                                        != (IData)(vlSelf->__Vtrigprevexpr___TOP__pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__AEXT__0))));
    vlSelf->__VstlTriggered.set(2U, ((IData)(vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__WORD) 
                                     != (IData)(vlSelf->__Vtrigprevexpr___TOP__pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__WORD__0)));
    vlSelf->__VstlTriggered.set(3U, (((IData)(vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__WORD) 
                                      != (IData)(vlSelf->__Vtrigprevexpr___TOP__pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__WORD__0)) 
                                     | ((IData)(vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__DISEL) 
                                        != (IData)(vlSelf->__Vtrigprevexpr___TOP__pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__DISEL__0))));
    vlSelf->__VstlTriggered.set(4U, (((((IData)(vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__WORD) 
                                        != (IData)(vlSelf->__Vtrigprevexpr___TOP__pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__WORD__0)) 
                                       | ((IData)(vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__ALU16__DOT__ALUOUT) 
                                          != (IData)(vlSelf->__Vtrigprevexpr___TOP__pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__ALU16__DOT__ALUOUT__0))) 
                                      | ((IData)(vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__ALU16__DOT__CPLOP2) 
                                         != (IData)(vlSelf->__Vtrigprevexpr___TOP__pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__ALU16__DOT__CPLOP2__0))) 
                                     | ((IData)(vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__ALU16__DOT__COUT) 
                                        != (IData)(vlSelf->__Vtrigprevexpr___TOP__pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__ALU16__DOT__COUT__0))));
    vlSelf->__VstlTriggered.set(5U, (((IData)(vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__WORD) 
                                      != (IData)(vlSelf->__Vtrigprevexpr___TOP__pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__WORD__0)) 
                                     | ((IData)(vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__RASEL) 
                                        != (IData)(vlSelf->__Vtrigprevexpr___TOP__pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__RASEL__0))));
    vlSelf->__VstlTriggered.set(6U, (((IData)(vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__WORD) 
                                      != (IData)(vlSelf->__Vtrigprevexpr___TOP__pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__WORD__0)) 
                                     | ((IData)(vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__ALU16__DOT__CPLOP2) 
                                        != (IData)(vlSelf->__Vtrigprevexpr___TOP__pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__ALU16__DOT__CPLOP2__0))));
    vlSelf->__VstlTriggered.set(7U, (((IData)(vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__DISP16) 
                                      != (IData)(vlSelf->__Vtrigprevexpr___TOP__pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__DISP16__0)) 
                                     | ((IData)(vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__AEXT) 
                                        != (IData)(vlSelf->__Vtrigprevexpr___TOP__pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__AEXT__0))));
    vlSelf->__VstlTriggered.set(8U, ((IData)(vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__BASEL) 
                                     != (IData)(vlSelf->__Vtrigprevexpr___TOP__pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__BASEL__0)));
    vlSelf->__VstlTriggered.set(9U, (((IData)(vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__RASEL) 
                                      != (IData)(vlSelf->__Vtrigprevexpr___TOP__pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__RASEL__0)) 
                                     | ((IData)(vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT____Vcellinp__REGS__WORD) 
                                        != (IData)(vlSelf->__Vtrigprevexpr___TOP__pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT____Vcellinp__REGS__WORD__0))));
    vlSelf->__VstlTriggered.set(0xaU, ((((IData)(vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__NOBP) 
                                         != (IData)(vlSelf->__Vtrigprevexpr___TOP__pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__NOBP__0)) 
                                        | ((IData)(vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__WBIT) 
                                           != (IData)(vlSelf->__Vtrigprevexpr___TOP__pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__WBIT__0))) 
                                       | ((IData)(vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__WRBIT) 
                                          != (IData)(vlSelf->__Vtrigprevexpr___TOP__pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__WRBIT__0))));
    vlSelf->__VstlTriggered.set(0xbU, ((IData)(vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__ISIZE) 
                                       != (IData)(vlSelf->__Vtrigprevexpr___TOP__pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__ISIZE__0)));
    vlSelf->__VstlTriggered.set(0xcU, ((IData)(vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__WBIT) 
                                       != (IData)(vlSelf->__Vtrigprevexpr___TOP__pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__WBIT__0)));
    vlSelf->__VstlTriggered.set(0xdU, ((IData)(vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT____Vcellinp__REGS__WORD) 
                                       != (IData)(vlSelf->__Vtrigprevexpr___TOP__pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT____Vcellinp__REGS__WORD__0)));
    vlSelf->__VstlTriggered.set(0xeU, ((IData)(vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__REGS__DOT__ASEL) 
                                       != (IData)(vlSelf->__Vtrigprevexpr___TOP__pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__REGS__DOT__ASEL__0)));
    vlSelf->__VstlTriggered.set(0xfU, ((IData)(vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__ALU16__DOT__ALUOUT) 
                                       != (IData)(vlSelf->__Vtrigprevexpr___TOP__pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__ALU16__DOT__ALUOUT__0)));
    vlSelf->__VstlTriggered.set(0x10U, ((IData)(vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__ALU16__DOT__CPLOP2) 
                                        != (IData)(vlSelf->__Vtrigprevexpr___TOP__pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__ALU16__DOT__CPLOP2__0)));
    vlSelf->__VstlTriggered.set(0x11U, ((IData)(vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__ALU16__DOT__SCIN) 
                                        != (IData)(vlSelf->__Vtrigprevexpr___TOP__pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__ALU16__DOT__SCIN__0)));
    vlSelf->__Vtrigprevexpr___TOP__pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__WORD__0 
        = vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__WORD;
    vlSelf->__Vtrigprevexpr___TOP__pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__DISP16__0 
        = vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__DISP16;
    vlSelf->__Vtrigprevexpr___TOP__pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__AEXT__0 
        = vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__AEXT;
    vlSelf->__Vtrigprevexpr___TOP__pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__DISEL__0 
        = vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__DISEL;
    vlSelf->__Vtrigprevexpr___TOP__pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__ALU16__DOT__ALUOUT__0 
        = vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__ALU16__DOT__ALUOUT;
    vlSelf->__Vtrigprevexpr___TOP__pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__ALU16__DOT__CPLOP2__0 
        = vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__ALU16__DOT__CPLOP2;
    vlSelf->__Vtrigprevexpr___TOP__pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__ALU16__DOT__COUT__0 
        = vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__ALU16__DOT__COUT;
    vlSelf->__Vtrigprevexpr___TOP__pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__RASEL__0 
        = vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__RASEL;
    vlSelf->__Vtrigprevexpr___TOP__pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__BASEL__0 
        = vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__BASEL;
    vlSelf->__Vtrigprevexpr___TOP__pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT____Vcellinp__REGS__WORD__0 
        = vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT____Vcellinp__REGS__WORD;
    vlSelf->__Vtrigprevexpr___TOP__pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__NOBP__0 
        = vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__NOBP;
    vlSelf->__Vtrigprevexpr___TOP__pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__WBIT__0 
        = vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__WBIT;
    vlSelf->__Vtrigprevexpr___TOP__pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__WRBIT__0 
        = vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__WRBIT;
    vlSelf->__Vtrigprevexpr___TOP__pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__ISIZE__0 
        = vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__ISIZE;
    vlSelf->__Vtrigprevexpr___TOP__pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__REGS__DOT__ASEL__0 
        = vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__REGS__DOT__ASEL;
    vlSelf->__Vtrigprevexpr___TOP__pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__ALU16__DOT__SCIN__0 
        = vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__ALU16__DOT__SCIN;
    if (VL_UNLIKELY((1U & (~ (IData)(vlSelf->__VstlDidInit))))) {
        vlSelf->__VstlDidInit = 1U;
        vlSelf->__VstlTriggered.set(1U, 1U);
        vlSelf->__VstlTriggered.set(2U, 1U);
        vlSelf->__VstlTriggered.set(3U, 1U);
        vlSelf->__VstlTriggered.set(4U, 1U);
        vlSelf->__VstlTriggered.set(5U, 1U);
        vlSelf->__VstlTriggered.set(6U, 1U);
        vlSelf->__VstlTriggered.set(7U, 1U);
        vlSelf->__VstlTriggered.set(8U, 1U);
        vlSelf->__VstlTriggered.set(9U, 1U);
        vlSelf->__VstlTriggered.set(0xaU, 1U);
        vlSelf->__VstlTriggered.set(0xbU, 1U);
        vlSelf->__VstlTriggered.set(0xcU, 1U);
        vlSelf->__VstlTriggered.set(0xdU, 1U);
        vlSelf->__VstlTriggered.set(0xeU, 1U);
        vlSelf->__VstlTriggered.set(0xfU, 1U);
        vlSelf->__VstlTriggered.set(0x10U, 1U);
        vlSelf->__VstlTriggered.set(0x11U, 1U);
    }
#ifdef VL_DEBUG
    if (VL_UNLIKELY(vlSymsp->_vm_contextp__->debug())) {
        Vpcxt_phoenix___024root___dump_triggers__stl(vlSelf);
    }
#endif
}
