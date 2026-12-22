// expect: 73
char spelled[sizeof(char const) + sizeof(short volatile int const)];
int main(void) {
    typedef int volatile unsigned const U;
    struct { const int signed a; char c; } r = {-1, 0};
    return sizeof(spelled) + sizeof(unsigned volatile char const) * 10 +
           (sizeof(U) == 4) * 20 + (r.a < 0) * 40;
}
