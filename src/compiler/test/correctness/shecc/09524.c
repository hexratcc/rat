// expect: 0
int plus1(int value) { return value + 1; }
int plus2(int value) { return value + 2; }
int main(void) {
    typedef int (**row_t[2])(int);
    typedef row_t cube_t[2][2];
    int (*first)(int) = plus1;
    int (*second)(int) = plus2;
    cube_t slots = {{{&first, 0}, {0, 0}}, {{0, 0}, {0, &second}}};
    slots[0][0][0] = &second;
    return sizeof(cube_t) != 8 * sizeof(void *) || (*slots[0][0][0])(5) != 7;
}
