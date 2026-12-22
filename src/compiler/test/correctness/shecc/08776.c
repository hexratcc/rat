// expect: 19
int main(void) {
    typedef long unsigned reordered_t;
    typedef unsigned short short_t;
    reordered_t a = 12;
    short_t b = 7;
    return a + b;
}
