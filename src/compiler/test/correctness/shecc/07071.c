// expect: 8
int main(void) {
    typedef int *pointer_row[2];
    typedef pointer_row pointer_row_alias;
    int first = 3, second = 7;
    pointer_row_alias values = { &first, &second };
    return *values[1] + 1;
}
