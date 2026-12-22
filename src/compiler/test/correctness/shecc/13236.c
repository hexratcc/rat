// expect: 6
int global_pointer_array_rectangles[2][2][3] =
    {{{1, 2, 3}, {4, 5, 6}}, {{7, 8, 9}, {10, 11, 12}}};
int (*global_pointer_rectangle)[2][3] = global_pointer_array_rectangles;
int main(void) {
    return global_pointer_rectangle[0][1][2];
}
