// expect: 10
struct point { int x; int y; };
int main() {
    /* Single element struct arrays now work correctly */
    struct point pts[1] = { {10, 20} };
    return pts[0].x;  /* Returns 10 correctly */
}
