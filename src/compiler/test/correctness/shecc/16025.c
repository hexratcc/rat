// expect: 7
int main()
{
    int b = 1;
    int *p = &b;
    for (int i = 0; i < 3; i++)
        b = b + 2;
    return *p;
}
