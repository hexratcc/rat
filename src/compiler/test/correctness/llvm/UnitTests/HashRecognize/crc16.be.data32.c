// expect: 0
// output:
//| 53091
//| 52487
//| 53418
//| 20233
//| 20233
//| 53418
//| 52487
//| 53091
#include "crc_macros.h"
#include <stdint.h>

#define GENPOLY 4129

static NOINLINE uint16_t crc_loop(uint16_t crc_initval, uint32_t data) {
  uint16_t crc = crc_initval;

  // This loop will be optimized by HashRecognize.
  CRCLOOP_BE(uint16_t, GENPOLY, crc, data);
  return crc;
}

int main() {
  PRINT_RESULTS(crc_loop);
  return 0;
}
