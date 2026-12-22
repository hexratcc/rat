// expect: 6
int main()
{
    int b = 1;
    int *p = &b;
    b = 5;
    *p = *p + 1;
    return b;
}
