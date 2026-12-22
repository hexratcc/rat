// expect: 11
int main(void) {
    int rows[2][2] = { { 4, 9 }, { 6, 8 } };
    int (*p)[2] = &rows[1];
    int step = 1;
    p -= step++;
    return step + p[0][1];
}
