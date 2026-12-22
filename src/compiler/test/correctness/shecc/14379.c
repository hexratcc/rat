// expect: 7
int main(void) {
    int value = 3;
    int *pointer = &value;
    return *pointer += 4;
}
