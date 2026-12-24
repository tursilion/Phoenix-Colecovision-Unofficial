// Verilated -*- C++ -*-
// DESCRIPTION: Verilator output: Design implementation internals
// See Vpcxt_phoenix.h for the primary calling header

#include "verilated.h"
#include "verilated_dpi.h"

#include "Vpcxt_phoenix__Syms.h"
#include "Vpcxt_phoenix___024root.h"

VL_ATTR_COLD void Vpcxt_phoenix___024root___stl_sequent__TOP__3(Vpcxt_phoenix___024root* vlSelf) {
    if (false && vlSelf) {}  // Prevent unused
    Vpcxt_phoenix__Syms* const __restrict vlSymsp VL_ATTR_UNUSED = vlSelf->vlSymsp;
    VL_DEBUG_IF(VL_DBG_MSGF("+    Vpcxt_phoenix___024root___stl_sequent__TOP__3\n"); );
    // Body
    vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT____Vcellinp__REGS__WORD 
        = ((IData)(vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__WORD) 
           | (3U == (IData)(vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__DISEL)));
}

VL_ATTR_COLD void Vpcxt_phoenix___024root___stl_sequent__TOP__5(Vpcxt_phoenix___024root* vlSelf) {
    if (false && vlSelf) {}  // Prevent unused
    Vpcxt_phoenix__Syms* const __restrict vlSymsp VL_ATTR_UNUSED = vlSelf->vlSymsp;
    VL_DEBUG_IF(VL_DBG_MSGF("+    Vpcxt_phoenix___024root___stl_sequent__TOP__5\n"); );
    // Body
    vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__ISIZES 
        = ((IData)(vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__DISP16)
            ? 4U : ((IData)(vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__AEXT)
                     ? 3U : 2U));
    vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__ISELS 
        = ((((IData)(vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__AEXT) 
             | (IData)(vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__DISP16)) 
            << 1U) | (1U & ((~ (IData)(vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__AEXT)) 
                            | (IData)(vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__DISP16))));
}

