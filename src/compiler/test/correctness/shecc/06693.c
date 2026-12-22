// expect: 38
int f(int a, int b)
{
    int r = a * b;
    int s = a * b;
    while (b-- > 0)
        a += r + s;
    return a;
}

int main()
{
    return f(2, 3);
}
