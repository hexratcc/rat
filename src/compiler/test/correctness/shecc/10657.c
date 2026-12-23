// expect: 3
int count(int n, ...) { return n; }
int main(void) {
    typedef int scalar_t, variadic_t(int, ...);
    variadic_t *callback = count;
    scalar_t value = callback(3, 1, 2);
    return value;
}
