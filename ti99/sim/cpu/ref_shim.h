// What Classic99's CPU source needs from Windows and the rest of Classic99
#include <cstdint>
#include <cstdio>
#include <cstring>
#include <cstdlib>
typedef uint8_t Byte; typedef uint16_t Word; typedef int32_t LONG;
#define __int32 int
enum READACCESSTYPE { ACCESS_READ = 0, ACCESS_RMW, ACCESS_FREE };
#define BIT_LGT 0x8000
#define BIT_AGT 0x4000
#define BIT_EQ  0x2000
#define BIT_C   0x1000
#define BIT_OV  0x0800
#define BIT_OP  0x0400
#define BIT_XOP 0x0200
#define InterlockedExchange(p, v) (*(p) = (v))
#define InterlockedExchangeAdd(p, v) (*(p) += (v))
#define EnterCriticalSection(x)
#define LeaveCriticalSection(x)
#define SwitchToThread()
#define debug_write(...)
#define warn(x)
static FILE *fpDisasm = nullptr; static int disasmLogType = 0;
static int skip_interrupt = 0, enableDebugOpcodes = 0, xbBank = 0;
static bool BreakOnIllegal = false;
static inline void TriggerBreakPoint(bool = false) {}
static inline void spi_reset() {}
Word romword(Word a, READACCESSTYPE t = ACCESS_READ);
void wrword(Word a, Word v);
void wcru(Word a, int v);
int rcru(Word a);
static inline Byte GetSafeCpuByte(int, int) { return 0; }
