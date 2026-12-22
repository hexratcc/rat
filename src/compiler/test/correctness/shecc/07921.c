// expect: 0
int main(void) {
    int rows[2][2] = { { 2, 5 }, { 3, 7 } };
    int (*planes[])[2] = { rows, rows };
    return planes[1][1][0] != 3;
}
