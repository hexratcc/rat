// expect: 50
int main() {
    int a, b;
    int *p1, *p2;
    a = 5; b = 15;
    p1 = &a;
    p2 = &b;
    p1[0] = 100;  /* multiple pointer assignments in same block */
    p2[0] = 200;
    return p1[0] / 2;  /* 100 / 2 = 50 */
}
