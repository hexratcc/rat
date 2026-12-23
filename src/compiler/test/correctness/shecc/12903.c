// expect: 0
int a = 2, b = 3, c = 5, d = 7;
int *(*p)[2] = (int *[2][2]){{&a, &b}, {&c, &d}};
int main(void) {
    return *p[1][0] != 5 || *p[0][1] != 3;
}
