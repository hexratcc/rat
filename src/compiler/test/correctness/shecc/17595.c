// expect: 16
static int global_sizeof_inferred_matrix_compound =
    sizeof((int[][2]){{1, 2}, {3, 4}});
int main(void) { return global_sizeof_inferred_matrix_compound; }
