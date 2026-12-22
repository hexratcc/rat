// expect: 0
int main(void) {
    int *values = (int[4]){3, 4};
    return values[2] != 0 || values[3] != 0;
}
