// expect: 0
int global_compound_address_matrix[2][3] = {{2, 3, 5}, {7, 11, 13}};
int (**global_compound_address_matrix_rows)[3] =
    (int (*[])[3]){&global_compound_address_matrix[1]};
int main(void) {
    int (*row)[3] = global_compound_address_matrix_rows[0];
    return row != &global_compound_address_matrix[1];
}
