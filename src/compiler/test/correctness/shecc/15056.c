// expect: 41
int main(void)
{
    int x = 7;
    int *p = &x;
    int y = x;
    if (y > 3)
        x = 1;
    else
        x = 2;
    int z = *p;
    *p = z + 40;
    return x;
}
