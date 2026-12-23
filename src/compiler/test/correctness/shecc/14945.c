// expect: 4
int first_param(int a, int b)
{
    int x = a + b;
    int *p = &a;
    return x + *p;
}
int main(void)
{
    return first_param(1, 2);
}
