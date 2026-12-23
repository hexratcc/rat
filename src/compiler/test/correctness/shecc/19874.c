// expect: 0
int add(x, y) int x; int y; { return x + y; }
int proto(int a, char *s);
int proto(n, str) int n; char *str; { return n + str[1]; }
int later();
int narrow(c, s) char c; short s; { return c + s; }
int arr(a, n) int a[]; int n; { return a[n - 1]; }
int fn(f, v) int f(int); int v; { return f(v); }
int twice(int v) { return 2 * v; }
long long wide(ll, i) long long ll; register int i; { return ll + i; }
int multi(a, b, c) int a, *b; char c; { return a + *b + c; }
int main(void)
{
    int v[3] = {4, 5, 6};
    int seven = 7;
    int (*fp)() = add;
    return add(1, 2) != 3 || proto(1, "ab") != 'b' + 1 || later(5) != 6 ||
           narrow('a', 1) != 'a' + 1 || arr(v, 3) != 6 || fn(twice, 4) != 8 ||
           wide(0x100000000LL, 1) != 0x100000001LL || multi(1, &seven, 2) != 10 ||
           fp(3, 4) != 7;
}
int later(x) int x; { return x + 1; }
