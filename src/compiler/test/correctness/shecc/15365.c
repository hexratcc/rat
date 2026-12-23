// expect: 20
typedef int *int_ptr;
int main() {
    int values[3] = {10, 20, 30};
    int_ptr p = values;
    ++p;  /* Prefix increment */
    return *p;  /* Should return 20 */
}
