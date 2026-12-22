// expect: 47
int main(void)
{
    int a = 4, b = 7;
    int *ptr;
    int **pp = &ptr;
    ptr = &a;
    int x = *ptr;
    *pp = &b;
    int y = *ptr;
    return x * 10 + y;
}
