// expect: 13
int add_one(int value) { return value + 1; }
int value = 4, *value_ref = &value, values[2] = {3, 5},
    (*apply)(int) = add_one;
int main(void) { return *value_ref + values[1] + apply(values[0]); }
