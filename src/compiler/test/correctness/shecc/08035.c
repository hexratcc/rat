// expect: 0
int main(void) {
    int planes[2][2][3] = {{{1, 2, 3}, {4, 5, 6}},
                            {{7, 8, 9}, {10, 11, 12}}};
    typedef int (*plane_pointer)[2][3];
    plane_pointer p = &planes[0];
    int value = (p[1][1][2] = 15);
    return value != 15 || p[1][1][2] != 15;
}
