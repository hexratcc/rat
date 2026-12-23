// expect: 8
typedef int (*function_selector_t)(int);
int increment_selected(int value) { return value + 1; }
int decrement_selected(int value) { return value - 1; }
int select_and_call(int select)
{
    function_selector_t callback =
        select ? increment_selected : decrement_selected;
    return callback(4);
}
int main(void) { return select_and_call(1) + select_and_call(0); }
