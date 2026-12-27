// The BSD licensed MAME/Classic99 speech model, for comparison
#include <cstdint>
#include <cstdio>
#include <cmath>
#include <iterator>
#define fatalerror(...)
static int32_t raw;
#include "ref_model.inc"
#include "ref.h"
static tms5200_device *chip; static speechrom_device *vsm;
void ref_init(uint8_t *rom, int len) {
   machine_config m; chip = new tms5200_device(m, nullptr, nullptr, 640000);
   vsm = new speechrom_device(m, nullptr, nullptr, 640000); vsm->device_start(rom, len);
   chip->device_start(vsm); chip->device_reset();
}
bool ref_write(uint8_t v) { bool ok = chip->data_write(v); chip->tryCommand(); return ok; }
uint8_t ref_read() { return chip->status_read(false); }
int ref_sample() { int16_t b; raw = 0; chip->process(&b, 1); return raw; }
