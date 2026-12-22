// expect: 15
struct outer { int values[2][2]; int tail; };
int main(void) {
    struct outer value = (struct outer){{{1, 2}, {3, 4}}, 5};
    return value.values[0][0] + value.values[0][1] + value.values[1][0] +
           value.values[1][1] + value.tail;
}
