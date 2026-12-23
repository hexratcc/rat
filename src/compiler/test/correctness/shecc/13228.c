// expect: 13
int global_pointer_array_cubes[2][2][2] =
    {{{1, 2}, {3, 4}}, {{5, 6}, {7, 8}}};
int (*global_pointer_cube)[2][2] = global_pointer_array_cubes;
int main(void) {
    return global_pointer_cube[1][0][0] + global_pointer_cube[0][1][1] * 2;
}
