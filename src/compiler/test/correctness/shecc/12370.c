// expect: 42
typedef struct { short x; short y; } point_t;
int main() {
    point_t p = {42, 100};
    return p.x;
}
