// expect: 0
int main(void) {
    typedef int (*row_pointer)[2];
    typedef row_pointer table[2];
    int rows[2][2] = { { 3, 5 }, { 7, 8 } };
    table pointers = { rows, rows + 1 };
    return pointers[1][0][1] != 8 ||
           sizeof(*pointers[1]) != 2 * sizeof(int);
}
