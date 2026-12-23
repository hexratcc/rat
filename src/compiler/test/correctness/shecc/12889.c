// expect: 12
int main(void) {
    int *values = (int[3]){3, 4, 5};
    return values[0] + values[1] + values[2];
}
