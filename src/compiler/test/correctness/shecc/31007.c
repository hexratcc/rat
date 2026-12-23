// expect: 0
int f(int n, int a[n++]) { return n; }
int g(int n, int a[n + sizeof(int)]) { return a[0]; }
int main(void)
{
    int a[1] = {5}, n = 3;
    int b[n + sizeof(int)];
    int c[n];
    b[6] = 1;
    return (f(3, a) != 4) + (g(1, a) != 5) + ((int) sizeof((c)) != 12) +
           ((int) sizeof(((c))) != 12) + ((int) sizeof(b) != 7 * 4);
}
