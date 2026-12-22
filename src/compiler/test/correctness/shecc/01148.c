// expect: 0
int a[64];
int m[8][8];
int f1()
{
    int s = 0;
    int i = -1;
    while (i < 6) {
        i++;
        s += m[i][3];
    }
    return s * 1000 + i;
}
int f2()
{
    int s = 0;
    int i = -1;
    while (i < 9) {
        i++;
        s += a[i];
    }
    return s;
}
int main()
{
    int junk[16];
    for (int i = 0; i < 16; i++)
        junk[i] = 1000 + i;
    for (int i = 0; i < 64; i++)
        a[i] = i * 3 + 1;
    for (int r = 0; r < 8; r++)
        for (int c = 0; c < 8; c++)
            m[r][c] = r * 8 + c;
    return f1() != 189006 || junk[3] != 1003 || f2() != 145;
}
