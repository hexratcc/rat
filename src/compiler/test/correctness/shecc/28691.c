// expect: 24
typedef int hyper_t[2][2][3][2];
hyper_t *hypers(void) {
    static hyper_t value = {0};
    value[1][1][2][1] = 24;
    return &value;
}
int main(void) { return hypers()[0][1][1][2][1]; }
