// expect: 8
typedef int (*global_callback_t)(int);
int plus1(int value) { return value + 1; }
global_callback_t choose(void) { return plus1; }
int main(void) {
    typedef int (*callback_t)(int);
    extern callback_t choose(void);
    return choose()(7);
}
