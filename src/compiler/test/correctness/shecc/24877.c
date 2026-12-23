// expect: 101
int f(int a, int b)
{
    int x = a + b;
    int *p = &a;
    *p = 99;
    int y = a + b;
    return y;
}
int main(void)
{
    return f(1, 2);
}
