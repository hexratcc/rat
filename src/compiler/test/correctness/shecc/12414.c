// expect: 7
int main(void) {
    int *values = (int[4]){[3] = 5, [1] = 2};
    return values[0] + values[1] + values[2] + values[3];
}
