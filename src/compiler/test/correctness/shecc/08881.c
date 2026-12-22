// expect: 24
int main(void) {
    for (typedef int row_t[2]; sizeof(row_t) == 8; ) {
        typedef row_t matrix_t[3];
        matrix_t matrix = { { 1, 2 }, { 3, 4 }, { 5, 6 } };
        return sizeof(matrix_t);
    }
}
