// expect: 0
void valid_void_function(void) {}
typedef void valid_void_alias;
typedef void *valid_void_pointer_alias;
int valid_void_pointer_parameter(void *value) { return value != 0; }
int main(void) {
    void *pointer = 0;
    void *pointer_array[1] = { pointer };
    valid_void_pointer_alias alias_pointer_array[1] = { pointer };
    valid_void_alias *alias_pointer = pointer;
    valid_void_function();
    return pointer != 0 || alias_pointer != 0 ||
           pointer_array[0] != 0 || alias_pointer_array[0] != 0 ||
           valid_void_pointer_parameter(pointer);
}
