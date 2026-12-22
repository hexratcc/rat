// expect: 3
int sum_before_write(int a, int b)
{
    int x = a + b;
    int *p = &a;
    *p = 99;
    return x;
}
int main(void)
{
    return sum_before_write(1, 2);
}
