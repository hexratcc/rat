// expect: 42
int add_values(int a, int b) { return a + b; }
int main() {
    /* Compound literals as function arguments */
    return add_values((int){30}, (int){12});
}
