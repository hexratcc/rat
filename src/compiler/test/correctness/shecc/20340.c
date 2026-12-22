// expect: 0
typedef int (**slot_t)(int);
typedef int (***slot3_t)(int);
int inc(int x) { return x + 1; }
int (*f)(int) = inc;
slot_t s = &f;
slot3_t t = &s;
int main(void)
{
    typedef int (***local3_t)(int);
    local3_t lt = &s;
    slot3_t *pt = &t;
    return (**t)(1) != 2 || (**lt)(2) != 3 || (***pt)(3) != 4 ||
           sizeof(slot3_t) != sizeof(void *);
}
