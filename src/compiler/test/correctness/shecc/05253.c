// expect: 0
// output:
//| 015
#include <stdio.h>
int main(void) {
    long long vals[3];
    int r = 0;
    vals[0] = 0LL;
    vals[1] = -1LL;
    vals[2] = 5LL;
    for (int j = 0; j < 3; j++) {
        long long a = vals[0], b = vals[j];
        int sum = (a < b);
        sum = sum * 5 + (a > b);
        r = r * 10 + sum;
        printf("%d", sum);
    }
    printf("\n");
    return r != 15;
}
