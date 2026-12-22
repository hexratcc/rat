// expect: 12
struct triple { int first; int second; int third; };
struct triple make_triple(int first, int second, int third) {
    struct triple value = {first, second, third};
    return value;
}
int main(void) {
    struct triple value = make_triple(3, 4, 5);
    return value.first + value.second + value.third;
}
