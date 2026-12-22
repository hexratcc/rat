// expect: 23
int plus1(int x) { return x + 1; }
int plus2(int x) { return x + 2; }
struct callbacks { int (*items[2])(int); };
int main(void) {
    struct callbacks value;
    value.items[0] = plus1;
    value.items[1] = plus2;
    return value.items[0](10) + value.items[1](10);
}
