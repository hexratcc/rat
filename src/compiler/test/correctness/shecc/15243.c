// expect: 30
typedef int *int_ptr;
int add_via_ptr(int_ptr a, int_ptr b) {
    return *a + *b;
}
int main() {
    int x = 10, y = 20;
    return add_via_ptr(&x, &y);  /* Function call with typedef pointers - WORKING */
}
