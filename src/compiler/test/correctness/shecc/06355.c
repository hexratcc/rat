// expect: 0
int main(void) {
    int planes[1][2][3] = {{{1, 2, 3}, {4, 5, 6}}};
    typedef int (*plane_pointer)[2][3];
    plane_pointer p = &planes[0];
    int r = 0, c = 0;
    int value = ((*p)[r++][c++] += 9);
    return value != 10 || r != 1 || c != 1 || (*p)[0][0] != 10;
}
