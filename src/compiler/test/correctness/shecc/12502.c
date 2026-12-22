// expect: 12
struct outer { int values[2]; int tail; };
struct outer value = {{2, 3}, 7};
int main(void) {
    return value.values[0] + value.values[1] + value.tail;
}
