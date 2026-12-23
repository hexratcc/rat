// expect: 57
int main(void)
{
    char buf[4];
    int i = 1;
    buf[1] = 5;
    int x = buf[i];
    buf[i] = 7;
    int y = buf[i];
    return x * 10 + y;
}
