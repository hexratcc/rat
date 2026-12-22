// expect: 0
int main() {
    int x = 0;
    goto skip;
    x = 1;
skip:
    return x;  /* Should return 0 */
}
