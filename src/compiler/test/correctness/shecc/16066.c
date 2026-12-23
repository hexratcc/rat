// expect: 6
int f(int a, int b)
{
    int *p = &b;
    b = a + 5;
    return *p;
}
int main() { return f(1, 2); }
