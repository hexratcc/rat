// expect: 9
int main(void) {
    int rows[2][2] = { { 4, 9 }, { 6, 8 } };
    int (*p)[2] = &rows[1];
    int (*q)[2] = p - 1;
    return q[0][1];
}
