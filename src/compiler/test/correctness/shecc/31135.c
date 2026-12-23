// expect: 0
#include <inttypes.h>
#include <stdio.h>
#include <string.h>
int main(void)
{
    char buf[64];
    int32_t a = 5;
    int64_t b = 1LL << 40;

    snprintf(buf, sizeof(buf), "%" PRId32 " %" PRIx64 " %" PRIu8, a, b,
             (uint8_t) 200);
    return strcmp(buf, "5 10000000000 200") != 0;
}
