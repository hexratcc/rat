// expect: 5
int global_pointer_array_rows[2][2] = {{1, 2}, {3, 4}};
int (*global_pointer_array)[2] = global_pointer_array_rows;
int main(void) {
    return global_pointer_array[1][0] + global_pointer_array[0][1];
}
