// expect: 24
int main(void) {
    int values[3][2][2][2] = {0};
    values[1][1][1][1] = 24;
    return (values + 1)[0][1][1][1];
}
