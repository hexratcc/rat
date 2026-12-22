// expect: 3
int f(int a, int b)
{
    int x = a - b;
    int *p = &b;
    return x;
}
int main() { return f(5, 2); }
