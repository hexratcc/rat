// expect: 1
int main(void) {
    int value = 1;
    int * const fixed = &value;
    int * const *indirect = &fixed;
    int * const *copy = (int * const *)indirect;
    return **copy;
}
