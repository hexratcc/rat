// expect: 7
int main(void) {
    int *rows[2][3];
    return (sizeof rows[0] == 3 * sizeof(int *)) +
           2 * (sizeof(rows[1]) == 3 * sizeof(int *)) +
           4 * (sizeof rows[1][2] == sizeof(int *));
}
