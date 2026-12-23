// expect: 1
int function_name_width(void) { return sizeof __func__ == 20; }
int main(void) {
    int value = 0;
    int *pointer = &value;
    return function_name_width() && sizeof value == 4 && sizeof *pointer == 4;
}
