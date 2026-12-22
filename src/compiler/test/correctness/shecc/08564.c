// expect: 1
int main(void) {
    short rows[2][3] = { { 1, 2, 3 }, { 4, 5, 6 } };
    typedef short (*row_pointer)[3];
    row_pointer p = &rows[0];
    return (p + 1) - p;
}
