// expect: 13
int f(int a, int b)
{
    int x = a - b;
    if (a > 0) {
        int *p = &b;
        *p = 10;
    }
    return x + b;
}
int main() { return f(5, 2); }
