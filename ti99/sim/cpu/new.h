// tb.cpp's hooks for rtl/tms9900.v
#include "Vtms9900.h"
#include "Vtms9900___024root.h"
#define DUT Vtms9900
#define HAVE_INT 1
#define DIRECTED
#define ST_ R->tms9900__DOT__state
#define DEBT ((int)(R->tms9900__DOT__debt << 22) >> 22)
// FETCH = 0; the debt is allowed to be negative (credit)
#define SETTLE do { for (int k = 0; ST_ != 0; k++) { clk(); if (k > 100000) { printf("stuck\n"); return 2; } } } while (0)
#define POKE do { R->tms9900__DOT__pc = r.pc >> 1; R->tms9900__DOT__wp = r.wp >> 1; R->tms9900__DOT__st = r.st; R->tms9900__DOT__noint = 0; R->tms9900__DOT__debt = 0; } while (0)
#define RUN do { clk(); int k = 0; while (ST_ != 0) { clk(); if (++k > 5000) { printf("stuck in %d, op %04X\n", ST_, op); return 2; } } dcyc = DEBT + ticks; } while (0)
#define GETREGS (Regs{(uint16_t)(R->tms9900__DOT__pc << 1), (uint16_t)(R->tms9900__DOT__wp << 1), (uint16_t)R->tms9900__DOT__st})
