// expect: 2
int main(void) {
    int *values[4];
    return &values[3] - &values[1];
}
