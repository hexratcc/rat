// expect: 0
int global_compound_source_rows[2][2] = {{1, 2}, {3, 4}};
int (**global_compound_initialized_pointer_rows)[2] =
    (int (*[])[2]){global_compound_source_rows,
                    global_compound_source_rows + 1,
                    global_compound_source_rows - 0};
int main(void) {
    return global_compound_initialized_pointer_rows[1][0][1] != 4 ||
           global_compound_initialized_pointer_rows[0][0][0] != 1 ||
           global_compound_initialized_pointer_rows[2][1][0] != 3;
}
