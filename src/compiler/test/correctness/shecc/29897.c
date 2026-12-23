// expect: 0
#define NDEBUG
#include <assert.h>
int main(void) { int calls = 0; (assert(++calls), calls); return calls; }
