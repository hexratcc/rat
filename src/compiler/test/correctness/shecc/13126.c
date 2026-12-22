// expect: 7
struct point { int x; int y; };
int main(void) {
    struct point pts[2] = { {1, 2}, {3, 4} };
    return pts[1].x + pts[1].y;
}
