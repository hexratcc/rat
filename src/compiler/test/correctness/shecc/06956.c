// expect: 7
int main(void) {
    typedef int *local_pointer;
    int value = 7;
    local_pointer pointer = &value;
    return *pointer;
}
