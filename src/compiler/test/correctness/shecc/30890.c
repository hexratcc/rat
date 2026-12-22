// expect: 0
struct S { int a; char b; };
static int fill(int n)
{
    int a[n];
    for (int i = 0; i < n; i++)
        a[i] = i;
    return a[n - 1] + (int) (sizeof(a) / sizeof(a[0])) + (int) sizeof a / 4;
}
static int loop(int n)
{
    int total = 0;
    for (int i = 1; i <= n; i++) {
        int t[i];
        t[i - 1] = i;
        if (i == 3)
            continue;
        if (i == 6)
            break;
        total += t[i - 1];
    }
    return total;
}
static int early(int n)
{
    int a[n];
    a[0] = 7;
    if (n > 2) {
        int b[n * 2];
        b[0] = 1;
        return a[0] + b[0];
    }
    return a[0];
}
static int rec(int n)
{
    if (n == 0)
        return 0;
    int a[n];
    a[0] = n;
    return a[0] + rec(n - 1);
}
static int structs(int n)
{
    struct S s[n];
    for (int i = 0; i < n; i++) {
        s[i].a = i;
        s[i].b = 'a' + i;
    }
    return s[n - 1].a + s[n - 1].b;
}
static int ptrs(int n)
{
    int x = 5;
    int *p[n];
    for (int i = 0; i < n; i++)
        p[i] = &x;
    return *p[n - 1];
}
static int sw(int n)
{
    switch (n) {
    case 1: {
        int a[n + 2];
        a[2] = 9;
        return a[2];
    }
    default:
        break;
    }
    return 0;
}
static int param(int n, int b[n]) { return b[n - 1]; }
int main(void)
{
    int bad = 0, x[3] = {1, 2, 3};
    bad += fill(10) != 9 + 10 + 10;
    bad += loop(8) != 1 + 2 + 4 + 5;
    bad += early(5) != 8;
    bad += early(1) != 7;
    bad += rec(100) != 5050;
    bad += structs(4) != 3 + 'd';
    bad += ptrs(3) != 5;
    bad += sw(1) != 9;
    bad += param(3, x) != 3;
    for (int k = 0; k < 100000; k++) {
        int a[(k % 7) + 1];
        a[0] = k;
        if (a[0] != k)
            bad++;
    }
    return bad;
}
