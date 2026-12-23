// expect: 100
typedef union {
    int value;
    int number;
    int data;
} multi_int_union_t;

int main() {
    multi_int_union_t u;
    u.value = 100;
    return u.number;  /* Returns 100 - same memory location */
}
