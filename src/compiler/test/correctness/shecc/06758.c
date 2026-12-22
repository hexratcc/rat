// expect: 22
int f(int a, int b, int c)
{
    int k = 4;
    int r = k * b;
    return r + (k >> a);
}

int main()
{
    return f(1, 5, 64);
}
