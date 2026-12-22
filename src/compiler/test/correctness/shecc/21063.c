// expect: 1
typedef int *const fixed_ptr;
typedef fixed_ptr *const fixed_handle;
int main(void) {
    int value = 1;
    fixed_ptr fixed = &value;
    fixed_handle handle = &fixed;
    return **handle;
}
