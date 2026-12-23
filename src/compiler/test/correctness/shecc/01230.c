// expect: 92
int a[64], b[64];
int m[8][64];
int reuse(void)
{
    int s = 0, i;
    for (i = 0; i < 64; i++)
        s += a[i] * b[i];
    for (i = 0; i < 64; i++)
        s += a[i];
    return s;
}
int incl(int r)
{
    int s = 0;
    for (int k = 0; k <= 63; k++)
        s += m[r][k];
    for (int k = 2; 64 > k; k++)
        s += m[r][k] * 2;
    return s;
}
void bump(int r)
{
    for (int k = 0; k < 64; k++)
        m[r][k] = m[r][k] + 1;
}
int main()
{
    for (int i = 0; i < 64; i++) {
        a[i] = i;
        b[i] = 64 - i;
        for (int r = 0; r < 8; r++)
            m[r][i] = r * 100 + i;
    }
    bump(3);
    return (reuse() + incl(3) + m[3][5]) & 255;
}
