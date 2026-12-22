// expect: 30
int main() {
    int table[5][6];
    int i, j;

    /* Create multiplication table */
    for (i = 0; i < 5; i = i + 1) {
        for (j = 0; j < 6; j = j + 1) {
            table[i][j] = (i + 1) * (j + 1);
        }
    }

    /* Check specific values and return 5*6 = 30 */
    if (table[2][3] != 12) return 1;  /* 3*4 = 12 */
    if (table[4][5] != 30) return 2;  /* 5*6 = 30 */

    return table[4][5];
}
