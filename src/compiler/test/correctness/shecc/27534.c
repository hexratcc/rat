// expect: 25
typedef union {
    int integer;
    char character;
} init_union_t;

int main() {
    init_union_t u1, u2;
    u1.integer = 25;
    u2.character = 25;
    return u1.integer;  /* Returns 25 */
}
