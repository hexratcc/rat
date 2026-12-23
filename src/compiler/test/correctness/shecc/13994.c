// expect: 3
int bump(int *value) { *value = *value + 1; return *value; }
int main(void) {
    int value = 0;
    for (; value < 3; bump(&value)) {}
    return value;
}
