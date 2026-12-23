// expect: 0
#include <stddef.h>
struct VLABound { int x; int y; };
int main(void) {
    int n = 3;
    int a[n];
    char b[sizeof a + offsetof(struct VLABound, y)];
    return sizeof b != 16;
}
