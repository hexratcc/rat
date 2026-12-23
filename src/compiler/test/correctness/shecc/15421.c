// expect: 35
typedef int *int_ptr;
int main() {
    int values[10] = {5, 10, 15, 20, 25, 30, 35, 40, 45, 50};
    int_ptr p = values;
    p = p + 2;  /* Move to values[2] = 15 */
    p++;        /* Move to values[3] = 20 */
    p = p + 3;  /* Move to values[6] = 35 */
    return *p;
}
