// expect: 0
int global_address_row_matrix[2][3] = {{2, 3, 5}, {7, 11, 13}};
int (*global_address_row)[3] = &global_address_row_matrix[1];
int *global_address_matrix_element = &global_address_row_matrix[1][2];
int (*global_address_decay_row)[3] = global_address_row_matrix + 1;
struct global_address_matrix_holder { int matrix[2][3]; };
struct global_address_matrix_holder global_address_matrix_object =
    {{{29, 31, 37}, {41, 43, 47}}};
int *global_address_matrix_member =
    &global_address_matrix_object.matrix[1][2];
int main(void) {
    return global_address_row != &global_address_row_matrix[1] ||
           global_address_decay_row != &global_address_row_matrix[1] ||
           *global_address_matrix_element != 13 ||
           *global_address_matrix_member != 47;
}
