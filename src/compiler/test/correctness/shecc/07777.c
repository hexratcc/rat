// expect: 3
int main(void) {
    int src[2][2] = { { 1, 2 }, { 3, 4 } };
    int (*q)[2] = src + 1;
    return q[0][0];
}
