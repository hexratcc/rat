// expect: 10
typedef struct {
    int x;
    int y;
} point_t;

int main() {
    point_t p;
    p.x = 3;
    p.y = 7;
    return p.x + p.y;  /* 3+7 = 10 */
}
