// expect: 8
int int_ternary_grouped_true_arm = 0 ? (1 ? 2 : 3) : 4;
int int_ternary_nested_true_arm = 0 ? 1 ? 2 : 3 : 4;
int int_ternary_nested_false_arm = 1 ? 5 : 0 ? 6 : 7;
int int_ternary_nested_selected = 1 ? 1 ? 19 : 20 : 21;
int int_ternary_list = 1 ? 22 : 23, int_ternary_list_next = 24;
int int_ternary_deep = 0 ? 1 ? 2 : 3 ? 4 : 5 : 1 ? 25 : 26;
int main(void) {
    static int grouped_static = 0 ? (1 ? 2 : 3) : 18;
    static int nested_static = 1 ? 1 ? 19 : 20 : 21;
    return (int_ternary_grouped_true_arm == 4) +
           (int_ternary_nested_true_arm == 4) +
           (int_ternary_nested_false_arm == 5) +
           (int_ternary_nested_selected == 19) +
           (int_ternary_list == 22 && int_ternary_list_next == 24) +
           (int_ternary_deep == 25) + (grouped_static == 18) +
           (nested_static == 19);
}
