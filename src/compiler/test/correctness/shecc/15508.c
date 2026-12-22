// expect: 4
typedef int *int_ptr;
int main(void) {
    int values[10];
    int_ptr start = &values[2];
    int_ptr end = &values[6];
    return end - start;
}
