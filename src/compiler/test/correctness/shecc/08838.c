// expect: 24
int main(void) {
    int values[2][2][3][2] = {0};
    int (*pointer)[2][2][3][2] = &values;
    pointer[0][1][1][2][1] = 24;
    return pointer[0][1][1][2][1];
}
