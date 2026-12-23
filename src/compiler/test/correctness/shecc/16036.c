// expect: 55
int f(int c)
{
    int b = 1;
    int *p = &b;
    if (c)
        b = 2;
    else
        *p = 3;
    return b * 10 + *p;
}
int main() { return f(1) + f(0); }
