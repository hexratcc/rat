// expect: 30
int sum(int *p, int n) {
    int total = 0;
    for (int i = 0; i < n; i++)
        total += p[i];
    return total;
}
int main() {
    int a[] = {5, 10, 15};
    return sum(a, 3);  /* Should return 5+10+15=30 */
}
