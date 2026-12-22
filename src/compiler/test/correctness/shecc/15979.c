// expect: 32
typedef struct { int a; int b; int c; int d; int e; } S;
S f(int a, int b)
{
    S s;
    int x = a - b;
    int *p = &b;
    s.a = x;
    s.b = *p;
    s.c = 0;
    s.d = 0;
    s.e = 0;
    return s;
}
int main()
{
    S s = f(5, 2);
    return s.a * 10 + s.b;
}
