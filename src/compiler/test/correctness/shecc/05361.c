// expect: 0
struct wide_counter { long long count; };
int main(void) {
    unsigned long long u = 0xffffffffULL;
    long long s = 0x100000000LL;
    long long cells[2] = {0xffffffffLL, 0x100000000LL};
    struct wide_counter counter = {0xffffffffLL};
    struct wide_counter *p = &counter;
    unsigned long long old = u++;
    long long before = --s;
    cells[0]++;
    --cells[1];
    p->count++;
    return u != 0x100000000ULL || old != 0xffffffffULL ||
           s != 0xffffffffLL || before != 0xffffffffLL ||
           cells[0] != 0x100000000LL || cells[1] != 0xffffffffLL ||
           counter.count != 0x100000000LL;
}
