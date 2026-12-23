// expect: 45
typedef union {
    int value;
    char byte;
} return_union_t;

return_union_t create_union(int val) {
    return_union_t u;
    u.value = val;
    return u;
}

int main() {
    return_union_t result = create_union(45);
    return result.value;  /* Returns 45 */
}
