// expect: 250
struct values { int a; int b; int c; int d; int e; };
int consume(struct values value) {
    value.a = 100;
    return value.a + value.b + value.c + value.d + value.e;
}
int main(void) {
    struct values source = {10, 20, 30, 40, 50};
    return consume(source) + source.a;
}
