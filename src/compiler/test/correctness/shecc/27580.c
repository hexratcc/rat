// expect: 200
typedef union {
    int total;
    int sum;
} modify_union_t;

int main() {
    modify_union_t u;
    u.total = 100;
    u.sum += 100;  /* Modifies same memory location */
    return u.total;  /* Returns 200 */
}
