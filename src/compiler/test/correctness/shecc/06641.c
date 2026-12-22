// expect: 12
int f(int a, int b)
{
    int r = a * b;
    int s = a * b;
    return r + s;
}

int main()
{
    return f(2, 3);
}
