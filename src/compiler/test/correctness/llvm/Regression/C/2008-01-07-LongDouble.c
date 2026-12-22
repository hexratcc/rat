// expect: 0
// output:
//| 1.000000 1.000000
#include <stdio.h>
int main(void) {
  long double x = 1.0;
  printf("%Lf %Lf\n", x, x);
  return 0;
}
