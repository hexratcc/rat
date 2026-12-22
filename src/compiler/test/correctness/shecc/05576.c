// expect: 1
unsigned int eighth(unsigned int a, unsigned int b, unsigned int c,
                    unsigned int d, unsigned int e, unsigned int f,
                    unsigned int g, unsigned int h) { return h; }
int main(void) {
    return eighth(1U, 2U, 3U, 4U, 5U, 6U, 7U, 4294967295U) >> 31;
}
