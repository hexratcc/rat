// expect: 30
struct point { int x; int y; };
int main(void) {
    struct point p = (struct point){10, 20};
    return p.x + p.y;
}
