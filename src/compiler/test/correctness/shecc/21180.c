// expect: 2
typedef int *const fixed_ptr;
typedef fixed_ptr *fixed_ptr_slot;
int main(void) {
    int value = 1;
    fixed_ptr fixed = &value;
    fixed_ptr_slot slot = &fixed;
    **slot = 2;
    return value;
}
