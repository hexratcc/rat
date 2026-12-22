// expect: 0
int sum(int *p, int n) {
    int s = 0;
    for (int i = 0; i < n; i++)
        s += p[i];
    return s;
}
int main(void) {
    int s = sum((int[]){1, 2, 3, 0, 0}, 3);
    return s != 6;
}
