// expect: 100
typedef struct { int x; int y; } point_t;
int main() {
    point_t p = {42, 100};
    return p.y;
}
