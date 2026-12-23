// expect: 12
typedef struct { int a; int b; int c; int d; } quad_t;
int main() {
    quad_t q = {3, 4, 5, 0};
    return q.a + q.b + q.c;  /* 3 + 4 + 5 = 12 */
}
