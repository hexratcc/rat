// expect: 31
int bool_pointer_object;
_Bool pointer_to_bool(int *value) { return value; }
_Bool bool_identity(_Bool value) { return value; }
int main(void) {
    _Bool direct = &bool_pointer_object;
    int *null_value = 0;
    _Bool passed = pointer_to_bool(&bool_pointer_object);
    _Bool null_result = pointer_to_bool(null_value);
    return direct + 2 * passed + 4 * (!null_result) +
           8 * (bool_identity(&bool_pointer_object) == 1) +
           16 * (bool_identity(null_value) == 0);
}
