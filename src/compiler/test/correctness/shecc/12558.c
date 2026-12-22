// expect: 12
struct pair { int x; int y; };
struct outer { struct pair pair; int tail; };
struct outer value = {{2, 3}, 7};
int main(void) {
    return value.pair.x + value.pair.y + value.tail;
}
