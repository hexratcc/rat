// expect: 0
struct S { int a, b, c, d; };
typedef struct S (*maker_t)(int);
struct S make(int x) { struct S s = {x, x + 1, x + 2, x + 3}; return s; }
struct S (*cb)(int) = make;
maker_t tcb = make;
maker_t get_t(void) { return make; }
int main(void)
{
    struct S (*local)(int) = make;
    struct S r1 = cb(1);
    struct S r3 = local(20);
    struct S r4 = tcb(30);
    struct S r5 = get_t()(40);
    return r1.d != 4 || r3.c != 22 || r4.b != 31 || r5.d != 43;
}
