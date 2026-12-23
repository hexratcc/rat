// expect: 120
typedef union {
    int x;
    char c;
} union1_t;

typedef union {
    int y;
    char d;
} union2_t;

int main() {
    union1_t u1;
    union2_t u2;
    u1.x = 50;
    u2.y = 70;
    return u1.x + u2.y;  /* Returns 120 */
}
