// expect: 3
int main(void) {
    int grouped = sizeof("a\0bc");
    int adjacent = sizeof "a\0" "b\0c";
    return (grouped == 5) + 2 * (adjacent == 6);
}
