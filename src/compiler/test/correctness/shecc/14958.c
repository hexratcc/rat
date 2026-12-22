// expect: 51
int second_param(int a, int b)
{
    int x = a - b;
    int *p = &b;
    *p = 1;
    return x * 10 + b;
}
int main(void)
{
    return second_param(7, 2);
}
