// expect: 22
struct matrix_inner { int cells[2][3]; };
struct matrix_outer { struct matrix_inner inner; int tag; };
struct matrix_outer global_matrix = {.inner.cells[1][2] = 7, .tag = 3};
int main(void) {
    struct matrix_outer local_matrix = {.inner.cells[0] = {4, 5, 6},
                                        .inner.cells[1][1] = 2};
    return global_matrix.inner.cells[1][2] + global_matrix.tag +
           local_matrix.inner.cells[0][0] + local_matrix.inner.cells[0][2] +
           local_matrix.inner.cells[1][1];
}
