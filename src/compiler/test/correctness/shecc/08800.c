// expect: 30
int main(void) {
    typedef int row_t[2];
    typedef row_t matrix_t[3];
    matrix_t matrix = { { 1, 2 }, { 3, 4 }, { 5, 6 } };
    return matrix[2][1] + sizeof(matrix_t);
}
