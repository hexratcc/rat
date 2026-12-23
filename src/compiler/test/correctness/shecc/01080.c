// expect: 0
int a[64];
int b[64];
int dot(void)
{
    int s = 0;
    for (int k = 0; k < 64; k++)
        s += a[k] * b[k];
    return s;
}
int main()
{
    for (int i = 0; i < 64; i++) {
        a[i] = i;
        b[i] = 64 - i;
    }
    return dot() != 43680;
}
