// expect: 24
static int global_sizeof_matrix_compound =
    sizeof((int[2][3]){{1, 2, 3}, {4, 5, 6}});
int main(void) { return global_sizeof_matrix_compound; }
