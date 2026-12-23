// expect: 7
struct point { int x; };
int main(void) {
    struct point point = {0};
    struct point *pointer = &point;
    return (*pointer).x = 7;
}
