CPU9900 * volatile pCurrentCPU;
#include "ref.h"
static CPU9900 *cpu;
void ref_init() { cpu = new CPU9900; pCurrentCPU = cpu; cpu->X_flag = 0; cpu->idling = cpu->halted = 0; }
void ref_set(const Regs &r) { cpu->PC = r.pc; cpu->WP = r.wp; cpu->ST = r.st; }
Regs ref_get() { return Regs{cpu->PC, cpu->WP, cpu->ST}; }
int ref_step() { cpu->ResetCycleCount(); cpu->ExecuteOpcode(false); return cpu->GetCycleCount(); }
int ref_int() { cpu->ResetCycleCount(); cpu->TriggerInterrupt(4, 1); return cpu->GetCycleCount(); }
