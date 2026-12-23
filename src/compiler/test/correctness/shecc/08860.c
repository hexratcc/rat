// expect: 6
int main(void) {
    int values[3][2][3] = {0};
    values[1][1][2] = 6;
    return (values + 2 - 1)[0][1][2];
}
