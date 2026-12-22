// expect: 6
int main(void) {
    short rows[1][3] = { { 1, 2, 3 } };
    typedef short (*row_pointer)[3];
    row_pointer p = rows;
    short value = ++(*p)[1];
    return value + rows[0][1];
}
