// expect: 1
typedef int *const fixed_ptr;
int main(void) {
    int value = 1;
    fixed_ptr fixed = &value;
    return *fixed;
}
