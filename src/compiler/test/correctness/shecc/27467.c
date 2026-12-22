// expect: 42
typedef union {
    int *int_ptr;
    char *char_ptr;
} ptr_union_t;

int main() {
    int value = 42;
    ptr_union_t u;
    u.int_ptr = &value;
    return *(u.int_ptr);  /* Returns 42 */
}
