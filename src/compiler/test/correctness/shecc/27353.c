// expect: 65
typedef union {
    int i;
    char c;
} char_int_union_t;

int main() {
    char_int_union_t u;
    u.c = 65;  /* ASCII 'A' */
    return u.c;  /* Returns 65 */
}
