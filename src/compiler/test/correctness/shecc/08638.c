// expect: 8
int main(void) {
    short rows[2][3] = { { 1, 2, 3 }, { 4, 5, 6 } };
    typedef short (*row_pointer)[3];
    row_pointer p = &rows[0];
    row_pointer old = p++;
    return old[0][1] + p[0][2];
}
