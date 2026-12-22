// expect: 7
int main() {
    char *str = "A\a\b\v\f";
    return str[1];  /* Should return '\a' = 7 */
}
