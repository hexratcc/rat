// expect: 6
int main(void) {
    return (sizeof(("abc")) == 4) + (sizeof((("a" "b"))) == 3) +
           (sizeof((L"ab")) == 3 * sizeof(L"")) +
           (sizeof(((L"a" L"b"))) == 3 * sizeof(L"")) +
           (sizeof(("abc") + 1) == sizeof(char *)) +
           (sizeof ("a" "bc") == 4);
}
