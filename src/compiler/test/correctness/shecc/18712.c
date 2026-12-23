// expect: 0
union u { int a[2][2]; char c; };
struct w { int t; union u u; };
int f(void) {
    union u v = { .a[1] = 7, 8 };
    return v.a[0][0] || v.a[0][1] || v.a[1][0] != 7 || v.a[1][1] != 8;
}
int g(void) {
    union u v = { 5 };
    return v.a[0][0] != 5 || v.a[0][1] || v.a[1][1];
}
int h(void) {
    struct w v = { 1, { .a[0][1] = 2 } };
    return v.t != 1 || v.u.a[0][0] || v.u.a[0][1] != 2 || v.u.a[1][1];
}
void dirty(void) {
    int junk[16];
    for (int i = 0; i < 16; i++)
        junk[i] = 99;
}
int main(void) {
    int r;
    dirty();
    r = f();
    dirty();
    r |= g() << 1;
    dirty();
    return r | h() << 2;
}
