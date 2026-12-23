// expect: 88
int test_func(char c) {
    return (int)c;
}

int main() {
    int x = 88;
    return test_func((char)x);  /* Returns 88 */
}
