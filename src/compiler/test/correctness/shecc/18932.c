// expect: 26
struct S { int a[3]; int m[2][2]; };
int main(void) {
    enum { K = 1 };
    static struct S s = {.a[K] = 5, .m[K][K] = 6};
    static struct S t = {.a = {[K] = 7}, .m = {[K] = {[K] = 8}}};
    return s.a[1] + s.m[1][1] + t.a[1] + t.m[1][1];
}
