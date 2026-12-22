// expect: 0
int global_nested_designated[2][2][2] = { [0] = { [1] = { 2 } }, 3, 4, 5 };
int nested_designated(void) {
    static int local[2][2][2] = { [0] = { [1] = { 2 } }, 3, 4, 5 };
    return local[0][1][0] != 2 || local[0][1][1] != 0 ||
           local[1][0][0] != 3 || local[1][0][1] != 4 ||
           local[1][1][0] != 5 || global_nested_designated[0][1][0] != 2 ||
           global_nested_designated[1][0][0] != 3 ||
           global_nested_designated[1][0][1] != 4 ||
           global_nested_designated[1][1][0] != 5;
}
int main(void) { return nested_designated(); }
