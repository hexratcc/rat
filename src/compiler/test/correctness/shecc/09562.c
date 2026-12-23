// expect: 0
typedef int unary_t(int), count_t;
typedef void setter_t(int *);
int plus1(int value) { return value + 1; }
void set3(int *p) { *p = 3; }
unary_t plus2, *global_callback = plus1;
static unary_t times2;
count_t three = 3;
int apply(unary_t *callback, int value) { return callback(value); }
int main(void) {
    unary_t *callback = plus1;
    setter_t *setter = set3;
    int x = 0;
    setter(&x);
    return callback(7) != 8 || global_callback(1) != 2 || plus2(1) != 3 ||
           times2(4) != 8 || apply(plus1, 2) != 3 || x != three ||
           sizeof(unary_t *) != sizeof(void *);
}
int plus2(int value) { return value + 2; }
static int times2(int value) { return value * 2; }
