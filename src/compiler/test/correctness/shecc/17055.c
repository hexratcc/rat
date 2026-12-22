// expect: 73
int global_values[2][2][2] = {[1][0][1] = 2, 3, 4};
int local_values(void) {
    int values[2][2][2] = {[1][0] = {5, 6}, 7, 8};
    return values[1][0][0] + values[1][0][1] + values[1][1][0] +
           values[1][1][1];
}
int static_values(void) {
    static int values[2][2][2] = {[1][0] = {8, 9}, 10, 11};
    return values[1][0][0] + values[1][0][1] + values[1][1][0] +
           values[1][1][1];
}
int main(void) {
    return global_values[1][0][1] + global_values[1][1][0] +
           global_values[1][1][1] + local_values() + static_values();
}
