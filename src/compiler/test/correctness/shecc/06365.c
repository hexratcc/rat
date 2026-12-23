// expect: 9
union typedef_value { int left; int right; };
typedef union typedef_value *value_pointer;
int main(void) {
    union typedef_value value;
    value.right = 9;
    value_pointer pointer = &value;
    return pointer[0].right;
}
