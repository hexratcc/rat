// expect: 15
typedef union {
    int array[3];
    char bytes[12];
} array_union_t;

int main() {
    array_union_t u;
    u.array[0] = 5;
    u.array[1] = 10;
    u.array[2] = 0;
    return u.array[0] + u.array[1] + u.array[2];  /* Returns 15 */
}
