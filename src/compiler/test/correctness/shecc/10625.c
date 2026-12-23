// expect: 5
int plus1(int value) { return value + 1; }
int main(void) {
    typedef int row_t[2], unary_t(int);
    row_t row = {3, 4};
    unary_t *callback = plus1;
    return callback(row[1]);
}
