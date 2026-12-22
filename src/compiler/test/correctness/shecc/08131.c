// expect: 0
int main(void) {
    int cubes[1][2][2][2] = {{{{1, 2}, {3, 4}}, {{5, 6}, {7, 8}}}};
    typedef int (*cube_pointer)[2][2][2];
    cube_pointer p = &cubes[0];
    int value = ((*p)[1][1][1] <<= 1);
    return value != 16 || (*p)[1][1][1] != 16;
}
