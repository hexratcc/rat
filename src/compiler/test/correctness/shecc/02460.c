// expect: 4
_Bool echo_bool(_Bool value) { return value; }
int main(void) {
    _Bool positive = 2;
    _Bool negative = -7;
    _Bool zero = 0;
    positive = 42;
    return (positive == 1) + (negative == 1) + (zero == 0) +
           (echo_bool(-3) == 1);
}
