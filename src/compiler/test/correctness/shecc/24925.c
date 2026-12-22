// expect: 10
int f(int a, int b)
{
    int x = a < b;
    int *p = &a;
    *p = 10;
    int y = a < b;
    return x * 10 + y;
}
int main(void)
{
    return f(1, 2);
}
