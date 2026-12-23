// expect: 0
#include <assert.h>
int main(void) { int calls = 0; assert(++calls == 1); return calls - 1; }
