// expect: 33
typedef struct {
    int a;
    int b;
} pair_t;

typedef union {
    pair_t pair;
    int values[2];
    char bytes[8];
} complex_union_t;

int main() {
    complex_union_t u;
    u.pair.a = 11;
    u.pair.b = 22;
    return u.values[0] + u.values[1];  /* Returns 33 */
}
