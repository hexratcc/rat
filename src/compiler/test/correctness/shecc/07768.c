// expect: 8
int main(void) {
    int rows[2][2] = { { 4, 9 }, { 6, 8 } };
    typedef int (*row_pointer)[2];
    row_pointer p = &rows[0];
    row_pointer q = p + 1;
    return q[0][1];
}
