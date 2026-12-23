// expect: 42
int add(int left, int right) { return left + right; }
int main(void) {
    int (*callback)(int, int) = add;
    return (add)(19, 23) + (callback)(8, 13) + (*callback)(5, 16) == 84
               ? 42
               : 1;
}
