// expect: 5
int main()
{
    int b = 1;
    int *p = &b;
    b = 5;
    return *p;
}
