// expect: 0
#include "test.h"

// C99 6.4.4.4p9, a numeric escape must fit the element width, 0..0xFF for a
// narrow literal. '\x1ff' and '\777' are constraint violations, not covered here
// because the harness only runs programs that compile.
int main() {
  // 0xFF is the largest value that fits
  ASSERT(255, (unsigned char)'\xff');
  ASSERT(255, (unsigned char)'\377');
  ASSERT(-1, (char)'\xff');
  ASSERT(-1, (char)'\377');
  ASSERT(0, (unsigned char)'\x00');
  ASSERT(0, (unsigned char)'\0');

  // narrow string elements have the same range
  ASSERT(255, (unsigned char)"\xff"[0]);
  ASSERT(255, (unsigned char)"\377"[0]);
  ASSERT(126, (unsigned char)"\x7e"[0]);
  ASSERT(255, (unsigned char)"\xfe\xff"[1]);

  printf("OK\n");
  return 0;
}
