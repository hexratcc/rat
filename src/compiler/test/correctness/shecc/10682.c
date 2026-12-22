// expect: 8
int plus1(int value) { return value + 1; }
int main(void) {
    int plus1 = 0;
    {
        typedef int unary_t(int);
        unary_t plus1;
        return plus1(7);
    }
}
