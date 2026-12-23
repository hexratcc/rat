// expect: 48
int plus1(int x) { return x + 1; }
int plus2(int x) { return x + 2; }
int (*callbacks[2][2][2])(int) = {
    {{plus1, &plus2}, {plus2, plus1}},
    {{plus2, plus1}, {plus1, plus2}}
};
int invoke(int value) {
    static int (*local[2][2][2])(int) = {
        {{plus1, plus2}, {plus2, plus1}},
        {{plus2, plus1}, {plus1, plus2}}
    };
    return local[1][0][0](value) + local[1][1][1](value);
}
int main(void) {
    return callbacks[1][0][0](10) + callbacks[1][1][1](10) + invoke(10);
}
