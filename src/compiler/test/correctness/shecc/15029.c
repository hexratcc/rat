// expect: 10
int main(void)
{
    int a = 3;
    int *p = &a;
    a = 9;
    *p = a + 1;
    return a;
}
