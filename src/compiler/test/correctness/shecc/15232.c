// expect: 55
typedef int *int_ptr;
int main() {
    int a = 55, b = 100;
    int_ptr p1 = &a;
    int_ptr p2 = &b;
    return *p1;  /* Should return 55 - WORKING */
}
