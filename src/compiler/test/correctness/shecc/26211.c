// expect: 8
int main() {
    char *str = "A\a\b\v\f";
    return str[2];  /* Should return '\b' = 8 */
}
