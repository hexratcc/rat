// expect: 42
typedef int *int_ptr;
int main() {
    int x = 42;
    int_ptr p = &x;
    return *p;  /* Basic dereference - WORKING */
}
