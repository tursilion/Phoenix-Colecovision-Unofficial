#pragma once
#include <cstdint>
struct Regs { uint16_t pc, wp, st; };
void ref_init(); void ref_set(const Regs &); Regs ref_get(); int ref_step(); int ref_int();
