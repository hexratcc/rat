// expect: 7
int f(int a, int b)
{
    int x = a + b;
    int *p = &a;
    return x;
}
int main() { return f(5, 2); }
