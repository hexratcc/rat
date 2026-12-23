// expect: 1
struct S { int a; char b; long long c; };
struct S table[2] = { { 1, 2, 3 }, { 4, 5, 6 } };
struct S *get(int i) { return &table[i]; }
struct S *ptab = table;
struct S **pp = &ptab;
int take(struct S s) { return s.a * 100 + s.b * 10 + (int) s.c; }
struct S ret1(void) { return *get(1); }
struct S ret2(void) { return *table; }
struct S ret3(void) { return **pp; }
int main(void) {
    struct S s;
    int r = 0;
    s = *get(1);
    r += (s.a == 4 && s.b == 5 && s.c == 6);
    struct S t = *table;
    r += (t.a == 1 && t.c == 3) * 2;
    struct S s6 = **pp;
    r += (s6.a == 1 && s6.b == 2) * 4;
    r += (take(*get(0)) == 123) * 8;
    r += (take(*table) == 123 && take(**pp) == 123) * 16;
    r += (ret1().a == 4 && ret2().b == 2 && ret3().c == 3) * 32;
    s = *table;
    r += (s.a == 1) * 64;
    s = **pp;
    r += (s.b == 2) * 128;
    struct S u = *get(1);
    r += (u.c == 6) * 256;
    t = *(table + 1);
    r += (t.a == 4) * 512;
    return r == 1023;
}
