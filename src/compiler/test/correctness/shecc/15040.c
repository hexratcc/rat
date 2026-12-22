// expect: 5
int pick(int a)
{
    int *p = &a;
    if (a > 2)
        a = 5;
    else
        a = 6;
    return *p;
}
int main(void)
{
    return pick(3);
}
