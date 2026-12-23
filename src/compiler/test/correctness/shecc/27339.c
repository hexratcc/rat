// expect: 42
typedef union {
    int i;
    char c;
} basic_union_t;

int main() {
    basic_union_t u;
    u.i = 42;
    return u.i;  /* Returns 42 */
}
