// expect: 42
static int increment(int value);
int increment(int value) { return value + 1; }
int main(void) {
    int (*internal_call)(int) = increment;
    return internal_call(41);
}
