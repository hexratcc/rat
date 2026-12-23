// expect: 65
int main() {
    char *str = "A\a\b\v\f";
    return str[0];  /* Should return 'A' = 65 */
}
