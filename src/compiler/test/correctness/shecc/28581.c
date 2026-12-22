// expect: 17
struct ops { int (*apply)(int); int bias; };
int twice(int value) { return value * 2; }
struct ops make_ops(void) {
    struct ops ops = {0, 1};
    ops.apply = twice;
    return ops;
}
int main(void) {
    struct ops ops = make_ops();
    struct ops *q = &ops;
    return make_ops().apply(3) + (*q).apply(4) + (make_ops()).apply(1) +
           make_ops().bias;
}
