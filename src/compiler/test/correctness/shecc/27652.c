// expect: 60
typedef union {
    int i;
    char c;
} param_union_t;

int process_union(param_union_t u) {
    return u.i;
}

int main() {
    param_union_t u;
    u.i = 60;
    return process_union(u);  /* Returns 60 */
}
