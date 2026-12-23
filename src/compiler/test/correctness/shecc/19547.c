// expect: 49
static int increment(int value) { return value + 1; }
int double_value(int value) { return value * 2; }
static int (*internal_call)(int) = increment;
int (*external_call)(int) = double_value;
int (*address_call)(int) = &increment;
static int internal_value = 3;
int external_value = 4;
static int *internal_value_ptr = &internal_value;
int *external_value_ptr = &external_value;
int main(void) {
    return internal_call(20) + external_call(10) + address_call(0) +
           *internal_value_ptr + *external_value_ptr;
}
