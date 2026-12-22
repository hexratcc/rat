// expect: 1
int main(void) {
    short rows[2][3] = { { 1, 2, 3 }, { 4, 5, 6 } };
    typedef short (*row_pointer)[3];
    row_pointer p = &rows[1];
    row_pointer q = p - 1;
    return q[0][1] == 2 && q == &rows[0];
}
