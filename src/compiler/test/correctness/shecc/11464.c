// expect: 6
int main(void) {
    int value = 6;
    int *restrict direct = (int *restrict)&value;
    int *volatile indirect = (int *volatile)direct;
    return *indirect;
}
