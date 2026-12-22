// expect: 0
// output:
//| i == 0
//| i == 1
//| i == 2
//| i == 3
//| i == 4
//| i == 5
//| i == 6
//| i == 7
//| i == 8
//| i == 9
#include <setjmp.h>
#include <stdio.h>

int main()
{
  jmp_buf buf;
  volatile unsigned i = 0;

  if (setjmp(buf) < 10) {
    printf("i == %u\n", i);
    longjmp(buf, ++i);
  }

  return 0;
}
