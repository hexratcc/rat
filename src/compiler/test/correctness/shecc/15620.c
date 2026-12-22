// expect: 15
int main() {
    char str[100];
    char *p = str + 5;
    char *q = str + 20;
    return q - p;  /* 20 - 5 = 15 */
}
