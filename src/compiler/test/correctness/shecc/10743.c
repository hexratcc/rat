// expect: 10
int main(void) {
    int rows[2][2] = { { 4, 9 }, { 6, 8 } };
    typedef int (*row_pointer)[2];
    row_pointer p = &rows[0];
    return (*p)[1] + (sizeof(*p) == 2 * sizeof(int));
}
