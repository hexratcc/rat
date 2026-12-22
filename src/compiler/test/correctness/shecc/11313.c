// expect: 3
static inline int permitted_internal_inline(void) {
    static int value;
    return ++value;
}
int main(void) {
    return permitted_internal_inline() + permitted_internal_inline();
}
