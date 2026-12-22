// expect: 0
char c[8];
short h[8];
int w[8];
long long q[8];
int *p[8];
int base_used(int i)
{
    w[i] = -7;
    return w[0] + w[i];
}
int main()
{
    int x = 3;
    for (int i = 0; i < 8; i++) {
        c[i] = -2;
        h[i] = -300;
        w[i] = 100000;
        q[i] = -5;
        p[i] = 0;
    }
    p[x] = &x;
    return c[5] != -2 || h[6] != -300 || w[7] != 100000 || q[4] != -5 ||
           p[1] != 0 || *p[3] != 3 || base_used(2) != 99993;
}
