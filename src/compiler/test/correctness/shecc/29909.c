// expect: 0
#include <assert.h>
#define NDEBUG
#include <assert.h>
int main(void) { int calls = 0; assert(++calls); return calls; }
