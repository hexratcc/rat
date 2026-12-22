// expect: 4
typedef struct { char c; int value; } inner_t;
struct outer { char tag; inner_t inner; short tail; };
int main(void) {
    struct outer value;
    return (sizeof(value) == 16) +
           ((char *)&value.inner - (char *)&value == 4) +
           ((char *)&value.tail - (char *)&value == 12) +
           (sizeof(value.inner) == 8);
}
