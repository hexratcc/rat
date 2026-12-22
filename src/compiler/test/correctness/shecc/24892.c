// expect: 34
void inc(int *p)
{
    *p = *p + 1;
}
int f(int a, int b)
{
    int x = a + b;
    inc(&a);
    int y = a + b;
    return x * 10 + y;
}
int main(void)
{
    return f(1, 2);
}
