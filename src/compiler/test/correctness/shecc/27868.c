// expect: 0
int main() {
    int a[5] = {};
    return a[0] + a[1] + a[2] + a[3] + a[4];  /* Should return 0 */
}
