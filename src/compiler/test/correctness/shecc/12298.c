// expect: 7
struct S { int a; int b; int c; char d; };
int main(void) {
    struct S s = {1, 2, 3, 4}, t, *p = &s;
    int x = 1;
    (void) s;
    t = x ? s : *p;
    x = (t = *p).b;
    return x + (x ? s.a : 0) + t.d;
}
