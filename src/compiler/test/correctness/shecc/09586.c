// expect: 0
typedef int thunk_t(void);
int five(void) { return 5; }
int (*global_thunk)(void) = five;
struct holder { thunk_t *callback; };
int main(void) {
    typedef int local_thunk_t(void);
    struct local_holder { local_thunk_t *callback; } local;
    struct holder h;
    h.callback = five;
    local.callback = five;
    return global_thunk() + h.callback() + local.callback() != 15;
}
