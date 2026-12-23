// expect: 13
struct grid { int values[2][2][2]; };
int main(void) {
    struct grid value = {{{{1, 2}, {3, 4}}, {{5, 6}, {7, 8}}}};
    return value.values[1][0][1] + value.values[1][1][0];
}
