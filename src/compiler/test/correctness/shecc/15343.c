// expect: 40
typedef int *int_ptr;
int main() {
    int values[5] = {10, 20, 30, 40, 50};
    int_ptr p = values;
    p = p + 3;  /* Move forward by 3 elements */
    return *p;  /* Should return 40 */
}
