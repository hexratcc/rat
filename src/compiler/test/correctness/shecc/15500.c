// expect: 5
struct point { int x; int y; };
int main(void) {
    struct point values[10];
    return &values[8] - &values[3];
}
