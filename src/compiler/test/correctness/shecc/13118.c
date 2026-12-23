// expect: 10
struct point { int x; int y; };
int main() {
    struct point pts[2] = { {1, 2}, {3, 4} };
    return pts[0].x + pts[0].y + pts[1].x + pts[1].y;
}
