// expect: 17
int global_values[][2] = {[3][1] = 7};
int local_values(void) {
    int values[][2] = {{1}, {2, 3}};
    return values[0][0] + values[0][1] + values[1][0] + values[1][1];
}
int static_values(void) {
    static int values[][2] = {[2][1] = 4};
    return values[2][0] + values[2][1];
}
int main(void) {
    return global_values[3][0] + global_values[3][1] + local_values() +
           static_values();
}
