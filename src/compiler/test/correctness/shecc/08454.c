// expect: 0
int main(void) {
    int cubes[1][2][2][2] = {{{{1, 2}, {3, 4}}, {{5, 6}, {7, 8}}}};
    int (*p)[2][2][2] = &cubes[0];
    int value = ++(*p)[1][1][1];
    return value != 9 || (*p)[1][1][1] != 9;
}
