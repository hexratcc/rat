// expect: 15
struct pair { int x; int y; };
struct outer { struct pair values[2]; int tail; };
int main(void) {
    struct outer value = {{{1, 2}, {3, 4}}, 5};
    return value.values[0].x + value.values[0].y + value.values[1].x +
           value.values[1].y + value.tail;
}
