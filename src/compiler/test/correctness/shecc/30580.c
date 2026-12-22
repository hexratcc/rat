// expect: 0
int leaf(int a, int b) { return a * 3 + b; }
int fwd(int a, int b) { return leaf(a + 1, b); }
int chain3(int a) { return fwd(a, a); }
int count_down(int n, int acc) { if (n == 0) return acc; return count_down(n - 1, acc + n); }
int even(int n);
int odd(int n) { if (n == 0) return 0; return even(n - 1); }
int even(int n) { if (n == 0) return 1; return odd(n - 1); }
int big(int a, int b, int c, int d, int e, int f, int g) { return a + b + c + d + e + f + g; }
int calls_big(int a) { return big(a, 1, 2, 3, 4, 5, 6); }
int local_ptr(int a) { int x = a; return leaf(x, 0) + 0; }

int deref(int *p) { return *p; }
int escape(int a) { int x = a * 2; return deref(&x); }
int main(void) {
    int bad = 0;
    bad += chain3(4) != 19;
    bad += leaf(1, 2) != 5;
    bad += fwd(2, 3) != 12;
    bad += chain3(5) != (6 * 3 + 5);
    bad += count_down(60000, 0) != 1800030000;
    bad += count_down(10, 0) != 55;
    bad += even(100001) != 0;
    bad += odd(100001) != 1;
    bad += calls_big(7) != 28;
    bad += local_ptr(3) != 9;
    bad += escape(21) != 42;
    return bad;
}
