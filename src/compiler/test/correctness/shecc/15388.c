// expect: 10
typedef int *int_ptr;
int main() {
    int values[3] = {10, 20, 30};
    int_ptr p = values;
    int val = *p++;  /* Get value, then increment */
    return val;  /* Should return 10 */
}
