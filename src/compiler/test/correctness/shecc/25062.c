// expect: 15
int f(int i)
{
    char c = 1;
    char *s = &c;
    int x = s[i];
    c = 5;
    int y = s[i];
    return x * 10 + y;
}
int main(void)
{
    return f(0);
}
