// expect: 19
void put(char *s, int i)
{
    s[i] = 9;
}
int main(void)
{
    char buf[4];
    int i = 2;
    buf[2] = 1;
    int x = buf[i];
    put(buf, i);
    int y = buf[i];
    return x * 10 + y;
}
