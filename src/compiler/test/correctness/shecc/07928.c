// expect: 6
int main(void) {
    short src[2][3] = { { 1, 2, 3 }, { 4, 5, 6 } };
    short (*q)[3] = src + 1;
    return q[0][2];
}
