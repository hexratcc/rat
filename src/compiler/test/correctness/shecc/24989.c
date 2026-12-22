// expect: 57
int main(void)
{
    char buf[4];
    char *s = buf, *t = buf;
    int i = 1;
    s[1] = 5;
    int x = s[i];
    t[i] = 7;
    int y = s[i];
    return x * 10 + y;
}
