// expect: 0
int test_ll(int a, int b, int c, int d, long long e) {
    return e == 1000LL && a == 1 && b == 2 && c == 3 && d == 4;
}
int main(void) { return !test_ll(1, 2, 3, 4, 1000); }
