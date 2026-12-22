// expect: 0
int global_pointer_to_array_size = sizeof(int (*)[2]);
int global_array_of_pointer_size = sizeof(int (*[2]));
int global_pointer_to_matrix_size = sizeof(int (*)[2][3]);
int global_matrix_of_pointer_size = sizeof(int (*[2][3]));
int main(void) {
    return global_pointer_to_array_size != sizeof(int *) ||
           global_array_of_pointer_size != 2 * sizeof(int *) ||
           global_pointer_to_matrix_size != sizeof(int *) ||
           global_matrix_of_pointer_size != 6 * sizeof(int *);
}
