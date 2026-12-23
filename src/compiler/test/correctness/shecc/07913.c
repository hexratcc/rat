// expect: 3
int main(void) {
    int src[2][2] = { { 1, 2 }, { 3, 4 } };
    int (*slots[2])[2] = { src, src + 1 };
    int (**p)[2] = slots;
    return p[1][0][0];
}
