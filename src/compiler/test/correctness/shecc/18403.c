// expect: 30
struct continued_matrix { int cells[2][3]; } global_matrix_continue =
    {.cells[0][1] = 4, 5, 6, 7, 8};
int main(void) {
    return global_matrix_continue.cells[0][0] +
           global_matrix_continue.cells[0][1] +
           global_matrix_continue.cells[0][2] +
           global_matrix_continue.cells[1][0] +
           global_matrix_continue.cells[1][1] +
           global_matrix_continue.cells[1][2];
}
