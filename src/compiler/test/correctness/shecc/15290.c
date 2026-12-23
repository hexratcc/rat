// expect: 15
typedef int *int_ptr;
int main() {
    int x = 5, y = 10;
    int_ptr px = &x;
    int_ptr py = &y;
    return *px + *py;  /* Expression with multiple derefs - WORKING */
}
