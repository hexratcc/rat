// expect: 64
typedef int T;
struct S { int a; };
enum E { E0, E1 };
typedef int *P;
int main(void) {
    typedef short B;
    int x = 5, *p = &x;
    struct S s = { 3 };
    int r = ((char volatile) 1 - 1 == 0) +
            ((int volatile signed const) -1 == -1) * 2 +
            ((short const int unsigned) -1 == 65535) * 4 +
            ((B) 65539 == 3) * 8 +
            ((struct S const *) &s)->a;
    {
        int T = 3;
        r += ((T) - 1 == 2) * 16;
    }
    r += (*(P restrict) p == 5) * 32 + ((enum E volatile) 1 == E1) - 3;
    return r + (sizeof(enum E const) == sizeof(int)) - 1;
}
