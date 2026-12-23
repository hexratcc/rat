// expect: 88
typedef struct {
    int x;
    int y;
} coord_t;

int main() {
    int a = 10;
    coord_t pos;
    int b = 20;
    coord_t vel;
    pos.x = 15;
    pos.y = 18;
    vel.x = 25;
    vel.y = 20;
    return a + b + pos.x + pos.y + vel.x;  /* 10+20+15+18+25 = 88 */
}
