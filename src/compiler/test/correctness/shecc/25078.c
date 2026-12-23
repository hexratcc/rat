// expect: 15
char g;
int f(int i)
{
    char *s = &g;
    g = 1;
    int x = s[i];
    g = 5;
    int y = s[i];
    return x * 10 + y;
}
int main(void)
{
    return f(0);
}
