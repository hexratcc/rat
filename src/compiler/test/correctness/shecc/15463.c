// expect: 3
int main() {
    char str[20];
    char *start = str + 2;
    char *end = str + 5;
    return end - start;  /* Should return 3 */
}
