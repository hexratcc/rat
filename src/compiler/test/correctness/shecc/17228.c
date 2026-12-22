// expect: 66
int sum1(int a[], int n)
{
    int t = 0;
    for (int i = 0; i < n; i++)
        t += a[i];
    return t;
}
int main()
{
    int m[12];
    for (int i = 0; i < 12; i++)
        m[i] = i;
    return sum1(m, 12);
}
