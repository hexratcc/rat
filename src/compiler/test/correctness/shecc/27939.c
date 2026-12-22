// expect: 20
struct point {
    int x;
    int y;
};

int main() {
    struct point p1;
    struct point p2;
    p1.x = 10;
    p1.y = 15;
    p2.x = 3;
    p2.y = 2;
    return p1.x + p1.y - p2.x - p2.y;
}
