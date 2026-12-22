// expect: 0
int global_unbraced_designated[2][2][2] = { [0] = { [1] = 2, 3 }, 4, 5 };
int nested_unbraced_designated(void) {
    int automatic_values[2][2][2] = { [0] = { [1] = 2, 3 }, 4, 5 };
    static int static_values[2][2][2] = { [0] = { [1] = 2, 3 }, 4, 5 };
    return automatic_values[0][1][0] != 2 ||
           automatic_values[0][1][1] != 3 ||
           automatic_values[1][0][0] != 4 ||
           automatic_values[1][0][1] != 5 ||
           static_values[0][1][0] != 2 || static_values[0][1][1] != 3 ||
           static_values[1][0][0] != 4 || static_values[1][0][1] != 5 ||
           global_unbraced_designated[0][1][0] != 2 ||
           global_unbraced_designated[0][1][1] != 3 ||
           global_unbraced_designated[1][0][0] != 4 ||
           global_unbraced_designated[1][0][1] != 5;
}
int main(void) { return nested_unbraced_designated(); }
