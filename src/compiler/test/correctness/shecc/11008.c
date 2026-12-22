// expect: 7
int main(void) {
    int rows[2][2] = { { 4, 9 }, { 6, 8 } };
    int (*p)[2] = &rows[0];
    p[1][0] = 7;
    return rows[1][0];
}
