// expect: 0
int main(void) {
    int a = 2, b = 3, c = 5, d = 7;
    int *data[2][2] = {{&a, &b}, {&c, &d}};
    int *(*p)[2] = data;
    return *p[1][0] != 5 || *p[0][1] != 3;
}
