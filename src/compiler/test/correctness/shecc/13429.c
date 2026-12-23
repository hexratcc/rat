// expect: 1
int (**global_compound_constant_bound_pointer_rows)[2] =
    (int (*[1 + 1])[2]){0, 0};
int main(void) {
    return global_compound_constant_bound_pointer_rows[0] == 0 &&
           global_compound_constant_bound_pointer_rows[1] == 0;
}
