// expect: 3
int reset(int *value) { *value = 0; return 0; }
int main(void) {
    int value = 7;
    for (reset(&value); value < 3; value++) {}
    return value;
}
