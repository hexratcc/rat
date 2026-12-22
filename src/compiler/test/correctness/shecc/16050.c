// expect: 7
int main()
{
    int b = 1;
    int *p = &b;
    int i = 0;
again:
    b = b + i;
    i++;
    if (i < 4)
        goto again;
    return *p;
}
