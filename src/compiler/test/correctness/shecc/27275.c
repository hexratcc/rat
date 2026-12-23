// expect: 42
typedef struct {
    int x;
    int y;
} point_t;

int main() {
    point_t p;
    p.x = 10;
    p.y = 32;
    return p.x + p.y;  /* Returns 42 */
}
