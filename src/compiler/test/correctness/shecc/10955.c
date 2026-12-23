// expect: 8
int main(void) {
    int rows[1][2] = { { 4, 9 } };
    int (*p)[2] = rows;
    int column = 0;
    (*p)[column++] += 4;
    return column + rows[0][0] - 1;
}
