// expect: 25
typedef int *int_ptr;
int main() {
    int value = 25;
    int_ptr ptr;
    ptr = &value;  /* Assignment after declaration */
    return *ptr;  /* WORKING */
}
