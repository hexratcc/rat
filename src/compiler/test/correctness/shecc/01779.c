// expect: 0
int nested_hyperplane_designated(void) {
    int values[2][2][2][2] = { [0] = { [1] = { [1] = { 2 } } }, 3, 4, 5 };
    return values[0][1][1][0] != 2 || values[0][1][1][1] != 0 ||
           values[1][0][0][0] != 3 || values[1][0][0][1] != 4 ||
           values[1][0][1][0] != 5;
}
int main(void) { return nested_hyperplane_designated(); }
