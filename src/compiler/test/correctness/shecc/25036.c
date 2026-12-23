// expect: 57
int main(void)
{
    char buf[4];
    char *s = buf;
    int i = 1;
    s[1] = 5;
    int x = s[i];
    s[i] += 2;
    return x * 10 + buf[1];
}
