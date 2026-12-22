// expect: 0
int global_compound_bounded_source_rows[2][2] = {{5, 6}, {7, 8}};
int (**global_compound_bounded_initialized_pointer_rows)[2] =
    (int (*[2])[2]){global_compound_bounded_source_rows + 1,
                    global_compound_bounded_source_rows};
int main(void) {
    return global_compound_bounded_initialized_pointer_rows[0][0][0] != 7 ||
           global_compound_bounded_initialized_pointer_rows[1][0][1] != 6;
}
