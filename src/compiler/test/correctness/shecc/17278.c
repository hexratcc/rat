// expect: 78
int main() {
    int matrix[3][4];
    int sum = 0;
    int i, j;

    /* Initialize array */
    for (i = 0; i < 3; i = i + 1) {
        for (j = 0; j < 4; j = j + 1) {
            matrix[i][j] = i * 4 + j + 1;
        }
    }

    /* Calculate sum (1+2+...+12 = 78) */
    for (i = 0; i < 3; i = i + 1) {
        for (j = 0; j < 4; j = j + 1) {
            sum = sum + matrix[i][j];
        }
    }

    return sum;
}
