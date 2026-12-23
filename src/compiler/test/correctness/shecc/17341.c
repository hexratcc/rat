// expect: 12
int main() {
    int row[1][5];
    int col[5][1];
    int i;

    /* Initialize single row array */
    for (i = 0; i < 5; i = i + 1) {
        row[0][i] = i + 1;
    }

    /* Initialize single column array */
    for (i = 0; i < 5; i = i + 1) {
        col[i][0] = i + 1;
    }

    return row[0][2] + col[3][0] + row[0][4]; /* 3 + 4 + 5 = 12 */
}