VL_ATTR_COLD void Vpcxt_phoenix___024root___stl_comb__TOP__0(Vpcxt_phoenix___024root* vlSelf) {
    if (false && vlSelf) {}  // Prevent unused
    Vpcxt_phoenix__Syms* const __restrict vlSymsp VL_ATTR_UNUSED = vlSelf->vlSymsp;
    VL_DEBUG_IF(VL_DBG_MSGF("+    Vpcxt_phoenix___024root___stl_comb__TOP__0\n"); );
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
    vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__ISEL = 0U;
    if (((((((((0U == (IData)(vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__ICODE1)) 
               | (1U == (IData)(vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__ICODE1))) 
              | (2U == (IData)(vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__ICODE1))) 
             | (3U == (IData)(vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__ICODE1))) 
            | (4U == (IData)(vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__ICODE1))) 
           | (5U == (IData)(vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__ICODE1))) 
          | (6U == (IData)(vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__ICODE1))) 
         | (7U == (IData)(vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__ICODE1)))) {
        if ((0U != (IData)(vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__ICODE1))) {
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
    } else if (((((((((8U == (IData)(vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__ICODE1)) 
                      | (9U == (IData)(vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__ICODE1))) 
                     | (0xaU == (IData)(vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__ICODE1))) 
                    | (0xbU == (IData)(vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__ICODE1))) 
                   | (0xcU == (IData)(vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__ICODE1))) 
                  | (0xdU == (IData)(vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__ICODE1))) 
                 | (0xeU == (IData)(vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__ICODE1))) 
                | (0xfU == (IData)(vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__ICODE1)))) {
        if ((8U != (IData)(vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__ICODE1))) {
            if ((9U == (IData)(vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__ICODE1))) {
                vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__ISEL = 0U;
            }
        }
    } else if ((1U & (~ ((((((((0x10U == (IData)(vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__ICODE1)) 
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
                    vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__ISEL 
                        = vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__ISELS;
                }
            } else if ((0x19U == (IData)(vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__ICODE1))) {
                vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__ISEL = 0U;
            } else if ((0x1aU != (IData)(vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__ICODE1))) {
                if ((0x1bU == (IData)(vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__ICODE1))) {
                    if ((0x20U & vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__FETCH
                         [1U])) {
                        if ((0x10U & vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__FETCH
                             [1U])) {
                            if (vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__DIVEND) {
                                if ((2U & (IData)(vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__STAGE))) {
                                    if ((1U & (IData)(vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__STAGE))) {
                                        vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__ISEL = 1U;
                                    }
                                }
                            } else if ((2U & (IData)(vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__STAGE))) {
                                if ((1U & (IData)(vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__STAGE))) {
                                    vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__ISEL = 1U;
                                }
                            }
                        }
                    } else if ((1U & (~ (vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__FETCH
                                         [1U] >> 4U)))) {
                        if ((1U & (~ (vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__FETCH
                                      [1U] >> 3U)))) {
                            if (((3U == (IData)(vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__MOD)) 
                                 | (0U != (3U & (IData)(vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__STAGE))))) {
                                vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__ISEL 
                                    = vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__ISELS;
                            }
                        }
                    }
                } else if ((0x1cU == (IData)(vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__ICODE1))) {
                    if ((1U & (~ (IData)(vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__STAGE)))) {
                        vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__ISEL 
                            = vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__ISELS;
                    }
                } else if ((0x1dU == (IData)(vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__ICODE1))) {
                    if ((1U & (~ ((IData)(vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__STAGE) 
                                  >> 1U)))) {
                        if ((1U & (~ (IData)(vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__STAGE)))) {
                            vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__ISEL = 0U;
                        }
                    }
                } else if ((0x1eU != (IData)(vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__ICODE1))) {
                    if ((1U & ((3U == (IData)(vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__MOD)) 
                               | (IData)(vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__STAGE)))) {
                        vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__ISEL 
                            = vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__ISELS;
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
                if ((0x21U == (IData)(vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__ICODE1))) {
                    if ((0U != (3U & (IData)(vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__STAGE)))) {
                        if ((1U != (3U & (IData)(vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__STAGE)))) {
                            if ((2U == (3U & (IData)(vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__STAGE)))) {
                                vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__ISEL = 1U;
                            }
                        }
                    }
                } else if ((0x22U != (IData)(vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__ICODE1))) {
                    if ((0x23U != (IData)(vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__ICODE1))) {
                        if ((0x24U != (IData)(vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__ICODE1))) {
                            if ((0x25U != (IData)(vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__ICODE1))) {
                                if ((0x26U != (IData)(vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__ICODE1))) {
                                    vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__ISEL = 0U;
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
                                   << 1U)) | (1U & 
                                              (vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__FETCH
                                               [0U] 
                                               >> 6U))))) {
                    if (((2U == ((6U & ((IData)(vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__STAGE) 
                                        << 1U)) | (1U 
                                                   & (vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__FETCH
                                                      [0U] 
                                                      >> 6U)))) 
                         | (1U == ((6U & ((IData)(vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__STAGE) 
                                          << 1U)) | 
                                   (1U & (vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__FETCH
                                          [0U] >> 6U)))))) {
                        vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__ISEL = 2U;
                    } else if (((4U == ((6U & ((IData)(vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__STAGE) 
                                               << 1U)) 
                                        | (1U & (vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__FETCH
                                                 [0U] 
                                                 >> 6U)))) 
                                | (3U == ((6U & ((IData)(vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__STAGE) 
                                                 << 1U)) 
                                          | (1U & (
                                                   vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__FETCH
                                                   [0U] 
                                                   >> 6U)))))) {
                        vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__ISEL = 0U;
                    }
                }
            } else if ((0x29U != (IData)(vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__ICODE1))) {
                if ((0x2aU != (IData)(vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__ICODE1))) {
                    if ((0x2bU == (IData)(vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__ICODE1))) {
                        if ((2U & (IData)(vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__STAGE))) {
                            if ((1U & (IData)(vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__STAGE))) {
                                vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__ISEL = 1U;
                            }
                        }
                    } else if ((0x2cU != (IData)(vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__ICODE1))) {
                        if ((0x2dU == (IData)(vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__ICODE1))) {
                            vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__ISEL = 0U;
                        } else if ((0x2eU != (IData)(vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__ICODE1))) {
                            if ((0U != (3U & (IData)(vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__STAGE)))) {
                                if ((1U != (3U & (IData)(vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__STAGE)))) {
                                    if ((2U == (3U 
                                                & (IData)(vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__STAGE)))) {
                                        vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__ISEL = 0U;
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
                            vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__ISEL = 1U;
                        } else if ((1U & (IData)(vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__STAGE))) {
                            vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__ISEL = 1U;
                        }
                    } else if ((0x33U != (IData)(vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__ICODE1))) {
                        if ((0x34U != (IData)(vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__ICODE1))) {
                            if ((0x35U == (IData)(vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__ICODE1))) {
                                if ((0U != (((IData)(vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__DIVEND) 
                                             << 2U) 
                                            | (3U & (IData)(vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__STAGE))))) {
                                    if (((1U == (((IData)(vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__DIVEND) 
                                                  << 2U) 
                                                 | (3U 
                                                    & (IData)(vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__STAGE)))) 
                                         | (5U == (
                                                   ((IData)(vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__DIVEND) 
                                                    << 2U) 
                                                   | (3U 
                                                      & (IData)(vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__STAGE)))))) {
                                        vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__ISEL = 0U;
                                    }
                                }
                            } else if ((0x36U == (IData)(vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__ICODE1))) {
                                if ((8U & (IData)(vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__STAGE))) {
                                    if ((1U & (~ vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__FETCH
                                               [5U]))) {
                                        if ((8U != 
                                             ((8U & 
                                               (vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__FETCH
                                                [5U] 
                                                << 2U)) 
                                              | (7U 
                                                 & (IData)(vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__STAGE))))) {
                                            if ((1U 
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
                            }
                        }
                    }
                }
            }
        }
    }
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
    vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT____Vcellinp__REGS__DIMM 
        = ((IData)(vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__DEXT)
            ? ((0xff00U & ((- (IData)((1U & ((IData)(vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__DIMM1) 
                                             >> 7U)))) 
                           << 8U)) | (0xffU & (IData)(vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__DIMM1)))
            : (IData)(vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__DIMM1));
    vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__REGS__DOT__DIMM 
        = vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT____Vcellinp__REGS__DIMM;
}

VL_ATTR_COLD void Vpcxt_phoenix___024root___stl_comb__TOP__5(Vpcxt_phoenix___024root* vlSelf) {
    if (false && vlSelf) {}  // Prevent unused
    Vpcxt_phoenix__Syms* const __restrict vlSymsp VL_ATTR_UNUSED = vlSelf->vlSymsp;
    VL_DEBUG_IF(VL_DBG_MSGF("+    Vpcxt_phoenix___024root___stl_comb__TOP__5\n"); );
    // Body
    vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__REGS__DOT__WORD 
        = vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT____Vcellinp__REGS__WORD;
}

void Vpcxt_phoenix___024root___act_sequent__TOP__0(Vpcxt_phoenix___024root* vlSelf);
void Vpcxt_phoenix___024root___act_sequent__TOP__1(Vpcxt_phoenix___024root* vlSelf);
VL_ATTR_COLD void Vpcxt_phoenix___024root___stl_sequent__TOP__2(Vpcxt_phoenix___024root* vlSelf);
void Vpcxt_phoenix___024root___act_sequent__TOP__3(Vpcxt_phoenix___024root* vlSelf);
void Vpcxt_phoenix___024root___act_sequent__TOP__5(Vpcxt_phoenix___024root* vlSelf);
void Vpcxt_phoenix___024root___ico_comb__TOP__1(Vpcxt_phoenix___024root* vlSelf);
void Vpcxt_phoenix___024root___ico_comb__TOP__2(Vpcxt_phoenix___024root* vlSelf);
void Vpcxt_phoenix___024root___ico_comb__TOP__3(Vpcxt_phoenix___024root* vlSelf);
void Vpcxt_phoenix___024root___act_sequent__TOP__9(Vpcxt_phoenix___024root* vlSelf);
void Vpcxt_phoenix___024root___ico_comb__TOP__5(Vpcxt_phoenix___024root* vlSelf);
void Vpcxt_phoenix___024root___ico_comb__TOP__6(Vpcxt_phoenix___024root* vlSelf);
void Vpcxt_phoenix___024root___act_comb__TOP__2(Vpcxt_phoenix___024root* vlSelf);
void Vpcxt_phoenix___024root___ico_comb__TOP__8(Vpcxt_phoenix___024root* vlSelf);
void Vpcxt_phoenix___024root___ico_comb__TOP__7(Vpcxt_phoenix___024root* vlSelf);
void Vpcxt_phoenix___024root___ico_comb__TOP__9(Vpcxt_phoenix___024root* vlSelf);
void Vpcxt_phoenix___024root___ico_comb__TOP__10(Vpcxt_phoenix___024root* vlSelf);
void Vpcxt_phoenix___024root___ico_comb__TOP__11(Vpcxt_phoenix___024root* vlSelf);
void Vpcxt_phoenix___024root___ico_comb__TOP__12(Vpcxt_phoenix___024root* vlSelf);
void Vpcxt_phoenix___024root___ico_comb__TOP__13(Vpcxt_phoenix___024root* vlSelf);
void Vpcxt_phoenix___024root___ico_comb__TOP__14(Vpcxt_phoenix___024root* vlSelf);
void Vpcxt_phoenix___024root___ico_comb__TOP__15(Vpcxt_phoenix___024root* vlSelf);
void Vpcxt_phoenix___024root___ico_comb__TOP__16(Vpcxt_phoenix___024root* vlSelf);
void Vpcxt_phoenix___024root___ico_comb__TOP__17(Vpcxt_phoenix___024root* vlSelf);
void Vpcxt_phoenix___024root___ico_comb__TOP__18(Vpcxt_phoenix___024root* vlSelf);
void Vpcxt_phoenix___024root___ico_comb__TOP__19(Vpcxt_phoenix___024root* vlSelf);

VL_ATTR_COLD void Vpcxt_phoenix___024root___eval_stl(Vpcxt_phoenix___024root* vlSelf) {
    if (false && vlSelf) {}  // Prevent unused
    Vpcxt_phoenix__Syms* const __restrict vlSymsp VL_ATTR_UNUSED = vlSelf->vlSymsp;
    VL_DEBUG_IF(VL_DBG_MSGF("+    Vpcxt_phoenix___024root___eval_stl\n"); );
    // Body
    if ((0x20ULL & vlSelf->__VstlTriggered.word(0U))) {
        Vpcxt_phoenix___024root___act_sequent__TOP__0(vlSelf);
    }
    if ((0x200ULL & vlSelf->__VstlTriggered.word(0U))) {
        Vpcxt_phoenix___024root___act_sequent__TOP__1(vlSelf);
    }
    if ((1ULL & vlSelf->__VstlTriggered.word(0U))) {
        Vpcxt_phoenix___024root___stl_sequent__TOP__2(vlSelf);
    }
    if ((8ULL & vlSelf->__VstlTriggered.word(0U))) {
        Vpcxt_phoenix___024root___stl_sequent__TOP__3(vlSelf);
    }
    if ((2ULL & vlSelf->__VstlTriggered.word(0U))) {
        Vpcxt_phoenix___024root___act_sequent__TOP__3(vlSelf);
    }
    if ((0x80ULL & vlSelf->__VstlTriggered.word(0U))) {
        Vpcxt_phoenix___024root___stl_sequent__TOP__5(vlSelf);
    }
    if ((0x81ULL & vlSelf->__VstlTriggered.word(0U))) {
        Vpcxt_phoenix___024root___stl_comb__TOP__0(vlSelf);
    }
    if ((0x8000ULL & vlSelf->__VstlTriggered.word(0U))) {
        Vpcxt_phoenix___024root___act_sequent__TOP__5(vlSelf);
    }
    if ((0x4001ULL & vlSelf->__VstlTriggered.word(0U))) {
        Vpcxt_phoenix___024root___ico_comb__TOP__1(vlSelf);
    }
    if ((0x801ULL & vlSelf->__VstlTriggered.word(0U))) {
        Vpcxt_phoenix___024root___ico_comb__TOP__2(vlSelf);
    }
    if ((5ULL & vlSelf->__VstlTriggered.word(0U))) {
        Vpcxt_phoenix___024root___ico_comb__TOP__3(vlSelf);
    }
    if ((0x2001ULL & vlSelf->__VstlTriggered.word(0U))) {
        Vpcxt_phoenix___024root___act_sequent__TOP__9(vlSelf);
    }
    if ((9ULL & vlSelf->__VstlTriggered.word(0U))) {
        Vpcxt_phoenix___024root___stl_comb__TOP__5(vlSelf);
    }
    if ((0x4201ULL & vlSelf->__VstlTriggered.word(0U))) {
        Vpcxt_phoenix___024root___ico_comb__TOP__5(vlSelf);
    }
    if ((0x10005ULL & vlSelf->__VstlTriggered.word(0U))) {
        Vpcxt_phoenix___024root___ico_comb__TOP__6(vlSelf);
    }
    if ((0x2081ULL & vlSelf->__VstlTriggered.word(0U))) {
        Vpcxt_phoenix___024root___act_comb__TOP__2(vlSelf);
    }
    if ((0x4301ULL & vlSelf->__VstlTriggered.word(0U))) {
        Vpcxt_phoenix___024root___ico_comb__TOP__8(vlSelf);
    }
    if ((0x2085ULL & vlSelf->__VstlTriggered.word(0U))) {
        Vpcxt_phoenix___024root___ico_comb__TOP__7(vlSelf);
    }
    if ((0x4b01ULL & vlSelf->__VstlTriggered.word(0U))) {
        Vpcxt_phoenix___024root___ico_comb__TOP__9(vlSelf);
    }
    if ((0x4b05ULL & vlSelf->__VstlTriggered.word(0U))) {
        Vpcxt_phoenix___024root___ico_comb__TOP__10(vlSelf);
    }
    if ((0x6b8dULL & vlSelf->__VstlTriggered.word(0U))) {
        Vpcxt_phoenix___024root___ico_comb__TOP__11(vlSelf);
    }
    if ((0x6b85ULL & vlSelf->__VstlTriggered.word(0U))) {
        Vpcxt_phoenix___024root___ico_comb__TOP__12(vlSelf);
    }
    if ((0x16b8dULL & vlSelf->__VstlTriggered.word(0U))) {
        Vpcxt_phoenix___024root___ico_comb__TOP__13(vlSelf);
    }
    if ((0x36b8dULL & vlSelf->__VstlTriggered.word(0U))) {
        Vpcxt_phoenix___024root___ico_comb__TOP__14(vlSelf);
    }
    if ((0x36bcdULL & vlSelf->__VstlTriggered.word(0U))) {
        Vpcxt_phoenix___024root___ico_comb__TOP__15(vlSelf);
    }
    if ((0x3eb9dULL & vlSelf->__VstlTriggered.word(0U))) {
        Vpcxt_phoenix___024root___ico_comb__TOP__16(vlSelf);
    }
    if ((0x3ef9fULL & vlSelf->__VstlTriggered.word(0U))) {
        Vpcxt_phoenix___024root___ico_comb__TOP__17(vlSelf);
    }
    if ((0x3ff9fULL & vlSelf->__VstlTriggered.word(0U))) {
        Vpcxt_phoenix___024root___ico_comb__TOP__18(vlSelf);
    }
    if ((0x3efdfULL & vlSelf->__VstlTriggered.word(0U))) {
        Vpcxt_phoenix___024root___ico_comb__TOP__19(vlSelf);
    }
}

#ifdef VL_DEBUG
VL_ATTR_COLD void Vpcxt_phoenix___024root___dump_triggers__ico(Vpcxt_phoenix___024root* vlSelf) {
    if (false && vlSelf) {}  // Prevent unused
    Vpcxt_phoenix__Syms* const __restrict vlSymsp VL_ATTR_UNUSED = vlSelf->vlSymsp;
    VL_DEBUG_IF(VL_DBG_MSGF("+    Vpcxt_phoenix___024root___dump_triggers__ico\n"); );
    // Body
    if ((1U & (~ (IData)(vlSelf->__VicoTriggered.any())))) {
        VL_DBG_MSGF("         No triggers active\n");
    }
    if ((1ULL & vlSelf->__VicoTriggered.word(0U))) {
        VL_DBG_MSGF("         'ico' region trigger index 0 is active: Internal 'ico' trigger - first iteration\n");
    }
    if ((2ULL & vlSelf->__VicoTriggered.word(0U))) {
        VL_DBG_MSGF("         'ico' region trigger index 1 is active: @([hybrid] pcxt_phoenix.cpu_unit.cpu.WORD)\n");
    }
    if ((4ULL & vlSelf->__VicoTriggered.word(0U))) {
        VL_DBG_MSGF("         'ico' region trigger index 2 is active: @([hybrid] pcxt_phoenix.cpu_unit.cpu.WORD or [hybrid] pcxt_phoenix.cpu_unit.cpu.DISEL)\n");
    }
    if ((8ULL & vlSelf->__VicoTriggered.word(0U))) {
        VL_DBG_MSGF("         'ico' region trigger index 3 is active: @([hybrid] pcxt_phoenix.cpu_unit.cpu.WORD or [hybrid] pcxt_phoenix.cpu_unit.cpu.ALU16.ALUOUT or [hybrid] pcxt_phoenix.cpu_unit.cpu.ALU16.CPLOP2 or [hybrid] pcxt_phoenix.cpu_unit.cpu.ALU16.COUT)\n");
    }
    if ((0x10ULL & vlSelf->__VicoTriggered.word(0U))) {
        VL_DBG_MSGF("         'ico' region trigger index 4 is active: @([hybrid] pcxt_phoenix.cpu_unit.cpu.WORD or [hybrid] pcxt_phoenix.cpu_unit.cpu.ALU16.CPLOP2)\n");
    }
    if ((0x20ULL & vlSelf->__VicoTriggered.word(0U))) {
        VL_DBG_MSGF("         'ico' region trigger index 5 is active: @([hybrid] pcxt_phoenix.cpu_unit.cpu.DISP16 or [hybrid] pcxt_phoenix.cpu_unit.cpu.AEXT)\n");
    }
    if ((0x40ULL & vlSelf->__VicoTriggered.word(0U))) {
        VL_DBG_MSGF("         'ico' region trigger index 6 is active: @([hybrid] pcxt_phoenix.cpu_unit.cpu.BASEL)\n");
    }
    if ((0x80ULL & vlSelf->__VicoTriggered.word(0U))) {
        VL_DBG_MSGF("         'ico' region trigger index 7 is active: @([hybrid] pcxt_phoenix.cpu_unit.cpu.RASEL or [hybrid] pcxt_phoenix.cpu_unit.cpu.__Vcellinp__REGS__WORD)\n");
    }
    if ((0x100ULL & vlSelf->__VicoTriggered.word(0U))) {
        VL_DBG_MSGF("         'ico' region trigger index 8 is active: @([hybrid] pcxt_phoenix.cpu_unit.cpu.NOBP or [hybrid] pcxt_phoenix.cpu_unit.cpu.WBIT or [hybrid] pcxt_phoenix.cpu_unit.cpu.WRBIT)\n");
    }
    if ((0x200ULL & vlSelf->__VicoTriggered.word(0U))) {
        VL_DBG_MSGF("         'ico' region trigger index 9 is active: @([hybrid] pcxt_phoenix.cpu_unit.cpu.ISIZE)\n");
    }
    if ((0x400ULL & vlSelf->__VicoTriggered.word(0U))) {
        VL_DBG_MSGF("         'ico' region trigger index 10 is active: @([hybrid] pcxt_phoenix.cpu_unit.cpu.WBIT)\n");
    }
    if ((0x800ULL & vlSelf->__VicoTriggered.word(0U))) {
        VL_DBG_MSGF("         'ico' region trigger index 11 is active: @([hybrid] pcxt_phoenix.cpu_unit.cpu.__Vcellinp__REGS__WORD)\n");
    }
    if ((0x1000ULL & vlSelf->__VicoTriggered.word(0U))) {
        VL_DBG_MSGF("         'ico' region trigger index 12 is active: @([hybrid] pcxt_phoenix.cpu_unit.cpu.REGS.ASEL)\n");
    }
    if ((0x2000ULL & vlSelf->__VicoTriggered.word(0U))) {
        VL_DBG_MSGF("         'ico' region trigger index 13 is active: @([hybrid] pcxt_phoenix.cpu_unit.cpu.ALU16.CPLOP2)\n");
    }
    if ((0x4000ULL & vlSelf->__VicoTriggered.word(0U))) {
        VL_DBG_MSGF("         'ico' region trigger index 14 is active: @([hybrid] pcxt_phoenix.cpu_unit.cpu.ALU16.SCIN)\n");
    }
}
#endif  // VL_DEBUG

#ifdef VL_DEBUG
VL_ATTR_COLD void Vpcxt_phoenix___024root___dump_triggers__act(Vpcxt_phoenix___024root* vlSelf) {
    if (false && vlSelf) {}  // Prevent unused
    Vpcxt_phoenix__Syms* const __restrict vlSymsp VL_ATTR_UNUSED = vlSelf->vlSymsp;
    VL_DEBUG_IF(VL_DBG_MSGF("+    Vpcxt_phoenix___024root___dump_triggers__act\n"); );
    // Body
    if ((1U & (~ (IData)(vlSelf->__VactTriggered.any())))) {
        VL_DBG_MSGF("         No triggers active\n");
    }
    if ((1ULL & vlSelf->__VactTriggered.word(0U))) {
        VL_DBG_MSGF("         'act' region trigger index 0 is active: @([hybrid] pcxt_phoenix.cpu_unit.cpu.WORD or [hybrid] pcxt_phoenix.cpu_unit.cpu.DISP16 or [hybrid] pcxt_phoenix.cpu_unit.cpu.AEXT)\n");
    }
    if ((2ULL & vlSelf->__VactTriggered.word(0U))) {
        VL_DBG_MSGF("         'act' region trigger index 1 is active: @([hybrid] pcxt_phoenix.cpu_unit.cpu.WORD)\n");
    }
    if ((4ULL & vlSelf->__VactTriggered.word(0U))) {
        VL_DBG_MSGF("         'act' region trigger index 2 is active: @([hybrid] pcxt_phoenix.cpu_unit.cpu.WORD or [hybrid] pcxt_phoenix.cpu_unit.cpu.DISEL)\n");
    }
    if ((8ULL & vlSelf->__VactTriggered.word(0U))) {
        VL_DBG_MSGF("         'act' region trigger index 3 is active: @([hybrid] pcxt_phoenix.cpu_unit.cpu.WORD or [hybrid] pcxt_phoenix.cpu_unit.cpu.ALU16.ALUOUT or [hybrid] pcxt_phoenix.cpu_unit.cpu.ALU16.CPLOP2 or [hybrid] pcxt_phoenix.cpu_unit.cpu.ALU16.COUT)\n");
    }
    if ((0x10ULL & vlSelf->__VactTriggered.word(0U))) {
        VL_DBG_MSGF("         'act' region trigger index 4 is active: @([hybrid] pcxt_phoenix.cpu_unit.cpu.WORD or [hybrid] pcxt_phoenix.cpu_unit.cpu.RASEL)\n");
    }
    if ((0x20ULL & vlSelf->__VactTriggered.word(0U))) {
        VL_DBG_MSGF("         'act' region trigger index 5 is active: @([hybrid] pcxt_phoenix.cpu_unit.cpu.WORD or [hybrid] pcxt_phoenix.cpu_unit.cpu.ALU16.CPLOP2)\n");
    }
    if ((0x40ULL & vlSelf->__VactTriggered.word(0U))) {
        VL_DBG_MSGF("         'act' region trigger index 6 is active: @([hybrid] pcxt_phoenix.cpu_unit.cpu.DISP16 or [hybrid] pcxt_phoenix.cpu_unit.cpu.AEXT)\n");
    }
    if ((0x80ULL & vlSelf->__VactTriggered.word(0U))) {
        VL_DBG_MSGF("         'act' region trigger index 7 is active: @([hybrid] pcxt_phoenix.cpu_unit.cpu.BASEL)\n");
    }
    if ((0x100ULL & vlSelf->__VactTriggered.word(0U))) {
        VL_DBG_MSGF("         'act' region trigger index 8 is active: @([hybrid] pcxt_phoenix.cpu_unit.cpu.RASEL or [hybrid] pcxt_phoenix.cpu_unit.cpu.__Vcellinp__REGS__WORD)\n");
    }
    if ((0x200ULL & vlSelf->__VactTriggered.word(0U))) {
        VL_DBG_MSGF("         'act' region trigger index 9 is active: @([hybrid] pcxt_phoenix.cpu_unit.cpu.NOBP or [hybrid] pcxt_phoenix.cpu_unit.cpu.WBIT or [hybrid] pcxt_phoenix.cpu_unit.cpu.WRBIT)\n");
    }
    if ((0x400ULL & vlSelf->__VactTriggered.word(0U))) {
        VL_DBG_MSGF("         'act' region trigger index 10 is active: @([hybrid] pcxt_phoenix.cpu_unit.cpu.ISIZE)\n");
    }
    if ((0x800ULL & vlSelf->__VactTriggered.word(0U))) {
        VL_DBG_MSGF("         'act' region trigger index 11 is active: @([hybrid] pcxt_phoenix.cpu_unit.cpu.WBIT)\n");
    }
    if ((0x1000ULL & vlSelf->__VactTriggered.word(0U))) {
        VL_DBG_MSGF("         'act' region trigger index 12 is active: @([hybrid] pcxt_phoenix.cpu_unit.cpu.__Vcellinp__REGS__WORD)\n");
    }
    if ((0x2000ULL & vlSelf->__VactTriggered.word(0U))) {
        VL_DBG_MSGF("         'act' region trigger index 13 is active: @([hybrid] pcxt_phoenix.cpu_unit.cpu.REGS.ASEL)\n");
    }
    if ((0x4000ULL & vlSelf->__VactTriggered.word(0U))) {
        VL_DBG_MSGF("         'act' region trigger index 14 is active: @([hybrid] pcxt_phoenix.cpu_unit.cpu.ALU16.ALUOUT)\n");
    }
    if ((0x8000ULL & vlSelf->__VactTriggered.word(0U))) {
        VL_DBG_MSGF("         'act' region trigger index 15 is active: @([hybrid] pcxt_phoenix.cpu_unit.cpu.ALU16.CPLOP2)\n");
    }
    if ((0x10000ULL & vlSelf->__VactTriggered.word(0U))) {
        VL_DBG_MSGF("         'act' region trigger index 16 is active: @([hybrid] pcxt_phoenix.cpu_unit.cpu.ALU16.SCIN)\n");
    }
    if ((0x20000ULL & vlSelf->__VactTriggered.word(0U))) {
        VL_DBG_MSGF("         'act' region trigger index 17 is active: @(posedge clk)\n");
    }
    if ((0x40000ULL & vlSelf->__VactTriggered.word(0U))) {
        VL_DBG_MSGF("         'act' region trigger index 18 is active: @(posedge mclk)\n");
    }
    if ((0x80000ULL & vlSelf->__VactTriggered.word(0U))) {
        VL_DBG_MSGF("         'act' region trigger index 19 is active: @(posedge clk or posedge pcxt_phoenix.cpu_rst)\n");
    }
    if ((0x100000ULL & vlSelf->__VactTriggered.word(0U))) {
        VL_DBG_MSGF("         'act' region trigger index 20 is active: @(posedge clk or posedge mclk)\n");
    }
}
#endif  // VL_DEBUG

#ifdef VL_DEBUG
VL_ATTR_COLD void Vpcxt_phoenix___024root___dump_triggers__nba(Vpcxt_phoenix___024root* vlSelf) {
    if (false && vlSelf) {}  // Prevent unused
    Vpcxt_phoenix__Syms* const __restrict vlSymsp VL_ATTR_UNUSED = vlSelf->vlSymsp;
    VL_DEBUG_IF(VL_DBG_MSGF("+    Vpcxt_phoenix___024root___dump_triggers__nba\n"); );
    // Body
    if ((1U & (~ (IData)(vlSelf->__VnbaTriggered.any())))) {
        VL_DBG_MSGF("         No triggers active\n");
    }
    if ((1ULL & vlSelf->__VnbaTriggered.word(0U))) {
        VL_DBG_MSGF("         'nba' region trigger index 0 is active: @([hybrid] pcxt_phoenix.cpu_unit.cpu.WORD or [hybrid] pcxt_phoenix.cpu_unit.cpu.DISP16 or [hybrid] pcxt_phoenix.cpu_unit.cpu.AEXT)\n");
    }
    if ((2ULL & vlSelf->__VnbaTriggered.word(0U))) {
        VL_DBG_MSGF("         'nba' region trigger index 1 is active: @([hybrid] pcxt_phoenix.cpu_unit.cpu.WORD)\n");
    }
    if ((4ULL & vlSelf->__VnbaTriggered.word(0U))) {
        VL_DBG_MSGF("         'nba' region trigger index 2 is active: @([hybrid] pcxt_phoenix.cpu_unit.cpu.WORD or [hybrid] pcxt_phoenix.cpu_unit.cpu.DISEL)\n");
    }
    if ((8ULL & vlSelf->__VnbaTriggered.word(0U))) {
        VL_DBG_MSGF("         'nba' region trigger index 3 is active: @([hybrid] pcxt_phoenix.cpu_unit.cpu.WORD or [hybrid] pcxt_phoenix.cpu_unit.cpu.ALU16.ALUOUT or [hybrid] pcxt_phoenix.cpu_unit.cpu.ALU16.CPLOP2 or [hybrid] pcxt_phoenix.cpu_unit.cpu.ALU16.COUT)\n");
    }
    if ((0x10ULL & vlSelf->__VnbaTriggered.word(0U))) {
        VL_DBG_MSGF("         'nba' region trigger index 4 is active: @([hybrid] pcxt_phoenix.cpu_unit.cpu.WORD or [hybrid] pcxt_phoenix.cpu_unit.cpu.RASEL)\n");
    }
    if ((0x20ULL & vlSelf->__VnbaTriggered.word(0U))) {
        VL_DBG_MSGF("         'nba' region trigger index 5 is active: @([hybrid] pcxt_phoenix.cpu_unit.cpu.WORD or [hybrid] pcxt_phoenix.cpu_unit.cpu.ALU16.CPLOP2)\n");
    }
    if ((0x40ULL & vlSelf->__VnbaTriggered.word(0U))) {
        VL_DBG_MSGF("         'nba' region trigger index 6 is active: @([hybrid] pcxt_phoenix.cpu_unit.cpu.DISP16 or [hybrid] pcxt_phoenix.cpu_unit.cpu.AEXT)\n");
    }
    if ((0x80ULL & vlSelf->__VnbaTriggered.word(0U))) {
        VL_DBG_MSGF("         'nba' region trigger index 7 is active: @([hybrid] pcxt_phoenix.cpu_unit.cpu.BASEL)\n");
    }
    if ((0x100ULL & vlSelf->__VnbaTriggered.word(0U))) {
        VL_DBG_MSGF("         'nba' region trigger index 8 is active: @([hybrid] pcxt_phoenix.cpu_unit.cpu.RASEL or [hybrid] pcxt_phoenix.cpu_unit.cpu.__Vcellinp__REGS__WORD)\n");
    }
    if ((0x200ULL & vlSelf->__VnbaTriggered.word(0U))) {
        VL_DBG_MSGF("         'nba' region trigger index 9 is active: @([hybrid] pcxt_phoenix.cpu_unit.cpu.NOBP or [hybrid] pcxt_phoenix.cpu_unit.cpu.WBIT or [hybrid] pcxt_phoenix.cpu_unit.cpu.WRBIT)\n");
    }
    if ((0x400ULL & vlSelf->__VnbaTriggered.word(0U))) {
        VL_DBG_MSGF("         'nba' region trigger index 10 is active: @([hybrid] pcxt_phoenix.cpu_unit.cpu.ISIZE)\n");
    }
    if ((0x800ULL & vlSelf->__VnbaTriggered.word(0U))) {
        VL_DBG_MSGF("         'nba' region trigger index 11 is active: @([hybrid] pcxt_phoenix.cpu_unit.cpu.WBIT)\n");
    }
    if ((0x1000ULL & vlSelf->__VnbaTriggered.word(0U))) {
        VL_DBG_MSGF("         'nba' region trigger index 12 is active: @([hybrid] pcxt_phoenix.cpu_unit.cpu.__Vcellinp__REGS__WORD)\n");
    }
    if ((0x2000ULL & vlSelf->__VnbaTriggered.word(0U))) {
        VL_DBG_MSGF("         'nba' region trigger index 13 is active: @([hybrid] pcxt_phoenix.cpu_unit.cpu.REGS.ASEL)\n");
    }
    if ((0x4000ULL & vlSelf->__VnbaTriggered.word(0U))) {
        VL_DBG_MSGF("         'nba' region trigger index 14 is active: @([hybrid] pcxt_phoenix.cpu_unit.cpu.ALU16.ALUOUT)\n");
    }
    if ((0x8000ULL & vlSelf->__VnbaTriggered.word(0U))) {
        VL_DBG_MSGF("         'nba' region trigger index 15 is active: @([hybrid] pcxt_phoenix.cpu_unit.cpu.ALU16.CPLOP2)\n");
    }
    if ((0x10000ULL & vlSelf->__VnbaTriggered.word(0U))) {
        VL_DBG_MSGF("         'nba' region trigger index 16 is active: @([hybrid] pcxt_phoenix.cpu_unit.cpu.ALU16.SCIN)\n");
    }
    if ((0x20000ULL & vlSelf->__VnbaTriggered.word(0U))) {
        VL_DBG_MSGF("         'nba' region trigger index 17 is active: @(posedge clk)\n");
    }
    if ((0x40000ULL & vlSelf->__VnbaTriggered.word(0U))) {
        VL_DBG_MSGF("         'nba' region trigger index 18 is active: @(posedge mclk)\n");
    }
    if ((0x80000ULL & vlSelf->__VnbaTriggered.word(0U))) {
        VL_DBG_MSGF("         'nba' region trigger index 19 is active: @(posedge clk or posedge pcxt_phoenix.cpu_rst)\n");
    }
    if ((0x100000ULL & vlSelf->__VnbaTriggered.word(0U))) {
        VL_DBG_MSGF("         'nba' region trigger index 20 is active: @(posedge clk or posedge mclk)\n");
    }
}
#endif  // VL_DEBUG

VL_ATTR_COLD void Vpcxt_phoenix___024root___ctor_var_reset(Vpcxt_phoenix___024root* vlSelf) {
    if (false && vlSelf) {}  // Prevent unused
    Vpcxt_phoenix__Syms* const __restrict vlSymsp VL_ATTR_UNUSED = vlSelf->vlSymsp;
    VL_DEBUG_IF(VL_DBG_MSGF("+    Vpcxt_phoenix___024root___ctor_var_reset\n"); );
    // Body
    vlSelf->clk = VL_RAND_RESET_I(1);
    vlSelf->mclk = VL_RAND_RESET_I(1);
    vlSelf->reset = VL_RAND_RESET_I(1);
    vlSelf->sram_addr = VL_RAND_RESET_I(19);
    vlSelf->sram_dout = VL_RAND_RESET_I(8);
    vlSelf->sram_din = VL_RAND_RESET_I(8);
    vlSelf->sram_doe = VL_RAND_RESET_I(1);
    vlSelf->sram_we_n = VL_RAND_RESET_I(1);
    vlSelf->sram_oe_n = VL_RAND_RESET_I(1);
    vlSelf->sd_cs_n = VL_RAND_RESET_I(1);
    vlSelf->sd_sclk = VL_RAND_RESET_I(1);
    vlSelf->sd_mosi = VL_RAND_RESET_I(1);
    vlSelf->sd_miso = VL_RAND_RESET_I(1);
    vlSelf->ps2_clk_i = VL_RAND_RESET_I(1);
    vlSelf->ps2_data_i = VL_RAND_RESET_I(1);
    vlSelf->ps2_clk_low = VL_RAND_RESET_I(1);
    vlSelf->ps2_data_low = VL_RAND_RESET_I(1);
    vlSelf->joy = VL_RAND_RESET_I(6);
    vlSelf->disk_btn = VL_RAND_RESET_I(1);
    vlSelf->vid_r = VL_RAND_RESET_I(8);
    vlSelf->vid_g = VL_RAND_RESET_I(8);
    vlSelf->vid_b = VL_RAND_RESET_I(8);
    vlSelf->vid_hsync_n = VL_RAND_RESET_I(1);
    vlSelf->vid_vsync_n = VL_RAND_RESET_I(1);
    vlSelf->vid_blank = VL_RAND_RESET_I(1);
    vlSelf->audio = VL_RAND_RESET_I(16);
    vlSelf->led = VL_RAND_RESET_I(1);
    vlSelf->pcxt_phoenix__DOT__clk = VL_RAND_RESET_I(1);
    vlSelf->pcxt_phoenix__DOT__mclk = VL_RAND_RESET_I(1);
    vlSelf->pcxt_phoenix__DOT__reset = VL_RAND_RESET_I(1);
    vlSelf->pcxt_phoenix__DOT__sram_addr = VL_RAND_RESET_I(19);
    vlSelf->pcxt_phoenix__DOT__sram_dout = VL_RAND_RESET_I(8);
    vlSelf->pcxt_phoenix__DOT__sram_din = VL_RAND_RESET_I(8);
    vlSelf->pcxt_phoenix__DOT__sram_doe = VL_RAND_RESET_I(1);
    vlSelf->pcxt_phoenix__DOT__sram_we_n = VL_RAND_RESET_I(1);
    vlSelf->pcxt_phoenix__DOT__sram_oe_n = VL_RAND_RESET_I(1);
    vlSelf->pcxt_phoenix__DOT__sd_cs_n = VL_RAND_RESET_I(1);
    vlSelf->pcxt_phoenix__DOT__sd_sclk = VL_RAND_RESET_I(1);
    vlSelf->pcxt_phoenix__DOT__sd_mosi = VL_RAND_RESET_I(1);
    vlSelf->pcxt_phoenix__DOT__sd_miso = VL_RAND_RESET_I(1);
    vlSelf->pcxt_phoenix__DOT__ps2_clk_i = VL_RAND_RESET_I(1);
    vlSelf->pcxt_phoenix__DOT__ps2_data_i = VL_RAND_RESET_I(1);
    vlSelf->pcxt_phoenix__DOT__ps2_clk_low = VL_RAND_RESET_I(1);
    vlSelf->pcxt_phoenix__DOT__ps2_data_low = VL_RAND_RESET_I(1);
    vlSelf->pcxt_phoenix__DOT__joy = VL_RAND_RESET_I(6);
    vlSelf->pcxt_phoenix__DOT__disk_btn = VL_RAND_RESET_I(1);
    vlSelf->pcxt_phoenix__DOT__vid_r = VL_RAND_RESET_I(8);
    vlSelf->pcxt_phoenix__DOT__vid_g = VL_RAND_RESET_I(8);
    vlSelf->pcxt_phoenix__DOT__vid_b = VL_RAND_RESET_I(8);
    vlSelf->pcxt_phoenix__DOT__vid_hsync_n = VL_RAND_RESET_I(1);
    vlSelf->pcxt_phoenix__DOT__vid_vsync_n = VL_RAND_RESET_I(1);
    vlSelf->pcxt_phoenix__DOT__vid_blank = VL_RAND_RESET_I(1);
    vlSelf->pcxt_phoenix__DOT__audio = VL_RAND_RESET_I(16);
    vlSelf->pcxt_phoenix__DOT__led = VL_RAND_RESET_I(1);
    vlSelf->pcxt_phoenix__DOT__CPU_DOUT = VL_RAND_RESET_I(16);
    vlSelf->pcxt_phoenix__DOT__PORT_ADDR = VL_RAND_RESET_I(16);
    vlSelf->pcxt_phoenix__DOT__DOUT = VL_RAND_RESET_I(32);
    vlSelf->pcxt_phoenix__DOT__ADDR = VL_RAND_RESET_I(21);
    vlSelf->pcxt_phoenix__DOT__RAM_WMASK = VL_RAND_RESET_I(4);
    vlSelf->pcxt_phoenix__DOT__IORQ = VL_RAND_RESET_I(1);
    vlSelf->pcxt_phoenix__DOT__MREQ = VL_RAND_RESET_I(1);
    vlSelf->pcxt_phoenix__DOT__WR = VL_RAND_RESET_I(1);
    vlSelf->pcxt_phoenix__DOT__WORD = VL_RAND_RESET_I(1);
    vlSelf->pcxt_phoenix__DOT__INTA = VL_RAND_RESET_I(1);
    vlSelf->pcxt_phoenix__DOT__LOCK = VL_RAND_RESET_I(1);
    vlSelf->pcxt_phoenix__DOT__HALT = VL_RAND_RESET_I(1);
    vlSelf->pcxt_phoenix__DOT__CPU_CE = VL_RAND_RESET_I(1);
    vlSelf->pcxt_phoenix__DOT__CE_186 = VL_RAND_RESET_I(1);
    vlSelf->pcxt_phoenix__DOT__PIC_IVECT = VL_RAND_RESET_I(8);
    vlSelf->pcxt_phoenix__DOT__INT = VL_RAND_RESET_I(1);
    vlSelf->pcxt_phoenix__DOT__PORT_IN = VL_RAND_RESET_I(16);
    vlSelf->pcxt_phoenix__DOT__CPU_DIN = VL_RAND_RESET_I(32);
    vlSelf->pcxt_phoenix__DOT__CE = VL_RAND_RESET_I(1);
    vlSelf->pcxt_phoenix__DOT__rstcount = VL_RAND_RESET_I(5);
    vlSelf->pcxt_phoenix__DOT__nmi = VL_RAND_RESET_I(1);
    vlSelf->pcxt_phoenix__DOT__cpu_rst = VL_RAND_RESET_I(1);
    vlSelf->pcxt_phoenix__DOT____Vcellinp__cpu_unit__INPORT = VL_RAND_RESET_I(16);
    vlSelf->pcxt_phoenix__DOT__io_wr = VL_RAND_RESET_I(1);
    vlSelf->pcxt_phoenix__DOT__io_rd = VL_RAND_RESET_I(1);
    vlSelf->pcxt_phoenix__DOT__A = VL_RAND_RESET_I(20);
    vlSelf->pcxt_phoenix__DOT__a_ram = VL_RAND_RESET_I(1);
    vlSelf->pcxt_phoenix__DOT__a_vid = VL_RAND_RESET_I(1);
    vlSelf->pcxt_phoenix__DOT__a_bios = VL_RAND_RESET_I(1);
    vlSelf->pcxt_phoenix__DOT__vid_phys = VL_RAND_RESET_I(17);
    vlSelf->pcxt_phoenix__DOT__thr_cnt = VL_RAND_RESET_I(6);
    vlSelf->pcxt_phoenix__DOT__speed = VL_RAND_RESET_I(2);
    vlSelf->pcxt_phoenix__DOT__thr_div = VL_RAND_RESET_I(6);
    vlSelf->pcxt_phoenix__DOT__thr_ok = VL_RAND_RESET_I(1);
    vlSelf->pcxt_phoenix__DOT__spi_busy = VL_RAND_RESET_I(1);
    vlSelf->pcxt_phoenix__DOT__sd_port = VL_RAND_RESET_I(1);
    vlSelf->pcxt_phoenix__DOT__sd_port2 = VL_RAND_RESET_I(1);
    vlSelf->pcxt_phoenix__DOT__adlib_port = VL_RAND_RESET_I(1);
    vlSelf->pcxt_phoenix__DOT__io_wait = VL_RAND_RESET_I(6);
    vlSelf->pcxt_phoenix__DOT__io_stall = VL_RAND_RESET_I(1);
    vlSelf->pcxt_phoenix__DOT__u_state = VL_RAND_RESET_I(2);
    vlSelf->pcxt_phoenix__DOT__unc = VL_RAND_RESET_I(1);
    vlSelf->pcxt_phoenix__DOT__pre_ok = VL_RAND_RESET_I(1);
    vlSelf->pcxt_phoenix__DOT__cache_ce = VL_RAND_RESET_I(1);
    vlSelf->pcxt_phoenix__DOT__cache_dout = VL_RAND_RESET_I(32);
    vlSelf->pcxt_phoenix__DOT__dsrc = VL_RAND_RESET_I(2);
    vlSelf->pcxt_phoenix__DOT__c_req = VL_RAND_RESET_I(1);
    vlSelf->pcxt_phoenix__DOT__c_ack = VL_RAND_RESET_I(1);
    vlSelf->pcxt_phoenix__DOT__c_flush = VL_RAND_RESET_I(1);
    vlSelf->pcxt_phoenix__DOT__c_flush_line = VL_RAND_RESET_I(11);
    vlSelf->pcxt_phoenix__DOT__c_fill_line = VL_RAND_RESET_I(11);
    vlSelf->pcxt_phoenix__DOT__c_blk = VL_RAND_RESET_I(3);
    vlSelf->pcxt_phoenix__DOT__ca_addr = VL_RAND_RESET_I(11);
    vlSelf->pcxt_phoenix__DOT__ca_we = VL_RAND_RESET_I(1);
    vlSelf->pcxt_phoenix__DOT__ca_din = VL_RAND_RESET_I(8);
    vlSelf->pcxt_phoenix__DOT__ca_dout = VL_RAND_RESET_I(8);
    vlSelf->pcxt_phoenix__DOT____Vcellinp__cache__mreq = VL_RAND_RESET_I(1);
    vlSelf->pcxt_phoenix__DOT__u_req = VL_RAND_RESET_I(1);
    vlSelf->pcxt_phoenix__DOT__u_ack = VL_RAND_RESET_I(1);
    vlSelf->pcxt_phoenix__DOT__u_addr = VL_RAND_RESET_I(17);
    vlSelf->pcxt_phoenix__DOT__u_wmask = VL_RAND_RESET_I(4);
    vlSelf->pcxt_phoenix__DOT__u_wdata = VL_RAND_RESET_I(32);
    vlSelf->pcxt_phoenix__DOT__u_rdata = VL_RAND_RESET_I(32);
    vlSelf->pcxt_phoenix__DOT__u_data = VL_RAND_RESET_I(32);
    vlSelf->pcxt_phoenix__DOT__u_ack_s = VL_RAND_RESET_I(3);
    vlSelf->pcxt_phoenix__DOT__v_req = VL_RAND_RESET_I(1);
    vlSelf->pcxt_phoenix__DOT__v_ack = VL_RAND_RESET_I(1);
    vlSelf->pcxt_phoenix__DOT__v_half = VL_RAND_RESET_I(1);
    vlSelf->pcxt_phoenix__DOT__v_base = VL_RAND_RESET_I(19);
    vlSelf->pcxt_phoenix__DOT__v_off = VL_RAND_RESET_I(16);
    vlSelf->pcxt_phoenix__DOT__v_mask = VL_RAND_RESET_I(16);
    vlSelf->pcxt_phoenix__DOT__v_len = VL_RAND_RESET_I(10);
    vlSelf->pcxt_phoenix__DOT__lb_addr = VL_RAND_RESET_I(10);
    vlSelf->pcxt_phoenix__DOT__lb_we = VL_RAND_RESET_I(1);
    vlSelf->pcxt_phoenix__DOT__lb_din = VL_RAND_RESET_I(8);
    for (int __Vi0 = 0; __Vi0 < 8192; ++__Vi0) {
        vlSelf->pcxt_phoenix__DOT__bios0[__Vi0] = VL_RAND_RESET_I(8);
    }
    for (int __Vi0 = 0; __Vi0 < 8192; ++__Vi0) {
        vlSelf->pcxt_phoenix__DOT__bios1[__Vi0] = VL_RAND_RESET_I(8);
    }
    for (int __Vi0 = 0; __Vi0 < 8192; ++__Vi0) {
        vlSelf->pcxt_phoenix__DOT__bios2[__Vi0] = VL_RAND_RESET_I(8);
    }
    for (int __Vi0 = 0; __Vi0 < 8192; ++__Vi0) {
        vlSelf->pcxt_phoenix__DOT__bios3[__Vi0] = VL_RAND_RESET_I(8);
    }
    vlSelf->pcxt_phoenix__DOT__bios_q = VL_RAND_RESET_I(32);
    vlSelf->pcxt_phoenix__DOT__bios_en = VL_RAND_RESET_I(1);
    vlSelf->pcxt_phoenix__DOT__bios_a = VL_RAND_RESET_I(13);
    vlSelf->pcxt_phoenix__DOT__TIMER_OE = VL_RAND_RESET_I(1);
    vlSelf->pcxt_phoenix__DOT__SPEAKER_OE = VL_RAND_RESET_I(1);
    vlSelf->pcxt_phoenix__DOT__SPEED_OE = VL_RAND_RESET_I(1);
    vlSelf->pcxt_phoenix__DOT__MEMSIZE_OE = VL_RAND_RESET_I(1);
    vlSelf->pcxt_phoenix__DOT__RTC_OE = VL_RAND_RESET_I(1);
    vlSelf->pcxt_phoenix__DOT__PIC_OE = VL_RAND_RESET_I(1);
    vlSelf->pcxt_phoenix__DOT__KB_OE = VL_RAND_RESET_I(1);
    vlSelf->pcxt_phoenix__DOT__TIMER_DOUT = VL_RAND_RESET_I(8);
    vlSelf->pcxt_phoenix__DOT__KB_DOUT = VL_RAND_RESET_I(8);
    vlSelf->pcxt_phoenix__DOT__PIC_DOUT = VL_RAND_RESET_I(8);
    vlSelf->pcxt_phoenix__DOT__opl2_dout = VL_RAND_RESET_I(8);
    vlSelf->pcxt_phoenix__DOT__vid_sel = VL_RAND_RESET_I(1);
    vlSelf->pcxt_phoenix__DOT__vid_dout = VL_RAND_RESET_I(8);
    vlSelf->pcxt_phoenix__DOT__sd_rx = VL_RAND_RESET_I(8);
    vlSelf->pcxt_phoenix__DOT__speaker_on = VL_RAND_RESET_I(2);
    vlSelf->pcxt_phoenix__DOT__timer_spk = VL_RAND_RESET_I(1);
    vlSelf->pcxt_phoenix__DOT__timer_int = VL_RAND_RESET_I(1);
    vlSelf->pcxt_phoenix__DOT__refresh_cnt = VL_RAND_RESET_I(9);
    vlSelf->pcxt_phoenix__DOT__refresh = VL_RAND_RESET_I(1);
    vlSelf->pcxt_phoenix__DOT__I_KB = VL_RAND_RESET_I(1);
    vlSelf->pcxt_phoenix__DOT__I_MOUSE = VL_RAND_RESET_I(1);
    vlSelf->pcxt_phoenix__DOT__KB_RST = VL_RAND_RESET_I(1);
    vlSelf->pcxt_phoenix__DOT__kbd_mreset = VL_RAND_RESET_I(1);
    vlSelf->pcxt_phoenix__DOT__kbd_creset = VL_RAND_RESET_I(1);
    vlSelf->pcxt_phoenix__DOT__nmi_button = VL_RAND_RESET_I(1);
    vlSelf->pcxt_phoenix__DOT__mono_sw = VL_RAND_RESET_I(2);
    vlSelf->pcxt_phoenix__DOT__speed_sw = VL_RAND_RESET_I(2);
    vlSelf->pcxt_phoenix__DOT____Vcellinp__kbc__cpu_speed_io = VL_RAND_RESET_I(1);
    vlSelf->pcxt_phoenix__DOT____Vcellinp__kbc__CS = VL_RAND_RESET_I(1);
    vlSelf->pcxt_phoenix__DOT__disk_s = VL_RAND_RESET_I(3);
    vlSelf->pcxt_phoenix__DOT__nmi_cnt = VL_RAND_RESET_I(10);
    vlSelf->pcxt_phoenix__DOT__sys_reset = VL_RAND_RESET_I(1);
    vlSelf->pcxt_phoenix__DOT__rtc_div = VL_RAND_RESET_I(5);
    vlSelf->pcxt_phoenix__DOT__rtc = VL_RAND_RESET_I(16);
    vlSelf->pcxt_phoenix__DOT__rtc_set = VL_RAND_RESET_I(16);
    vlSelf->pcxt_phoenix__DOT__rtc_end = VL_RAND_RESET_I(1);
    vlSelf->pcxt_phoenix__DOT____Vcellinp__pic__I = VL_RAND_RESET_I(5);
    vlSelf->pcxt_phoenix__DOT____Vcellinp__pic__IACK = VL_RAND_RESET_I(1);
    vlSelf->pcxt_phoenix__DOT____Vcellinp__pic__CS = VL_RAND_RESET_I(1);
    vlSelf->pcxt_phoenix__DOT____Vcellinp__pit__CS = VL_RAND_RESET_I(1);
    vlSelf->pcxt_phoenix__DOT__sd_fast = VL_RAND_RESET_I(1);
    vlSelf->pcxt_phoenix__DOT__sd_tx = VL_RAND_RESET_I(8);
    vlSelf->pcxt_phoenix__DOT__sd_bits = VL_RAND_RESET_I(4);
    vlSelf->pcxt_phoenix__DOT__sd_div = VL_RAND_RESET_I(6);
    vlSelf->pcxt_phoenix__DOT__sd_phase = VL_RAND_RESET_I(1);
    vlSelf->pcxt_phoenix__DOT__opl_acc = VL_RAND_RESET_I(24);
    vlSelf->pcxt_phoenix__DOT__opl_cen = VL_RAND_RESET_I(1);
    vlSelf->pcxt_phoenix__DOT__opl_wr = VL_RAND_RESET_I(1);
    vlSelf->pcxt_phoenix__DOT__opl_a = VL_RAND_RESET_I(1);
    vlSelf->pcxt_phoenix__DOT__opl_d = VL_RAND_RESET_I(8);
    vlSelf->pcxt_phoenix__DOT__opl_snd = VL_RAND_RESET_I(16);
    vlSelf->pcxt_phoenix__DOT__spk = VL_RAND_RESET_I(18);
    vlSelf->pcxt_phoenix__DOT__spk_mix = VL_RAND_RESET_I(18);
    vlSelf->pcxt_phoenix__DOT__mix = VL_RAND_RESET_I(18);
    vlSelf->pcxt_phoenix__DOT__mix8 = VL_RAND_RESET_I(28);
    vlSelf->pcxt_phoenix__DOT__lp1 = VL_RAND_RESET_I(28);
    vlSelf->pcxt_phoenix__DOT__lp2 = VL_RAND_RESET_I(28);
    vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__INPORT = VL_RAND_RESET_I(16);
    vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__DIN = VL_RAND_RESET_I(32);
    vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__CPU_DOUT = VL_RAND_RESET_I(16);
    vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__DOUT = VL_RAND_RESET_I(32);
    vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__ADDR = VL_RAND_RESET_I(21);
    vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__WMASK = VL_RAND_RESET_I(4);
    vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__PORT_ADDR = VL_RAND_RESET_I(16);
    vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__CLK = VL_RAND_RESET_I(1);
    vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__CE = VL_RAND_RESET_I(1);
    vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__CPU_CE = VL_RAND_RESET_I(1);
    vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__CE_186 = VL_RAND_RESET_I(1);
    vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__INTR = VL_RAND_RESET_I(1);
    vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__NMI = VL_RAND_RESET_I(1);
    vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__RST = VL_RAND_RESET_I(1);
    vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__INTA = VL_RAND_RESET_I(1);
    vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__LOCK = VL_RAND_RESET_I(1);
    vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__HALT = VL_RAND_RESET_I(1);
    vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__MREQ = VL_RAND_RESET_I(1);
    vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__IORQ = VL_RAND_RESET_I(1);
    vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__WR = VL_RAND_RESET_I(1);
    vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__WORD = VL_RAND_RESET_I(1);
    vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__FASTIO = VL_RAND_RESET_I(1);
    vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__CPU_DIN = VL_RAND_RESET_I(16);
    vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__CPU_WDATA = VL_RAND_RESET_I(16);
    vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__CPU_IADDR = VL_RAND_RESET_I(21);
    vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__CPU_ADDR = VL_RAND_RESET_I(21);
    vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__CPU_INSTR = VL_RAND_RESET_Q(48);
    vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__CPU_MREQ = VL_RAND_RESET_I(1);
    vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__IFETCH = VL_RAND_RESET_I(1);
    vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__FLUSH = VL_RAND_RESET_I(1);
    vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__ISIZE = VL_RAND_RESET_I(3);
    vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT____Vcellinp__cpu__DIN = VL_RAND_RESET_I(16);
    vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__ADDR = VL_RAND_RESET_I(21);
    vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__PORT_ADDR = VL_RAND_RESET_I(16);
    vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__DIN = VL_RAND_RESET_I(16);
    vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__DOUT = VL_RAND_RESET_I(16);
    vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__POUT = VL_RAND_RESET_I(16);
    vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__CLK = VL_RAND_RESET_I(1);
    vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__CE = VL_RAND_RESET_I(1);
    vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__INTR = VL_RAND_RESET_I(1);
    vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__NMI = VL_RAND_RESET_I(1);
    vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__RST = VL_RAND_RESET_I(1);
    vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__MREQ = VL_RAND_RESET_I(1);
    vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__IORQ = VL_RAND_RESET_I(1);
    vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__INTA = VL_RAND_RESET_I(1);
    vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__WR = VL_RAND_RESET_I(1);
    vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__WORD = VL_RAND_RESET_I(1);
    vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__LOCK = VL_RAND_RESET_I(1);
    vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__IADDR = VL_RAND_RESET_I(21);
    vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__INSTR = VL_RAND_RESET_Q(48);
    vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__IFETCH = VL_RAND_RESET_I(1);
    vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__FLUSH = VL_RAND_RESET_I(1);
    vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__ISIZE = VL_RAND_RESET_I(3);
    vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__HALT = VL_RAND_RESET_I(1);
    vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__RA = VL_RAND_RESET_I(16);
    vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__RB = VL_RAND_RESET_I(16);
    vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__TMP16 = VL_RAND_RESET_I(16);
    vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__SP = VL_RAND_RESET_I(16);
    vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__IP = VL_RAND_RESET_I(16);
    vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__AX = VL_RAND_RESET_I(16);
    vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__BX = VL_RAND_RESET_I(16);
    vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__BP = VL_RAND_RESET_I(16);
    vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__SI = VL_RAND_RESET_I(16);
    vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__DI = VL_RAND_RESET_I(16);
    vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__DX = VL_RAND_RESET_I(16);
    vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__FLAGS = VL_RAND_RESET_I(16);
    vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__FIN = VL_RAND_RESET_I(16);
    vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__ALUOUT = VL_RAND_RESET_I(16);
    vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__ALUOUTA = VL_RAND_RESET_I(16);
    vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__AIMM1 = VL_RAND_RESET_I(16);
    vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__DIMM1 = VL_RAND_RESET_I(16);
    vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__RS = VL_RAND_RESET_I(16);
    vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__ADDR16 = VL_RAND_RESET_I(16);
    vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__CS = VL_RAND_RESET_I(16);
    vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__ALUCONT = VL_RAND_RESET_I(1);
    vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__NULLSHIFT = VL_RAND_RESET_I(1);
    vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__CXZ = VL_RAND_RESET_I(2);
    vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__COUT = VL_RAND_RESET_I(1);
    vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__DIVEXC = VL_RAND_RESET_I(1);
    for (int __Vi0 = 0; __Vi0 < 6; ++__Vi0) {
        vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__FETCH[__Vi0] = VL_RAND_RESET_I(8);
    }
    vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__STAGE = VL_RAND_RESET_I(7);
    vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__CPUStatus = VL_RAND_RESET_I(6);
    vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__TZF = VL_RAND_RESET_I(1);
    vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__TLF = VL_RAND_RESET_I(1);
    vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__SRST = VL_RAND_RESET_I(1);
    vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__SNMI = VL_RAND_RESET_I(1);
    vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__FNMI = VL_RAND_RESET_I(1);
    vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__SINTR = VL_RAND_RESET_I(1);
    vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__CRTIP = VL_RAND_RESET_I(16);
    vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__DIVQSGN = VL_RAND_RESET_I(1);
    vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__RDIVEXC = VL_RAND_RESET_I(1);
    vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__RASEL = VL_RAND_RESET_I(3);
    vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__RBSEL = VL_RAND_RESET_I(3);
    vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__BASEL = VL_RAND_RESET_I(1);
    vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__BBSEL = VL_RAND_RESET_I(2);
    vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__RSSEL = VL_RAND_RESET_I(2);
    vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__WE = VL_RAND_RESET_I(5);
    vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__ALUOP = VL_RAND_RESET_I(5);
    vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__EAC = VL_RAND_RESET_I(4);
    vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__DISEL = VL_RAND_RESET_I(2);
    vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__ISEL = VL_RAND_RESET_I(2);
    vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__ASEL = VL_RAND_RESET_I(1);
    vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__AEXT = VL_RAND_RESET_I(1);
    vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__DEXT = VL_RAND_RESET_I(1);
    vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__DOSEL = VL_RAND_RESET_I(2);
    vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__IPWSEL = VL_RAND_RESET_I(1);
    vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__status = VL_RAND_RESET_I(6);
    vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__NOBP = VL_RAND_RESET_I(1);
    vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__ALUSTAGE = VL_RAND_RESET_I(1);
    vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__DIVSTAGE = VL_RAND_RESET_I(1);
    vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__DISP16 = VL_RAND_RESET_I(1);
    vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__DECCX = VL_RAND_RESET_I(1);
    vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__IRQ = VL_RAND_RESET_I(1);
    vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__IRQL = VL_RAND_RESET_I(3);
    vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__REPINT = VL_RAND_RESET_I(1);
    vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__ICODE1 = VL_RAND_RESET_I(6);
    vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__NULLSEG = VL_RAND_RESET_I(1);
    vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__DIVOP = VL_RAND_RESET_I(1);
    vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__DIVIRQ = VL_RAND_RESET_I(1);
    vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__AAMIRQ = VL_RAND_RESET_I(1);
    vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__RCOUT = VL_RAND_RESET_I(1);
    vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__FFLUSH_REQ = VL_RAND_RESET_I(1);
    vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__FFLUSH = VL_RAND_RESET_I(1);
    vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__IPADD = VL_RAND_RESET_I(16);
    vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__IPIN = VL_RAND_RESET_I(16);
    vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__MOD = VL_RAND_RESET_I(2);
    vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__REG = VL_RAND_RESET_I(3);
    vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__RM = VL_RAND_RESET_I(3);
    vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__USEBP = VL_RAND_RESET_I(1);
    vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__POP = VL_RAND_RESET_I(1);
    vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__ADDR16_SP = VL_RAND_RESET_I(16);
    vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__WBIT = VL_RAND_RESET_I(2);
    vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__ISELS = VL_RAND_RESET_I(2);
    vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__ISIZES = VL_RAND_RESET_I(3);
    vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__ISIZEW = VL_RAND_RESET_I(3);
    vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__ISIZEI = VL_RAND_RESET_I(3);
    vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__PUSH_SP = VL_RAND_RESET_I(1);
    vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__WRBIT = VL_RAND_RESET_I(2);
    vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__RCXZ = VL_RAND_RESET_I(1);
    vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__NRORCXLE1 = VL_RAND_RESET_I(1);
    vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__JMPC = VL_RAND_RESET_I(8);
    vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__LOOPC = VL_RAND_RESET_I(4);
    vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__IDIV = VL_RAND_RESET_I(1);
    vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__DIVRSGN = VL_RAND_RESET_I(1);
    vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__DIVSGN = VL_RAND_RESET_I(1);
    vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__DIVEND = VL_RAND_RESET_I(1);
    vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__DIVC = VL_RAND_RESET_I(1);
    vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__QSGN = VL_RAND_RESET_I(1);
    vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__SAMPLEINT = VL_RAND_RESET_I(1);
    vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__NMIACK = VL_RAND_RESET_I(1);
    vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__INTRACK = VL_RAND_RESET_I(1);
    vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__IACK = VL_RAND_RESET_I(1);
    vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__CMPS = VL_RAND_RESET_I(1);
    vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__SCAS = VL_RAND_RESET_I(1);
    vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT____Vcellinp__REGS__WORD = VL_RAND_RESET_I(1);
    vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT____Vcellinp__REGS__DIMM = VL_RAND_RESET_I(16);
    vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT____Vcellinp__ALU16__FETCH23 = VL_RAND_RESET_I(16);
    vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT____Vcellinp__ALU16__RB = VL_RAND_RESET_I(16);
    vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT____Vcellinp__ALU16__RA = VL_RAND_RESET_I(16);
    vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__REGS__DOT__RASEL = VL_RAND_RESET_I(3);
    vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__REGS__DOT__RBSEL = VL_RAND_RESET_I(3);
    vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__REGS__DOT__BASEL = VL_RAND_RESET_I(1);
    vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__REGS__DOT__BBSEL = VL_RAND_RESET_I(2);
    vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__REGS__DOT__RSSEL = VL_RAND_RESET_I(2);
    vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__REGS__DOT__DIN = VL_RAND_RESET_I(16);
    vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__REGS__DOT__ALUOUT = VL_RAND_RESET_I(16);
    vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__REGS__DOT__ADDR16 = VL_RAND_RESET_I(16);
    vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__REGS__DOT__DIMM = VL_RAND_RESET_I(16);
    vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__REGS__DOT__WE = VL_RAND_RESET_I(5);
    vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__REGS__DOT__IFETCH = VL_RAND_RESET_I(1);
    vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__REGS__DOT__FIN = VL_RAND_RESET_I(16);
    vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__REGS__DOT__DISEL = VL_RAND_RESET_I(2);
    vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__REGS__DOT__IPIN = VL_RAND_RESET_I(16);
    vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__REGS__DOT__WORD = VL_RAND_RESET_I(1);
    vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__REGS__DOT__INCSP = VL_RAND_RESET_I(1);
    vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__REGS__DOT__DECCX = VL_RAND_RESET_I(1);
    vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__REGS__DOT__DIVOP = VL_RAND_RESET_I(1);
    vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__REGS__DOT__DIVEND = VL_RAND_RESET_I(1);
    vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__REGS__DOT__DIVC = VL_RAND_RESET_I(1);
    vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__REGS__DOT__DIVSGN = VL_RAND_RESET_I(1);
    vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__REGS__DOT__CXZ = VL_RAND_RESET_I(2);
    vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__REGS__DOT__FOUT = VL_RAND_RESET_I(16);
    vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__REGS__DOT__RA = VL_RAND_RESET_I(16);
    vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__REGS__DOT__RB = VL_RAND_RESET_I(16);
    vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__REGS__DOT__TMP16 = VL_RAND_RESET_I(16);
    vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__REGS__DOT__SP = VL_RAND_RESET_I(16);
    vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__REGS__DOT__IP = VL_RAND_RESET_I(16);
    vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__REGS__DOT__AX = VL_RAND_RESET_I(16);
    vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__REGS__DOT__BX = VL_RAND_RESET_I(16);
    vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__REGS__DOT__BP = VL_RAND_RESET_I(16);
    vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__REGS__DOT__SI = VL_RAND_RESET_I(16);
    vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__REGS__DOT__DI = VL_RAND_RESET_I(16);
    vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__REGS__DOT__RS = VL_RAND_RESET_I(16);
    vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__REGS__DOT__CS = VL_RAND_RESET_I(16);
    vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__REGS__DOT__DX = VL_RAND_RESET_I(16);
    vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__REGS__DOT__DIVEXC = VL_RAND_RESET_I(1);
    vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__REGS__DOT__CLK = VL_RAND_RESET_I(1);
    vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__REGS__DOT__CLKEN = VL_RAND_RESET_I(1);
    vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__REGS__DOT__CX = VL_RAND_RESET_I(16);
    for (int __Vi0 = 0; __Vi0 < 4; ++__Vi0) {
        vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__REGS__DOT__SREG[__Vi0] = VL_RAND_RESET_I(16);
    }
    vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__REGS__DOT__FLG = VL_RAND_RESET_I(9);
    vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__REGS__DOT__REG_ASEL = VL_RAND_RESET_I(16);
    vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__REGS__DOT__REG_BSEL = VL_RAND_RESET_I(16);
    vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__REGS__DOT__RW = VL_RAND_RESET_I(16);
    vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__REGS__DOT__ASEL = VL_RAND_RESET_I(3);
    vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__REGS__DOT__BSEL = VL_RAND_RESET_I(3);
    vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__REGS__DOT__RWHI = VL_RAND_RESET_I(8);
    vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__REGS__DOT__RWDL = VL_RAND_RESET_I(9);
    vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__REGS__DOT__RWDH = VL_RAND_RESET_I(9);
    vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__REGS__DOT__RWAH = VL_RAND_RESET_I(9);
    vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__REGS__DOT__FASTDIN = VL_RAND_RESET_I(1);
    vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__REGS__DOT__FDRW = VL_RAND_RESET_I(16);
    vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__REGS__DOT__FASTDINH = VL_RAND_RESET_I(8);
    vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__REGS__DOT__CXM1 = VL_RAND_RESET_I(16);
    vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__REGS__DOT__RA1 = VL_RAND_RESET_I(16);
    vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__REGS__DOT____VdfgTmp_h3fbe53ad__0 = 0;
    vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__ALU16__DOT__RA = VL_RAND_RESET_I(16);
    vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__ALU16__DOT__RB = VL_RAND_RESET_I(16);
    vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__ALU16__DOT__TMP16 = VL_RAND_RESET_I(16);
    vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__ALU16__DOT__FETCH23 = VL_RAND_RESET_I(16);
    vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__ALU16__DOT__FIN = VL_RAND_RESET_I(16);
    vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__ALU16__DOT__ALUOP = VL_RAND_RESET_I(5);
    vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__ALU16__DOT__EXOP = VL_RAND_RESET_I(3);
    vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__ALU16__DOT__FLAGOP = VL_RAND_RESET_I(4);
    vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__ALU16__DOT__WORD = VL_RAND_RESET_I(1);
    vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__ALU16__DOT__INC2 = VL_RAND_RESET_I(1);
    vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__ALU16__DOT__FOUT = VL_RAND_RESET_I(16);
    vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__ALU16__DOT__ALUOUT = VL_RAND_RESET_I(16);
    vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__ALU16__DOT__ALUOUTA = VL_RAND_RESET_I(16);
    vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__ALU16__DOT__ALUCONT = VL_RAND_RESET_I(1);
    vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__ALU16__DOT__NULLSHIFT = VL_RAND_RESET_I(1);
    vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__ALU16__DOT__COUT = VL_RAND_RESET_I(1);
    vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__ALU16__DOT__STAGE = VL_RAND_RESET_I(3);
    vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__ALU16__DOT__CLK = VL_RAND_RESET_I(1);
    vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__ALU16__DOT__CPLOP2 = VL_RAND_RESET_I(1);
    vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__ALU16__DOT__SUMOP1 = VL_RAND_RESET_I(16);
    vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__ALU16__DOT__SUMOP21 = VL_RAND_RESET_I(16);
    vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__ALU16__DOT__SUMOP2 = VL_RAND_RESET_I(16);
    vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__ALU16__DOT__SCIN1 = VL_RAND_RESET_I(1);
    vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__ALU16__DOT__SCIN = VL_RAND_RESET_I(1);
    vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__ALU16__DOT__SC16OUT = VL_RAND_RESET_I(1);
    vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__ALU16__DOT__SC8OUT = VL_RAND_RESET_I(1);
    vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__ALU16__DOT__AF = VL_RAND_RESET_I(1);
    vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__ALU16__DOT__SUMOUT = VL_RAND_RESET_I(16);
    vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__ALU16__DOT__parity = VL_RAND_RESET_I(1);
    vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__ALU16__DOT__zero8 = VL_RAND_RESET_I(1);
    vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__ALU16__DOT__zero = VL_RAND_RESET_I(1);
    vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__ALU16__DOT__overflow8 = VL_RAND_RESET_I(1);
    vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__ALU16__DOT__overflow = VL_RAND_RESET_I(1);
    vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__ALU16__DOT__LONIBBLE = VL_RAND_RESET_I(1);
    vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__ALU16__DOT__HINIBBLE = VL_RAND_RESET_I(1);
    vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__ALU16__DOT__SHNOPT = VL_RAND_RESET_I(5);
    vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__ALU16__DOT__SHN = VL_RAND_RESET_I(5);
    vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__ALU16__DOT__COUNT = VL_RAND_RESET_I(3);
    vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__ALU16__DOT__SCOUNT = VL_RAND_RESET_I(3);
    vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__ALU16__DOT__SHEX = VL_RAND_RESET_I(8);
    vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__ALU16__DOT__SHBAR = VL_RAND_RESET_I(18);
    vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__ALU16__DOT__MULOP1 = VL_RAND_RESET_I(17);
    vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__ALU16__DOT__MULOP2 = VL_RAND_RESET_I(17);
    vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__ALU16__DOT__MUL = VL_RAND_RESET_I(32);
    vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__ALU16__DOT____VdfgTmp_h53ae2910__0 = 0;
    vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__ALU16__DOT____VdfgTmp_h6f0bd2de__0 = 0;
    vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__ALU16__DOT____VdfgTmp_h6f2ab3dd__0 = 0;
    vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__ALU16__DOT____VdfgTmp_h52345973__0 = 0;
    vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__ALU16__DOT____VdfgTmp_h5fc1ea77__0 = 0;
    vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__ALU16__DOT____VdfgTmp_h0406d4ba__0 = 0;
    vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__ALU16__DOT____VdfgTmp_hb95a96fc__0 = 0;
    vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__EA__DOT__SP = VL_RAND_RESET_I(16);
    vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__EA__DOT__BX = VL_RAND_RESET_I(16);
    vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__EA__DOT__BP = VL_RAND_RESET_I(16);
    vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__EA__DOT__SI = VL_RAND_RESET_I(16);
    vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__EA__DOT__DI = VL_RAND_RESET_I(16);
    vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__EA__DOT__TMP16 = VL_RAND_RESET_I(16);
    vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__EA__DOT__AL = VL_RAND_RESET_I(8);
    vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__EA__DOT__AIMM = VL_RAND_RESET_I(16);
    vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__EA__DOT__EAC = VL_RAND_RESET_I(4);
    vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__EA__DOT__ADDR16 = VL_RAND_RESET_I(16);
    vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__EA__DOT__OP1 = VL_RAND_RESET_I(16);
    vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__EA__DOT__OP2 = VL_RAND_RESET_I(16);
    vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__EA__DOT__OP3 = VL_RAND_RESET_I(16);
    vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__BIU__DOT__CLK = VL_RAND_RESET_I(1);
    vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__BIU__DOT__INSTR = VL_RAND_RESET_Q(48);
    vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__BIU__DOT__ISIZE = VL_RAND_RESET_I(3);
    vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__BIU__DOT__IFETCH = VL_RAND_RESET_I(1);
    vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__BIU__DOT__FLUSH = VL_RAND_RESET_I(1);
    vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__BIU__DOT__MREQ = VL_RAND_RESET_I(1);
    vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__BIU__DOT__WR = VL_RAND_RESET_I(1);
    vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__BIU__DOT__WORD = VL_RAND_RESET_I(1);
    vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__BIU__DOT__ADDR = VL_RAND_RESET_I(21);
    vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__BIU__DOT__IADDR = VL_RAND_RESET_I(21);
    vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__BIU__DOT__CE186 = VL_RAND_RESET_I(1);
    vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__BIU__DOT__RAM_DIN = VL_RAND_RESET_I(32);
    vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__BIU__DOT__RAM_DOUT = VL_RAND_RESET_I(32);
    vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__BIU__DOT__RAM_ADDR = VL_RAND_RESET_I(19);
    vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__BIU__DOT__RAM_MREQ = VL_RAND_RESET_I(1);
    vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__BIU__DOT__RAM_WMASK = VL_RAND_RESET_I(4);
    vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__BIU__DOT__DOUT = VL_RAND_RESET_I(16);
    vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__BIU__DOT__DIN = VL_RAND_RESET_I(16);
    vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__BIU__DOT__CE = VL_RAND_RESET_I(1);
    vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__BIU__DOT__data_bound = VL_RAND_RESET_I(1);
    vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__BIU__DOT__WSEL = VL_RAND_RESET_I(2);
    vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__BIU__DOT__RAM_RD = VL_RAND_RESET_I(1);
    vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__BIU__DOT__RAM_WR = VL_RAND_RESET_I(1);
    vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__BIU__DOT__IORQ = VL_RAND_RESET_I(1);
    vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__BIU__DOT__FASTIO = VL_RAND_RESET_I(1);
    for (int __Vi0 = 0; __Vi0 < 4; ++__Vi0) {
        vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__BIU__DOT__queue[__Vi0] = VL_RAND_RESET_I(32);
    }
    vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__BIU__DOT__STATE = VL_RAND_RESET_I(2);
    vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__BIU__DOT__OLDSTATE = VL_RAND_RESET_I(1);
    vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__BIU__DOT__qpos = VL_RAND_RESET_I(4);
    vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__BIU__DOT__qsize = VL_RAND_RESET_I(5);
    vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__BIU__DOT__rpos = VL_RAND_RESET_I(2);
    vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__BIU__DOT__piaddr = VL_RAND_RESET_I(19);
    vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__BIU__DOT__exdata = VL_RAND_RESET_I(8);
    vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__BIU__DOT__rdi = VL_RAND_RESET_I(1);
    vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__BIU__DOT__NEXTSTATE = VL_RAND_RESET_I(2);
    vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__BIU__DOT__sflush = VL_RAND_RESET_I(1);
    vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__BIU__DOT__newqsize = VL_RAND_RESET_I(5);
    vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__BIU__DOT__qnofull = VL_RAND_RESET_I(1);
    vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__BIU__DOT__iread = VL_RAND_RESET_I(1);
    vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__BIU__DOT__nqpos = VL_RAND_RESET_I(4);
    vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__BIU__DOT__MIADDR = VL_RAND_RESET_I(19);
    vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__BIU__DOT__split = VL_RAND_RESET_I(1);
    vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__BIU__DOT__DSWAP = VL_RAND_RESET_I(16);
    vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__BIU__DOT__a1 = VL_RAND_RESET_I(2);
    vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__BIU__DOT__a2 = VL_RAND_RESET_I(2);
    vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__BIU__DOT__q1 = VL_RAND_RESET_I(32);
    vlSelf->pcxt_phoenix__DOT__cpu_unit__DOT__BIU__DOT__q2 = VL_RAND_RESET_I(8);
    vlSelf->pcxt_phoenix__DOT__cache__DOT__clk = VL_RAND_RESET_I(1);
    vlSelf->pcxt_phoenix__DOT__cache__DOT__addr = VL_RAND_RESET_I(21);
    vlSelf->pcxt_phoenix__DOT__cache__DOT__dout = VL_RAND_RESET_I(32);
    vlSelf->pcxt_phoenix__DOT__cache__DOT__din = VL_RAND_RESET_I(32);
    vlSelf->pcxt_phoenix__DOT__cache__DOT__mreq = VL_RAND_RESET_I(1);
    vlSelf->pcxt_phoenix__DOT__cache__DOT__wmask = VL_RAND_RESET_I(4);
    vlSelf->pcxt_phoenix__DOT__cache__DOT__ce = VL_RAND_RESET_I(1);
    vlSelf->pcxt_phoenix__DOT__cache__DOT__c_req = VL_RAND_RESET_I(1);
    vlSelf->pcxt_phoenix__DOT__cache__DOT__c_ack = VL_RAND_RESET_I(1);
    vlSelf->pcxt_phoenix__DOT__cache__DOT__c_flush = VL_RAND_RESET_I(1);
    vlSelf->pcxt_phoenix__DOT__cache__DOT__c_flush_line = VL_RAND_RESET_I(11);
    vlSelf->pcxt_phoenix__DOT__cache__DOT__c_fill_line = VL_RAND_RESET_I(11);
    vlSelf->pcxt_phoenix__DOT__cache__DOT__c_blk = VL_RAND_RESET_I(3);
    vlSelf->pcxt_phoenix__DOT__cache__DOT__mclk = VL_RAND_RESET_I(1);
    vlSelf->pcxt_phoenix__DOT__cache__DOT__ca_addr = VL_RAND_RESET_I(11);
    vlSelf->pcxt_phoenix__DOT__cache__DOT__ca_we = VL_RAND_RESET_I(1);
    vlSelf->pcxt_phoenix__DOT__cache__DOT__ca_din = VL_RAND_RESET_I(8);
    vlSelf->pcxt_phoenix__DOT__cache__DOT__ca_dout = VL_RAND_RESET_I(8);
    vlSelf->pcxt_phoenix__DOT__cache__DOT__fit = VL_RAND_RESET_I(8);
    vlSelf->pcxt_phoenix__DOT__cache__DOT__free = VL_RAND_RESET_I(8);
    vlSelf->pcxt_phoenix__DOT__cache__DOT__wr = VL_RAND_RESET_I(1);
    vlSelf->pcxt_phoenix__DOT__cache__DOT__cache0 = VL_RAND_RESET_I(17);
    vlSelf->pcxt_phoenix__DOT__cache__DOT__cache1 = VL_RAND_RESET_I(17);
    vlSelf->pcxt_phoenix__DOT__cache__DOT__cache2 = VL_RAND_RESET_I(17);
    vlSelf->pcxt_phoenix__DOT__cache__DOT__cache3 = VL_RAND_RESET_I(17);
    vlSelf->pcxt_phoenix__DOT__cache__DOT__cache4 = VL_RAND_RESET_I(17);
    vlSelf->pcxt_phoenix__DOT__cache__DOT__cache5 = VL_RAND_RESET_I(17);
    vlSelf->pcxt_phoenix__DOT__cache__DOT__cache6 = VL_RAND_RESET_I(17);
    vlSelf->pcxt_phoenix__DOT__cache__DOT__cache7 = VL_RAND_RESET_I(17);
    vlSelf->pcxt_phoenix__DOT__cache__DOT__dirty = VL_RAND_RESET_I(1);
    vlSelf->pcxt_phoenix__DOT__cache__DOT__busy = VL_RAND_RESET_I(1);
    vlSelf->pcxt_phoenix__DOT__cache__DOT__ack_s = VL_RAND_RESET_I(3);
    vlSelf->pcxt_phoenix__DOT__cache__DOT__ack = VL_RAND_RESET_I(1);
    vlSelf->pcxt_phoenix__DOT__cache__DOT__hit = VL_RAND_RESET_I(1);
    vlSelf->pcxt_phoenix__DOT__cache__DOT__st0 = VL_RAND_RESET_I(1);
    vlSelf->pcxt_phoenix__DOT__cache__DOT__blk = VL_RAND_RESET_I(3);
    vlSelf->pcxt_phoenix__DOT__cache__DOT__fblk = VL_RAND_RESET_I(3);
    vlSelf->pcxt_phoenix__DOT__cache__DOT__csblk = VL_RAND_RESET_I(3);
    vlSelf->pcxt_phoenix__DOT__cache__DOT__en_b = VL_RAND_RESET_I(1);
    vlSelf->pcxt_phoenix__DOT__cache__DOT____Vcellinp__ram__addrb = VL_RAND_RESET_I(9);
    vlSelf->pcxt_phoenix__DOT__cache__DOT____Vcellinp__ram__web = VL_RAND_RESET_I(4);
    vlSelf->pcxt_phoenix__DOT__cache__DOT__ram__DOT__clka = VL_RAND_RESET_I(1);
    vlSelf->pcxt_phoenix__DOT__cache__DOT__ram__DOT__addra = VL_RAND_RESET_I(11);
    vlSelf->pcxt_phoenix__DOT__cache__DOT__ram__DOT__wea = VL_RAND_RESET_I(1);
    vlSelf->pcxt_phoenix__DOT__cache__DOT__ram__DOT__dina = VL_RAND_RESET_I(8);
    vlSelf->pcxt_phoenix__DOT__cache__DOT__ram__DOT__douta = VL_RAND_RESET_I(8);
    vlSelf->pcxt_phoenix__DOT__cache__DOT__ram__DOT__clkb = VL_RAND_RESET_I(1);
    vlSelf->pcxt_phoenix__DOT__cache__DOT__ram__DOT__enb = VL_RAND_RESET_I(1);
    vlSelf->pcxt_phoenix__DOT__cache__DOT__ram__DOT__web = VL_RAND_RESET_I(4);
    vlSelf->pcxt_phoenix__DOT__cache__DOT__ram__DOT__addrb = VL_RAND_RESET_I(9);
    vlSelf->pcxt_phoenix__DOT__cache__DOT__ram__DOT__dinb = VL_RAND_RESET_I(32);
    vlSelf->pcxt_phoenix__DOT__cache__DOT__ram__DOT__doutb = VL_RAND_RESET_I(32);
    for (int __Vi0 = 0; __Vi0 < 2048; ++__Vi0) {
        vlSelf->pcxt_phoenix__DOT__cache__DOT__ram__DOT__mem[__Vi0] = VL_RAND_RESET_I(8);
    }
    vlSelf->pcxt_phoenix__DOT__cache__DOT__ram__DOT__qa = VL_RAND_RESET_I(8);
    vlSelf->pcxt_phoenix__DOT__cache__DOT__ram__DOT__qb = VL_RAND_RESET_I(32);
    vlSelf->pcxt_phoenix__DOT__mem__DOT__clk = VL_RAND_RESET_I(1);
    vlSelf->pcxt_phoenix__DOT__mem__DOT__sram_addr = VL_RAND_RESET_I(19);
    vlSelf->pcxt_phoenix__DOT__mem__DOT__sram_dout = VL_RAND_RESET_I(8);
    vlSelf->pcxt_phoenix__DOT__mem__DOT__sram_din = VL_RAND_RESET_I(8);
    vlSelf->pcxt_phoenix__DOT__mem__DOT__sram_doe = VL_RAND_RESET_I(1);
    vlSelf->pcxt_phoenix__DOT__mem__DOT__sram_we_n = VL_RAND_RESET_I(1);
    vlSelf->pcxt_phoenix__DOT__mem__DOT__sram_oe_n = VL_RAND_RESET_I(1);
    vlSelf->pcxt_phoenix__DOT__mem__DOT__c_req = VL_RAND_RESET_I(1);
    vlSelf->pcxt_phoenix__DOT__mem__DOT__c_ack = VL_RAND_RESET_I(1);
    vlSelf->pcxt_phoenix__DOT__mem__DOT__c_flush = VL_RAND_RESET_I(1);
    vlSelf->pcxt_phoenix__DOT__mem__DOT__c_flush_line = VL_RAND_RESET_I(11);
    vlSelf->pcxt_phoenix__DOT__mem__DOT__c_fill_line = VL_RAND_RESET_I(11);
    vlSelf->pcxt_phoenix__DOT__mem__DOT__c_blk = VL_RAND_RESET_I(3);
    vlSelf->pcxt_phoenix__DOT__mem__DOT__ca_addr = VL_RAND_RESET_I(11);
    vlSelf->pcxt_phoenix__DOT__mem__DOT__ca_we = VL_RAND_RESET_I(1);
    vlSelf->pcxt_phoenix__DOT__mem__DOT__ca_din = VL_RAND_RESET_I(8);
    vlSelf->pcxt_phoenix__DOT__mem__DOT__ca_dout = VL_RAND_RESET_I(8);
    vlSelf->pcxt_phoenix__DOT__mem__DOT__u_req = VL_RAND_RESET_I(1);
    vlSelf->pcxt_phoenix__DOT__mem__DOT__u_ack = VL_RAND_RESET_I(1);
    vlSelf->pcxt_phoenix__DOT__mem__DOT__u_addr = VL_RAND_RESET_I(17);
    vlSelf->pcxt_phoenix__DOT__mem__DOT__u_wmask = VL_RAND_RESET_I(4);
    vlSelf->pcxt_phoenix__DOT__mem__DOT__u_wdata = VL_RAND_RESET_I(32);
    vlSelf->pcxt_phoenix__DOT__mem__DOT__u_rdata = VL_RAND_RESET_I(32);
    vlSelf->pcxt_phoenix__DOT__mem__DOT__v_req = VL_RAND_RESET_I(1);
    vlSelf->pcxt_phoenix__DOT__mem__DOT__v_ack = VL_RAND_RESET_I(1);
    vlSelf->pcxt_phoenix__DOT__mem__DOT__v_base = VL_RAND_RESET_I(19);
    vlSelf->pcxt_phoenix__DOT__mem__DOT__v_off = VL_RAND_RESET_I(16);
    vlSelf->pcxt_phoenix__DOT__mem__DOT__v_mask = VL_RAND_RESET_I(16);
    vlSelf->pcxt_phoenix__DOT__mem__DOT__v_len = VL_RAND_RESET_I(10);
    vlSelf->pcxt_phoenix__DOT__mem__DOT__v_half = VL_RAND_RESET_I(1);
    vlSelf->pcxt_phoenix__DOT__mem__DOT__lb_addr = VL_RAND_RESET_I(10);
    vlSelf->pcxt_phoenix__DOT__mem__DOT__lb_we = VL_RAND_RESET_I(1);
    vlSelf->pcxt_phoenix__DOT__mem__DOT__lb_din = VL_RAND_RESET_I(8);
    vlSelf->pcxt_phoenix__DOT__mem__DOT__c_s = VL_RAND_RESET_I(3);
    vlSelf->pcxt_phoenix__DOT__mem__DOT__u_s = VL_RAND_RESET_I(3);
    vlSelf->pcxt_phoenix__DOT__mem__DOT__v_s = VL_RAND_RESET_I(3);
    vlSelf->pcxt_phoenix__DOT__mem__DOT__c_pend = VL_RAND_RESET_I(1);
    vlSelf->pcxt_phoenix__DOT__mem__DOT__u_pend = VL_RAND_RESET_I(1);
    vlSelf->pcxt_phoenix__DOT__mem__DOT__v_pend = VL_RAND_RESET_I(1);
    vlSelf->pcxt_phoenix__DOT__mem__DOT__din_r = VL_RAND_RESET_I(8);
    vlSelf->pcxt_phoenix__DOT__mem__DOT__state = VL_RAND_RESET_I(3);
    vlSelf->pcxt_phoenix__DOT__mem__DOT__job = VL_RAND_RESET_I(2);
    vlSelf->pcxt_phoenix__DOT__mem__DOT__ph = VL_RAND_RESET_I(2);
    vlSelf->pcxt_phoenix__DOT__mem__DOT__cnt = VL_RAND_RESET_I(10);
    vlSelf->pcxt_phoenix__DOT__mem__DOT__len = VL_RAND_RESET_I(10);
    vlSelf->pcxt_phoenix__DOT__mem__DOT__p1v = VL_RAND_RESET_I(1);
    vlSelf->pcxt_phoenix__DOT__mem__DOT__p2v = VL_RAND_RESET_I(1);
    vlSelf->pcxt_phoenix__DOT__mem__DOT__p1i = VL_RAND_RESET_I(10);
    vlSelf->pcxt_phoenix__DOT__mem__DOT__p2i = VL_RAND_RESET_I(10);
    vlSelf->pcxt_phoenix__DOT__mem__DOT__blk = VL_RAND_RESET_I(3);
    vlSelf->pcxt_phoenix__DOT__mem__DOT__ca_lo = VL_RAND_RESET_I(8);
    vlSelf->pcxt_phoenix__DOT__mem__DOT__voff = VL_RAND_RESET_I(16);
    vlSelf->pcxt_phoenix__DOT__mem__DOT__vbase = VL_RAND_RESET_I(19);
    vlSelf->pcxt_phoenix__DOT__mem__DOT__vmask = VL_RAND_RESET_I(16);
    vlSelf->pcxt_phoenix__DOT__mem__DOT__vhalf = VL_RAND_RESET_I(1);
    vlSelf->pcxt_phoenix__DOT__mem__DOT__fill_line = VL_RAND_RESET_I(11);
    vlSelf->pcxt_phoenix__DOT__mem__DOT__flush_line = VL_RAND_RESET_I(11);
    vlSelf->pcxt_phoenix__DOT__mem__DOT__uaddr = VL_RAND_RESET_I(17);
    vlSelf->pcxt_phoenix__DOT__mem__DOT__umask = VL_RAND_RESET_I(4);
    vlSelf->pcxt_phoenix__DOT__mem__DOT__uwdata = VL_RAND_RESET_I(32);
    vlSelf->pcxt_phoenix__DOT__mem__DOT__cur_addr = VL_RAND_RESET_I(19);
    vlSelf->pcxt_phoenix__DOT__mem__DOT__wb_next = VL_RAND_RESET_I(3);
    vlSelf->pcxt_phoenix__DOT__kbc__DOT__CS = VL_RAND_RESET_I(1);
    vlSelf->pcxt_phoenix__DOT__kbc__DOT__WR = VL_RAND_RESET_I(1);
    vlSelf->pcxt_phoenix__DOT__kbc__DOT__cmd = VL_RAND_RESET_I(1);
    vlSelf->pcxt_phoenix__DOT__kbc__DOT__din = VL_RAND_RESET_I(8);
    vlSelf->pcxt_phoenix__DOT__kbc__DOT__dout = VL_RAND_RESET_I(8);
    vlSelf->pcxt_phoenix__DOT__kbc__DOT__clk = VL_RAND_RESET_I(1);
    vlSelf->pcxt_phoenix__DOT__kbc__DOT__I_KB = VL_RAND_RESET_I(1);
    vlSelf->pcxt_phoenix__DOT__kbc__DOT__I_MOUSE = VL_RAND_RESET_I(1);
    vlSelf->pcxt_phoenix__DOT__kbc__DOT__CPU_RST = VL_RAND_RESET_I(1);
    vlSelf->pcxt_phoenix__DOT__kbc__DOT__ps2_clk_i = VL_RAND_RESET_I(1);
    vlSelf->pcxt_phoenix__DOT__kbc__DOT__ps2_data_i = VL_RAND_RESET_I(1);
    vlSelf->pcxt_phoenix__DOT__kbc__DOT__ps2_clk_low = VL_RAND_RESET_I(1);
    vlSelf->pcxt_phoenix__DOT__kbc__DOT__ps2_data_low = VL_RAND_RESET_I(1);
    vlSelf->pcxt_phoenix__DOT__kbc__DOT__monochrome_switcher = VL_RAND_RESET_I(2);
    vlSelf->pcxt_phoenix__DOT__kbc__DOT__cpu_speed_switcher = VL_RAND_RESET_I(2);
    vlSelf->pcxt_phoenix__DOT__kbc__DOT__kbd_mreset = VL_RAND_RESET_I(1);
    vlSelf->pcxt_phoenix__DOT__kbc__DOT__kbd_creset = VL_RAND_RESET_I(1);
    vlSelf->pcxt_phoenix__DOT__kbc__DOT__nmi_button = VL_RAND_RESET_I(1);
    vlSelf->pcxt_phoenix__DOT__kbc__DOT__cpu_speed_io = VL_RAND_RESET_I(1);
    vlSelf->pcxt_phoenix__DOT__kbc__DOT__cpu_speed = VL_RAND_RESET_I(2);
    vlSelf->pcxt_phoenix__DOT__kbc__DOT__joy_up = VL_RAND_RESET_I(1);
    vlSelf->pcxt_phoenix__DOT__kbc__DOT__joy_down = VL_RAND_RESET_I(1);
    vlSelf->pcxt_phoenix__DOT__kbc__DOT__joy_left = VL_RAND_RESET_I(1);
    vlSelf->pcxt_phoenix__DOT__kbc__DOT__joy_right = VL_RAND_RESET_I(1);
    vlSelf->pcxt_phoenix__DOT__kbc__DOT__joy_fire1 = VL_RAND_RESET_I(1);
    vlSelf->pcxt_phoenix__DOT__kbc__DOT__joy_fire2 = VL_RAND_RESET_I(1);
    vlSelf->pcxt_phoenix__DOT__kbc__DOT__coreset = VL_RAND_RESET_I(1);
    vlSelf->pcxt_phoenix__DOT__kbc__DOT__cmdbyte = VL_RAND_RESET_I(4);
    vlSelf->pcxt_phoenix__DOT__kbc__DOT__wcfg = VL_RAND_RESET_I(1);
    vlSelf->pcxt_phoenix__DOT__kbc__DOT__next_mouse = VL_RAND_RESET_I(1);
    vlSelf->pcxt_phoenix__DOT__kbc__DOT__ctl_outb = VL_RAND_RESET_I(1);
    vlSelf->pcxt_phoenix__DOT__kbc__DOT__wr_data = VL_RAND_RESET_I(10);
    vlSelf->pcxt_phoenix__DOT__kbc__DOT__clkdiv128 = VL_RAND_RESET_I(8);
    vlSelf->pcxt_phoenix__DOT__kbc__DOT__cnt100us = VL_RAND_RESET_I(8);
    vlSelf->pcxt_phoenix__DOT__kbc__DOT__wr_mouse = VL_RAND_RESET_I(1);
    vlSelf->pcxt_phoenix__DOT__kbc__DOT__wr_kb = VL_RAND_RESET_I(1);
    vlSelf->pcxt_phoenix__DOT__kbc__DOT__rd_kb = VL_RAND_RESET_I(1);
    vlSelf->pcxt_phoenix__DOT__kbc__DOT__rd_mouse = VL_RAND_RESET_I(1);
    vlSelf->pcxt_phoenix__DOT__kbc__DOT__OBF = VL_RAND_RESET_I(1);
    vlSelf->pcxt_phoenix__DOT__kbc__DOT__MOBF = VL_RAND_RESET_I(1);
    vlSelf->pcxt_phoenix__DOT__kbc__DOT__s_data = VL_RAND_RESET_I(8);
    vlSelf->pcxt_phoenix__DOT__kbc__DOT__ctrl_pressed = VL_RAND_RESET_I(1);
    vlSelf->pcxt_phoenix__DOT__kbc__DOT__alt_pressed = VL_RAND_RESET_I(1);
    vlSelf->pcxt_phoenix__DOT__kbc__DOT__joy_map = VL_RAND_RESET_I(6);
    vlSelf->pcxt_phoenix__DOT__kbc__DOT__joy_map_aux = VL_RAND_RESET_I(6);
    vlSelf->pcxt_phoenix__DOT__kbc__DOT__joy_map_changes = VL_RAND_RESET_I(6);
    vlSelf->pcxt_phoenix__DOT__kbc__DOT__kbd_mreset_req = VL_RAND_RESET_I(1);
    vlSelf->pcxt_phoenix__DOT__kbc__DOT__kbd_creset_req = VL_RAND_RESET_I(1);
    vlSelf->pcxt_phoenix__DOT__kbc__DOT__monochrome_switcher_req = VL_RAND_RESET_I(21);
    vlSelf->pcxt_phoenix__DOT__kbc__DOT__nmi_button_req = VL_RAND_RESET_I(1);
    vlSelf->pcxt_phoenix__DOT__kbc__DOT__kb_data = VL_RAND_RESET_I(8);
    vlSelf->pcxt_phoenix__DOT__kbc__DOT__mouse_data = VL_RAND_RESET_I(8);
    vlSelf->pcxt_phoenix__DOT__kbc__DOT__kb_data_out_ready = VL_RAND_RESET_I(1);
    vlSelf->pcxt_phoenix__DOT__kbc__DOT__kb_data_in_ready = VL_RAND_RESET_I(1);
    vlSelf->pcxt_phoenix__DOT__kbc__DOT__mouse_data_out_ready = VL_RAND_RESET_I(1);
    vlSelf->pcxt_phoenix__DOT__kbc__DOT__mouse_data_in_ready = VL_RAND_RESET_I(1);
    vlSelf->pcxt_phoenix__DOT__kbc__DOT__IBF = VL_RAND_RESET_I(1);
    vlSelf->pcxt_phoenix__DOT__kbc__DOT__kb_shift = VL_RAND_RESET_I(1);
    vlSelf->pcxt_phoenix__DOT__kbc__DOT__mouse_shift = VL_RAND_RESET_I(1);
    vlSelf->pcxt_phoenix__DOT__kbc__DOT__Keyboard__DOT__ps2_clk_i = VL_RAND_RESET_I(1);
    vlSelf->pcxt_phoenix__DOT__kbc__DOT__Keyboard__DOT__ps2_data_i = VL_RAND_RESET_I(1);
    vlSelf->pcxt_phoenix__DOT__kbc__DOT__Keyboard__DOT__ps2_clk_low = VL_RAND_RESET_I(1);
    vlSelf->pcxt_phoenix__DOT__kbc__DOT__Keyboard__DOT__ps2_data_low = VL_RAND_RESET_I(1);
    vlSelf->pcxt_phoenix__DOT__kbc__DOT__Keyboard__DOT__clk = VL_RAND_RESET_I(1);
    vlSelf->pcxt_phoenix__DOT__kbc__DOT__Keyboard__DOT__rd = VL_RAND_RESET_I(1);
    vlSelf->pcxt_phoenix__DOT__kbc__DOT__Keyboard__DOT__wr = VL_RAND_RESET_I(1);
    vlSelf->pcxt_phoenix__DOT__kbc__DOT__Keyboard__DOT__data_in = VL_RAND_RESET_I(1);
    vlSelf->pcxt_phoenix__DOT__kbc__DOT__Keyboard__DOT__delay100us = VL_RAND_RESET_I(1);
    vlSelf->pcxt_phoenix__DOT__kbc__DOT__Keyboard__DOT__data_out = VL_RAND_RESET_I(8);
    vlSelf->pcxt_phoenix__DOT__kbc__DOT__Keyboard__DOT__data_out_ready = VL_RAND_RESET_I(1);
    vlSelf->pcxt_phoenix__DOT__kbc__DOT__Keyboard__DOT__data_in_ready = VL_RAND_RESET_I(1);
    vlSelf->pcxt_phoenix__DOT__kbc__DOT__Keyboard__DOT__data_shift = VL_RAND_RESET_I(1);
    vlSelf->pcxt_phoenix__DOT__kbc__DOT__Keyboard__DOT__clk_sample = VL_RAND_RESET_I(1);
    vlSelf->pcxt_phoenix__DOT__kbc__DOT__Keyboard__DOT__s_clk = VL_RAND_RESET_I(2);
    vlSelf->pcxt_phoenix__DOT__kbc__DOT__Keyboard__DOT__ps2_clk_fall = VL_RAND_RESET_I(1);
    vlSelf->pcxt_phoenix__DOT__kbc__DOT__Keyboard__DOT__data = VL_RAND_RESET_I(10);
    vlSelf->pcxt_phoenix__DOT__kbc__DOT__Keyboard__DOT__rd_progress = VL_RAND_RESET_I(1);
    vlSelf->pcxt_phoenix__DOT__kbc__DOT__Keyboard__DOT__s_ps2_clk = VL_RAND_RESET_I(1);
    vlSelf->pcxt_phoenix__DOT__kbc__DOT__Keyboard__DOT__rclk = VL_RAND_RESET_I(1);
    vlSelf->pcxt_phoenix__DOT__kbc__DOT__Keyboard__DOT__rdata = VL_RAND_RESET_I(1);
    vlSelf->pcxt_phoenix__DOT__kbc__DOT__Keyboard__DOT__s_ps2_data = VL_RAND_RESET_I(1);
    vlSelf->pcxt_phoenix__DOT__pic__DOT__RST = VL_RAND_RESET_I(1);
    vlSelf->pcxt_phoenix__DOT__pic__DOT__CS = VL_RAND_RESET_I(1);
    vlSelf->pcxt_phoenix__DOT__pic__DOT__A = VL_RAND_RESET_I(1);
    vlSelf->pcxt_phoenix__DOT__pic__DOT__WR = VL_RAND_RESET_I(1);
    vlSelf->pcxt_phoenix__DOT__pic__DOT__din = VL_RAND_RESET_I(8);
    vlSelf->pcxt_phoenix__DOT__pic__DOT__slave = VL_RAND_RESET_I(1);
    vlSelf->pcxt_phoenix__DOT__pic__DOT__dout = VL_RAND_RESET_I(8);
    vlSelf->pcxt_phoenix__DOT__pic__DOT__ivect = VL_RAND_RESET_I(8);
    vlSelf->pcxt_phoenix__DOT__pic__DOT__clk = VL_RAND_RESET_I(1);
    vlSelf->pcxt_phoenix__DOT__pic__DOT__INT = VL_RAND_RESET_I(1);
    vlSelf->pcxt_phoenix__DOT__pic__DOT__IACK = VL_RAND_RESET_I(1);
    vlSelf->pcxt_phoenix__DOT__pic__DOT__I = VL_RAND_RESET_I(5);
    vlSelf->pcxt_phoenix__DOT__pic__DOT__dbg_slave = VL_RAND_RESET_I(1);
    vlSelf->pcxt_phoenix__DOT__pic__DOT__dbg_a = VL_RAND_RESET_I(1);
    vlSelf->pcxt_phoenix__DOT__pic__DOT__dbg_wr = VL_RAND_RESET_I(1);
    vlSelf->pcxt_phoenix__DOT__pic__DOT__dbg_din = VL_RAND_RESET_I(8);
    vlSelf->pcxt_phoenix__DOT__pic__DOT__ss_I = VL_RAND_RESET_I(5);
    vlSelf->pcxt_phoenix__DOT__pic__DOT__s_I = VL_RAND_RESET_I(5);
    vlSelf->pcxt_phoenix__DOT__pic__DOT__IMR_m = VL_RAND_RESET_I(8);
    vlSelf->pcxt_phoenix__DOT__pic__DOT__IMR_s = VL_RAND_RESET_I(8);
    vlSelf->pcxt_phoenix__DOT__pic__DOT__IRR = VL_RAND_RESET_I(5);
    vlSelf->pcxt_phoenix__DOT__pic__DOT__ISR = VL_RAND_RESET_I(5);
    vlSelf->pcxt_phoenix__DOT__pic__DOT__RIS = VL_RAND_RESET_I(1);
    vlSelf->pcxt_phoenix__DOT__pic__DOT__AEOI = VL_RAND_RESET_I(1);
    vlSelf->pcxt_phoenix__DOT__pic__DOT__IMR = VL_RAND_RESET_I(5);
    vlSelf->pcxt_phoenix__DOT__pic__DOT__IRQ = VL_RAND_RESET_I(5);
    vlSelf->pcxt_phoenix__DOT__pit__DOT__CS = VL_RAND_RESET_I(1);
    vlSelf->pcxt_phoenix__DOT__pit__DOT__WR = VL_RAND_RESET_I(1);
    vlSelf->pcxt_phoenix__DOT__pit__DOT__addr = VL_RAND_RESET_I(2);
    vlSelf->pcxt_phoenix__DOT__pit__DOT__din = VL_RAND_RESET_I(8);
    vlSelf->pcxt_phoenix__DOT__pit__DOT__dout = VL_RAND_RESET_I(8);
    vlSelf->pcxt_phoenix__DOT__pit__DOT__CLK_25 = VL_RAND_RESET_I(1);
    vlSelf->pcxt_phoenix__DOT__pit__DOT__clk = VL_RAND_RESET_I(1);
    vlSelf->pcxt_phoenix__DOT__pit__DOT__gate2 = VL_RAND_RESET_I(1);
    vlSelf->pcxt_phoenix__DOT__pit__DOT__out0 = VL_RAND_RESET_I(1);
    vlSelf->pcxt_phoenix__DOT__pit__DOT__out2 = VL_RAND_RESET_I(1);
    vlSelf->pcxt_phoenix__DOT__pit__DOT__dbg_wr = VL_RAND_RESET_I(1);
    vlSelf->pcxt_phoenix__DOT__pit__DOT__dbg_addr = VL_RAND_RESET_I(2);
    vlSelf->pcxt_phoenix__DOT__pit__DOT__dbg_din = VL_RAND_RESET_I(8);
    vlSelf->pcxt_phoenix__DOT__pit__DOT__rclk = VL_RAND_RESET_I(9);
    vlSelf->pcxt_phoenix__DOT__pit__DOT__cclk = VL_RAND_RESET_I(2);
    vlSelf->pcxt_phoenix__DOT__pit__DOT__a0 = VL_RAND_RESET_I(1);
    vlSelf->pcxt_phoenix__DOT__pit__DOT__a2 = VL_RAND_RESET_I(1);
    vlSelf->pcxt_phoenix__DOT__pit__DOT__a3 = VL_RAND_RESET_I(1);
    vlSelf->pcxt_phoenix__DOT__pit__DOT__cmd0 = VL_RAND_RESET_I(1);
    vlSelf->pcxt_phoenix__DOT__pit__DOT__cmd2 = VL_RAND_RESET_I(1);
    vlSelf->pcxt_phoenix__DOT__pit__DOT__dout0 = VL_RAND_RESET_I(8);
    vlSelf->pcxt_phoenix__DOT__pit__DOT__dout2 = VL_RAND_RESET_I(8);
    vlSelf->pcxt_phoenix__DOT__pit__DOT__mode0 = VL_RAND_RESET_I(8);
    vlSelf->pcxt_phoenix__DOT__pit__DOT__mode2 = VL_RAND_RESET_I(8);
    vlSelf->pcxt_phoenix__DOT__pit__DOT____Vcellinp__counter0__CS = VL_RAND_RESET_I(1);
    vlSelf->pcxt_phoenix__DOT__pit__DOT____Vcellinp__counter2__CS = VL_RAND_RESET_I(1);
    vlSelf->pcxt_phoenix__DOT__pit__DOT__counter0__DOT__CS = VL_RAND_RESET_I(1);
    vlSelf->pcxt_phoenix__DOT__pit__DOT__counter0__DOT__WR = VL_RAND_RESET_I(1);
    vlSelf->pcxt_phoenix__DOT__pit__DOT__counter0__DOT__clk = VL_RAND_RESET_I(1);
    vlSelf->pcxt_phoenix__DOT__pit__DOT__counter0__DOT__gate = VL_RAND_RESET_I(1);
    vlSelf->pcxt_phoenix__DOT__pit__DOT__counter0__DOT__cmd = VL_RAND_RESET_I(1);
    vlSelf->pcxt_phoenix__DOT__pit__DOT__counter0__DOT__din = VL_RAND_RESET_I(8);
    vlSelf->pcxt_phoenix__DOT__pit__DOT__counter0__DOT__dout = VL_RAND_RESET_I(8);
    vlSelf->pcxt_phoenix__DOT__pit__DOT__counter0__DOT__out = VL_RAND_RESET_I(1);
    vlSelf->pcxt_phoenix__DOT__pit__DOT__counter0__DOT__CE = VL_RAND_RESET_I(2);
    vlSelf->pcxt_phoenix__DOT__pit__DOT__counter0__DOT__count = VL_RAND_RESET_I(16);
    vlSelf->pcxt_phoenix__DOT__pit__DOT__counter0__DOT__init = VL_RAND_RESET_I(16);
    vlSelf->pcxt_phoenix__DOT__pit__DOT__counter0__DOT__latched = VL_RAND_RESET_I(16);
    vlSelf->pcxt_phoenix__DOT__pit__DOT__counter0__DOT__state = VL_RAND_RESET_I(2);
    vlSelf->pcxt_phoenix__DOT__pit__DOT__counter0__DOT__strobe = VL_RAND_RESET_I(1);
    vlSelf->pcxt_phoenix__DOT__pit__DOT__counter0__DOT__rd = VL_RAND_RESET_I(1);
    vlSelf->pcxt_phoenix__DOT__pit__DOT__counter0__DOT__latch = VL_RAND_RESET_I(1);
    vlSelf->pcxt_phoenix__DOT__pit__DOT__counter0__DOT__newcmd = VL_RAND_RESET_I(1);
    vlSelf->pcxt_phoenix__DOT__pit__DOT__counter0__DOT__newdata = VL_RAND_RESET_I(1);
    vlSelf->pcxt_phoenix__DOT__pit__DOT__counter0__DOT__mode = VL_RAND_RESET_I(7);
    vlSelf->pcxt_phoenix__DOT__pit__DOT__counter0__DOT__c1 = VL_RAND_RESET_I(1);
    vlSelf->pcxt_phoenix__DOT__pit__DOT__counter0__DOT__c2 = VL_RAND_RESET_I(1);
    vlSelf->pcxt_phoenix__DOT__pit__DOT__counter0__DOT__CE1 = VL_RAND_RESET_I(1);
    vlSelf->pcxt_phoenix__DOT__pit__DOT__counter0__DOT__waitgate = VL_RAND_RESET_I(1);
    vlSelf->pcxt_phoenix__DOT__pit__DOT__counter0__DOT__gate_d = VL_RAND_RESET_I(1);
    vlSelf->pcxt_phoenix__DOT__pit__DOT__counter0__DOT__gate_r = VL_RAND_RESET_I(1);
    vlSelf->pcxt_phoenix__DOT__pit__DOT__counter2__DOT__CS = VL_RAND_RESET_I(1);
    vlSelf->pcxt_phoenix__DOT__pit__DOT__counter2__DOT__WR = VL_RAND_RESET_I(1);
    vlSelf->pcxt_phoenix__DOT__pit__DOT__counter2__DOT__clk = VL_RAND_RESET_I(1);
    vlSelf->pcxt_phoenix__DOT__pit__DOT__counter2__DOT__gate = VL_RAND_RESET_I(1);
    vlSelf->pcxt_phoenix__DOT__pit__DOT__counter2__DOT__cmd = VL_RAND_RESET_I(1);
    vlSelf->pcxt_phoenix__DOT__pit__DOT__counter2__DOT__din = VL_RAND_RESET_I(8);
    vlSelf->pcxt_phoenix__DOT__pit__DOT__counter2__DOT__dout = VL_RAND_RESET_I(8);
    vlSelf->pcxt_phoenix__DOT__pit__DOT__counter2__DOT__out = VL_RAND_RESET_I(1);
    vlSelf->pcxt_phoenix__DOT__pit__DOT__counter2__DOT__CE = VL_RAND_RESET_I(2);
    vlSelf->pcxt_phoenix__DOT__pit__DOT__counter2__DOT__count = VL_RAND_RESET_I(16);
    vlSelf->pcxt_phoenix__DOT__pit__DOT__counter2__DOT__init = VL_RAND_RESET_I(16);
    vlSelf->pcxt_phoenix__DOT__pit__DOT__counter2__DOT__latched = VL_RAND_RESET_I(16);
    vlSelf->pcxt_phoenix__DOT__pit__DOT__counter2__DOT__state = VL_RAND_RESET_I(2);
    vlSelf->pcxt_phoenix__DOT__pit__DOT__counter2__DOT__strobe = VL_RAND_RESET_I(1);
    vlSelf->pcxt_phoenix__DOT__pit__DOT__counter2__DOT__rd = VL_RAND_RESET_I(1);
    vlSelf->pcxt_phoenix__DOT__pit__DOT__counter2__DOT__latch = VL_RAND_RESET_I(1);
    vlSelf->pcxt_phoenix__DOT__pit__DOT__counter2__DOT__newcmd = VL_RAND_RESET_I(1);
    vlSelf->pcxt_phoenix__DOT__pit__DOT__counter2__DOT__newdata = VL_RAND_RESET_I(1);
    vlSelf->pcxt_phoenix__DOT__pit__DOT__counter2__DOT__mode = VL_RAND_RESET_I(7);
    vlSelf->pcxt_phoenix__DOT__pit__DOT__counter2__DOT__c1 = VL_RAND_RESET_I(1);
    vlSelf->pcxt_phoenix__DOT__pit__DOT__counter2__DOT__c2 = VL_RAND_RESET_I(1);
    vlSelf->pcxt_phoenix__DOT__pit__DOT__counter2__DOT__CE1 = VL_RAND_RESET_I(1);
    vlSelf->pcxt_phoenix__DOT__pit__DOT__counter2__DOT__waitgate = VL_RAND_RESET_I(1);
    vlSelf->pcxt_phoenix__DOT__pit__DOT__counter2__DOT__gate_d = VL_RAND_RESET_I(1);
    vlSelf->pcxt_phoenix__DOT__pit__DOT__counter2__DOT__gate_r = VL_RAND_RESET_I(1);
    vlSelf->pcxt_phoenix__DOT__video__DOT__clk = VL_RAND_RESET_I(1);
    vlSelf->pcxt_phoenix__DOT__video__DOT__reset = VL_RAND_RESET_I(1);
    vlSelf->pcxt_phoenix__DOT__video__DOT__io_addr = VL_RAND_RESET_I(16);
    vlSelf->pcxt_phoenix__DOT__video__DOT__io_wdata = VL_RAND_RESET_I(16);
    vlSelf->pcxt_phoenix__DOT__video__DOT__io_word = VL_RAND_RESET_I(1);
    vlSelf->pcxt_phoenix__DOT__video__DOT__io_wr = VL_RAND_RESET_I(1);
    vlSelf->pcxt_phoenix__DOT__video__DOT__io_rd = VL_RAND_RESET_I(1);
    vlSelf->pcxt_phoenix__DOT__video__DOT__io_sel = VL_RAND_RESET_I(1);
    vlSelf->pcxt_phoenix__DOT__video__DOT__io_rdata = VL_RAND_RESET_I(8);
    vlSelf->pcxt_phoenix__DOT__video__DOT__v_req = VL_RAND_RESET_I(1);
    vlSelf->pcxt_phoenix__DOT__video__DOT__v_ack = VL_RAND_RESET_I(1);
    vlSelf->pcxt_phoenix__DOT__video__DOT__v_base = VL_RAND_RESET_I(19);
    vlSelf->pcxt_phoenix__DOT__video__DOT__v_off = VL_RAND_RESET_I(16);
    vlSelf->pcxt_phoenix__DOT__video__DOT__v_mask = VL_RAND_RESET_I(16);
    vlSelf->pcxt_phoenix__DOT__video__DOT__v_len = VL_RAND_RESET_I(10);
    vlSelf->pcxt_phoenix__DOT__video__DOT__v_half = VL_RAND_RESET_I(1);
    vlSelf->pcxt_phoenix__DOT__video__DOT__mclk = VL_RAND_RESET_I(1);
    vlSelf->pcxt_phoenix__DOT__video__DOT__lb_waddr = VL_RAND_RESET_I(10);
    vlSelf->pcxt_phoenix__DOT__video__DOT__lb_we = VL_RAND_RESET_I(1);
    vlSelf->pcxt_phoenix__DOT__video__DOT__lb_wdata = VL_RAND_RESET_I(8);
    vlSelf->pcxt_phoenix__DOT__video__DOT__vid_r = VL_RAND_RESET_I(8);
    vlSelf->pcxt_phoenix__DOT__video__DOT__vid_g = VL_RAND_RESET_I(8);
    vlSelf->pcxt_phoenix__DOT__video__DOT__vid_b = VL_RAND_RESET_I(8);
    vlSelf->pcxt_phoenix__DOT__video__DOT__vid_hsync_n = VL_RAND_RESET_I(1);
    vlSelf->pcxt_phoenix__DOT__video__DOT__vid_vsync_n = VL_RAND_RESET_I(1);
    vlSelf->pcxt_phoenix__DOT__video__DOT__vid_blank = VL_RAND_RESET_I(1);
    vlSelf->pcxt_phoenix__DOT__video__DOT__vblank = VL_RAND_RESET_I(1);
    vlSelf->pcxt_phoenix__DOT__video__DOT__crtc_idx = VL_RAND_RESET_I(5);
    vlSelf->pcxt_phoenix__DOT__video__DOT__r1 = VL_RAND_RESET_I(8);
    vlSelf->pcxt_phoenix__DOT__video__DOT__r6 = VL_RAND_RESET_I(7);
    vlSelf->pcxt_phoenix__DOT__video__DOT__r9 = VL_RAND_RESET_I(5);
    vlSelf->pcxt_phoenix__DOT__video__DOT__r10 = VL_RAND_RESET_I(7);
    vlSelf->pcxt_phoenix__DOT__video__DOT__r11 = VL_RAND_RESET_I(5);
    vlSelf->pcxt_phoenix__DOT__video__DOT__start = VL_RAND_RESET_I(14);
    vlSelf->pcxt_phoenix__DOT__video__DOT__cursor = VL_RAND_RESET_I(14);
    vlSelf->pcxt_phoenix__DOT__video__DOT__mcga = VL_RAND_RESET_I(2);
    vlSelf->pcxt_phoenix__DOT__video__DOT__mode = VL_RAND_RESET_I(8);
    vlSelf->pcxt_phoenix__DOT__video__DOT__color = VL_RAND_RESET_I(8);
    vlSelf->pcxt_phoenix__DOT__video__DOT__pel_mask = VL_RAND_RESET_I(8);
    vlSelf->pcxt_phoenix__DOT__video__DOT__dac_widx = VL_RAND_RESET_I(8);
    vlSelf->pcxt_phoenix__DOT__video__DOT__dac_ridx = VL_RAND_RESET_I(8);
    vlSelf->pcxt_phoenix__DOT__video__DOT__dac_wsub = VL_RAND_RESET_I(2);
    vlSelf->pcxt_phoenix__DOT__video__DOT__dac_rsub = VL_RAND_RESET_I(2);
    vlSelf->pcxt_phoenix__DOT__video__DOT__dac_rmode = VL_RAND_RESET_I(1);
    vlSelf->pcxt_phoenix__DOT__video__DOT__dac_r = VL_RAND_RESET_I(6);
    vlSelf->pcxt_phoenix__DOT__video__DOT__dac_g = VL_RAND_RESET_I(6);
    vlSelf->pcxt_phoenix__DOT__video__DOT__crtc_cs = VL_RAND_RESET_I(1);
    vlSelf->pcxt_phoenix__DOT__video__DOT__mode_cs = VL_RAND_RESET_I(1);
    vlSelf->pcxt_phoenix__DOT__video__DOT__color_cs = VL_RAND_RESET_I(1);
    vlSelf->pcxt_phoenix__DOT__video__DOT__status_cs = VL_RAND_RESET_I(1);
    vlSelf->pcxt_phoenix__DOT__video__DOT__dac_cs = VL_RAND_RESET_I(1);
    vlSelf->pcxt_phoenix__DOT__video__DOT__crtc_dwr = VL_RAND_RESET_I(1);
    vlSelf->pcxt_phoenix__DOT__video__DOT__crtc_widx = VL_RAND_RESET_I(5);
    vlSelf->pcxt_phoenix__DOT__video__DOT__crtc_wdat = VL_RAND_RESET_I(8);
    for (int __Vi0 = 0; __Vi0 < 256; ++__Vi0) {
        vlSelf->pcxt_phoenix__DOT__video__DOT__dac[__Vi0] = VL_RAND_RESET_I(18);
    }
    vlSelf->pcxt_phoenix__DOT__video__DOT__dac_we = VL_RAND_RESET_I(1);
    vlSelf->pcxt_phoenix__DOT__video__DOT__dac_qa = VL_RAND_RESET_I(18);
    vlSelf->pcxt_phoenix__DOT__video__DOT__vretrace = VL_RAND_RESET_I(1);
    vlSelf->pcxt_phoenix__DOT__video__DOT__dispoff = VL_RAND_RESET_I(1);
    vlSelf->pcxt_phoenix__DOT__video__DOT__m13 = VL_RAND_RESET_I(1);
    vlSelf->pcxt_phoenix__DOT__video__DOT__m11 = VL_RAND_RESET_I(1);
    vlSelf->pcxt_phoenix__DOT__video__DOT__cga = VL_RAND_RESET_I(1);
    vlSelf->pcxt_phoenix__DOT__video__DOT__gfx = VL_RAND_RESET_I(1);
    vlSelf->pcxt_phoenix__DOT__video__DOT__hres = VL_RAND_RESET_I(1);
    vlSelf->pcxt_phoenix__DOT__video__DOT__m640 = VL_RAND_RESET_I(1);
    vlSelf->pcxt_phoenix__DOT__video__DOT__tandy = VL_RAND_RESET_I(1);
    vlSelf->pcxt_phoenix__DOT__video__DOT__text = VL_RAND_RESET_I(1);
    vlSelf->pcxt_phoenix__DOT__video__DOT__text40 = VL_RAND_RESET_I(1);
    vlSelf->pcxt_phoenix__DOT__video__DOT__r1x2 = VL_RAND_RESET_I(9);
    vlSelf->pcxt_phoenix__DOT__video__DOT__cga_len = VL_RAND_RESET_I(10);
    vlSelf->pcxt_phoenix__DOT__video__DOT__src_h = VL_RAND_RESET_I(9);
    vlSelf->pcxt_phoenix__DOT__video__DOT__dbl = VL_RAND_RESET_I(1);
    vlSelf->pcxt_phoenix__DOT__video__DOT__top = VL_RAND_RESET_I(9);
    vlSelf->pcxt_phoenix__DOT__video__DOT__cga_h = VL_RAND_RESET_I(13);
    vlSelf->pcxt_phoenix__DOT__video__DOT__hc = VL_RAND_RESET_I(10);
    vlSelf->pcxt_phoenix__DOT__video__DOT__vc = VL_RAND_RESET_I(10);
    vlSelf->pcxt_phoenix__DOT__video__DOT__frame = VL_RAND_RESET_I(6);
    vlSelf->pcxt_phoenix__DOT__video__DOT__vs = VL_RAND_RESET_I(11);
    vlSelf->pcxt_phoenix__DOT__video__DOT__vd = VL_RAND_RESET_I(11);
    vlSelf->pcxt_phoenix__DOT__video__DOT__fd = VL_RAND_RESET_I(11);
    vlSelf->pcxt_phoenix__DOT__video__DOT__fsn = VL_RAND_RESET_I(11);
    vlSelf->pcxt_phoenix__DOT__video__DOT__fetch_now = VL_RAND_RESET_I(1);
    vlSelf->pcxt_phoenix__DOT__video__DOT__ack_s = VL_RAND_RESET_I(3);
    vlSelf->pcxt_phoenix__DOT__video__DOT__f_scan = VL_RAND_RESET_I(5);
    vlSelf->pcxt_phoenix__DOT__video__DOT__f_ma = VL_RAND_RESET_I(14);
    vlSelf->pcxt_phoenix__DOT__video__DOT__f_lin = VL_RAND_RESET_I(16);
    for (int __Vi0 = 0; __Vi0 < 2; ++__Vi0) {
        vlSelf->pcxt_phoenix__DOT__video__DOT__meta_scan[__Vi0] = VL_RAND_RESET_I(5);
    }
    for (int __Vi0 = 0; __Vi0 < 2; ++__Vi0) {
        vlSelf->pcxt_phoenix__DOT__video__DOT__meta_ma[__Vi0] = VL_RAND_RESET_I(14);
    }
    for (int __Vi0 = 0; __Vi0 < 1024; ++__Vi0) {
        vlSelf->pcxt_phoenix__DOT__video__DOT__lbuf[__Vi0] = VL_RAND_RESET_I(8);
    }
    vlSelf->pcxt_phoenix__DOT__video__DOT__lb_q = VL_RAND_RESET_I(8);
    vlSelf->pcxt_phoenix__DOT__video__DOT__lb_raddr = VL_RAND_RESET_I(10);
    for (int __Vi0 = 0; __Vi0 < 2048; ++__Vi0) {
        vlSelf->pcxt_phoenix__DOT__video__DOT__font[__Vi0] = VL_RAND_RESET_I(8);
    }
    vlSelf->pcxt_phoenix__DOT__video__DOT__font_q = VL_RAND_RESET_I(8);
    vlSelf->pcxt_phoenix__DOT__video__DOT__font_addr = VL_RAND_RESET_I(11);
    vlSelf->pcxt_phoenix__DOT__video__DOT__g16 = VL_RAND_RESET_I(1);
    vlSelf->pcxt_phoenix__DOT__video__DOT__sub = VL_RAND_RESET_I(4);
    vlSelf->pcxt_phoenix__DOT__video__DOT__glast = VL_RAND_RESET_I(1);
    vlSelf->pcxt_phoenix__DOT__video__DOT__gcur = VL_RAND_RESET_I(7);
    vlSelf->pcxt_phoenix__DOT__video__DOT__gnext = VL_RAND_RESET_I(7);
    vlSelf->pcxt_phoenix__DOT__video__DOT__sl = VL_RAND_RESET_I(11);
    vlSelf->pcxt_phoenix__DOT__video__DOT__line_on = VL_RAND_RESET_I(1);
    vlSelf->pcxt_phoenix__DOT__video__DOT__pd = VL_RAND_RESET_I(11);
    vlSelf->pcxt_phoenix__DOT__video__DOT__psl = VL_RAND_RESET_I(11);
    vlSelf->pcxt_phoenix__DOT__video__DOT__pline_on = VL_RAND_RESET_I(1);
    vlSelf->pcxt_phoenix__DOT__video__DOT__half = VL_RAND_RESET_I(1);
    vlSelf->pcxt_phoenix__DOT__video__DOT__scan = VL_RAND_RESET_I(5);
    vlSelf->pcxt_phoenix__DOT__video__DOT__row_ma = VL_RAND_RESET_I(14);
    vlSelf->pcxt_phoenix__DOT__video__DOT__gaddr = VL_RAND_RESET_I(9);
    vlSelf->pcxt_phoenix__DOT__video__DOT__d0 = VL_RAND_RESET_I(8);
    vlSelf->pcxt_phoenix__DOT__video__DOT__d1 = VL_RAND_RESET_I(8);
    vlSelf->pcxt_phoenix__DOT__video__DOT__d2 = VL_RAND_RESET_I(8);
    vlSelf->pcxt_phoenix__DOT__video__DOT__d3 = VL_RAND_RESET_I(8);
    vlSelf->pcxt_phoenix__DOT__video__DOT__nbytes = VL_RAND_RESET_I(10);
    vlSelf->pcxt_phoenix__DOT__video__DOT__gend = VL_RAND_RESET_I(10);
    vlSelf->pcxt_phoenix__DOT__video__DOT__s0 = VL_RAND_RESET_I(8);
    vlSelf->pcxt_phoenix__DOT__video__DOT__s1 = VL_RAND_RESET_I(8);
    vlSelf->pcxt_phoenix__DOT__video__DOT__s2 = VL_RAND_RESET_I(8);
    vlSelf->pcxt_phoenix__DOT__video__DOT__s3 = VL_RAND_RESET_I(8);
    vlSelf->pcxt_phoenix__DOT__video__DOT__sf = VL_RAND_RESET_I(8);
    vlSelf->pcxt_phoenix__DOT__video__DOT__s_on = VL_RAND_RESET_I(1);
    vlSelf->pcxt_phoenix__DOT__video__DOT__s_cur = VL_RAND_RESET_I(1);
    vlSelf->pcxt_phoenix__DOT__video__DOT__v_len_disp = VL_RAND_RESET_I(10);
    vlSelf->pcxt_phoenix__DOT__video__DOT__px = VL_RAND_RESET_I(3);
    vlSelf->pcxt_phoenix__DOT__video__DOT__ci = VL_RAND_RESET_I(8);
    vlSelf->pcxt_phoenix__DOT__video__DOT__c2 = VL_RAND_RESET_I(2);
    vlSelf->pcxt_phoenix__DOT__video__DOT__c4 = VL_RAND_RESET_I(4);
    vlSelf->pcxt_phoenix__DOT__video__DOT__bit1 = VL_RAND_RESET_I(1);
    vlSelf->pcxt_phoenix__DOT__video__DOT__dac_qb = VL_RAND_RESET_I(18);
    vlSelf->pcxt_phoenix__DOT__video__DOT__hs_d = VL_RAND_RESET_I(2);
    vlSelf->pcxt_phoenix__DOT__video__DOT__vs_d = VL_RAND_RESET_I(2);
    vlSelf->pcxt_phoenix__DOT__video__DOT__bl_d = VL_RAND_RESET_I(2);
    vlSelf->pcxt_phoenix__DOT__opl2__DOT__rst = VL_RAND_RESET_I(1);
    vlSelf->pcxt_phoenix__DOT__opl2__DOT__clk = VL_RAND_RESET_I(1);
    vlSelf->pcxt_phoenix__DOT__opl2__DOT__cen = VL_RAND_RESET_I(1);
    vlSelf->pcxt_phoenix__DOT__opl2__DOT__din = VL_RAND_RESET_I(8);
    vlSelf->pcxt_phoenix__DOT__opl2__DOT__addr = VL_RAND_RESET_I(1);
    vlSelf->pcxt_phoenix__DOT__opl2__DOT__cs_n = VL_RAND_RESET_I(1);
    vlSelf->pcxt_phoenix__DOT__opl2__DOT__wr_n = VL_RAND_RESET_I(1);
    vlSelf->pcxt_phoenix__DOT__opl2__DOT__dout = VL_RAND_RESET_I(8);
    vlSelf->pcxt_phoenix__DOT__opl2__DOT__irq_n = VL_RAND_RESET_I(1);
    vlSelf->pcxt_phoenix__DOT__opl2__DOT__snd = VL_RAND_RESET_I(16);
    vlSelf->pcxt_phoenix__DOT__opl2__DOT__sample = VL_RAND_RESET_I(1);
    vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__rst = VL_RAND_RESET_I(1);
    vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__clk = VL_RAND_RESET_I(1);
    vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__cen = VL_RAND_RESET_I(1);
    vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__din = VL_RAND_RESET_I(8);
    vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__addr = VL_RAND_RESET_I(1);
    vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__cs_n = VL_RAND_RESET_I(1);
    vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__wr_n = VL_RAND_RESET_I(1);
    vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__dout = VL_RAND_RESET_I(8);
    vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__irq_n = VL_RAND_RESET_I(1);
    vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__snd = VL_RAND_RESET_I(16);
    vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__sample = VL_RAND_RESET_I(1);
    vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__cenop = VL_RAND_RESET_I(1);
    vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__write = VL_RAND_RESET_I(1);
    vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__group = VL_RAND_RESET_I(2);
    vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__slot = VL_RAND_RESET_I(18);
    vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__trem = VL_RAND_RESET_I(4);
    vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__flag_A = VL_RAND_RESET_I(1);
    vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__flag_B = VL_RAND_RESET_I(1);
    vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__flagen_A = VL_RAND_RESET_I(1);
    vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__flagen_B = VL_RAND_RESET_I(1);
    vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__value_A = VL_RAND_RESET_I(8);
    vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__value_B = VL_RAND_RESET_I(8);
    vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__load_A = VL_RAND_RESET_I(1);
    vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__load_B = VL_RAND_RESET_I(1);
    vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__clr_flag_A = VL_RAND_RESET_I(1);
    vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__clr_flag_B = VL_RAND_RESET_I(1);
    vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__overflow_A = VL_RAND_RESET_I(1);
    vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__zero = VL_RAND_RESET_I(1);
    vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__fnum_I = VL_RAND_RESET_I(10);
    vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__block_I = VL_RAND_RESET_I(3);
    vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__mul_II = VL_RAND_RESET_I(4);
    vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__phase_IV = VL_RAND_RESET_I(10);
    vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__pg_rst_II = VL_RAND_RESET_I(1);
    vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__viben_I = VL_RAND_RESET_I(1);
    vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__vib_cnt = VL_RAND_RESET_I(3);
    vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__en_sus_I = VL_RAND_RESET_I(1);
    vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__keycode_II = VL_RAND_RESET_I(4);
    vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__arate_I = VL_RAND_RESET_I(4);
    vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__drate_I = VL_RAND_RESET_I(4);
    vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__rrate_I = VL_RAND_RESET_I(4);
    vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__sl_I = VL_RAND_RESET_I(4);
    vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__ksr_II = VL_RAND_RESET_I(1);
    vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__ksl_IV = VL_RAND_RESET_I(2);
    vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__keyon_I = VL_RAND_RESET_I(1);
    vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__eg_stop = VL_RAND_RESET_I(1);
    vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__amen_IV = VL_RAND_RESET_I(1);
    vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__tl_IV = VL_RAND_RESET_I(6);
    vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__eg_V = VL_RAND_RESET_I(10);
    vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__am_dep = VL_RAND_RESET_I(1);
    vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__vib_dep = VL_RAND_RESET_I(1);
    vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__rhy_en = VL_RAND_RESET_I(1);
    vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__fb_I = VL_RAND_RESET_I(3);
    vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__wavsel_I = VL_RAND_RESET_I(2);
    vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__op = VL_RAND_RESET_I(1);
    vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__con_I = VL_RAND_RESET_I(1);
    vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__op_out = VL_RAND_RESET_I(1);
    vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__con_out = VL_RAND_RESET_I(1);
    vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__op_result = VL_RAND_RESET_I(13);
    vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_mmr__DOT__rst = VL_RAND_RESET_I(1);
    vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_mmr__DOT__clk = VL_RAND_RESET_I(1);
    vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_mmr__DOT__cen = VL_RAND_RESET_I(1);
    vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_mmr__DOT__cenop = VL_RAND_RESET_I(1);
    vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_mmr__DOT__din = VL_RAND_RESET_I(8);
    vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_mmr__DOT__write = VL_RAND_RESET_I(1);
    vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_mmr__DOT__addr = VL_RAND_RESET_I(1);
    vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_mmr__DOT__zero = VL_RAND_RESET_I(1);
    vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_mmr__DOT__group = VL_RAND_RESET_I(2);
    vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_mmr__DOT__op = VL_RAND_RESET_I(1);
    vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_mmr__DOT__slot = VL_RAND_RESET_I(18);
    vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_mmr__DOT__rhy_en = VL_RAND_RESET_I(1);
    vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_mmr__DOT__value_A = VL_RAND_RESET_I(8);
    vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_mmr__DOT__value_B = VL_RAND_RESET_I(8);
    vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_mmr__DOT__load_A = VL_RAND_RESET_I(1);
    vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_mmr__DOT__load_B = VL_RAND_RESET_I(1);
    vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_mmr__DOT__flagen_A = VL_RAND_RESET_I(1);
    vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_mmr__DOT__flagen_B = VL_RAND_RESET_I(1);
    vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_mmr__DOT__clr_flag_A = VL_RAND_RESET_I(1);
    vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_mmr__DOT__clr_flag_B = VL_RAND_RESET_I(1);
    vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_mmr__DOT__flag_A = VL_RAND_RESET_I(1);
    vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_mmr__DOT__overflow_A = VL_RAND_RESET_I(1);
    vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_mmr__DOT__fnum_I = VL_RAND_RESET_I(10);
    vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_mmr__DOT__block_I = VL_RAND_RESET_I(3);
    vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_mmr__DOT__mul_II = VL_RAND_RESET_I(4);
    vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_mmr__DOT__viben_I = VL_RAND_RESET_I(1);
    vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_mmr__DOT__wavsel_I = VL_RAND_RESET_I(2);
    vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_mmr__DOT__keyon_I = VL_RAND_RESET_I(1);
    vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_mmr__DOT__en_sus_I = VL_RAND_RESET_I(1);
    vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_mmr__DOT__arate_I = VL_RAND_RESET_I(4);
    vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_mmr__DOT__drate_I = VL_RAND_RESET_I(4);
    vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_mmr__DOT__rrate_I = VL_RAND_RESET_I(4);
    vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_mmr__DOT__sl_I = VL_RAND_RESET_I(4);
    vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_mmr__DOT__ks_II = VL_RAND_RESET_I(1);
    vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_mmr__DOT__tl_IV = VL_RAND_RESET_I(6);
    vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_mmr__DOT__amen_IV = VL_RAND_RESET_I(1);
    vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_mmr__DOT__am_dep = VL_RAND_RESET_I(1);
    vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_mmr__DOT__vib_dep = VL_RAND_RESET_I(1);
    vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_mmr__DOT__ksl_IV = VL_RAND_RESET_I(2);
    vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_mmr__DOT__fb_I = VL_RAND_RESET_I(3);
    vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_mmr__DOT__con_I = VL_RAND_RESET_I(1);
    vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_mmr__DOT__selreg = VL_RAND_RESET_I(8);
    vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_mmr__DOT__din_copy = VL_RAND_RESET_I(8);
    vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_mmr__DOT__csm = VL_RAND_RESET_I(1);
    vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_mmr__DOT__effect = VL_RAND_RESET_I(1);
    vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_mmr__DOT__sel_group = VL_RAND_RESET_I(2);
    vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_mmr__DOT__sel_sub = VL_RAND_RESET_I(3);
    vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_mmr__DOT__up_fnumlo = VL_RAND_RESET_I(1);
    vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_mmr__DOT__up_fnumhi = VL_RAND_RESET_I(1);
    vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_mmr__DOT__up_fbcon = VL_RAND_RESET_I(1);
    vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_mmr__DOT__up_mult = VL_RAND_RESET_I(1);
    vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_mmr__DOT__up_ksl_tl = VL_RAND_RESET_I(1);
    vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_mmr__DOT__up_ar_dr = VL_RAND_RESET_I(1);
    vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_mmr__DOT__up_sl_rr = VL_RAND_RESET_I(1);
    vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_mmr__DOT__up_wav = VL_RAND_RESET_I(1);
    vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_mmr__DOT__wave_mode = VL_RAND_RESET_I(1);
    vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_mmr__DOT__csm_en = VL_RAND_RESET_I(1);
    vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_mmr__DOT__note_sel = VL_RAND_RESET_I(1);
    vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_mmr__DOT__rhy_kon = VL_RAND_RESET_I(5);
    vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_mmr__DOT__u_div__DOT__rst = VL_RAND_RESET_I(1);
    vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_mmr__DOT__u_div__DOT__clk = VL_RAND_RESET_I(1);
    vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_mmr__DOT__u_div__DOT__cen = VL_RAND_RESET_I(1);
    vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_mmr__DOT__u_div__DOT__cenop = VL_RAND_RESET_I(1);
    vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_mmr__DOT__u_div__DOT__cnt = VL_RAND_RESET_I(2);
    vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_mmr__DOT__u_reg__DOT__rst = VL_RAND_RESET_I(1);
    vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_mmr__DOT__u_reg__DOT__clk = VL_RAND_RESET_I(1);
    vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_mmr__DOT__u_reg__DOT__cen = VL_RAND_RESET_I(1);
    vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_mmr__DOT__u_reg__DOT__din = VL_RAND_RESET_I(8);
    vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_mmr__DOT__u_reg__DOT__write = VL_RAND_RESET_I(1);
    vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_mmr__DOT__u_reg__DOT__zero = VL_RAND_RESET_I(1);
    vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_mmr__DOT__u_reg__DOT__group = VL_RAND_RESET_I(2);
    vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_mmr__DOT__u_reg__DOT__op = VL_RAND_RESET_I(1);
    vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_mmr__DOT__u_reg__DOT__slot = VL_RAND_RESET_I(18);
    vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_mmr__DOT__u_reg__DOT__sel_group = VL_RAND_RESET_I(2);
    vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_mmr__DOT__u_reg__DOT__sel_sub = VL_RAND_RESET_I(3);
    vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_mmr__DOT__u_reg__DOT__rhy_en = VL_RAND_RESET_I(1);
    vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_mmr__DOT__u_reg__DOT__rhy_kon = VL_RAND_RESET_I(5);
    vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_mmr__DOT__u_reg__DOT__up_fbcon = VL_RAND_RESET_I(1);
    vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_mmr__DOT__u_reg__DOT__up_fnumlo = VL_RAND_RESET_I(1);
    vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_mmr__DOT__u_reg__DOT__up_fnumhi = VL_RAND_RESET_I(1);
    vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_mmr__DOT__u_reg__DOT__up_mult = VL_RAND_RESET_I(1);
    vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_mmr__DOT__u_reg__DOT__up_ksl_tl = VL_RAND_RESET_I(1);
    vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_mmr__DOT__u_reg__DOT__up_ar_dr = VL_RAND_RESET_I(1);
    vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_mmr__DOT__u_reg__DOT__up_sl_rr = VL_RAND_RESET_I(1);
    vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_mmr__DOT__u_reg__DOT__up_wav = VL_RAND_RESET_I(1);
    vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_mmr__DOT__u_reg__DOT__fnum_I = VL_RAND_RESET_I(10);
    vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_mmr__DOT__u_reg__DOT__block_I = VL_RAND_RESET_I(3);
    vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_mmr__DOT__u_reg__DOT__fb_I = VL_RAND_RESET_I(3);
    vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_mmr__DOT__u_reg__DOT__mul_II = VL_RAND_RESET_I(4);
    vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_mmr__DOT__u_reg__DOT__ksl_IV = VL_RAND_RESET_I(2);
    vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_mmr__DOT__u_reg__DOT__amen_IV = VL_RAND_RESET_I(1);
    vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_mmr__DOT__u_reg__DOT__viben_I = VL_RAND_RESET_I(1);
    vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_mmr__DOT__u_reg__DOT__wavsel_I = VL_RAND_RESET_I(2);
    vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_mmr__DOT__u_reg__DOT__wave_mode = VL_RAND_RESET_I(1);
    vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_mmr__DOT__u_reg__DOT__keyon_I = VL_RAND_RESET_I(1);
    vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_mmr__DOT__u_reg__DOT__tl_IV = VL_RAND_RESET_I(6);
    vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_mmr__DOT__u_reg__DOT__en_sus_I = VL_RAND_RESET_I(1);
    vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_mmr__DOT__u_reg__DOT__arate_I = VL_RAND_RESET_I(4);
    vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_mmr__DOT__u_reg__DOT__drate_I = VL_RAND_RESET_I(4);
    vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_mmr__DOT__u_reg__DOT__rrate_I = VL_RAND_RESET_I(4);
    vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_mmr__DOT__u_reg__DOT__sl_I = VL_RAND_RESET_I(4);
    vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_mmr__DOT__u_reg__DOT__ks_II = VL_RAND_RESET_I(1);
    vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_mmr__DOT__u_reg__DOT__con_I = VL_RAND_RESET_I(1);
    vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_mmr__DOT__u_reg__DOT__subslot = VL_RAND_RESET_I(3);
    vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_mmr__DOT__u_reg__DOT__rhy_csr = VL_RAND_RESET_I(6);
    vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_mmr__DOT__u_reg__DOT__rhy_oen = VL_RAND_RESET_I(1);
    vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_mmr__DOT__u_reg__DOT__match = VL_RAND_RESET_I(1);
    vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_mmr__DOT__u_reg__DOT__next_sub = VL_RAND_RESET_I(3);
    vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_mmr__DOT__u_reg__DOT__next_group = VL_RAND_RESET_I(2);
    vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_mmr__DOT__u_reg__DOT__fb_in = VL_RAND_RESET_I(3);
    vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_mmr__DOT__u_reg__DOT__con_in = VL_RAND_RESET_I(1);
    vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_mmr__DOT__u_reg__DOT__up_fnumlo_ch = VL_RAND_RESET_I(1);
    vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_mmr__DOT__u_reg__DOT__up_fnumhi_ch = VL_RAND_RESET_I(1);
    vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_mmr__DOT__u_reg__DOT__up_fbcon_ch = VL_RAND_RESET_I(1);
    vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_mmr__DOT__u_reg__DOT__update_op_I = VL_RAND_RESET_I(1);
    vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_mmr__DOT__u_reg__DOT__update_op_II = VL_RAND_RESET_I(1);
    vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_mmr__DOT__u_reg__DOT__update_op_III = VL_RAND_RESET_I(1);
    vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_mmr__DOT__u_reg__DOT__update_op_IV = VL_RAND_RESET_I(1);
    vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_mmr__DOT__u_reg__DOT__shift_out = VL_RAND_RESET_Q(34);
    vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_mmr__DOT__u_reg__DOT__en_sus = VL_RAND_RESET_I(1);
    vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_mmr__DOT__u_reg__DOT__chcfg0_out = VL_RAND_RESET_I(18);
    vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_mmr__DOT__u_reg__DOT__chcfg1_out = VL_RAND_RESET_I(18);
    vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_mmr__DOT__u_reg__DOT__chcfg2_out = VL_RAND_RESET_I(18);
    vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_mmr__DOT__u_reg__DOT__chcfg = VL_RAND_RESET_I(18);
    vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_mmr__DOT__u_reg__DOT__chcfg0_in = VL_RAND_RESET_I(18);
    vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_mmr__DOT__u_reg__DOT__chcfg1_in = VL_RAND_RESET_I(18);
    vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_mmr__DOT__u_reg__DOT__chcfg2_in = VL_RAND_RESET_I(18);
    vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_mmr__DOT__u_reg__DOT__chcfg_inmux = VL_RAND_RESET_I(18);
    vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_mmr__DOT__u_reg__DOT__keyon_csr = VL_RAND_RESET_I(1);
    vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_mmr__DOT__u_reg__DOT__con_csr = VL_RAND_RESET_I(1);
    vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_mmr__DOT__u_reg__DOT__disable_con = VL_RAND_RESET_I(1);
    vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_mmr__DOT__u_reg__DOT__u_csr__DOT__rst = VL_RAND_RESET_I(1);
    vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_mmr__DOT__u_reg__DOT__u_csr__DOT__clk = VL_RAND_RESET_I(1);
    vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_mmr__DOT__u_reg__DOT__u_csr__DOT__cen = VL_RAND_RESET_I(1);
    vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_mmr__DOT__u_reg__DOT__u_csr__DOT__din = VL_RAND_RESET_I(8);
    vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_mmr__DOT__u_reg__DOT__u_csr__DOT__shift_out = VL_RAND_RESET_Q(34);
    vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_mmr__DOT__u_reg__DOT__u_csr__DOT__up_mult = VL_RAND_RESET_I(1);
    vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_mmr__DOT__u_reg__DOT__u_csr__DOT__up_ksl_tl = VL_RAND_RESET_I(1);
    vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_mmr__DOT__u_reg__DOT__u_csr__DOT__up_ar_dr = VL_RAND_RESET_I(1);
    vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_mmr__DOT__u_reg__DOT__u_csr__DOT__up_sl_rr = VL_RAND_RESET_I(1);
    vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_mmr__DOT__u_reg__DOT__u_csr__DOT__up_wav = VL_RAND_RESET_I(1);
    vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_mmr__DOT__u_reg__DOT__u_csr__DOT__update_op_I = VL_RAND_RESET_I(1);
    vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_mmr__DOT__u_reg__DOT__u_csr__DOT__update_op_II = VL_RAND_RESET_I(1);
    vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_mmr__DOT__u_reg__DOT__u_csr__DOT__update_op_IV = VL_RAND_RESET_I(1);
    vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_mmr__DOT__u_reg__DOT__u_csr__DOT__regop_in = VL_RAND_RESET_Q(34);
    vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_mmr__DOT__u_reg__DOT__u_csr__DOT__up_mult_I = VL_RAND_RESET_I(1);
    vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_mmr__DOT__u_reg__DOT__u_csr__DOT__up_mult_II = VL_RAND_RESET_I(1);
    vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_mmr__DOT__u_reg__DOT__u_csr__DOT__up_mult_IV = VL_RAND_RESET_I(1);
    vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_mmr__DOT__u_reg__DOT__u_csr__DOT__up_ksl_tl_IV = VL_RAND_RESET_I(1);
    vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_mmr__DOT__u_reg__DOT__u_csr__DOT__up_ar_dr_op = VL_RAND_RESET_I(1);
    vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_mmr__DOT__u_reg__DOT__u_csr__DOT__up_sl_rr_op = VL_RAND_RESET_I(1);
    vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_mmr__DOT__u_reg__DOT__u_csr__DOT__up_wav_I = VL_RAND_RESET_I(1);
    vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_mmr__DOT__u_reg__DOT__u_csr__DOT__u_regch__DOT__rst = VL_RAND_RESET_I(1);
    vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_mmr__DOT__u_reg__DOT__u_csr__DOT__u_regch__DOT__clk = VL_RAND_RESET_I(1);
    vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_mmr__DOT__u_reg__DOT__u_csr__DOT__u_regch__DOT__cen = VL_RAND_RESET_I(1);
    vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_mmr__DOT__u_reg__DOT__u_csr__DOT__u_regch__DOT__din = VL_RAND_RESET_Q(34);
    vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_mmr__DOT__u_reg__DOT__u_csr__DOT__u_regch__DOT__drop = VL_RAND_RESET_Q(34);
    for (int __Vi0 = 0; __Vi0 < 34; ++__Vi0) {
        vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_mmr__DOT__u_reg__DOT__u_csr__DOT__u_regch__DOT__bits[__Vi0] = VL_RAND_RESET_I(18);
    }
    vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_mmr__DOT__u_reg__DOT__u_csr__DOT__u_regch__DOT__k = VL_RAND_RESET_I(32);
    vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_mmr__DOT__u_reg__DOT__u_group0__DOT__rst = VL_RAND_RESET_I(1);
    vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_mmr__DOT__u_reg__DOT__u_group0__DOT__clk = VL_RAND_RESET_I(1);
    vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_mmr__DOT__u_reg__DOT__u_group0__DOT__cen = VL_RAND_RESET_I(1);
    vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_mmr__DOT__u_reg__DOT__u_group0__DOT__din = VL_RAND_RESET_I(18);
    vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_mmr__DOT__u_reg__DOT__u_group0__DOT__drop = VL_RAND_RESET_I(18);
    for (int __Vi0 = 0; __Vi0 < 18; ++__Vi0) {
        vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_mmr__DOT__u_reg__DOT__u_group0__DOT__bits[__Vi0] = VL_RAND_RESET_I(3);
    }
    vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_mmr__DOT__u_reg__DOT__u_group0__DOT__k = VL_RAND_RESET_I(32);
    vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_mmr__DOT__u_reg__DOT__u_group1__DOT__rst = VL_RAND_RESET_I(1);
    vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_mmr__DOT__u_reg__DOT__u_group1__DOT__clk = VL_RAND_RESET_I(1);
    vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_mmr__DOT__u_reg__DOT__u_group1__DOT__cen = VL_RAND_RESET_I(1);
    vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_mmr__DOT__u_reg__DOT__u_group1__DOT__din = VL_RAND_RESET_I(18);
    vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_mmr__DOT__u_reg__DOT__u_group1__DOT__drop = VL_RAND_RESET_I(18);
    for (int __Vi0 = 0; __Vi0 < 18; ++__Vi0) {
        vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_mmr__DOT__u_reg__DOT__u_group1__DOT__bits[__Vi0] = VL_RAND_RESET_I(3);
    }
    vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_mmr__DOT__u_reg__DOT__u_group1__DOT__k = VL_RAND_RESET_I(32);
    vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_mmr__DOT__u_reg__DOT__u_group2__DOT__rst = VL_RAND_RESET_I(1);
    vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_mmr__DOT__u_reg__DOT__u_group2__DOT__clk = VL_RAND_RESET_I(1);
    vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_mmr__DOT__u_reg__DOT__u_group2__DOT__cen = VL_RAND_RESET_I(1);
    vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_mmr__DOT__u_reg__DOT__u_group2__DOT__din = VL_RAND_RESET_I(18);
    vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_mmr__DOT__u_reg__DOT__u_group2__DOT__drop = VL_RAND_RESET_I(18);
    for (int __Vi0 = 0; __Vi0 < 18; ++__Vi0) {
        vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_mmr__DOT__u_reg__DOT__u_group2__DOT__bits[__Vi0] = VL_RAND_RESET_I(3);
    }
    vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_mmr__DOT__u_reg__DOT__u_group2__DOT__k = VL_RAND_RESET_I(32);
    vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_timers__DOT__clk = VL_RAND_RESET_I(1);
    vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_timers__DOT__rst = VL_RAND_RESET_I(1);
    vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_timers__DOT__cenop = VL_RAND_RESET_I(1);
    vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_timers__DOT__zero = VL_RAND_RESET_I(1);
    vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_timers__DOT__value_A = VL_RAND_RESET_I(8);
    vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_timers__DOT__value_B = VL_RAND_RESET_I(8);
    vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_timers__DOT__load_A = VL_RAND_RESET_I(1);
    vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_timers__DOT__load_B = VL_RAND_RESET_I(1);
    vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_timers__DOT__clr_flag_A = VL_RAND_RESET_I(1);
    vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_timers__DOT__clr_flag_B = VL_RAND_RESET_I(1);
    vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_timers__DOT__flag_A = VL_RAND_RESET_I(1);
    vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_timers__DOT__flag_B = VL_RAND_RESET_I(1);
    vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_timers__DOT__flagen_A = VL_RAND_RESET_I(1);
    vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_timers__DOT__flagen_B = VL_RAND_RESET_I(1);
    vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_timers__DOT__overflow_A = VL_RAND_RESET_I(1);
    vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_timers__DOT__irq_n = VL_RAND_RESET_I(1);
    vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_timers__DOT__pre_A = VL_RAND_RESET_I(1);
    vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_timers__DOT__pre_B = VL_RAND_RESET_I(1);
    vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_timers__DOT__timer_A__DOT__clk = VL_RAND_RESET_I(1);
    vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_timers__DOT__timer_A__DOT__rst = VL_RAND_RESET_I(1);
    vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_timers__DOT__timer_A__DOT__cenop = VL_RAND_RESET_I(1);
    vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_timers__DOT__timer_A__DOT__zero = VL_RAND_RESET_I(1);
    vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_timers__DOT__timer_A__DOT__start_value = VL_RAND_RESET_I(8);
    vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_timers__DOT__timer_A__DOT__load = VL_RAND_RESET_I(1);
    vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_timers__DOT__timer_A__DOT__clr_flag = VL_RAND_RESET_I(1);
    vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_timers__DOT__timer_A__DOT__flag = VL_RAND_RESET_I(1);
    vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_timers__DOT__timer_A__DOT__overflow = VL_RAND_RESET_I(1);
    vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_timers__DOT__timer_A__DOT__cnt = VL_RAND_RESET_I(8);
    vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_timers__DOT__timer_A__DOT__next = VL_RAND_RESET_I(8);
    vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_timers__DOT__timer_A__DOT__init = VL_RAND_RESET_I(8);
    vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_timers__DOT__timer_A__DOT__free_cnt = VL_RAND_RESET_I(2);
    vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_timers__DOT__timer_A__DOT__free_next = VL_RAND_RESET_I(2);
    vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_timers__DOT__timer_A__DOT__load_l = VL_RAND_RESET_I(1);
    vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_timers__DOT__timer_A__DOT__free_ov = VL_RAND_RESET_I(1);
    vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_timers__DOT__timer_B__DOT__clk = VL_RAND_RESET_I(1);
    vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_timers__DOT__timer_B__DOT__rst = VL_RAND_RESET_I(1);
    vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_timers__DOT__timer_B__DOT__cenop = VL_RAND_RESET_I(1);
    vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_timers__DOT__timer_B__DOT__zero = VL_RAND_RESET_I(1);
    vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_timers__DOT__timer_B__DOT__start_value = VL_RAND_RESET_I(8);
    vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_timers__DOT__timer_B__DOT__load = VL_RAND_RESET_I(1);
    vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_timers__DOT__timer_B__DOT__clr_flag = VL_RAND_RESET_I(1);
    vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_timers__DOT__timer_B__DOT__flag = VL_RAND_RESET_I(1);
    vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_timers__DOT__timer_B__DOT__overflow = VL_RAND_RESET_I(1);
    vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_timers__DOT__timer_B__DOT__cnt = VL_RAND_RESET_I(8);
    vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_timers__DOT__timer_B__DOT__next = VL_RAND_RESET_I(8);
    vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_timers__DOT__timer_B__DOT__init = VL_RAND_RESET_I(8);
    vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_timers__DOT__timer_B__DOT__free_cnt = VL_RAND_RESET_I(4);
    vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_timers__DOT__timer_B__DOT__free_next = VL_RAND_RESET_I(4);
    vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_timers__DOT__timer_B__DOT__load_l = VL_RAND_RESET_I(1);
    vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_timers__DOT__timer_B__DOT__free_ov = VL_RAND_RESET_I(1);
    vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_lfo__DOT__rst = VL_RAND_RESET_I(1);
    vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_lfo__DOT__clk = VL_RAND_RESET_I(1);
    vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_lfo__DOT__cenop = VL_RAND_RESET_I(1);
    vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_lfo__DOT__slot = VL_RAND_RESET_I(18);
    vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_lfo__DOT__vib_cnt = VL_RAND_RESET_I(3);
    vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_lfo__DOT__trem = VL_RAND_RESET_I(4);
    vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_lfo__DOT__cnt = VL_RAND_RESET_I(13);
    vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_lfo__DOT__am_inc = VL_RAND_RESET_I(1);
    vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_lfo__DOT__am_incen = VL_RAND_RESET_I(1);
    vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_lfo__DOT__am_dir = VL_RAND_RESET_I(1);
    vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_lfo__DOT__am_step = VL_RAND_RESET_I(1);
    vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_lfo__DOT__am_bit = VL_RAND_RESET_I(2);
    vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_lfo__DOT__am_carry = VL_RAND_RESET_I(1);
    vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_lfo__DOT__am_cnt = VL_RAND_RESET_I(9);
    vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_lfo__DOT__next = VL_RAND_RESET_I(13);
    vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_pg__DOT__rst = VL_RAND_RESET_I(1);
    vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_pg__DOT__clk = VL_RAND_RESET_I(1);
    vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_pg__DOT__cenop = VL_RAND_RESET_I(1);
    vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_pg__DOT__slot = VL_RAND_RESET_I(18);
    vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_pg__DOT__rhy_en = VL_RAND_RESET_I(1);
    vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_pg__DOT__fnum_I = VL_RAND_RESET_I(10);
    vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_pg__DOT__block_I = VL_RAND_RESET_I(3);
    vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_pg__DOT__mul_II = VL_RAND_RESET_I(4);
    vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_pg__DOT__vib_cnt = VL_RAND_RESET_I(3);
    vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_pg__DOT__vib_dep = VL_RAND_RESET_I(1);
    vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_pg__DOT__viben_I = VL_RAND_RESET_I(1);
    vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_pg__DOT__pg_rst_II = VL_RAND_RESET_I(1);
    vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_pg__DOT__keycode_II = VL_RAND_RESET_I(4);
    vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_pg__DOT__phase_IV = VL_RAND_RESET_I(10);
    vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_pg__DOT__keycode_I = VL_RAND_RESET_I(4);
    vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_pg__DOT__phinc_I = VL_RAND_RESET_I(17);
    vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_pg__DOT__phinc_II = VL_RAND_RESET_I(17);
    vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_pg__DOT__phase_drop = VL_RAND_RESET_I(19);
    vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_pg__DOT__phase_in = VL_RAND_RESET_I(19);
    vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_pg__DOT__phase_II = VL_RAND_RESET_I(10);
    vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_pg__DOT__noise = VL_RAND_RESET_I(1);
    vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_pg__DOT__hh = VL_RAND_RESET_I(10);
    vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_pg__DOT__tc = VL_RAND_RESET_I(10);
    vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_pg__DOT__rm_xor = VL_RAND_RESET_I(1);
    vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_pg__DOT__hh_en = VL_RAND_RESET_I(1);
    vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_pg__DOT__sd_en = VL_RAND_RESET_I(1);
    vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_pg__DOT__tc_en = VL_RAND_RESET_I(1);
    vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_pg__DOT__u_noise__DOT__rst = VL_RAND_RESET_I(1);
    vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_pg__DOT__u_noise__DOT__clk = VL_RAND_RESET_I(1);
    vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_pg__DOT__u_noise__DOT__cen = VL_RAND_RESET_I(1);
    vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_pg__DOT__u_noise__DOT__noise = VL_RAND_RESET_I(1);
    vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_pg__DOT__u_noise__DOT__no = VL_RAND_RESET_I(23);
    vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_pg__DOT__u_noise__DOT__nbit = VL_RAND_RESET_I(1);
    vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_pg__DOT__u_comb__DOT__block = VL_RAND_RESET_I(3);
    vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_pg__DOT__u_comb__DOT__fnum = VL_RAND_RESET_I(10);
    vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_pg__DOT__u_comb__DOT__vib_cnt = VL_RAND_RESET_I(3);
    vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_pg__DOT__u_comb__DOT__vib_dep = VL_RAND_RESET_I(1);
    vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_pg__DOT__u_comb__DOT__viben = VL_RAND_RESET_I(1);
    vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_pg__DOT__u_comb__DOT__keycode = VL_RAND_RESET_I(4);
    vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_pg__DOT__u_comb__DOT__phinc_out = VL_RAND_RESET_I(17);
    vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_pg__DOT__u_comb__DOT__mul = VL_RAND_RESET_I(4);
    vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_pg__DOT__u_comb__DOT__phase_in = VL_RAND_RESET_I(19);
    vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_pg__DOT__u_comb__DOT__pg_rst = VL_RAND_RESET_I(1);
    vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_pg__DOT__u_comb__DOT__phinc_in = VL_RAND_RESET_I(17);
    vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_pg__DOT__u_comb__DOT__noise = VL_RAND_RESET_I(1);
    vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_pg__DOT__u_comb__DOT__hh = VL_RAND_RESET_I(10);
    vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_pg__DOT__u_comb__DOT__hh_en = VL_RAND_RESET_I(1);
    vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_pg__DOT__u_comb__DOT__tc_en = VL_RAND_RESET_I(1);
    vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_pg__DOT__u_comb__DOT__sd_en = VL_RAND_RESET_I(1);
    vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_pg__DOT__u_comb__DOT__rm_xor = VL_RAND_RESET_I(1);
    vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_pg__DOT__u_comb__DOT__phase_out = VL_RAND_RESET_I(19);
    vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_pg__DOT__u_comb__DOT__phase_op = VL_RAND_RESET_I(10);
    vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_pg__DOT__u_comb__DOT__pm_offset = VL_RAND_RESET_I(4);
    vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_pg__DOT__u_comb__DOT__phase_pre = VL_RAND_RESET_I(10);
    vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_pg__DOT__u_comb__DOT__u_pm__DOT__vib_cnt = VL_RAND_RESET_I(3);
    vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_pg__DOT__u_comb__DOT__u_pm__DOT__fnum = VL_RAND_RESET_I(10);
    vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_pg__DOT__u_comb__DOT__u_pm__DOT__vib_dep = VL_RAND_RESET_I(1);
    vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_pg__DOT__u_comb__DOT__u_pm__DOT__viben = VL_RAND_RESET_I(1);
    vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_pg__DOT__u_comb__DOT__u_pm__DOT__pm_offset = VL_RAND_RESET_I(4);
    vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_pg__DOT__u_comb__DOT__u_pm__DOT__range = VL_RAND_RESET_I(3);
    vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_pg__DOT__u_comb__DOT__u_inc__DOT__block = VL_RAND_RESET_I(3);
    vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_pg__DOT__u_comb__DOT__u_inc__DOT__fnum = VL_RAND_RESET_I(10);
    vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_pg__DOT__u_comb__DOT__u_inc__DOT__pm_offset = VL_RAND_RESET_I(4);
    vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_pg__DOT__u_comb__DOT__u_inc__DOT__phinc_pure = VL_RAND_RESET_I(17);
    vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_pg__DOT__u_comb__DOT__u_inc__DOT__freq = VL_RAND_RESET_I(17);
    vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_pg__DOT__u_comb__DOT__u_sum__DOT__mul = VL_RAND_RESET_I(4);
    vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_pg__DOT__u_comb__DOT__u_sum__DOT__phase_in = VL_RAND_RESET_I(19);
    vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_pg__DOT__u_comb__DOT__u_sum__DOT__pg_rst = VL_RAND_RESET_I(1);
    vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_pg__DOT__u_comb__DOT__u_sum__DOT__phinc_pure = VL_RAND_RESET_I(17);
    vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_pg__DOT__u_comb__DOT__u_sum__DOT__phase_out = VL_RAND_RESET_I(19);
    vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_pg__DOT__u_comb__DOT__u_sum__DOT__phase_op = VL_RAND_RESET_I(10);
    vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_pg__DOT__u_comb__DOT__u_sum__DOT__phinc_mul = VL_RAND_RESET_I(22);
    for (int __Vi0 = 0; __Vi0 < 16; ++__Vi0) {
        vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_pg__DOT__u_comb__DOT__u_sum__DOT__factor[__Vi0] = VL_RAND_RESET_I(5);
    }
    vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_pg__DOT__u_comb__DOT__u_rhy__DOT__phase_pre = VL_RAND_RESET_I(10);
    vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_pg__DOT__u_comb__DOT__u_rhy__DOT__noise = VL_RAND_RESET_I(1);
    vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_pg__DOT__u_comb__DOT__u_rhy__DOT__hh = VL_RAND_RESET_I(10);
    vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_pg__DOT__u_comb__DOT__u_rhy__DOT__hh_en = VL_RAND_RESET_I(1);
    vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_pg__DOT__u_comb__DOT__u_rhy__DOT__tc_en = VL_RAND_RESET_I(1);
    vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_pg__DOT__u_comb__DOT__u_rhy__DOT__sd_en = VL_RAND_RESET_I(1);
    vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_pg__DOT__u_comb__DOT__u_rhy__DOT__rm_xor = VL_RAND_RESET_I(1);
    vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_pg__DOT__u_comb__DOT__u_rhy__DOT__phase_op = VL_RAND_RESET_I(10);
    vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_pg__DOT__u_phsh__DOT__rst = VL_RAND_RESET_I(1);
    vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_pg__DOT__u_phsh__DOT__clk = VL_RAND_RESET_I(1);
    vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_pg__DOT__u_phsh__DOT__cen = VL_RAND_RESET_I(1);
    vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_pg__DOT__u_phsh__DOT__din = VL_RAND_RESET_I(19);
    vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_pg__DOT__u_phsh__DOT__drop = VL_RAND_RESET_I(19);
    for (int __Vi0 = 0; __Vi0 < 19; ++__Vi0) {
        vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_pg__DOT__u_phsh__DOT__bits[__Vi0] = VL_RAND_RESET_I(18);
    }
    vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_pg__DOT__u_phsh__DOT__k = VL_RAND_RESET_I(32);
    vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_pg__DOT__u_pad__DOT__rst = VL_RAND_RESET_I(1);
    vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_pg__DOT__u_pad__DOT__clk = VL_RAND_RESET_I(1);
    vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_pg__DOT__u_pad__DOT__cen = VL_RAND_RESET_I(1);
    vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_pg__DOT__u_pad__DOT__din = VL_RAND_RESET_I(10);
    vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_pg__DOT__u_pad__DOT__drop = VL_RAND_RESET_I(10);
    for (int __Vi0 = 0; __Vi0 < 10; ++__Vi0) {
        vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_pg__DOT__u_pad__DOT__bits[__Vi0] = VL_RAND_RESET_I(2);
    }
    vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_pg__DOT__u_pad__DOT__k = VL_RAND_RESET_I(32);
    vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_eg__DOT__rst = VL_RAND_RESET_I(1);
    vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_eg__DOT__clk = VL_RAND_RESET_I(1);
    vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_eg__DOT__cenop = VL_RAND_RESET_I(1);
    vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_eg__DOT__zero = VL_RAND_RESET_I(1);
    vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_eg__DOT__eg_stop = VL_RAND_RESET_I(1);
    vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_eg__DOT__en_sus_I = VL_RAND_RESET_I(1);
    vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_eg__DOT__keycode_II = VL_RAND_RESET_I(4);
    vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_eg__DOT__arate_I = VL_RAND_RESET_I(4);
    vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_eg__DOT__drate_I = VL_RAND_RESET_I(4);
    vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_eg__DOT__rrate_I = VL_RAND_RESET_I(4);
    vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_eg__DOT__sl_I = VL_RAND_RESET_I(4);
    vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_eg__DOT__ksr_II = VL_RAND_RESET_I(1);
    vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_eg__DOT__keyon_I = VL_RAND_RESET_I(1);
    vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_eg__DOT__fnum_I = VL_RAND_RESET_I(10);
    vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_eg__DOT__block_I = VL_RAND_RESET_I(3);
    vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_eg__DOT__lfo_mod = VL_RAND_RESET_I(4);
    vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_eg__DOT__amsen_IV = VL_RAND_RESET_I(1);
    vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_eg__DOT__ams_IV = VL_RAND_RESET_I(1);
    vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_eg__DOT__tl_IV = VL_RAND_RESET_I(6);
    vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_eg__DOT__ksl_IV = VL_RAND_RESET_I(2);
    vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_eg__DOT__eg_V = VL_RAND_RESET_I(10);
    vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_eg__DOT__pg_rst_II = VL_RAND_RESET_I(1);
    vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_eg__DOT__eg_cnt = VL_RAND_RESET_I(15);
    vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_eg__DOT____Vcellinp__u_egcnt__cen = VL_RAND_RESET_I(1);
    vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_eg__DOT__keyon_last_I = VL_RAND_RESET_I(1);
    vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_eg__DOT__keyon_now_I = VL_RAND_RESET_I(1);
    vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_eg__DOT__keyoff_now_I = VL_RAND_RESET_I(1);
    vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_eg__DOT__cnt_in_II = VL_RAND_RESET_I(1);
    vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_eg__DOT__cnt_lsb_II = VL_RAND_RESET_I(1);
    vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_eg__DOT__step_II = VL_RAND_RESET_I(1);
    vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_eg__DOT__pg_rst_I = VL_RAND_RESET_I(1);
    vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_eg__DOT__state_in_I = VL_RAND_RESET_I(3);
    vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_eg__DOT__state_next_I = VL_RAND_RESET_I(3);
    vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_eg__DOT__attack_II = VL_RAND_RESET_I(1);
    vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_eg__DOT__attack_III = VL_RAND_RESET_I(1);
    vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_eg__DOT__base_rate_I = VL_RAND_RESET_I(5);
    vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_eg__DOT__base_rate_II = VL_RAND_RESET_I(5);
    vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_eg__DOT__rate_out_II = VL_RAND_RESET_I(6);
    vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_eg__DOT__rate_in_III = VL_RAND_RESET_I(5);
    vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_eg__DOT__step_III = VL_RAND_RESET_I(1);
    vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_eg__DOT__sum_out_II = VL_RAND_RESET_I(1);
    vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_eg__DOT__sum_in_III = VL_RAND_RESET_I(1);
    vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_eg__DOT__eg_in_I = VL_RAND_RESET_I(10);
    vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_eg__DOT__pure_eg_out_III = VL_RAND_RESET_I(10);
    vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_eg__DOT__eg_next_III = VL_RAND_RESET_I(10);
    vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_eg__DOT__eg_out_IV = VL_RAND_RESET_I(10);
    vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_eg__DOT__eg_in_II = VL_RAND_RESET_I(10);
    vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_eg__DOT__eg_in_III = VL_RAND_RESET_I(10);
    vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_eg__DOT__eg_in_IV = VL_RAND_RESET_I(10);
    vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_eg__DOT__keycode_III = VL_RAND_RESET_I(4);
    vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_eg__DOT__keycode_IV = VL_RAND_RESET_I(4);
    vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_eg__DOT__fnum_IV = VL_RAND_RESET_I(4);
    vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_eg__DOT__block_IV = VL_RAND_RESET_I(3);
    vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_eg__DOT__u_egcnt__DOT__rst = VL_RAND_RESET_I(1);
    vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_eg__DOT__u_egcnt__DOT__clk = VL_RAND_RESET_I(1);
    vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_eg__DOT__u_egcnt__DOT__cen = VL_RAND_RESET_I(1);
    vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_eg__DOT__u_egcnt__DOT__zero = VL_RAND_RESET_I(1);
    vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_eg__DOT__u_egcnt__DOT__eg_cnt = VL_RAND_RESET_I(15);
    vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_eg__DOT__u_comb__DOT__keyon_now = VL_RAND_RESET_I(1);
    vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_eg__DOT__u_comb__DOT__keyoff_now = VL_RAND_RESET_I(1);
    vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_eg__DOT__u_comb__DOT__state_in = VL_RAND_RESET_I(3);
    vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_eg__DOT__u_comb__DOT__eg_in = VL_RAND_RESET_I(10);
    vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_eg__DOT__u_comb__DOT__en_sus = VL_RAND_RESET_I(1);
    vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_eg__DOT__u_comb__DOT__arate = VL_RAND_RESET_I(4);
    vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_eg__DOT__u_comb__DOT__drate = VL_RAND_RESET_I(4);
    vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_eg__DOT__u_comb__DOT__rrate = VL_RAND_RESET_I(4);
    vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_eg__DOT__u_comb__DOT__sl = VL_RAND_RESET_I(4);
    vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_eg__DOT__u_comb__DOT__base_rate = VL_RAND_RESET_I(5);
    vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_eg__DOT__u_comb__DOT__state_next = VL_RAND_RESET_I(3);
    vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_eg__DOT__u_comb__DOT__pg_rst = VL_RAND_RESET_I(1);
    vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_eg__DOT__u_comb__DOT__step_attack = VL_RAND_RESET_I(1);
    vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_eg__DOT__u_comb__DOT__step_rate_in = VL_RAND_RESET_I(5);
    vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_eg__DOT__u_comb__DOT__keycode = VL_RAND_RESET_I(4);
    vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_eg__DOT__u_comb__DOT__eg_cnt = VL_RAND_RESET_I(15);
    vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_eg__DOT__u_comb__DOT__cnt_in = VL_RAND_RESET_I(1);
    vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_eg__DOT__u_comb__DOT__ksr = VL_RAND_RESET_I(1);
    vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_eg__DOT__u_comb__DOT__cnt_lsb = VL_RAND_RESET_I(1);
    vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_eg__DOT__u_comb__DOT__step = VL_RAND_RESET_I(1);
    vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_eg__DOT__u_comb__DOT__step_rate_out = VL_RAND_RESET_I(6);
    vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_eg__DOT__u_comb__DOT__sum_up_out = VL_RAND_RESET_I(1);
    vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_eg__DOT__u_comb__DOT__pure_attack = VL_RAND_RESET_I(1);
    vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_eg__DOT__u_comb__DOT__pure_step = VL_RAND_RESET_I(1);
    vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_eg__DOT__u_comb__DOT__pure_rate = VL_RAND_RESET_I(5);
    vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_eg__DOT__u_comb__DOT__pure_eg_in = VL_RAND_RESET_I(10);
    vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_eg__DOT__u_comb__DOT__pure_eg_out = VL_RAND_RESET_I(10);
    vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_eg__DOT__u_comb__DOT__sum_up_in = VL_RAND_RESET_I(1);
    vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_eg__DOT__u_comb__DOT__lfo_mod = VL_RAND_RESET_I(4);
    vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_eg__DOT__u_comb__DOT__fnum = VL_RAND_RESET_I(4);
    vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_eg__DOT__u_comb__DOT__block = VL_RAND_RESET_I(3);
    vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_eg__DOT__u_comb__DOT__amsen = VL_RAND_RESET_I(1);
    vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_eg__DOT__u_comb__DOT__ams = VL_RAND_RESET_I(1);
    vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_eg__DOT__u_comb__DOT__tl = VL_RAND_RESET_I(6);
    vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_eg__DOT__u_comb__DOT__ksl = VL_RAND_RESET_I(2);
    vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_eg__DOT__u_comb__DOT__final_keycode = VL_RAND_RESET_I(4);
    vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_eg__DOT__u_comb__DOT__final_eg_in = VL_RAND_RESET_I(10);
    vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_eg__DOT__u_comb__DOT__final_eg_out = VL_RAND_RESET_I(10);
    vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_eg__DOT__u_comb__DOT__egin = VL_RAND_RESET_I(10);
    vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_eg__DOT__u_comb__DOT__egout = VL_RAND_RESET_I(10);
    vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_eg__DOT__u_comb__DOT__u_ctrl__DOT__keyon_now = VL_RAND_RESET_I(1);
    vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_eg__DOT__u_comb__DOT__u_ctrl__DOT__keyoff_now = VL_RAND_RESET_I(1);
    vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_eg__DOT__u_comb__DOT__u_ctrl__DOT__state_in = VL_RAND_RESET_I(3);
    vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_eg__DOT__u_comb__DOT__u_ctrl__DOT__eg = VL_RAND_RESET_I(10);
    vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_eg__DOT__u_comb__DOT__u_ctrl__DOT__en_sus = VL_RAND_RESET_I(1);
    vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_eg__DOT__u_comb__DOT__u_ctrl__DOT__arate = VL_RAND_RESET_I(4);
    vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_eg__DOT__u_comb__DOT__u_ctrl__DOT__drate = VL_RAND_RESET_I(4);
    vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_eg__DOT__u_comb__DOT__u_ctrl__DOT__rrate = VL_RAND_RESET_I(4);
    vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_eg__DOT__u_comb__DOT__u_ctrl__DOT__sl = VL_RAND_RESET_I(4);
    vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_eg__DOT__u_comb__DOT__u_ctrl__DOT__base_rate = VL_RAND_RESET_I(5);
    vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_eg__DOT__u_comb__DOT__u_ctrl__DOT__state_next = VL_RAND_RESET_I(3);
    vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_eg__DOT__u_comb__DOT__u_ctrl__DOT__pg_rst = VL_RAND_RESET_I(1);
    vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_eg__DOT__u_comb__DOT__u_ctrl__DOT__sustain = VL_RAND_RESET_I(5);
    vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_eg__DOT__u_comb__DOT__u_step__DOT__attack = VL_RAND_RESET_I(1);
    vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_eg__DOT__u_comb__DOT__u_step__DOT__base_rate = VL_RAND_RESET_I(5);
    vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_eg__DOT__u_comb__DOT__u_step__DOT__keycode = VL_RAND_RESET_I(4);
    vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_eg__DOT__u_comb__DOT__u_step__DOT__eg_cnt = VL_RAND_RESET_I(15);
    vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_eg__DOT__u_comb__DOT__u_step__DOT__cnt_in = VL_RAND_RESET_I(1);
    vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_eg__DOT__u_comb__DOT__u_step__DOT__ksr = VL_RAND_RESET_I(1);
    vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_eg__DOT__u_comb__DOT__u_step__DOT__cnt_lsb = VL_RAND_RESET_I(1);
    vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_eg__DOT__u_comb__DOT__u_step__DOT__step = VL_RAND_RESET_I(1);
    vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_eg__DOT__u_comb__DOT__u_step__DOT__rate = VL_RAND_RESET_I(6);
    vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_eg__DOT__u_comb__DOT__u_step__DOT__sum_up = VL_RAND_RESET_I(1);
    vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_eg__DOT__u_comb__DOT__u_step__DOT__pre_rate = VL_RAND_RESET_I(7);
    vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_eg__DOT__u_comb__DOT__u_step__DOT__cnt = VL_RAND_RESET_I(3);
    vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_eg__DOT__u_comb__DOT__u_step__DOT__mux_sel = VL_RAND_RESET_I(5);
    vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_eg__DOT__u_comb__DOT__u_step__DOT__step_idx = VL_RAND_RESET_I(8);
    vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_eg__DOT__u_comb__DOT__u_pure__DOT__attack = VL_RAND_RESET_I(1);
    vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_eg__DOT__u_comb__DOT__u_pure__DOT__step = VL_RAND_RESET_I(1);
    vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_eg__DOT__u_comb__DOT__u_pure__DOT__rate = VL_RAND_RESET_I(5);
    vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_eg__DOT__u_comb__DOT__u_pure__DOT__eg_in = VL_RAND_RESET_I(10);
    vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_eg__DOT__u_comb__DOT__u_pure__DOT__sum_up = VL_RAND_RESET_I(1);
    vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_eg__DOT__u_comb__DOT__u_pure__DOT__eg_pure = VL_RAND_RESET_I(10);
    vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_eg__DOT__u_comb__DOT__u_pure__DOT__dr_sum = VL_RAND_RESET_I(4);
    vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_eg__DOT__u_comb__DOT__u_pure__DOT__dr_adj = VL_RAND_RESET_I(10);
    vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_eg__DOT__u_comb__DOT__u_pure__DOT__dr_result = VL_RAND_RESET_I(11);
    vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_eg__DOT__u_comb__DOT__u_pure__DOT__ar_sum0 = VL_RAND_RESET_I(8);
    vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_eg__DOT__u_comb__DOT__u_pure__DOT__ar_sum1 = VL_RAND_RESET_I(9);
    vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_eg__DOT__u_comb__DOT__u_pure__DOT__ar_result = VL_RAND_RESET_I(11);
    vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_eg__DOT__u_comb__DOT__u_pure__DOT__ar_sum = VL_RAND_RESET_I(10);
    vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_eg__DOT__u_comb__DOT__u_pure__DOT__eg_pre_fastar = VL_RAND_RESET_I(10);
    vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_eg__DOT__u_comb__DOT__u_final__DOT__lfo_mod = VL_RAND_RESET_I(4);
    vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_eg__DOT__u_comb__DOT__u_final__DOT__fnum = VL_RAND_RESET_I(4);
    vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_eg__DOT__u_comb__DOT__u_final__DOT__block = VL_RAND_RESET_I(3);
    vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_eg__DOT__u_comb__DOT__u_final__DOT__amsen = VL_RAND_RESET_I(1);
    vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_eg__DOT__u_comb__DOT__u_final__DOT__ams = VL_RAND_RESET_I(1);
    vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_eg__DOT__u_comb__DOT__u_final__DOT__tl = VL_RAND_RESET_I(6);
    vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_eg__DOT__u_comb__DOT__u_final__DOT__ksl = VL_RAND_RESET_I(2);
    vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_eg__DOT__u_comb__DOT__u_final__DOT__keycode = VL_RAND_RESET_I(4);
    vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_eg__DOT__u_comb__DOT__u_final__DOT__eg_pure_in = VL_RAND_RESET_I(10);
    vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_eg__DOT__u_comb__DOT__u_final__DOT__eg_limited = VL_RAND_RESET_I(10);
    vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_eg__DOT__u_comb__DOT__u_final__DOT__am_final = VL_RAND_RESET_I(6);
    vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_eg__DOT__u_comb__DOT__u_final__DOT__sum_eg_tl = VL_RAND_RESET_I(12);
    vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_eg__DOT__u_comb__DOT__u_final__DOT__sum_eg_tl_am = VL_RAND_RESET_I(12);
    vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_eg__DOT__u_comb__DOT__u_final__DOT__ksl_dB = VL_RAND_RESET_I(9);
    for (int __Vi0 = 0; __Vi0 < 16; ++__Vi0) {
        vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_eg__DOT__u_comb__DOT__u_final__DOT__ksl_lut[__Vi0] = VL_RAND_RESET_I(7);
    }
    vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_eg__DOT__u_comb__DOT__u_final__DOT__ksl_base = VL_RAND_RESET_I(8);
    vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_eg__DOT__u_cntsh__DOT__clk = VL_RAND_RESET_I(1);
    vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_eg__DOT__u_cntsh__DOT__cen = VL_RAND_RESET_I(1);
    vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_eg__DOT__u_cntsh__DOT__din = VL_RAND_RESET_I(1);
    vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_eg__DOT__u_cntsh__DOT__drop = VL_RAND_RESET_I(1);
    for (int __Vi0 = 0; __Vi0 < 1; ++__Vi0) {
        vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_eg__DOT__u_cntsh__DOT__bits[__Vi0] = VL_RAND_RESET_I(18);
    }
    vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_eg__DOT__u_fnumsh__DOT__clk = VL_RAND_RESET_I(1);
    vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_eg__DOT__u_fnumsh__DOT__cen = VL_RAND_RESET_I(1);
    vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_eg__DOT__u_fnumsh__DOT__din = VL_RAND_RESET_I(4);
    vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_eg__DOT__u_fnumsh__DOT__drop = VL_RAND_RESET_I(4);
    for (int __Vi0 = 0; __Vi0 < 4; ++__Vi0) {
        vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_eg__DOT__u_fnumsh__DOT__bits[__Vi0] = VL_RAND_RESET_I(3);
    }
    vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_eg__DOT__u_blocksh__DOT__clk = VL_RAND_RESET_I(1);
    vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_eg__DOT__u_blocksh__DOT__cen = VL_RAND_RESET_I(1);
    vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_eg__DOT__u_blocksh__DOT__din = VL_RAND_RESET_I(3);
    vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_eg__DOT__u_blocksh__DOT__drop = VL_RAND_RESET_I(3);
    for (int __Vi0 = 0; __Vi0 < 3; ++__Vi0) {
        vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_eg__DOT__u_blocksh__DOT__bits[__Vi0] = VL_RAND_RESET_I(3);
    }
    vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_eg__DOT__u_egsh__DOT__rst = VL_RAND_RESET_I(1);
    vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_eg__DOT__u_egsh__DOT__clk = VL_RAND_RESET_I(1);
    vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_eg__DOT__u_egsh__DOT__cen = VL_RAND_RESET_I(1);
    vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_eg__DOT__u_egsh__DOT__din = VL_RAND_RESET_I(10);
    vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_eg__DOT__u_egsh__DOT__drop = VL_RAND_RESET_I(10);
    for (int __Vi0 = 0; __Vi0 < 10; ++__Vi0) {
        vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_eg__DOT__u_egsh__DOT__bits[__Vi0] = VL_RAND_RESET_I(15);
    }
    vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_eg__DOT__u_egsh__DOT__k = VL_RAND_RESET_I(32);
    vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_eg__DOT__u_egstate__DOT__rst = VL_RAND_RESET_I(1);
    vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_eg__DOT__u_egstate__DOT__clk = VL_RAND_RESET_I(1);
    vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_eg__DOT__u_egstate__DOT__cen = VL_RAND_RESET_I(1);
    vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_eg__DOT__u_egstate__DOT__din = VL_RAND_RESET_I(3);
    vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_eg__DOT__u_egstate__DOT__drop = VL_RAND_RESET_I(3);
    for (int __Vi0 = 0; __Vi0 < 3; ++__Vi0) {
        vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_eg__DOT__u_egstate__DOT__bits[__Vi0] = VL_RAND_RESET_I(18);
    }
    vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_eg__DOT__u_egstate__DOT__k = VL_RAND_RESET_I(32);
    vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_eg__DOT__u_konsh__DOT__rst = VL_RAND_RESET_I(1);
    vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_eg__DOT__u_konsh__DOT__clk = VL_RAND_RESET_I(1);
    vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_eg__DOT__u_konsh__DOT__cen = VL_RAND_RESET_I(1);
    vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_eg__DOT__u_konsh__DOT__din = VL_RAND_RESET_I(1);
    vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_eg__DOT__u_konsh__DOT__drop = VL_RAND_RESET_I(1);
    for (int __Vi0 = 0; __Vi0 < 1; ++__Vi0) {
        vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_eg__DOT__u_konsh__DOT__bits[__Vi0] = VL_RAND_RESET_I(18);
    }
    vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_eg__DOT__u_konsh__DOT__k = VL_RAND_RESET_I(32);
    vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_op__DOT__rst = VL_RAND_RESET_I(1);
    vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_op__DOT__clk = VL_RAND_RESET_I(1);
    vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_op__DOT__cenop = VL_RAND_RESET_I(1);
    vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_op__DOT__group = VL_RAND_RESET_I(2);
    vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_op__DOT__op = VL_RAND_RESET_I(1);
    vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_op__DOT__con_I = VL_RAND_RESET_I(1);
    vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_op__DOT__fb_I = VL_RAND_RESET_I(3);
    vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_op__DOT__zero = VL_RAND_RESET_I(1);
    vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_op__DOT__pg_phase_I = VL_RAND_RESET_I(10);
    vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_op__DOT__wavsel_I = VL_RAND_RESET_I(2);
    vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_op__DOT__eg_atten_II = VL_RAND_RESET_I(10);
    vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_op__DOT__op_result = VL_RAND_RESET_I(13);
    vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_op__DOT__op_out = VL_RAND_RESET_I(1);
    vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_op__DOT__con_out = VL_RAND_RESET_I(1);
    vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_op__DOT__level_II = VL_RAND_RESET_I(12);
    vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_op__DOT__signbit_II = VL_RAND_RESET_I(1);
    vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_op__DOT__signbit_III = VL_RAND_RESET_I(1);
    vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_op__DOT__nullify_II = VL_RAND_RESET_I(1);
    vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_op__DOT__ctrl_in = VL_RAND_RESET_I(9);
    vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_op__DOT__ctrl_dly = VL_RAND_RESET_I(9);
    vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_op__DOT__group_d = VL_RAND_RESET_I(2);
    vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_op__DOT__op_d = VL_RAND_RESET_I(1);
    vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_op__DOT__con_I_d = VL_RAND_RESET_I(1);
    vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_op__DOT__wavsel_d = VL_RAND_RESET_I(2);
    vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_op__DOT__fb_I_d = VL_RAND_RESET_I(3);
    vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_op__DOT__prev = VL_RAND_RESET_I(26);
    vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_op__DOT__prev0_din = VL_RAND_RESET_I(26);
    vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_op__DOT__prev1_din = VL_RAND_RESET_I(26);
    vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_op__DOT__prev2_din = VL_RAND_RESET_I(26);
    vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_op__DOT__prev0 = VL_RAND_RESET_I(26);
    vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_op__DOT__prev1 = VL_RAND_RESET_I(26);
    vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_op__DOT__prev2 = VL_RAND_RESET_I(26);
    vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_op__DOT____Vcellinp__u_condly__din = VL_RAND_RESET_I(2);
    vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_op__DOT__subtresult = VL_RAND_RESET_I(11);
    vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_op__DOT__shifter = VL_RAND_RESET_I(13);
    vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_op__DOT__fb1 = VL_RAND_RESET_I(13);
    vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_op__DOT__fb0 = VL_RAND_RESET_I(13);
    vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_op__DOT__modmux_I = VL_RAND_RESET_I(13);
    vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_op__DOT__fbmod_I = VL_RAND_RESET_I(13);
    vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_op__DOT__phasemod_I = VL_RAND_RESET_I(10);
    vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_op__DOT__phase = VL_RAND_RESET_I(10);
    vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_op__DOT__aux_I = VL_RAND_RESET_I(8);
    vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_op__DOT__logsin_II = VL_RAND_RESET_I(12);
    vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_op__DOT__mantissa_III = VL_RAND_RESET_I(10);
    vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_op__DOT__exponent_III = VL_RAND_RESET_I(4);
    vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_op__DOT__u_delay__DOT__clk = VL_RAND_RESET_I(1);
    vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_op__DOT__u_delay__DOT__cen = VL_RAND_RESET_I(1);
    vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_op__DOT__u_delay__DOT__din = VL_RAND_RESET_I(9);
    vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_op__DOT__u_delay__DOT__drop = VL_RAND_RESET_I(9);
    for (int __Vi0 = 0; __Vi0 < 9; ++__Vi0) {
        vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_op__DOT__u_delay__DOT__bits[__Vi0] = VL_RAND_RESET_I(3);
    }
    vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_op__DOT__u_condly__DOT__clk = VL_RAND_RESET_I(1);
    vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_op__DOT__u_condly__DOT__cen = VL_RAND_RESET_I(1);
    vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_op__DOT__u_condly__DOT__din = VL_RAND_RESET_I(2);
    vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_op__DOT__u_condly__DOT__drop = VL_RAND_RESET_I(2);
    for (int __Vi0 = 0; __Vi0 < 2; ++__Vi0) {
        vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_op__DOT__u_condly__DOT__bits[__Vi0] = VL_RAND_RESET_I(3);
    }
    vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_op__DOT__u_csr0__DOT__clk = VL_RAND_RESET_I(1);
    vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_op__DOT__u_csr0__DOT__cen = VL_RAND_RESET_I(1);
    vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_op__DOT__u_csr0__DOT__din = VL_RAND_RESET_I(26);
    vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_op__DOT__u_csr0__DOT__drop = VL_RAND_RESET_I(26);
    for (int __Vi0 = 0; __Vi0 < 26; ++__Vi0) {
        vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_op__DOT__u_csr0__DOT__bits[__Vi0] = VL_RAND_RESET_I(3);
    }
    vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_op__DOT__u_csr1__DOT__clk = VL_RAND_RESET_I(1);
    vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_op__DOT__u_csr1__DOT__cen = VL_RAND_RESET_I(1);
    vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_op__DOT__u_csr1__DOT__din = VL_RAND_RESET_I(26);
    vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_op__DOT__u_csr1__DOT__drop = VL_RAND_RESET_I(26);
    for (int __Vi0 = 0; __Vi0 < 26; ++__Vi0) {
        vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_op__DOT__u_csr1__DOT__bits[__Vi0] = VL_RAND_RESET_I(3);
    }
    vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_op__DOT__u_csr2__DOT__clk = VL_RAND_RESET_I(1);
    vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_op__DOT__u_csr2__DOT__cen = VL_RAND_RESET_I(1);
    vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_op__DOT__u_csr2__DOT__din = VL_RAND_RESET_I(26);
    vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_op__DOT__u_csr2__DOT__drop = VL_RAND_RESET_I(26);
    for (int __Vi0 = 0; __Vi0 < 26; ++__Vi0) {
        vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_op__DOT__u_csr2__DOT__bits[__Vi0] = VL_RAND_RESET_I(3);
    }
    vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_op__DOT__u_logsin__DOT__clk = VL_RAND_RESET_I(1);
    vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_op__DOT__u_logsin__DOT__cen = VL_RAND_RESET_I(1);
    vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_op__DOT__u_logsin__DOT__addr = VL_RAND_RESET_I(8);
    vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_op__DOT__u_logsin__DOT__logsin = VL_RAND_RESET_I(12);
    for (int __Vi0 = 0; __Vi0 < 256; ++__Vi0) {
        vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_op__DOT__u_logsin__DOT__sinelut[__Vi0] = VL_RAND_RESET_I(12);
    }
    vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_op__DOT__u_exprom__DOT__addr = VL_RAND_RESET_I(8);
    vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_op__DOT__u_exprom__DOT__clk = VL_RAND_RESET_I(1);
    vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_op__DOT__u_exprom__DOT__cen = VL_RAND_RESET_I(1);
    vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_op__DOT__u_exprom__DOT__exp = VL_RAND_RESET_I(10);
    for (int __Vi0 = 0; __Vi0 < 256; ++__Vi0) {
        vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_op__DOT__u_exprom__DOT__explut_jt51[__Vi0] = VL_RAND_RESET_I(10);
    }
    vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_acc__DOT__rst = VL_RAND_RESET_I(1);
    vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_acc__DOT__clk = VL_RAND_RESET_I(1);
    vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_acc__DOT__cenop = VL_RAND_RESET_I(1);
    vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_acc__DOT__op_result = VL_RAND_RESET_I(13);
    vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_acc__DOT__zero = VL_RAND_RESET_I(1);
    vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_acc__DOT__op = VL_RAND_RESET_I(1);
    vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_acc__DOT__con = VL_RAND_RESET_I(1);
    vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_acc__DOT__snd = VL_RAND_RESET_I(16);
    vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_acc__DOT__sum_en = VL_RAND_RESET_I(1);
    vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_acc__DOT__u_acc__DOT__clk = VL_RAND_RESET_I(1);
    vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_acc__DOT__u_acc__DOT__cenop = VL_RAND_RESET_I(1);
    vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_acc__DOT__u_acc__DOT__op_result = VL_RAND_RESET_I(13);
    vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_acc__DOT__u_acc__DOT__sum_en = VL_RAND_RESET_I(1);
    vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_acc__DOT__u_acc__DOT__zero = VL_RAND_RESET_I(1);
    vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_acc__DOT__u_acc__DOT__snd = VL_RAND_RESET_I(16);
    vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_acc__DOT__u_acc__DOT__next = VL_RAND_RESET_I(16);
    vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_acc__DOT__u_acc__DOT__acc = VL_RAND_RESET_I(16);
    vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_acc__DOT__u_acc__DOT__current = VL_RAND_RESET_I(16);
    vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_acc__DOT__u_acc__DOT__overflow = VL_RAND_RESET_I(1);
    vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_acc__DOT__u_acc__DOT__plus_inf = VL_RAND_RESET_I(16);
    vlSelf->pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_acc__DOT__u_acc__DOT__minus_inf = VL_RAND_RESET_I(16);
    vlSelf->__VdfgTmp_hb9174244__0 = 0;
    vlSelf->__VdfgTmp_h1a01134a__0 = 0;
    vlSelf->__VdfgTmp_h3f8d458c__0 = 0;
    vlSelf->__Vdly__pcxt_phoenix__DOT__u_req = VL_RAND_RESET_I(1);
    vlSelf->__Vdly__pcxt_phoenix__DOT__u_state = VL_RAND_RESET_I(2);
    vlSelf->__Vdlyvdim0__pcxt_phoenix__DOT__cache__DOT__ram__DOT__mem__v0 = 0;
    vlSelf->__Vdlyvval__pcxt_phoenix__DOT__cache__DOT__ram__DOT__mem__v0 = VL_RAND_RESET_I(8);
    vlSelf->__Vdlyvset__pcxt_phoenix__DOT__cache__DOT__ram__DOT__mem__v0 = 0;
    vlSelf->__Vdlyvdim0__pcxt_phoenix__DOT__cache__DOT__ram__DOT__mem__v1 = 0;
    vlSelf->__Vdlyvval__pcxt_phoenix__DOT__cache__DOT__ram__DOT__mem__v1 = VL_RAND_RESET_I(8);
    vlSelf->__Vdlyvset__pcxt_phoenix__DOT__cache__DOT__ram__DOT__mem__v1 = 0;
    vlSelf->__Vdlyvdim0__pcxt_phoenix__DOT__cache__DOT__ram__DOT__mem__v2 = 0;
    vlSelf->__Vdlyvval__pcxt_phoenix__DOT__cache__DOT__ram__DOT__mem__v2 = VL_RAND_RESET_I(8);
    vlSelf->__Vdlyvset__pcxt_phoenix__DOT__cache__DOT__ram__DOT__mem__v2 = 0;
    vlSelf->__Vdlyvdim0__pcxt_phoenix__DOT__cache__DOT__ram__DOT__mem__v3 = 0;
    vlSelf->__Vdlyvval__pcxt_phoenix__DOT__cache__DOT__ram__DOT__mem__v3 = VL_RAND_RESET_I(8);
    vlSelf->__Vdlyvset__pcxt_phoenix__DOT__cache__DOT__ram__DOT__mem__v3 = 0;
    vlSelf->__Vdly__pcxt_phoenix__DOT__kbc__DOT__rd_kb = VL_RAND_RESET_I(1);
    vlSelf->__Vdly__pcxt_phoenix__DOT__kbc__DOT__cnt100us = VL_RAND_RESET_I(8);
    vlSelf->__Vdly__pcxt_phoenix__DOT__kbc__DOT__next_mouse = VL_RAND_RESET_I(1);
    vlSelf->__Vdly__pcxt_phoenix__DOT__kbc__DOT__Keyboard__DOT__rd_progress = VL_RAND_RESET_I(1);
    vlSelf->__Vdly__pcxt_phoenix__DOT__kbc__DOT__Keyboard__DOT__data_in_ready = VL_RAND_RESET_I(1);
    vlSelf->__Vdly__pcxt_phoenix__DOT__kbc__DOT__Keyboard__DOT__data_out_ready = VL_RAND_RESET_I(1);
    vlSelf->__Vdly__pcxt_phoenix__DOT__kbc__DOT__Keyboard__DOT__data = VL_RAND_RESET_I(10);
    vlSelf->__Vdly__pcxt_phoenix__DOT__kbc__DOT__Keyboard__DOT__s_ps2_data = VL_RAND_RESET_I(1);
    vlSelf->__Vdly__pcxt_phoenix__DOT__opl2__DOT__u_base__DOT__u_mmr__DOT__u_reg__DOT__slot = VL_RAND_RESET_I(18);
    vlSelf->__Vdlyvdim0__pcxt_phoenix__DOT__cache__DOT__ram__DOT__mem__v4 = 0;
    vlSelf->__Vdlyvval__pcxt_phoenix__DOT__cache__DOT__ram__DOT__mem__v4 = VL_RAND_RESET_I(8);
    vlSelf->__Vdlyvset__pcxt_phoenix__DOT__cache__DOT__ram__DOT__mem__v4 = 0;
    vlSelf->__Vtrigprevexpr___TOP__pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__WORD__0 = VL_RAND_RESET_I(1);
    vlSelf->__Vtrigprevexpr___TOP__pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__DISP16__0 = VL_RAND_RESET_I(1);
    vlSelf->__Vtrigprevexpr___TOP__pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__AEXT__0 = VL_RAND_RESET_I(1);
    vlSelf->__Vtrigprevexpr___TOP__pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__DISEL__0 = VL_RAND_RESET_I(2);
    vlSelf->__Vtrigprevexpr___TOP__pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__ALU16__DOT__ALUOUT__0 = VL_RAND_RESET_I(16);
    vlSelf->__Vtrigprevexpr___TOP__pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__ALU16__DOT__CPLOP2__0 = VL_RAND_RESET_I(1);
    vlSelf->__Vtrigprevexpr___TOP__pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__ALU16__DOT__COUT__0 = VL_RAND_RESET_I(1);
    vlSelf->__Vtrigprevexpr___TOP__pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__RASEL__0 = VL_RAND_RESET_I(3);
    vlSelf->__Vtrigprevexpr___TOP__pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__BASEL__0 = VL_RAND_RESET_I(1);
    vlSelf->__Vtrigprevexpr___TOP__pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT____Vcellinp__REGS__WORD__0 = VL_RAND_RESET_I(1);
    vlSelf->__Vtrigprevexpr___TOP__pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__NOBP__0 = VL_RAND_RESET_I(1);
    vlSelf->__Vtrigprevexpr___TOP__pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__WBIT__0 = VL_RAND_RESET_I(2);
    vlSelf->__Vtrigprevexpr___TOP__pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__WRBIT__0 = VL_RAND_RESET_I(2);
    vlSelf->__Vtrigprevexpr___TOP__pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__ISIZE__0 = VL_RAND_RESET_I(3);
    vlSelf->__Vtrigprevexpr___TOP__pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__REGS__DOT__ASEL__0 = VL_RAND_RESET_I(3);
    vlSelf->__Vtrigprevexpr___TOP__pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__ALU16__DOT__SCIN__0 = VL_RAND_RESET_I(1);
    vlSelf->__VstlDidInit = 0;
    vlSelf->__Vtrigprevexpr___TOP__pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__WORD__1 = VL_RAND_RESET_I(1);
    vlSelf->__Vtrigprevexpr___TOP__pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__DISEL__1 = VL_RAND_RESET_I(2);
    vlSelf->__Vtrigprevexpr___TOP__pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__ALU16__DOT__ALUOUT__1 = VL_RAND_RESET_I(16);
    vlSelf->__Vtrigprevexpr___TOP__pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__ALU16__DOT__CPLOP2__1 = VL_RAND_RESET_I(1);
    vlSelf->__Vtrigprevexpr___TOP__pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__ALU16__DOT__COUT__1 = VL_RAND_RESET_I(1);
    vlSelf->__Vtrigprevexpr___TOP__pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__DISP16__1 = VL_RAND_RESET_I(1);
    vlSelf->__Vtrigprevexpr___TOP__pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__AEXT__1 = VL_RAND_RESET_I(1);
    vlSelf->__Vtrigprevexpr___TOP__pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__BASEL__1 = VL_RAND_RESET_I(1);
    vlSelf->__Vtrigprevexpr___TOP__pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__RASEL__1 = VL_RAND_RESET_I(3);
    vlSelf->__Vtrigprevexpr___TOP__pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT____Vcellinp__REGS__WORD__1 = VL_RAND_RESET_I(1);
    vlSelf->__Vtrigprevexpr___TOP__pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__NOBP__1 = VL_RAND_RESET_I(1);
    vlSelf->__Vtrigprevexpr___TOP__pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__WBIT__1 = VL_RAND_RESET_I(2);
    vlSelf->__Vtrigprevexpr___TOP__pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__WRBIT__1 = VL_RAND_RESET_I(2);
    vlSelf->__Vtrigprevexpr___TOP__pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__ISIZE__1 = VL_RAND_RESET_I(3);
    vlSelf->__Vtrigprevexpr___TOP__pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__REGS__DOT__ASEL__1 = VL_RAND_RESET_I(3);
    vlSelf->__Vtrigprevexpr___TOP__pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__ALU16__DOT__SCIN__1 = VL_RAND_RESET_I(1);
    vlSelf->__VicoDidInit = 0;
    vlSelf->__Vtrigprevexpr___TOP__pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__WORD__2 = VL_RAND_RESET_I(1);
    vlSelf->__Vtrigprevexpr___TOP__pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__DISP16__2 = VL_RAND_RESET_I(1);
    vlSelf->__Vtrigprevexpr___TOP__pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__AEXT__2 = VL_RAND_RESET_I(1);
    vlSelf->__Vtrigprevexpr___TOP__pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__DISEL__2 = VL_RAND_RESET_I(2);
    vlSelf->__Vtrigprevexpr___TOP__pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__ALU16__DOT__ALUOUT__2 = VL_RAND_RESET_I(16);
    vlSelf->__Vtrigprevexpr___TOP__pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__ALU16__DOT__CPLOP2__2 = VL_RAND_RESET_I(1);
    vlSelf->__Vtrigprevexpr___TOP__pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__ALU16__DOT__COUT__2 = VL_RAND_RESET_I(1);
    vlSelf->__Vtrigprevexpr___TOP__pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__RASEL__2 = VL_RAND_RESET_I(3);
    vlSelf->__Vtrigprevexpr___TOP__pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__BASEL__2 = VL_RAND_RESET_I(1);
    vlSelf->__Vtrigprevexpr___TOP__pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT____Vcellinp__REGS__WORD__2 = VL_RAND_RESET_I(1);
    vlSelf->__Vtrigprevexpr___TOP__pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__NOBP__2 = VL_RAND_RESET_I(1);
    vlSelf->__Vtrigprevexpr___TOP__pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__WBIT__2 = VL_RAND_RESET_I(2);
    vlSelf->__Vtrigprevexpr___TOP__pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__WRBIT__2 = VL_RAND_RESET_I(2);
    vlSelf->__Vtrigprevexpr___TOP__pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__ISIZE__2 = VL_RAND_RESET_I(3);
    vlSelf->__Vtrigprevexpr___TOP__pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__REGS__DOT__ASEL__2 = VL_RAND_RESET_I(3);
    vlSelf->__Vtrigprevexpr___TOP__pcxt_phoenix__DOT__cpu_unit__DOT__cpu__DOT__ALU16__DOT__SCIN__2 = VL_RAND_RESET_I(1);
    vlSelf->__Vtrigprevexpr___TOP__clk__0 = VL_RAND_RESET_I(1);
    vlSelf->__Vtrigprevexpr___TOP__mclk__0 = VL_RAND_RESET_I(1);
    vlSelf->__Vtrigprevexpr___TOP__pcxt_phoenix__DOT__cpu_rst__0 = VL_RAND_RESET_I(1);
    vlSelf->__VactDidInit = 0;
}
