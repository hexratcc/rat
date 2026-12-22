// expect: 16
typedef int global_sizeof_matrix_type[2][2];
static int global_sizeof_typedef_matrix_compound =
    sizeof((global_sizeof_matrix_type){{1, 2}, {3, 4}});
int main(void) { return global_sizeof_typedef_matrix_compound; }
