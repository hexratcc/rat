// expect: 2
typedef int *int_pointer;
int main(void) {
    int value = 1;
    int_pointer restrict pointer = &value;
    *pointer += 1;
    return value;
}
