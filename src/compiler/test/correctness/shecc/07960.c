// expect: 1
int main(void) {
    int rows[2][2] = { { 4, 9 }, { 6, 8 } };
    int (*p)[2] = &rows[1];
    return sizeof(*(p - 1)) == 2 * sizeof(int);
}
