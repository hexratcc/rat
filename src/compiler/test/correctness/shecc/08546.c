// expect: 6
int main(void) {
    short rows[2][3] = { { 1, 2, 3 }, { 4, 5, 6 } };
    typedef short (*row_pointer)[3];
    row_pointer p = &rows[0];
    p += 1;
    return p[0][2];
}
