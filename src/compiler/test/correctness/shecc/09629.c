// expect: 0
typedef int thunk_t(void);
typedef int unary_t(int);
typedef void setter_t(int *);
int one(void) { return 1; }
int two(void) { return 2; }
int twice(int x) { return 2 * x; }
int inc(int x) { return x + 1; }
void set4(int *p) { *p = 4; }
thunk_t *global_table[2] = {one, two};
unary_t *global_ops[] = {twice, inc};
thunk_t *global_one = one;
thunk_t **global_slot = &global_one;
int call_slot(thunk_t **slot) { return (*slot)(); }
int main(void) {
    typedef int local_t(void);
    local_t *local_table[2] = {two, one};
    unary_t *ops[2];
    setter_t *setters[1] = {set4};
    thunk_t *first = one;
    thunk_t **slot = &first;
    int x = 0;
    ops[0] = inc;
    ops[1] = twice;
    setters[0](&x);
    return global_table[0]() + global_table[1]() + local_table[0]() +
           global_ops[0](3) + global_ops[1](3) + ops[0](1) + ops[1](5) + x +
           (*slot)() + (*global_slot)() + call_slot(&first) != 34 ||
           sizeof(local_table) != 2 * sizeof(local_t *) ||
           sizeof(global_ops) != 2 * sizeof(unary_t *);
}
