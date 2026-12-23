// expect: 42
typedef struct {
    int scalar;
    int x, y;
} mixed_t;

int main() {
    mixed_t m;
    m.scalar = 0;
    m.x = 10;
    m.y = 32;
    return m.x + m.y;  /* Returns 42 */
}
