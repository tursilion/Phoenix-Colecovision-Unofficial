// Verilated -*- C++ -*-
// DESCRIPTION: Verilator output: Model implementation (design independent parts)

#include "Vpcxt_phoenix.h"
#include "Vpcxt_phoenix__Syms.h"
#include "verilated_dpi.h"

//============================================================
// Constructors

Vpcxt_phoenix::Vpcxt_phoenix(VerilatedContext* _vcontextp__, const char* _vcname__)
    : VerilatedModel{*_vcontextp__}
    , vlSymsp{new Vpcxt_phoenix__Syms(contextp(), _vcname__, this)}
    , clk{vlSymsp->TOP.clk}
    , mclk{vlSymsp->TOP.mclk}
    , reset{vlSymsp->TOP.reset}
    , sram_dout{vlSymsp->TOP.sram_dout}
    , sram_din{vlSymsp->TOP.sram_din}
    , sram_doe{vlSymsp->TOP.sram_doe}
    , sram_we_n{vlSymsp->TOP.sram_we_n}
    , sram_oe_n{vlSymsp->TOP.sram_oe_n}
    , sd_cs_n{vlSymsp->TOP.sd_cs_n}
    , sd_sclk{vlSymsp->TOP.sd_sclk}
    , sd_mosi{vlSymsp->TOP.sd_mosi}
    , sd_miso{vlSymsp->TOP.sd_miso}
    , ps2_clk_i{vlSymsp->TOP.ps2_clk_i}
    , ps2_data_i{vlSymsp->TOP.ps2_data_i}
    , ps2_clk_low{vlSymsp->TOP.ps2_clk_low}
    , ps2_data_low{vlSymsp->TOP.ps2_data_low}
    , joy{vlSymsp->TOP.joy}
    , disk_btn{vlSymsp->TOP.disk_btn}
    , vid_r{vlSymsp->TOP.vid_r}
    , vid_g{vlSymsp->TOP.vid_g}
    , vid_b{vlSymsp->TOP.vid_b}
    , vid_hsync_n{vlSymsp->TOP.vid_hsync_n}
    , vid_vsync_n{vlSymsp->TOP.vid_vsync_n}
    , vid_blank{vlSymsp->TOP.vid_blank}
    , led{vlSymsp->TOP.led}
    , audio{vlSymsp->TOP.audio}
    , sram_addr{vlSymsp->TOP.sram_addr}
    , rootp{&(vlSymsp->TOP)}
{
    // Register model with the context
    contextp()->addModel(this);
}

Vpcxt_phoenix::Vpcxt_phoenix(const char* _vcname__)
    : Vpcxt_phoenix(Verilated::threadContextp(), _vcname__)
{
}

//============================================================
// Destructor

Vpcxt_phoenix::~Vpcxt_phoenix() {
    delete vlSymsp;
}

//============================================================
// Evaluation function

#ifdef VL_DEBUG
void Vpcxt_phoenix___024root___eval_debug_assertions(Vpcxt_phoenix___024root* vlSelf);
#endif  // VL_DEBUG
void Vpcxt_phoenix___024root___eval_static(Vpcxt_phoenix___024root* vlSelf);
void Vpcxt_phoenix___024root___eval_initial(Vpcxt_phoenix___024root* vlSelf);
void Vpcxt_phoenix___024root___eval_settle(Vpcxt_phoenix___024root* vlSelf);
void Vpcxt_phoenix___024root___eval(Vpcxt_phoenix___024root* vlSelf);

void Vpcxt_phoenix::eval_step() {
    VL_DEBUG_IF(VL_DBG_MSGF("+++++TOP Evaluate Vpcxt_phoenix::eval_step\n"); );
#ifdef VL_DEBUG
    // Debug assertions
    Vpcxt_phoenix___024root___eval_debug_assertions(&(vlSymsp->TOP));
#endif  // VL_DEBUG
    vlSymsp->__Vm_deleter.deleteAll();
    if (VL_UNLIKELY(!vlSymsp->__Vm_didInit)) {
        vlSymsp->__Vm_didInit = true;
        VL_DEBUG_IF(VL_DBG_MSGF("+ Initial\n"););
        Vpcxt_phoenix___024root___eval_static(&(vlSymsp->TOP));
        Vpcxt_phoenix___024root___eval_initial(&(vlSymsp->TOP));
        Vpcxt_phoenix___024root___eval_settle(&(vlSymsp->TOP));
    }
    // MTask 0 start
    VL_DEBUG_IF(VL_DBG_MSGF("MTask0 starting\n"););
    Verilated::mtaskId(0);
    VL_DEBUG_IF(VL_DBG_MSGF("+ Eval\n"););
    Vpcxt_phoenix___024root___eval(&(vlSymsp->TOP));
    // Evaluate cleanup
    Verilated::endOfThreadMTask(vlSymsp->__Vm_evalMsgQp);
    Verilated::endOfEval(vlSymsp->__Vm_evalMsgQp);
}

//============================================================
// Events and timing
bool Vpcxt_phoenix::eventsPending() { return false; }

uint64_t Vpcxt_phoenix::nextTimeSlot() {
    VL_FATAL_MT(__FILE__, __LINE__, "", "%Error: No delays in the design");
    return 0;
}

//============================================================
// Utilities

const char* Vpcxt_phoenix::name() const {
    return vlSymsp->name();
}

//============================================================
// Invoke final blocks

void Vpcxt_phoenix___024root___eval_final(Vpcxt_phoenix___024root* vlSelf);

VL_ATTR_COLD void Vpcxt_phoenix::final() {
    Vpcxt_phoenix___024root___eval_final(&(vlSymsp->TOP));
}

//============================================================
// Implementations of abstract methods from VerilatedModel

const char* Vpcxt_phoenix::hierName() const { return vlSymsp->name(); }
const char* Vpcxt_phoenix::modelName() const { return "Vpcxt_phoenix"; }
unsigned Vpcxt_phoenix::threads() const { return 1; }
void Vpcxt_phoenix::prepareClone() const { contextp()->prepareClone(); }
void Vpcxt_phoenix::atClone() const {
    contextp()->threadPoolpOnClone();
}

//============================================================
// Trace configuration

VL_ATTR_COLD void Vpcxt_phoenix::trace(VerilatedVcdC* tfp, int levels, int options) {
    vl_fatal(__FILE__, __LINE__, __FILE__,"'Vpcxt_phoenix::trace()' called on model that was Verilated without --trace option");
}
