// expect: 12
struct outer { int values[2]; int tail; };
int main(void) {
    struct outer value = (struct outer){{2, 3}, 7};
    return value.values[0] + value.values[1] + value.tail;
}
