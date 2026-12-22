// expect: 13
int increment(int *restrict value) { *value += 1; return *value; }
int main(void) {
    int value = 12;
    int *restrict pointer = &value;
    return increment(pointer);
}
