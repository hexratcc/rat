// expect: 42
int main(void) {
    int value = 42;
    const int *read_only = (const int *)&value;
    return *read_only;
}
