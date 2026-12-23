// expect: 11
int main(void) {
    int rows[1][2] = { { 4, 9 } };
    int (*p)[2] = rows;
    int index = 0;
    int value = ++(*p)[index++];
    return value + index + rows[0][0];
}
