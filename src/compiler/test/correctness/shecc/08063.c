// expect: 0
int main(void) {
    int cubes[1][2][2][2] = {{{{1, 2}, {3, 4}}, {{5, 6}, {7, 8}}}};
    typedef int (*cube_pointer)[2][2][2];
    cube_pointer p = &cubes[0];
    int i = 0;
    int j = 0;
    int k = 0;
    int value = ((*p)[i++][j++][k++] = 15);
    return value != 15 || i != 1 || j != 1 || k != 1 || (*p)[0][0][0] != 15;
}
