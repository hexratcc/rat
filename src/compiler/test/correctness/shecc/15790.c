// expect: 4
struct point {
    int x;
    int y;
    int z;
};

int main() {
    struct point pts[10];
    struct point *p1 = pts;
    struct point *p2 = pts + 4;
    return p2 - p1;  /* Struct pointer difference */
}
