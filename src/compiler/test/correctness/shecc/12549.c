// expect: 12
struct pair { int x; int y; };
struct outer { struct pair pair; int tail; };
int main(void) {
    struct outer value = (struct outer){{2, 3}, 7};
    return value.pair.x + value.pair.y + value.tail;
}
