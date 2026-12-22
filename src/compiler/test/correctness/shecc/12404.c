// expect: 0
struct point { int x; int y; int z; };
int main(void) {
    struct point p = (struct point){7};
    return p.y != 0 || p.z != 0;
}
