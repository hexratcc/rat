// expect: 42
struct point {
    int x;
    int y;
};

int main() {
    struct point p;
    p.x = 20;
    p.y = 22;
    return p.x + p.y;
}
