// expect: 10
int main(void)
{
    int i;
    int *p = &i;
    int s = 0;
    for (i = 0; i < 5; i++)
        s += *p;
    return s;
}
