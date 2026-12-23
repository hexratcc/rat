// expect: 2
int main(void)
{
    int a = 1;
    int *p = &a;
    a = 2;
    return *p;
}
