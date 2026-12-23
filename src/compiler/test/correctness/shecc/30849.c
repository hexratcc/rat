// expect: 0
int main(void)
{
    int n = 3;
    int a[n];
    a[0] = 7;
    a[2] = 9;
    n = 8;
    return sizeof *(&a) != 12 || sizeof *(&a + 1) != 12 ||
           (*(&a))[2] != 9 || sizeof(a[0]) != 4 ||
           (void *)&a != (void *)&a[0] ||
           (char *)(&a + 1) - (char *)&a != 12 ||
           (char *)(&(a) + 1) - (char *)&a != 12 ||
           (&a + 1) - &a != 1 || *(a + 2) != 9;
}
