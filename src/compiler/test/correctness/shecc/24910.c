// expect: 56
int f(int a, int b)
{
    int *p = &b;
    int x = a * b;
    *p = 5;
    int y = a * b;
    return x + y;
}
int main(void)
{
    return f(7, 3);
}
