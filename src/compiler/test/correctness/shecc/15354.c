// expect: 30
typedef int *int_ptr;
int main() {
    int values[5] = {10, 20, 30, 40, 50};
    int_ptr p = values + 4;  /* Point to last element */
    p = p - 2;  /* Move back by 2 elements */
    return *p;  /* Should return 30 */
}
