// expect: 12
int main(void) {
    typedef struct { int a; } I;
    typedef struct { I in; int b; } N;
    typedef struct { int x, y; } const CP, *CPP;
    typedef const union { int x; } CU;
    N n = {{5}, 7};
    CP c = {1, 2};
    CPP q = &c;
    CU cu = {9};
    return n.in.a + n.b + (q->y == 2) + (cu.x == 9) - 2;
}
