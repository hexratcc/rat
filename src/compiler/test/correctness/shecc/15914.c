// expect: 3
int f(long a, long b)
{
    long x = a - b;
    long *p = &b;
    return (int) x;
}
int main() { return f(5, 2); }
