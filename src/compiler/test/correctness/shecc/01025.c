// expect: 0
int a[8][64];
int after(int i)
{
    int k, s = 0;
    for (k = 2; k < 64; k++)
        s += a[i][k];
    return s + k;
}
int never(int i)
{
    int s = 0;
    for (int k = 5; k < 3; k++)
        s += a[i][k];
    return s;
}
int from_two(int i)
{
    int s = 0;
    for (int k = 2; k < 64; k++)
        s += a[i][k];
    return s;
}
int main()
{
    for (int i = 0; i < 8; i++)
        for (int k = 0; k < 64; k++)
            a[i][k] = i + k;
    return after(1) != 2141 || never(1) != 0 || from_two(1) != 2077;
}
