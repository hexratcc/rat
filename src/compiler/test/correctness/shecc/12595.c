// expect: 150
struct values { int a; int b; int c; int d; int e; };
int main(void) {
    struct values first = {10, 20, 30, 40, 50};
    struct values second;
    second = first;
    return second.a + second.b + second.c + second.d + second.e;
}
