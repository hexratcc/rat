// expect: 5
int main(void) {
    int values[10];
    return &values[7] - &values[2];
}
