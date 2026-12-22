// expect: 57
int g;
int main(void)
{
    int *q = &g;
    g = 4;
    int x = g + 1;
    *q = 6;
    int y = g + 1;
    return x * 10 + y;
}
