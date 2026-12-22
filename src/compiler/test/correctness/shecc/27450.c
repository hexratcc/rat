// expect: 30
typedef union {
    int i;
    char c;
} array_union_t;

int main() {
    array_union_t arr[3];
    arr[0].i = 10;
    arr[1].i = 20;
    arr[2].i = 0;  /* Will be overridden */
    arr[2].c = 0;  /* Sets to 0 */
    return arr[0].i + arr[1].i + arr[2].i;  /* Returns 30 */
}
