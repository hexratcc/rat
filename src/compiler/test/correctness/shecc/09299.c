// expect: 7
int plus1(int value) { return value + 1; }
int plus2(int value) { return value + 2; }
int main(void) {
    typedef int (**volatile row_t[2])(int);
    typedef row_t grid_t[2];
    int (*first)(int) = plus1;
    int (*second)(int) = plus2;
    grid_t slots = {{&first, 0}, {0, 0}};
    slots[1][1] = &second;
    return (*slots[1][1])(5);
}
