// expect: 99
typedef int *int_ptr_t;

typedef union {
    int_ptr_t ptr;
    int direct;
} typedef_ptr_union_t;

int main() {
    int value = 99;
    typedef_ptr_union_t u;
    u.ptr = &value;
    return *(u.ptr);  /* Returns 99 */
}
