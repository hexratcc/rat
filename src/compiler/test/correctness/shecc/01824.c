// expect: 0
int global_unbraced_hyperplane[2][2][2][2] =
    { [0] = { [1] = 2, 3, 4, 5 }, 6, 7, 8 };
int nested_unbraced_hyperplane(void) {
    int automatic_values[2][2][2][2] =
        { [0] = { [1] = 2, 3, 4, 5 }, 6, 7, 8 };
    static int static_values[2][2][2][2] =
        { [0] = { [1] = 2, 3, 4, 5 }, 6, 7, 8 };
    return automatic_values[0][1][0][0] != 2 ||
           automatic_values[0][1][0][1] != 3 ||
           automatic_values[0][1][1][0] != 4 ||
           automatic_values[0][1][1][1] != 5 ||
           automatic_values[1][0][0][0] != 6 ||
           automatic_values[1][0][0][1] != 7 ||
           automatic_values[1][0][1][0] != 8 ||
           static_values[0][1][0][0] != 2 ||
           static_values[0][1][0][1] != 3 ||
           static_values[0][1][1][0] != 4 ||
           static_values[0][1][1][1] != 5 ||
           static_values[1][0][0][0] != 6 ||
           static_values[1][0][0][1] != 7 ||
           static_values[1][0][1][0] != 8 ||
           global_unbraced_hyperplane[0][1][0][0] != 2 ||
           global_unbraced_hyperplane[0][1][0][1] != 3 ||
           global_unbraced_hyperplane[0][1][1][0] != 4 ||
           global_unbraced_hyperplane[0][1][1][1] != 5 ||
           global_unbraced_hyperplane[1][0][0][0] != 6 ||
           global_unbraced_hyperplane[1][0][0][1] != 7 ||
           global_unbraced_hyperplane[1][0][1][0] != 8;
}
int main(void) { return nested_unbraced_hyperplane(); }
