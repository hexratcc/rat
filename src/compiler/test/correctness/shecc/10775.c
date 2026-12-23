// expect: 6
int main(void) {
    short rows[1][3] = { { 1, 2, 3 } };
    typedef short (*row_pointer)[3];
    row_pointer p = rows;
    (*p)[1] += 4;
    return rows[0][1];
}
