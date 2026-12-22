// expect: 0
// output:
//| 0
//| 256
//| 2816
//| 4096
//| 33024
//| 36352
//| 50176
//| 65280
#include "crc_macros.h"
#include <stdint.h>

#define GENPOLY 4129

static NOINLINE uint16_t crc_loop(uint16_t crc_initval, uint8_t data) {
  uint16_t crc = crc_initval;

  // This loop will be optimized by HashRecognize.
  CRCLOOP_BE(uint16_t, GENPOLY, crc, data);
  return crc;
}

int main() {
  PRINT_RESULTS(crc_loop);
  return 0;
}
