// expect: 66
int sum2(int a[3][4], int rows)
{
    int t = 0;
    for (int i = 0; i < rows; i++)
        for (int j = 0; j < 4; j++)
            t += a[i][j];
    return t;
}
int main()
{
    int m[3][4];
    int c = 0;
    for (int i = 0; i < 3; i++)
        for (int j = 0; j < 4; j++) {
            m[i][j] = c;
            c++;
        }
    return sum2(m, 3);
}
