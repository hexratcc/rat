// expect: 0
int a[8][64];
int b[64][8];
int dot(int i)
{
    int s = 0;
    for (int k = 0; k < 64; k++)
        s += a[i][k] * b[k][i];
    return s;
}
int main()
{
    for (int i = 0; i < 8; i++)
        for (int k = 0; k < 64; k++) {
            a[i][k] = i + k;
            b[k][i] = 64 - k;
        }
    return dot(3) != 49920;
}
