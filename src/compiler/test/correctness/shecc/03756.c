// expect: 0
int half_remainder(int x, int d) { return (x % d) >> 1; }
int shifted_quotient(int x, int d) { return (x / d) >> 1; }
int main(void) {
    return half_remainder(-24122, 9) != -1 ||
           shifted_quotient(-24122, 9) != -1340;
}
