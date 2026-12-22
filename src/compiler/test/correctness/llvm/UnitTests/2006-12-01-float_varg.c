// expect: 0
// output:
//| foo 1.230000 12312.100000 3.100000 13.100000
#include <stdio.h>

int main(int argc, char *argv[]) {
  printf("foo %f %f %f %f\n", 1.23, 12312.1, 3.1, 13.1);
  return 0;
}
