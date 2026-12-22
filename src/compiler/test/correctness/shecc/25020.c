// expect: 59
int f(char *s, int i, int k)
{
    int x = s[i];
    if (k)
        s[i] = 9;
    int y = s[i];
    return x * 10 + y;
}
int main(void)
{
    char buf[4] = {0, 5, 0, 0};
    return f(buf, 1, 1);
}
