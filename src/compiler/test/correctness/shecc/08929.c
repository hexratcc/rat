// expect: 8
int main(void) {
    typedef int *pointer_row[2];
    int first = 3, second = 7;
    pointer_row values = { &first, &second };
    return *values[1] + 1;
}
