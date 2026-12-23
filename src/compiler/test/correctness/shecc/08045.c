// expect: 0
int main(void) {
    int planes[1][2][3] = {{{1, 2, 3}, {4, 5, 6}}};
    typedef int (*plane_pointer)[2][3];
    plane_pointer p = &planes[0];
    int value = ((*p)[1][2] = 15);
    return value != 15 || (*p)[1][2] != 15;
}
