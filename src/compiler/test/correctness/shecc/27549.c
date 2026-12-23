// expect: 15
int add_func(int a, int b) { return a + b; }
int mult_func(int a, int b) { return a * b; }

typedef union {
    int (*add_ptr)(int, int);
    int (*mult_ptr)(int, int);
} func_union_t;

int main() {
    func_union_t u;
    u.add_ptr = add_func;
    return u.add_ptr(7, 8);  /* Returns 15 */
}
