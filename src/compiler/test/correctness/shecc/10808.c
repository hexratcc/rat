// expect: 16
int main(void) {
    int rows[1][2] = { { 4, 9 } };
    int (*p)[2] = rows;
    int value = --(*p)[1];
    return value + rows[0][1];
}
